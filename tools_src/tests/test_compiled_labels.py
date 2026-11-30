"""SDK-free regression checks for combined compiler/maspsx local labels."""
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from build_overlay import PER_FUNC_JUMP_TABLES, compiled_parts, namespace_assembler_locals


class CompiledLocalLabelTests(unittest.TestCase):
    def parse(self, text, name):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "compiled.s"
            path.write_text(text, encoding="utf-8")
            return compiled_parts(path, name)

    def test_division_labels_are_disjoint_across_functions(self):
        source = (".text\nbnez $a0,.L_NOT_DIV_BY_ZERO_195\nnop\nbreak 7\n"
                  ".L_NOT_DIV_BY_ZERO_195:\n"
                  "bne $a0,$at,.L_DIV_BY_POSITIVE_SIGN_195\nnop\n"
                  ".L_DIV_BY_POSITIVE_SIGN_195:\nmflo $v0\n")
        first, table = self.parse(source, "func_first")
        second, other_table = self.parse(source, "func_second")
        self.assertIsNone(table)
        self.assertIsNone(other_table)
        for suffix in ("NOT_DIV_BY_ZERO_195", "DIV_BY_POSITIVE_SIGN_195"):
            self.assertEqual(first.count(f".L_func_first__{suffix}"), 2)
            self.assertEqual(second.count(f".L_func_second__{suffix}"), 2)
            self.assertNotIn(f".L_{suffix}", first + second)
        self.assertEqual(first.replace("func_first", "func_second"), second)

    def test_only_defined_complete_symbol_tokens_change(self):
        source = (".Lpart:\n.Lpart_more:\n"
                  "b .Lpart\n.word .Lpart_more+4\n"
                  "lui $at,%hi(.Lpart)\naddiu $at,$at,%lo(.Lpart)\n"
                  ".word .Lexternal,other.Lpart,.Lpart_missing\n1:\nb 1b\n")
        result = namespace_assembler_locals(source, "unit")
        self.assertIn(".L_unit_part:\n.L_unit_part_more:", result)
        self.assertIn(".word .L_unit_part_more+4", result)
        self.assertIn("%hi(.L_unit_part)", result)
        self.assertIn("%lo(.L_unit_part)", result)
        self.assertIn(".word .Lexternal,other.Lpart,.Lpart_missing", result)
        self.assertIn("1:\nb 1b", result)

    def test_strings_and_comments_keep_original_bytes(self):
        source = ('.Lsame:\n.ascii ".Lsame \\".Lsame"\n'
                  '# .Lsame is a comment\n/* .Lsame is also a comment */\n'
                  'b .Lsame # leave .Lsame in this comment\n')
        result = namespace_assembler_locals(source, "unit")
        self.assertTrue(result.startswith(".L_unit_same:\n"))
        self.assertIn('.ascii ".Lsame \\".Lsame"', result)
        self.assertIn('# .Lsame is a comment', result)
        self.assertIn('/* .Lsame is also a comment */', result)
        self.assertIn('b .L_unit_same # leave .Lsame in this comment', result)

    def test_indented_dot_dollar_and_repeated_definitions_keep_identity(self):
        source = "  .Ldiv.1$end:\nb .Ldiv.1$end\n.Ldiv.1$end:\n"
        self.assertEqual(namespace_assembler_locals(source, "unit"),
                         "  .L_unit_div.1$end:\nb .L_unit_div.1$end\n"
                         ".L_unit_div.1$end:\n")

    def test_existing_gcc_jump_table_namespacing_stays_compatible(self):
        name = "func_unit"
        source = (".section .rodata\n$L10:\n.word $L0\n.word $L1\n.text\n"
                  "$L0:\nb .Lguard\nnop\n.Lguard:\nmflo $v0\n$L1:\nnop\n")
        with patch.dict(PER_FUNC_JUMP_TABLES, {name: ("jtbl_unit", 2)}):
            code, table = self.parse(source, name)
        self.assertIn("$L_func_unit_0:", code)
        self.assertIn("b .L_func_unit_guard", code)
        self.assertIn(".L_func_unit_guard:", code)
        self.assertIn("$L_func_unit_10:", table)
        self.assertIn(".word $L_func_unit_0", table)
        self.assertIn(".word $L_func_unit_1", table)

    def test_no_assembler_local_labels_preserves_text(self):
        source = '.text\nfunc_unit:\njr $ra\nnop\n.ascii ".Lliteral"\n'
        self.assertEqual(namespace_assembler_locals(source, "unit"), source)


if __name__ == "__main__":
    unittest.main()
