#!/usr/bin/env python3
"""Build and verify SLPM_861.62 with matching C or its assembly baseline."""

from __future__ import annotations

import argparse
import ast
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

from build_overlay import (
    BuildError as CBuildError,
    compile_c_sources,
    compiled_parts,
    jump_table_slots,
    relocate_jump_table,
)


ROOT = Path(__file__).resolve().parent.parent
EXPECTED = ROOT / "extracted" / "SLPM_861.62"
EXPECTED_SHA1 = "7e480656a295dced6ec187286773ab897651e995"
LINKER = ROOT / "config" / "slpm_861.62.ld"
BUILD = ROOT / "build"

class Gas27Slot(NamedTuple):
    size: int
    padding: int
    frame: int
    mask: str
    section: str


# The original compiler and GNU as 2.7 schedule these three routines as
# independent objects. Two objects also carry the original zero-word tail.
GAS27_SLOTS = {
    "func_800B67B8": Gas27Slot(696, 8, 32, "0x80070000,-4", ".text"),
    "func_800B7DF4": Gas27Slot(712, 0, 64, "0xc0ff0000,-4", ".text.target"),
    "func_800BE938": Gas27Slot(836, 12, 112, "0x803f0000,-8", ".text"),
}


class BuildError(RuntimeError):
    pass


def digest(path: Path) -> str:
    value = hashlib.sha1()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            value.update(block)
    return value.hexdigest()


def find_tool(name: str, bin_dir: Path | None) -> Path:
    executable = name + (".exe" if os.name == "nt" else "")
    candidates = []
    if bin_dir is not None:
        candidates.append(bin_dir / executable)
    candidates.append(ROOT / "tools" / "mips" / "bin" / executable)
    for candidate in candidates:
        if candidate.is_file():
            return candidate.resolve()
    found = shutil.which(name) or shutil.which(executable)
    if found:
        return Path(found).resolve()
    raise BuildError(
        f"cannot find {executable}; pass --bin-dir or place the MIPS binutils "
        "under tools/mips/bin"
    )


def run(command: list[str]) -> None:
    shown = " ".join(command[:6])
    print(f"+ {shown}{' ...' if len(command) > 6 else ''}")
    result = subprocess.run(command, cwd=ROOT, text=True, capture_output=True)
    if result.returncode:
        if result.stdout:
            print(result.stdout, end="", file=sys.stderr)
        if result.stderr:
            print(result.stderr, end="", file=sys.stderr)
        raise BuildError(f"command failed with exit status {result.returncode}")
    if result.stdout:
        print(result.stdout, end="")
    if result.stderr:
        print(result.stderr, end="", file=sys.stderr)


def source_object(source: Path, output: Path, assembler: Path) -> None:
    output.parent.mkdir(parents=True, exist_ok=True)
    run(
        [
            str(assembler),
            "-EL",
            "-march=r3000",
            "-mtune=r3000",
            "-mabi=32",
            "-G0",
            "-no-pad-sections",
            f"-I{ROOT}",
            f"-I{ROOT / 'include'}",
            "-o",
            str(output),
            str(source),
        ]
    )


def function_address(path: Path) -> int:
    stem = path.stem
    if not stem.startswith("func_"):
        raise BuildError(f"unexpected nonmatching assembly filename: {path}")
    try:
        return int(stem.removeprefix("func_"), 16)
    except ValueError as error:
        raise BuildError(f"invalid function address in {path.name}") from error


def export_linkage_labels(text: str) -> str:
    """Make compiler-local $L labels linkable across resident objects.

    Resident rodata and text assemble as separate objects, so the $L labels
    an owned jump table references must be explicitly global; without .globl
    GAS keeps them object-local and the link fails. Only definition lines are
    affected, and .globl emits no section content.
    """
    lines: list[str] = []
    exported: set[str] = set()
    for line in text.splitlines():
        match = re.fullmatch(r"(\$L_[A-Za-z0-9_]+):", line.strip())
        if match and match.group(1) not in exported:
            lines.append(f".globl {match.group(1)}")
            exported.add(match.group(1))
        lines.append(line)
    return "\n".join(lines)


