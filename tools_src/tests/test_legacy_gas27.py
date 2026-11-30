"""SDK-free checks for the restricted source-based integer-pseudo profile.

Expected instructions follow official binutils 2.7 tc-mips.c:2695-2870 and
mips-opc.c:90-92, not retail code or the implementation under test. Archive:
https://ftp.gnu.org/gnu/binutils/binutils-2.7.tar.gz
SHA256 3f336a30166b85fa894271b4663a0ec427d797019cda8c468e7ba1b13baa162b.
These tests do not claim an original historical assembler binary oracle.

Pure tests always run. Optional word fixtures use current GNU tools from PATH
or WE3_TEST_MIPS_AS / WE3_TEST_MIPS_OBJCOPY, never an SDK or retail file.
"""
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build_overlay
from legacy_gas27 import expand_gas27_integer_pseudos as expand


def statements(text):
    return [re.sub(r"\s+", " ", line.partition("#")[0].strip())
            for line in text.splitlines() if line.partition("#")[0].strip()]


def normalized_labels(text):
    labels = re.findall(r"(?m)^\s*(\.L[A-Za-z0-9_.$]+):", text)
    for index, label in enumerate(labels):
        text = re.sub(re.escape(label) + r"(?![A-Za-z0-9_.$])", f"@L{index}", text)
    return statements(text)


