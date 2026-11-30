"""Checks for the optional indexed-load assembler dialect."""
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build_overlay as bo


def expansion(op="lhu", symbol="D_800E78DA", base="$3", dest="$2"):
    return ("# EXPAND_AT START\n.set\tnoat\n"
            f"lui\t$at,%hi({symbol})\n"
            f"addu\t$at,$at,{base}\n"
            f"{op}\t{dest},%lo({symbol})($at)\n"
            ".set\tat\n# EXPAND_AT END")


class IndexedLoadDialectTests(unittest.TestCase):
    def test_distinct_destination_restores_compiler_macro(self):
        for op in ("lb", "lbu", "lh", "lhu", "lw"):
            with self.subTest(op=op):
                self.assertEqual(bo.use_indexed_load_destination(expansion(op)),
                                 f"{op}\t$2,D_800E78DA($3)\n.set\tat")

    def test_base_destination_alias_keeps_at_expansion(self):
        for base, dest in (("$3", "$3"), ("$v1", "$3"), ("$3", "$v1"),
                           ("$s8", "$fp"), ("$1", "$2")):
            with self.subTest(base=base, dest=dest):
                text = expansion(base=base, dest=dest)
                self.assertEqual(bo.use_indexed_load_destination(text), text)

    def test_zero_at_and_unknown_destinations_remain_unchanged(self):
        for dest in ("$0", "$zero", "$1", "$at", "$unknown", "$33"):
            with self.subTest(dest=dest):
                text = expansion(dest=dest)
                self.assertEqual(bo.use_indexed_load_destination(text), text)

    def test_mismatched_symbol_or_unrelated_block_stays_unchanged(self):
        text = expansion().replace("%lo(D_800E78DA)", "%lo(other)")
        self.assertEqual(bo.use_indexed_load_destination(text), text)
        self.assertEqual(bo.use_indexed_load_destination("nop\n"), "nop\n")

    def test_profile_is_limited_to_the_assigned_function(self):
        self.assertEqual(bo.PER_FUNC_INDEXED_LOAD_DEST, frozenset({"func_800BE028"}))


if __name__ == "__main__":
    unittest.main()