def write_text_aggregate(compiled: dict[str, Path] | None = None) -> Path:
    compiled = compiled or {}
    functions = sorted(
        (ROOT / "asm" / "nonmatchings" / "5EBC").glob("func_*.s"),
        key=function_address,
    )
    if not functions:
        raise BuildError("no generated functions; run splat split first")
    unknown = sorted(set(compiled) - {path.stem for path in functions})
    if unknown:
        raise BuildError("resident C has no assembly slot: " + ", ".join(unknown))
    output = BUILD / "generated" / "5EBC.s"
    rodata_output = BUILD / "generated" / "800.rodata.s"
    rodata_output.parent.mkdir(parents=True, exist_ok=True)
    # A stale generated rodata from an earlier run must never reach the
    # assembler when this run claims no tables.
    rodata_output.unlink(missing_ok=True)
    rodata: str | None = None
    claimed_slots: set[str] = set()
    lines = ['.include "macro.inc"', ".set noat", ".set noreorder", ".section .text"]
    handwritten = re.compile(
        r"^(\s*)/\*\s+[0-9A-F]+\s+[0-9A-F]+\s+([0-9A-F]{8})\s+\*/"
        r".*?/\* handwritten instruction \*/\s*$"
    )
    raw_count = 0
    text_section = ".text"
    for path in functions:
        original_lines = path.read_text(encoding="utf-8").splitlines()
        if path.stem in GAS27_SLOTS and path.stem in compiled:
            slot = GAS27_SLOTS[path.stem]
            ends = [index for index, line in enumerate(original_lines)
                    if re.fullmatch(r"\s*endlabel\s+" + re.escape(path.stem) + r"\s*", line)]
            if len(ends) != 1:
                raise BuildError(f"{path.stem}: missing or duplicate original endlabel")
            tail = [line for line in original_lines[ends[0] + 1:] if line.strip()]
            if len(tail) * 4 != slot.padding or any(
                not re.fullmatch(r"\s*/\*\s+[0-9A-F]+\s+[0-9A-F]+\s+00000000\s+\*/\s+nop\s*", line)
                for line in tail
            ):
                raise BuildError(f"{path.stem}: unexpected original trailing contents")
            text_section = f".text.after.{path.stem}"
            lines.append(f'.section {text_section},"ax"')
            continue
        if path.stem in compiled:
            text, table = compiled_parts(compiled[path.stem], path.stem)
            if table is not None:
                # The table's entries live in the separately assembled rodata
                # object; the labels they name must link across objects.
                text = export_linkage_labels(text)
                tables = (table,) if isinstance(table, str) else table
                for slot, generated in zip(jump_table_slots(path.stem), tables,
                                           strict=True):
                    if slot[0] in claimed_slots:
                        raise BuildError(f"{path.stem}: table slot already claimed: {slot[0]}")
                    claimed_slots.add(slot[0])
                    if rodata is None:
                        rodata = (ROOT / "asm" / "data" / "800.rodata.s").read_text(
                            encoding="utf-8"
                        )
                    rodata = relocate_jump_table(rodata, path.stem, generated, slot)
            ends = [index for index, line in enumerate(original_lines)
                    if re.fullmatch(r"\s*endlabel\s+" + re.escape(path.stem) + r"\s*", line)]
            if len(ends) != 1:
                raise BuildError(f"{path.stem}: missing or duplicate original endlabel")
            section = ".section .text"
            if text_section != ".text":
                section = f'.section {text_section},"ax"'
                text = re.sub(r"(?m)^[ \t]*(?:\.section[ \t]+)?\.text[ \t]*$", section, text)
            lines.extend((f"/* matching C: {path.stem} */", text,
                          ".set noat", ".set noreorder", section))
            # Replace only the function, not original padding/data after its end.
            original_lines = original_lines[ends[0] + 1:]
            if any(line.strip() for line in original_lines):
                lines.append(f"/* original post-function tail: {path.stem} */")
        else:
            lines.append(f"/* {path.relative_to(ROOT).as_posix()} */")
        for line in original_lines:
            match = handwritten.match(line)
            if match:
                # Preserve Splat's source word literally. This covers PS1 GTE
                # opcodes and occasional unreachable data decoded as a MIPS-II
                # pseudo-instruction, which GNU as may otherwise expand.
                encoded = int.from_bytes(bytes.fromhex(match.group(2)), "little")
                line = f"{match.group(1)}.word 0x{encoded:08X}"
                raw_count += 1
            lines.append(line)
    output.write_text("\n".join(lines) + "\n", encoding="utf-8")
    if rodata is not None:
        # Same cross-object rule for the table label defined in the rodata.
        rodata_output.write_text(export_linkage_labels(rodata), encoding="utf-8")
    print(f"text functions: {len(functions)} ({len(compiled)} matching C substitutions, "
          f"{raw_count} raw instruction words, "
          f"{len(claimed_slots)} owned jump tables)")
    return output