class LegacyIntegerPseudoTests(unittest.TestCase):
    def test_four_register_macros_have_complete_independent_guards(self):
        for op, raw, transfer in (("div", "div", "mflo"),
                                  ("rem", "div", "mfhi"),
                                  ("divu", "divu", "mflo"),
                                  ("remu", "divu", "mfhi")):
            expected = [".set reorder", ".set noreorder", ".set noat",
                        f"{raw} $zero,$8,$9", "bne $9,$zero,@L0", "nop",
                        "break 7", "@L0:"]
            if op in ("div", "rem"):
                expected += ["addiu $at,$zero,-1", "bne $9,$at,@L1",
                             "lui $at,0x8000", "bne $8,$at,@L1", "nop",
                             "break 6", "@L1:"]
            expected += [".set at", ".set reorder", f"{transfer} $2",
                         ".set noreorder"]
            with self.subTest(op=op):
                self.assertEqual(normalized_labels(expand(f"{op} $2,$8,$9\n")), expected)

    def test_all_numeric_gprs_are_valid_destinations(self):
        for number in range(1, 32):
            with self.subTest(number=number):
                self.assertIn(f"mflo ${number}", statements(expand(f"div ${number},$8,$9\n")))
        for number in (0, *range(2, 32)):
            with self.subTest(numerator=number):
                self.assertIn(f"div $zero,${number},$9",
                              statements(expand(f"div $2,${number},$9\n")))
            if number:
                with self.subTest(divisor=number):
                    self.assertIn(f"div $zero,$8,${number}",
                                  statements(expand(f"div $2,$8,${number}\n")))

    def test_named_aliases_and_all_real_result_overlap_forms(self):
        aliases = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
                   "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp s8 ra").split()
        for alias in aliases:
            with self.subTest(alias=alias):
                self.assertIn(f"addu ${alias},${alias},$zero",
                              statements(expand(f"move ${alias},${alias}\n")))
                if alias not in ("zero", "at"):
                    result = statements(expand(f"rem ${alias},${alias},${alias}\n"))
                    self.assertIn(f"div $zero,${alias},${alias}", result)
                    self.assertIn(f"mfhi ${alias}", result)
        for operands in ("$2,$2,$4", "$4,$2,$4", "$2,$2,$2", "$v1,$v1,$v0"):
            with self.subTest(operands=operands):
                self.assertIn("mflo " + operands.split(",")[0],
                              statements(expand("div " + operands + "\n")))

    def test_move_always_selects_nontrapping_addu_alias(self):
        result = statements(expand("move $v0,$a0\nmove $0,$at\nmove $31,$30\n"))
        self.assertEqual(result, [".set reorder", "addu $v0,$a0,$zero",
                                  "addu $0,$at,$zero", "addu $31,$30,$zero",
                                  ".set noreorder"])

    def test_raw_zero_destination_division_is_not_a_result_macro(self):
        for op in ("div", "divu"):
            for zero in ("$zero", "$0"):
                source = f"{op} {zero},$8,$9 # retain this raw instruction\n"
                with self.subTest(op=op, zero=zero):
                    result = expand(source)
                    self.assertIn(source, result)
                    self.assertNotIn("mflo", result)
                    self.assertNotIn("break", result)

    def test_zero_destination_remainder_is_explicitly_unsupported(self):
        for op in ("rem", "remu"):
            for zero in ("$zero", "$0"):
                with self.subTest(op=op, zero=zero), self.assertRaises(ValueError):
                    expand(f"{op} {zero},$8,$9\n")

    def test_gpr_zero_numerator_remains_a_supported_actual_value(self):
        self.assertIn("div $zero,$zero,$9", statements(expand("div $2,$zero,$9\n")))

    def test_at_inputs_and_literal_zero_divisors_fail_closed(self):
        for op in ("div", "divu", "rem", "remu"):
            for operands in ("$2,$at,$9", "$2,$1,$9", "$2,$8,$at",
                             "$2,$8,$1", "$2,$8,$zero", "$2,$8,$0"):
                with self.subTest(op=op, operands=operands), self.assertRaises(ValueError):
                    expand(f"{op} {operands}\n")

    def test_malformed_registers_counts_and_immediates_fail_closed(self):
        for source in ("div", "div $2,$8", "div $2,$8,$9,$10",
                       "div $2,$8,3", "div $2,$8,-1", "div $2,$8,0x10",
                       "move", "move $2", "move $2,$3,$4"):
            with self.subTest(source=source), self.assertRaises(ValueError):
                expand(source + "\n")
        for register in ("$32", "$-1", "$hi", "$lo", "$f0", "$r8", "8"):
            with self.subTest(register=register), self.assertRaises(ValueError):
                expand(f"div $2,$8,{register}\n")
            with self.subTest(move=register), self.assertRaises(ValueError):
                expand(f"move $2,{register}\n")

    def test_comments_whitespace_and_unrelated_instructions(self):
        source = "# div $2,$8,7 is only a comment\n  lw $8,0($4) # real load\n"
        result = expand(source + "\trem\t$v0, $t0, $t1 # actual division\n")
        self.assertIn(source, result)
        self.assertIn("div $zero,$t0,$t1", statements(result))
        self.assertEqual(expand("# .word 1\n"), ".set\treorder\n# .word 1\n.set\tnoreorder\n")

    def test_outer_at_and_reorder_modes_restore_before_transfer(self):
        for at in ("at", "noat"):
            for order in ("reorder", "noreorder"):
                with self.subTest(at=at, order=order):
                    result = statements(expand(f".set {order}\n.set {at}\nrem $2,$8,$9\n"))
                    transfer = result.index("mfhi $2")
                    self.assertEqual(result[transfer - 2:transfer],
                                     [f".set {at}", f".set {order}"])
                    self.assertEqual(result[-1], ".set noreorder")

    def test_nomacro_rejects_result_macros_but_not_actual_instructions(self):
        prefix = ".set noreorder\n.set nomacro\n"
        for op in ("div", "divu", "rem", "remu"):
            with self.subTest(op=op), self.assertRaises(ValueError):
                expand(prefix + f"{op} $2,$8,$9\n")
        self.assertIn("div $zero,$8,$9", statements(expand(prefix + "div $zero,$8,$9\n")))
        self.assertIn("addu $2,$4,$zero", statements(expand(prefix + "move $2,$4\n")))
        self.assertIn("mflo $2", statements(expand(prefix + ".set macro\ndiv $2,$8,$9\n")))

    def test_unsupported_modes_directives_and_compound_statements_fail_closed(self):
        sources = (".set", ".set push", ".set pop", ".set at=$t0", ".set mips2",
                   ".set volatile", ".set unknown", ".word 1", ".byte 1", ".short 1",
                   ".comm object,4", ".lcomm object,4", ".space 4", ".org 16",
                   ".ascii \"data\"", ".rdata", ".data", ".sdata", ".bss", ".sbss",
                   ".section .rodata", ".section .text,\"ax\"", ".section .text_extra",
                   "label: div $2,$8,$9", "nop; div $2,$8,$9",
                   ".align 2; div $2,$8,$9", "DIV $2,$8,$9", "MOVE $2,$4")
        for source in sources:
            with self.subTest(source=source), self.assertRaises(ValueError):
                expand(source + "\n")

    def test_explicit_delay_slot_macros_reject_across_labels_and_modes(self):
        branches = ("b finish", "bal finish", "beq $4,$5,finish", "beqz $4,finish",
                    "bne $4,$5,finish", "bnez $4,finish", "bgez $4,finish",
                    "bgezal $4,finish", "bgtz $4,finish", "blez $4,finish",
                    "bltz $4,finish", "bltzal $4,finish", "j finish", "jal finish",
                    "jr $31", "jalr $31,$4", "bc0f finish", "bc0t finish",
                    "bc1f finish", "bc1t finish", "bc2f finish", "bc2t finish",
                    "bc3f finish", "bc3t finish", "blt $4,$5,finish",
                    "bltu $4,$5,finish", "ble $4,$5,finish", "bleu $4,$5,finish",
                    "bgt $4,$5,finish", "bgtu $4,$5,finish", "bge $4,$5,finish",
                    "bgeu $4,$5,finish")
        for branch in branches:
            for op in ("div", "remu"):
                source = (".set noreorder\n.set nomacro\n" + branch
                          + "\n# no instruction yet\nslot:\n.set macro\n"
                          + op + " $2,$8,$9\nfinish:\nnop\n")
                with self.subTest(branch=branch, op=op), self.assertRaises(ValueError):
                    expand(source)

    def test_unfilled_explicit_delay_slot_cannot_leak_into_next_function(self):
        for tail in ("", "# still no instruction\n", "slot:\n", ".end fixture\n"):
            with self.subTest(tail=tail), self.assertRaises(ValueError):
                expand(".set noreorder\njr $31\n" + tail)
        # Reorder-mode branches are not explicit slots; GNU as fills their delay.
        self.assertIn("jr $31", statements(expand("jr $31\n")))

    def test_real_single_instruction_can_fill_explicit_delay_slot(self):
        source = (".set noreorder\nbne $4,$5,finish\nmove $2,$4\n"
                  "rem $3,$8,$9\nfinish:\nnop\n")
        result = statements(expand(source))
        branch = result.index("bne $4,$5,finish")
        self.assertEqual(result[branch + 1], "addu $2,$4,$zero")
        self.assertIn("mfhi $3", result)

    def test_macro_labels_are_unique_reserved_and_function_local(self):
        result = expand("div $2,$8,$9\nremu $3,$10,$11\n")
        labels = re.findall(r"(?m)^(\.L[A-Za-z0-9_.$]+):", result)
        self.assertEqual(len(labels), 3)
        self.assertEqual(len(set(labels)), 3)
        with self.assertRaises(ValueError):
            expand(result)
        first = build_overlay.namespace_assembler_locals(result, "unit_first")
        second = build_overlay.namespace_assembler_locals(result, "unit_second")
        self.assertEqual(first.replace("unit_first", "unit_second"), second)
        self.assertTrue(set(re.findall(r"(?m)^(\.L[^:]+):", first)).isdisjoint(
            re.findall(r"(?m)^(\.L[^:]+):", second)))


