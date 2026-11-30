"""SDK-free failure checks for the separately assembled resident object."""

import struct
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest.mock import patch
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build as resident


def fixture(*, data_bytes=b"", bss_size=0, text_size=712, symbol_size=712):
    names = b"\0.text.target\0.data\0.symtab\0.strtab\0.shstrtab\0.bss\0"
    strings = b"\0func_800B7DF4\0"
    symbols = bytes(16) + struct.pack("<IIIBBH", 1, 0, symbol_size, 0x12, 0, 1)
    image = bytearray(52)

    def add(payload):
        offset = len(image)
        image.extend(payload)
        return offset, len(payload)

    text_offset, text_size = add(bytes(text_size))
    data_offset, data_size = add(data_bytes)
    sym_offset, sym_size = add(symbols)
    str_offset, str_size = add(strings)
    names_offset, names_size = add(names)
    sections = [
        (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (names.index(b".text.target"), 1, 6, 0, text_offset, text_size, 0, 0, 4, 0),
        (names.index(b".data"), 1, 3, 0, data_offset, data_size, 0, 0, 4, 0),
        (names.index(b".symtab"), 2, 0, 0, sym_offset, sym_size, 4, 1, 4, 16),
        (names.index(b".strtab"), 3, 0, 0, str_offset, str_size, 0, 0, 1, 0),
        (names.index(b".shstrtab"), 3, 0, 0, names_offset, names_size, 0, 0, 1, 0),
        (names.index(b".bss"), 8, 3, 0, 0, bss_size, 0, 0, 4, 0),
    ]
    shoff = len(image)
    for section in sections:
        image.extend(struct.pack("<IIIIIIIIII", *section))
    image[:6] = b"\x7fELF\x01\x01"
    struct.pack_into("<HH", image, 16, 1, 8)
    struct.pack_into("<I", image, 32, shoff)
    struct.pack_into("<HHH", image, 46, 40, len(sections), 5)
    return bytes(image)


class Gas27ObjectTests(unittest.TestCase):
    def check(self, content):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "target.o"
            path.write_bytes(content)
            return resident.validate_gas27_object(path, "func_800B7DF4")

    def test_expected_text_and_empty_data_are_accepted(self):
        self.assertEqual(len(self.check(fixture())), 712)

    def test_nonempty_data_is_rejected(self):
        with self.assertRaisesRegex(resident.BuildError, "unexpected allocated section"):
            self.check(fixture(data_bytes=b"x"))

    def test_nonempty_bss_is_rejected(self):
        with self.assertRaisesRegex(resident.BuildError, "unexpected allocated section"):
            self.check(fixture(bss_size=4))

    def test_changed_extent_is_rejected(self):
        with self.assertRaisesRegex(resident.BuildError, "text extent"):
            self.check(fixture(text_size=716))

    def test_wrong_function_extent_is_rejected(self):
        with self.assertRaisesRegex(resident.BuildError, "function symbol or size"):
            self.check(fixture(symbol_size=716))

    def test_gas27_version_banner_can_be_written_to_stderr(self):
        with tempfile.TemporaryDirectory() as temporary:
            assembler = Path(temporary) / "as"
            assembler.touch()
            result = SimpleNamespace(returncode=0, stdout="",
                                     stderr="GNU assembler version 2.7 (mipsel)\n")
            with patch.object(resident.subprocess, "run", return_value=result):
                resident.check_gas27_assembler(assembler)

    def test_other_assembler_version_is_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            assembler = Path(temporary) / "as"
            assembler.touch()
            result = SimpleNamespace(returncode=0, stdout="GNU assembler version 2.40\n",
                                     stderr="")
            with patch.object(resident.subprocess, "run", return_value=result):
                with self.assertRaisesRegex(resident.BuildError, "required GNU 2.7"):
                    resident.check_gas27_assembler(assembler)

    def test_non_mips_object_is_rejected(self):
        image = bytearray(fixture())
        struct.pack_into("<H", image, 18, 3)
        with self.assertRaisesRegex(resident.BuildError, "relocatable MIPS"):
            self.check(image)


if __name__ == "__main__":
    unittest.main()