def write_encoded_data(source: Path) -> Path:
    """Emit GNU-as data with splat strings encoded as the game's Shift-JIS."""
    output = BUILD / "generated" / source.name
    output.parent.mkdir(parents=True, exist_ok=True)
    asciz = re.compile(r'^(\s*)/\*.*?\*/\s*\.asciz\s+(".*")\s*$')
    lines: list[str] = []
    converted = 0
    for line in source.read_text(encoding="utf-8").splitlines():
        match = asciz.match(line)
        if match:
            value = ast.literal_eval(match.group(2))
            encoded = b"".join(
                bytes((ord(character),))
                if ord(character) <= 0xFF
                else character.encode("shift_jis")
                for character in value
            ) + b"\0"
            values = ", ".join(f"0x{byte:02X}" for byte in encoded)
            line = f"{match.group(1)}.byte {values}"
            converted += 1
        lines.append(line)
    output.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"data strings: {converted} converted to Shift-JIS")
    return output


def first_difference(expected: bytes, actual: bytes) -> str:
    common = min(len(expected), len(actual))
    offset = next((i for i in range(common) if expected[i] != actual[i]), common)
    if offset == common and len(expected) == len(actual):
        return "none"
    before = max(0, offset - 8)
    after = min(common, offset + 8)
    return (
        f"offset {offset:#x}; expected[{before:#x}:{after:#x}]="
        f"{expected[before:after].hex()} actual={actual[before:after].hex()}"
    )


def read_defsyms() -> list[str]:
    """Translate splat's generated symbol assignments for GNU ld."""
    arguments: list[str] = []
    for filename in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
        path = ROOT / "config" / filename
        if not path.is_file():
            continue
        for raw_line in path.read_text(encoding="utf-8").splitlines():
            line = raw_line.split("//", 1)[0].split("#", 1)[0].strip().rstrip(";")
            if not line or "=" not in line:
                continue
            symbol, value = (part.strip() for part in line.split("=", 1))
            arguments.extend(("--defsym", f"{symbol}={value}"))
    return arguments


def validate_gas27_object(path: Path, name: str) -> bytes:
    """Reject extra allocated sections or a changed function extent."""
    slot = GAS27_SLOTS[name]
    data = path.read_bytes()
    try:
        if data[:6] != b"\x7fELF\x01\x01":
            raise ValueError("expected little-endian ELF32")
        if struct.unpack_from("<HH", data, 16) != (1, 8):
            raise ValueError("expected a relocatable MIPS object")
        shoff = struct.unpack_from("<I", data, 32)[0]
        entsize, count, names_index = struct.unpack_from("<HHH", data, 46)
        if entsize < 40 or not count or names_index >= count:
            raise ValueError("invalid section table")
        sections = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * entsize)
                    for i in range(count)]

        def contents(section: tuple[int, ...]) -> bytes:
            offset, size = section[4], section[5]
            if offset + size > len(data):
                raise ValueError("section extends past object")
            return data[offset:offset + size]

        names = contents(sections[names_index])

        def name_at(strings: bytes, offset: int) -> str:
            end = strings.find(b"\0", offset)
            if end < 0:
                raise ValueError("unterminated symbol or section name")
            return strings[offset:end].decode("ascii")

        named = {name_at(names, section[0]): (index, section)
                 for index, section in enumerate(sections)}
        if len(named) != len(sections):
            raise ValueError("duplicate section names")
        text_index, text = named[slot.section]
        if text[1] != 1 or text[2] & 6 != 6:
            raise ValueError("invalid executable text section")
        text_bytes = contents(text)
        if len(text_bytes) != slot.size + slot.padding or any(text_bytes[slot.size:]):
            raise ValueError("unexpected text extent or alignment tail")
        for section_name, (_, section) in named.items():
            # .reginfo is assembler metadata, discarded by the linker.
            if section[5] and (section_name in (".data", ".bss", ".sdata", ".sbss", ".rodata")
                               or (section[2] & 2 and section_name not in (slot.section, ".reginfo"))):
                raise ValueError(f"unexpected allocated section {section_name}")
        _, symtab = named[".symtab"]
        if symtab[6] >= count or symtab[9] != 16:
            raise ValueError("invalid symbol table")
        symbols, strings = contents(symtab), contents(sections[symtab[6]])
        matches = []
        for offset in range(0, len(symbols), 16):
            name_offset, value, size, info, _other, section = struct.unpack_from(
                "<IIIBBH", symbols, offset)
            if name_at(strings, name_offset) == name:
                matches.append((value, size, section, info))
        if matches != [(0, slot.size, text_index, 0x12)]:
            raise ValueError("unexpected function symbol or size")
        return text_bytes
    except (IndexError, KeyError, UnicodeError, struct.error, ValueError) as error:
        raise BuildError(f"{name}: invalid GNU 2.7 object: {error}") from error