class AssemblerDialectSelectionTests(unittest.TestCase):
    name = "func_dialect_unit"

    def selected(self):
        return patch.dict(build_overlay.PER_FUNC_ASSEMBLER_DIALECT,
                          {self.name: "gas27-integer-pseudos"})

    def test_default_profile_is_byte_for_byte_unchanged(self):
        source = "move $2,$4\nrem $2,$2,$5\n"
        with patch.dict(build_overlay.PER_FUNC_ASSEMBLER_DIALECT, {self.name: "aspsx"}):
            text, options = build_overlay.assembler_translation(source, self.name)
        self.assertEqual(text, source)
        self.assertEqual(options, ["--aspsx-version=2.79", "--macro-inc", "--expand-div"])
        with patch.dict(build_overlay.PER_FUNC_MASPSX_VERSION, {self.name: "2.34"}):
            self.assertEqual(build_overlay.assembler_translation(source, self.name)[1][0],
                             "--aspsx-version=2.34")

    def test_selected_profile_uses_only_passthrough_and_is_mode_isolated(self):
        with self.selected():
            first, options = build_overlay.assembler_translation("div $2,$8,$9\n", self.name)
            second, _ = build_overlay.assembler_translation("remu $3,$10,$11\n", self.name)
        self.assertEqual(options, ["--passthrough"])
        self.assertTrue(first.startswith(".set\treorder\n"))
        self.assertTrue(first.endswith(".set\tnoreorder\n"))
        self.assertTrue(second.startswith(".set\treorder\n"))
        self.assertIn(".set reorder", statements(second))
        self.assertNotIn("break 6", second)

    def test_mixed_profile_settings_unknown_dialect_and_invalid_text_reject(self):
        for mapping, value in ((build_overlay.PER_FUNC_MASPSX_VERSION, "2.79"),
                               (build_overlay.PER_FUNC_SMALL_DATA, frozenset({"object"})),
                               (build_overlay.PER_FUNC_JUMP_TABLES, ("jtbl_unit", 1))):
            with self.subTest(mapping=id(mapping)), self.selected(), patch.dict(mapping, {self.name: value}):
                with self.assertRaises(build_overlay.BuildError):
                    build_overlay.assembler_translation("nop\n", self.name)
        with patch.dict(build_overlay.PER_FUNC_ASSEMBLER_DIALECT, {self.name: "unknown"}):
            with self.assertRaises(build_overlay.BuildError):
                build_overlay.assembler_translation("nop\n", self.name)
        with self.selected(), self.assertRaises(build_overlay.BuildError):
            build_overlay.assembler_translation("div $2,$8,3\n", self.name)


class OptionalGnuWordTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.assembler = os.environ.get("WE3_TEST_MIPS_AS") or shutil.which("mipsel-none-elf-as")
        cls.objcopy = os.environ.get("WE3_TEST_MIPS_OBJCOPY") or shutil.which("mipsel-none-elf-objcopy")
        if not cls.assembler or not cls.objcopy:
            raise unittest.SkipTest("optional current GNU MIPS assembler/objcopy not configured")

    def words(self, body):
        with tempfile.TemporaryDirectory(prefix="we3-gas27-test-") as directory:
            root = Path(directory)
            source, obj, binary = root / "fixture.s", root / "fixture.o", root / "fixture.bin"
            source.write_text(expand(".text\nfixture:\n" + body), encoding="utf-8")
            commands = ([self.assembler, "-EL", "-march=r3000", "-mtune=r3000", "-mabi=32",
                         "-G0", "-no-pad-sections", "-o", str(obj), str(source)],
                        [self.objcopy, "-O", "binary", "-j", ".text", str(obj), str(binary)])
            for command in commands:
                result = subprocess.run(command, capture_output=True, text=True, timeout=30)
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            data = binary.read_bytes()
            self.assertEqual(len(data) % 4, 0)
            return list(struct.unpack("<" + "I" * (len(data) // 4), data))

    def test_four_operations_have_literal_expected_words(self):
        signed = [0x0109001A, 0x15200002, 0, 0x0007000D, 0x2401FFFF,
                  0x15210004, 0x3C018000, 0x15010002, 0, 0x0006000D]
        unsigned = [0x0109001B, 0x15200002, 0, 0x0007000D]
        for op, guard, transfer in (("div", signed, 0x00001012),
                                     ("rem", signed, 0x00001010),
                                     ("divu", unsigned, 0x00001012),
                                     ("remu", unsigned, 0x00001010)):
            with self.subTest(op=op):
                self.assertEqual(self.words(f"{op} $2,$8,$9\naddu $3,$2,$zero\n"),
                                 guard + [transfer, 0x00401821, 0])

    def test_move_and_overlap_store_have_no_false_consumer_delay(self):
        self.assertEqual(self.words("move $2,$8\n"), [0x01001021])
        self.assertEqual(self.words("divu $3,$3,$2\nsh $3,84($7)\n"),
                         [0x0062001B, 0x14400002, 0, 0x0007000D,
                          0x00001812, 0xA4E30054, 0])

    def test_signed_result_can_overlap_divisor_or_both_inputs(self):
        ordinary_guard = [0x0109001A, 0x15200002, 0, 0x0007000D, 0x2401FFFF,
                          0x15210004, 0x3C018000, 0x15010002, 0, 0x0006000D]
        self.assertEqual(self.words("div $9,$8,$9\naddu $3,$9,$zero\n"),
                         ordinary_guard + [0x00004812, 0x01201821, 0])
        self.assertEqual(self.words("div $8,$8,$8\naddu $3,$8,$zero\n"),
                         [0x0108001A, 0x15000002, 0, 0x0007000D, 0x2401FFFF,
                          0x15010004, 0x3C018000, 0x15010002, 0, 0x0006000D,
                          0x00004012, 0x01001821, 0])

    def test_true_predecessor_load_and_hi_boundaries_are_preserved(self):
        guard = [0x0109001A, 0x15200002, 0, 0x0007000D, 0x2401FFFF,
                 0x15210004, 0x3C018000, 0x15010002, 0, 0x0006000D, 0x00001010]
        tail = [0x00401821, 0]
        self.assertEqual(self.words("lw $9,0($4)\nrem $2,$8,$9\naddu $3,$2,$zero\n"),
                         [0x8C890000, 0] + guard + tail)
        self.assertEqual(self.words("mfhi $4\nrem $2,$8,$9\naddu $3,$2,$zero\n"),
                         [0x00002010, 0, 0] + guard + tail)
        self.assertEqual(self.words("rem $2,$8,$9\nmult $2,$4\n"),
                         guard + [0, 0, 0x00440018])

    def test_implicit_branch_slot_and_explicit_noreorder_state(self):
        guard = [0x0109001A, 0x15200002, 0, 0x0007000D, 0x2401FFFF,
                 0x15210004, 0x3C018000, 0x15010002, 0, 0x0006000D, 0x00001010]
        self.assertEqual(self.words("bne $4,$zero,finish\nrem $2,$8,$9\n"
                                    "finish:\naddu $3,$2,$zero\n"),
                         [0x1480000C, 0] + guard + [0x00401821, 0])
        self.assertEqual(self.words(".set noreorder\nrem $2,$8,$9\nmult $2,$4\n"),
                         guard + [0x00440018])


if __name__ == "__main__":
    unittest.main()
