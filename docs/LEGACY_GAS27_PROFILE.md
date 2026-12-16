# Scoped GNU 2.7 integer-pseudo compatibility

`PER_FUNC_ASSEMBLER_DIALECT` in `tools_src/build_overlay.py` can opt a
function into `gas27-integer-pseudos`. Unlisted functions keep their existing
ASPSX version and translation options. This is not a global compiler change,
a complete historical assembler, or proof of the game's original toolchain.

The implementation in `tools_src/legacy_gas27.py` expands supported
register-divisor `div`, `divu`, `rem` and `remu` pseudo-instructions before
ordinary GNU assembly. It emits the documented zero-divisor and signed
overflow checks, then restores the surrounding assembler mode before
`mflo`/`mfhi`. These result transfers do not require a load-delay NOP before
an ordinary GPR consumer. Real memory-load, branch and HI/LO hazards remain
the assembler's responsibility. MIPS1 `move` selects `addu`, the first legal
alias in the historical opcode table, rather than modern GNU's `or` alias.

Behavior is derived from the official
[GNU binutils 2.7 source archive](https://ftp.gnu.org/gnu/binutils/binutils-2.7.tar.gz):
`gas/config/tc-mips.c` (`M_DIV_3`, `M_REM_3`, `M_DIVU_3`, `M_REMU_3`,
`append_insn`, and `mips_ip`) and `opcodes/mips-opc.c` (`move` entries).
The archive's SHA-256 is
`3f336a30166b85fa894271b4663a0ec427d797019cda8c468e7ba1b13baa162b`.
No historical assembler executable is included, and validation does not
claim an original-assembler binary oracle.

The profile accepts a restricted, text-only CC1 assembly grammar. Unsupported
directives/modes, generated data, immediate or literal-zero macro divisors,
AT macro inputs, zero-result remainder aliases, compound statements and
division macros in explicit branch delay slots fail closed. Raw
zero-destination `div`/`divu` instructions remain unexpanded. Other GNU
pseudos are not claimed to reproduce every historical assembler behavior.
New output shapes require separate source review and tests, not silent
fallback. Explicit ASPSX-version, GP-rewrite and owned-table settings cannot
be mixed with this profile.

maspsx runs with `--passthrough` solely to filter compiler/COFF metadata;
its ASPSX instruction translation is not run. The generated assembly then
uses the ordinary MIPS1 assembler/linker pipeline. Expansion never reads
retail instructions, addresses, sizes or expected hashes, and performs no
post-assembly opcode substitution. Local labels are namespaced by the
existing function aggregator. Each substituted function restores
`noreorder` before returning to surrounding original assembly.

SDK-free tests cover expansion, rejection, mode isolation and opt-in routing.
Independent generic machine-word fixtures can additionally run with
`WE3_TEST_MIPS_AS` and `WE3_TEST_MIPS_OBJCOPY` set to local GNU tools.
These do not require a game image or SDK. An accepted game function still
requires exact isolated bytes, no new data/BSS, independent original and
retail-slice comparisons, and the complete linked retail hash.