def check_gas27_assembler(assembler: Path) -> None:
    if not assembler.is_file():
        raise BuildError(f"cannot find GNU 2.7 assembler: {assembler}")
    version = subprocess.run([str(assembler), "--version"], cwd=ROOT,
                             text=True, capture_output=True)
    if version.returncode or not re.search(r"GNU assembler version 2\.7(?:\s|$)",
                                            version.stdout + version.stderr):
        raise BuildError(f"{assembler} is not the required GNU 2.7 assembler")


def assemble_gas27(name: str, source: Path, assembler: Path, objcopy: Path) -> None:
    slot = GAS27_SLOTS[name]
    address = name.removeprefix("func_")
    generated = BUILD / "generated" / f"{address}.gas27.s"
    generated.parent.mkdir(parents=True, exist_ok=True)
    compiler_text = source.read_text(encoding="utf-8")
    if not re.search(rf"(?m)^[ \t]*\.frame[ \t]+\$sp,{slot.frame},\$31(?:[ \t]|$)",
                     compiler_text):
        raise BuildError(f"{name}: unexpected stack frame")
    if not re.search(rf"(?mi)^[ \t]*\.mask[ \t]+{re.escape(slot.mask)}(?:[ \t]|$)",
                     compiler_text):
        raise BuildError(f"{name}: unexpected saved registers")
    if slot.section != ".text":
        # Avoid GNU as 2.7's default 16-byte padding for this one slot.
        compiler_text, count = re.subn(
            r"(?m)^[ \t]*\.text[ \t]*$", f'.section {slot.section},"ax"', compiler_text
        )
        if count != 1:
            raise BuildError(f"{name}: expected one compiler text directive")
    generated.write_text(compiler_text, encoding="utf-8", newline="\n")
    raw = BUILD / "src" / f"{address}.gas27.raw.o"
    output = BUILD / "src" / f"{address}.gas27.o"
    raw.parent.mkdir(parents=True, exist_ok=True)
    run([str(assembler), "-EL", "-mips1", "-G0", "-o", str(raw), str(generated)])
    original_text = validate_gas27_object(raw, name)
    run([str(objcopy), "--strip-debug", str(raw), str(output)])
    if validate_gas27_object(output, name) != original_text:
        raise BuildError(f"{name}: objcopy changed text")


