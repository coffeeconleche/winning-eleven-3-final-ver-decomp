"""Independent owned dispatch objects must retain their words and boundaries."""
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build_overlay as builder


class GroupedReadonlyTablesTests(unittest.TestCase):
    name = "func_80010000"
    slots = (("jtbl_80011000", 2), ("jtbl_80012000", 1))
    first = ".align 2\n$L_first:\n.word $L_case0\n.word $L_case1\n"
    second = ".align 2\n$L_second:\n.word $L_case2\n"

    def parse(self, data, extra_text=""):
        assembly = f".text\n{self.name}:\n" + extra_text + "jr $ra\nnop\n.section .rodata\n" + data + ".text\n$L_case0:\nnop\n$L_case1:\nnop\n$L_case2:\nnop\n"
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory) / "compiled.s"
            source.write_text(assembly)
            with patch.dict(builder.PER_FUNC_JUMP_TABLES, {self.name: self.slots}):
                return builder.compiled_parts(source, self.name)

    def test_independent_objects_preserve_order_and_words(self):
        code, tables = self.parse(self.first + self.second)
        self.assertEqual(len(tables), 2)
        prefix = "$L_func_80010000_"
        self.assertEqual(tables[0], self.first.replace("$L", prefix))
        self.assertEqual(tables[1], self.second.replace("$L", prefix))
        self.assertNotIn(".word", code)
        self.assertIn("jr $ra\nnop", code)
        for case in range(3):
            self.assertIn(prefix + f"_case{case}:\nnop", code)

    def test_table_count_cannot_absorb_an_extra_word(self):
        with self.assertRaises(builder.BuildError):
            self.parse(self.first + ".word $L_case0\n" + self.second)

    def test_compiler_static_names_keep_relocations_and_do_not_collide(self):
        data = self.first.replace("$L_first:", "dispatch.2:") + self.second
        reference = "lui $at,%hi(dispatch.2)\nlw $v0,%lo(dispatch.2)($at)\n"
        first_code, first_tables = self.parse(data, reference)
        with patch.object(self, "name", "func_80010004"):
            second_code, second_tables = self.parse(data, reference)
        for code, tables, name in (
            (first_code, first_tables, "func_80010000"),
            (second_code, second_tables, "func_80010004"),
        ):
            label = f"$L_{name}_static_dispatch_2"
            self.assertIn(label + ":\n", tables[0])
            self.assertIn(f"%hi({label})", code)
            self.assertIn(f"%lo({label})", code)
            self.assertEqual(tables[0].count(".word"), 2)
        self.assertNotEqual(first_tables[0].splitlines()[1], second_tables[0].splitlines()[1])

    def test_static_names_only_replace_defined_complete_unquoted_tokens(self):
        data = self.first.replace("$L_first:", "dispatch.2:") + self.second
        reference = ('# dispatch.2 stays a comment\n.ascii "dispatch.2"\n'
                     '/* dispatch.2 also stays here */\n'
                     '.word otherdispatch.2,dispatch.20,global.dispatch.2\n'
                     'lui $at,%hi(dispatch.2)\n')
        code, tables = self.parse(data, reference)
        self.assertIn('# dispatch.2 stays a comment\n.ascii "dispatch.2"', code)
        self.assertIn('/* dispatch.2 also stays here */', code)
        self.assertIn('.word otherdispatch.2,dispatch.20,global.dispatch.2', code)
        self.assertIn('%hi($L_func_80010000_static_dispatch_2)', code)
        self.assertEqual(len(tables), 2)

    def test_missing_independent_label_is_rejected(self):
        with self.assertRaises(builder.BuildError):
            self.parse(self.first + ".word $L_case2\n")

    def test_duplicate_object_label_is_rejected(self):
        with self.assertRaises(builder.BuildError):
            self.parse(self.first + self.second.replace("$L_second:", "$L_first:"))

    def test_numeric_data_cannot_masquerade_as_dispatch_words(self):
        with self.assertRaises(builder.BuildError):
            self.parse(self.first + self.second.replace(".word $L_case2", ".word 0x80010000"))

    def test_unowned_tail_is_rejected(self):
        with self.assertRaises(builder.BuildError):
            self.parse(self.first + self.second + ".word $L_case0\n")

    def test_object_alignment_does_not_merge_table_ownership(self):
        code, tables = self.parse(self.first + self.second.replace(".align 2", ".align 3"))
        self.assertEqual(len(tables), 2)
        self.assertTrue(tables[1].startswith(".align 3\n"))
        self.assertNotIn(".word", code)


if __name__ == "__main__":
    unittest.main()