def gas27_linker_script(names: list[str]) -> Path:
    script = LINKER.read_text(encoding="utf-8")
    old = "        build/src/5EBC.o(.text);"
    if script.count(old) != 1:
        raise BuildError("unexpected resident linker script layout")
    sections = [old]
    for name in names:
        slot = GAS27_SLOTS[name]
        address = name.removeprefix("func_")
        sections.extend((f"        build/src/{address}.gas27.o({slot.section});",
                         f"        build/src/5EBC.o(.text.after.{name});"))
    output = BUILD / "generated" / "gas27.ld"
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(script.replace(old, "\n".join(sections)), encoding="utf-8")
    return output


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin-dir", type=Path, help="directory containing mipsel-none-elf binutils")
    parser.add_argument("--psyq-bin", type=Path, help="local PsyQ BIN directory for matching C")
    parser.add_argument("--maspsx", type=Path, help="local maspsx.py for matching C")
    parser.add_argument("--dosbox", type=Path, help="local DOSBox-X for DOS compiler profiles")
    parser.add_argument("--dos-cc1", type=Path, help="local DOS CC1PSX.EXE")
    parser.add_argument("--gas27-as", type=Path, help="local GNU 2.7 MIPS assembler")
    parser.add_argument("--assembly-only", action="store_true", help="verify the original assembly baseline")
    args = parser.parse_args()
    try:
        if not EXPECTED.is_file():
            raise BuildError("missing extracted/SLPM_861.62; run tools_src/extract.py")
        if digest(EXPECTED) != EXPECTED_SHA1:
            raise BuildError("extracted/SLPM_861.62 has the wrong SHA-1")
        if not LINKER.is_file():
            raise BuildError("missing generated linker script; run splat split first")

        assembler = find_tool("mipsel-none-elf-as", args.bin_dir)
        linker = find_tool("mipsel-none-elf-ld", args.bin_dir)
        objcopy = find_tool("mipsel-none-elf-objcopy", args.bin_dir)

        compiled = {} if args.assembly_only else compile_c_sources(
            "RESIDENT", BUILD / "resident", args.psyq_bin, args.maspsx,
            args.dosbox, args.dos_cc1, source_dir=ROOT / "src" / "resident",
        )

        link_script = LINKER
        gas27_names = sorted(compiled.keys() & GAS27_SLOTS.keys())
        if gas27_names:
            gas27 = args.gas27_as or (Path(os.environ["WE3_GAS27_AS"])
                                      if os.environ.get("WE3_GAS27_AS") else None)
            if gas27 is None:
                raise BuildError("GNU 2.7 object slots require --gas27-as or WE3_GAS27_AS")
            check_gas27_assembler(gas27)
            for name in gas27_names:
                assemble_gas27(name, compiled[name], gas27, objcopy)
            link_script = gas27_linker_script(gas27_names)

        text_aggregate = write_text_aggregate(compiled)
        # Compiled jump tables replace their owned original rodata slots; the
        # original file is assembled unchanged when no function claims a table.
        rodata_source = BUILD / "generated" / "800.rodata.s"
        if not rodata_source.is_file():
            rodata_source = ROOT / "asm" / "data" / "800.rodata.s"

        jobs = [
            (ROOT / "asm" / "header.s", BUILD / "asm" / "header.o"),
            (rodata_source, BUILD / "asm" / "data" / "800.rodata.o"),
            (
                write_encoded_data(ROOT / "asm" / "data" / "B6874.data.s"),
                BUILD / "asm" / "data" / "B6874.data.o",
            ),
            (ROOT / "asm" / "data" / "D728C.sdata.s", BUILD / "asm" / "data" / "D728C.sdata.o"),
            (text_aggregate, BUILD / "src" / "5EBC.o"),
        ]
        for source, output in jobs:
            if not source.is_file():
                raise BuildError(f"missing generated source: {source.relative_to(ROOT)}")
            source_object(source, output, assembler)

        padding = ROOT / "assets" / "load_padding.bin"
        padding_object = BUILD / "assets" / "load_padding.o"
        padding_object.parent.mkdir(parents=True, exist_ok=True)
        if not padding.is_file():
            raise BuildError("missing assets/load_padding.bin; run splat split first")
        run(
            [
                str(objcopy),
                "-I",
                "binary",
                "-O",
                "elf32-littlemips",
                "-B",
                "mips",
                "--rename-section",
                ".data=.data,alloc,load,data,contents",
                str(padding),
                str(padding_object),
            ]
        )

        elf = BUILD / "slpm_861.62.elf"
        image = BUILD / "SLPM_861.62"
        run(
            [
                str(linker),
                "-EL",
                "-T",
                str(link_script),
                "-Map",
                str(BUILD / "slpm_861.62.map"),
                "--no-check-sections",
                *read_defsyms(),
                "-o",
                str(elf),
            ]
        )
        run([str(objcopy), "-O", "binary", str(elf), str(image)])

        wanted = EXPECTED.read_bytes()
        actual = image.read_bytes()
        actual_sha1 = hashlib.sha1(actual).hexdigest()
        print(f"wanted: {EXPECTED_SHA1} ({len(wanted)} bytes)")
        print(f"built : {actual_sha1} ({len(actual)} bytes)")
        if actual_sha1 != EXPECTED_SHA1:
            raise BuildError(f"binary mismatch: {first_difference(wanted, actual)}")
        for name in gas27_names:
            offset = int(name.removeprefix("func_"), 16) - 0x80010000 + 0x800
            size = GAS27_SLOTS[name].size
            if actual[offset:offset + size] != wanted[offset:offset + size]:
                raise BuildError(f"{name}: code bytes differ")
            print(f"{name}: all {size} code bytes match")
        print("MATCH")
        return 0
    except (BuildError, CBuildError, OSError) as error:
        print(f"build: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
