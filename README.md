# World Soccer Jikkyou Winning Eleven 3 Final Ver. — Decompilation

Matching decompilation and native-port research for the Japanese PlayStation
release **World Soccer Jikkyou Winning Eleven 3 Final Ver.**, revision 1
(`SLPM_861.62`).

The matching build reconstructs the retail boot executable and all five
confirmed runtime overlays byte for byte. The recovered source provides a
reference for native-port work.

## Status

All **1,778 routines** in the verified inventory have matching source.
Some routines use scoped PlayStation-specific assembly for hardware operations
and calling conventions.

| Module | Matching routines |
|---|---:|
| Resident boot executable | 1,366 |
| SELECT | 366 |
| ENTER | 31 |
| SELFORM | 13 |
| UNIFORM | 1 |
| SELSND | 1 |
| **Total** | **1,778** |

Four small resident ranges remain in their original assembly slots and occupy
28 bytes in total. Their addresses are `0x800AD570`, `0x800B2F78`,
`0x800B5BC8`, and `0x800BF484`. The verified inventory covers the boot
executable and the five confirmed overlays.

## Decompilation progress

![Instruction-weighted map of the 1,778 matching routines and four retained assembly ranges](docs/images/decompilation-progress.png)

The December 17, 2026 treemap weights each tile by its original four-byte
instruction slots. Green marks matched routines and gray marks retained assembly
ranges. The right panel enlarges the same five overlays shown on the left.

## Verified target

| Property | Value |
|---|---|
| Boot executable | `SLPM_861.62` |
| SHA-1 | `7e480656a295dced6ec187286773ab897651e995` |
| File size | `882,688` bytes (`0xD7800`) |
| Load address | `0x80010000` |
| Entry point | `0x800156C4` |
| Initial `$gp` | `0x800E6A8C` |

## What is and is not included

This repository does not contain the game, disc images, extracted executables,
BIOS files, media assets, or proprietary SDK and toolchain files. You must
provide your own legally obtained copy of the game and any required proprietary
tools. A fresh clone is not playable and cannot build or verify the game without
those local inputs.

The repository contains reverse-engineering research: configuration, hashes,
disassembly, matching source code, documentation, and original project tooling.
It is not affiliated with or endorsed by Konami. All game names, trademarks,
and copyrighted material belong to their respective owners.

## Repository layout

- `config/` — splat configuration, symbols, relocations and overlay metadata.
- `docs/` — measured disc/layout findings, decisions and contributor workflow.
- `asm/` — generated disassembly and retained handwritten assembly.
- `src/` — matching routine sources for the boot executable and overlays.
- `include/` — shared types, symbols and function declarations.
- `tools_src/` — original project tooling; MIT licensed separately.
- `tools/` — downloaded compilers and analysis tools; never committed.
- `extracted/` — generated retail inputs from a legally obtained disc; never
  committed.
- `build/` — generated objects, linker output and comparison reports.

The first PCSX-Redux tracing session is described in
`docs/RUNTIME_TRACE.md`. Regenerate its debugger symbol map with:

```powershell
.venv\Scripts\python.exe tools_src\export_pcsx_symbols.py
```

## First setup

From PowerShell in the repository root:

```powershell
py -m venv .venv
.venv\Scripts\python.exe -m pip install -r requirements.txt
.venv\Scripts\python.exe tools_src\extract.py
.venv\Scripts\splat.exe split config\SLPM_861.62.yaml
.venv\Scripts\python.exe tools_src\build.py --assembly-only
```

`build.py` looks for `mipsel-none-elf-{as,ld,objcopy}` in
`tools/mips/bin` or on `PATH`. Alternatively, pass the toolchain directory as
`--bin-dir C:\path\to\mips\bin`.

Matching C builds additionally expect the PsyQ 4.5 compiler beneath
`tools/psyq45/BIN` and `maspsx.py` at `tools/maspsx/maspsx.py`. These
third-party tools remain local and are ignored by Git.

The resident build also needs a local GNU 2.7 MIPS assembler for routines that
use its object format and scheduling. Pass its path with `--gas27-as` or set
`WE3_GAS27_AS`. Once the local tools are installed, verify the resident executable
from PowerShell.

```powershell
.venv\Scripts\python.exe tools_src\build.py --gas27-as C:\path\to\gas-2.7\as.exe
```

The extractor expects a local ZIP containing a dump made from your legally
obtained disc. The ZIP is not included. It validates the retail executable hash
and writes the boot executable plus suspected code modules beneath `extracted/`.

`build.py` compiles the sources in `src/resident/`, places owned jump tables at
their original addresses, and preserves the four original assembly ranges. The
C-substituted build and the `--assembly-only` baseline both produce the
882,688-byte reference image and verify its retail SHA-1.

The five runtime overlays with confirmed live addresses can be verified in one
command:

```powershell
.venv\Scripts\python.exe -B tools_src\build_overlay.py --all
```

`build_overlay.py` automatically compiles any `func_*.c` beneath the matching
`src/overlays/<name>/` directory through its established compiler profile,
maspsx and GNU binutils, substitutes it at the correct address, and then checks
the complete module SHA-1. Established profiles include PsyQ GCC 2.8.1 and a
locally supplied DOS GCC 2.7.2 compiler through DOSBox-X. Each function uses
its individually verified profile. See
[compiler profiles and local setup](docs/COMPILER_PROFILES.md)
for the additional ignored tools and `--dosbox` / `--dos-cc1` options.

For isolated parallel matching assignments and integration rules, see
[the parallel decompilation handoff](docs/PARALLEL_DECOMP.md).

## Two build lanes

1. **Matching PS1 build** — original addresses, original compiler behavior and
   byte-for-byte output. This is the correctness oracle.
2. **Native PC build** — recovered game C plus host implementations for GPU,
   GTE, SPU/CD audio, CD-ROM, movies, input, timing and saves.

Online play belongs to the native lane. Before networking is added, deterministic
record/replay must prove that identical per-frame inputs produce identical game
state checksums.

## Run under PCSX-Redux

The ignored `tools/pcsx-redux/` checkout contains the emulator source and the
ignored `tools/pcsx-redux-bin/` directory contains the verified Windows build
for the same commit. Your locally supplied multi-track disc dump is expanded
under `extracted/disc/`.

Launch the game from PowerShell:

```powershell
powershell -ExecutionPolicy Bypass -File tools_src\run_emulator.ps1
```

This uses the OpenBIOS bundled with PCSX-Redux and writes the emulator log to
`extracted/pcsx-redux.log`. It also enables the local web and GDB interfaces
used by the read-only analysis tools. To use a legally obtained Japanese
retail BIOS:

```powershell
powershell -ExecutionPolicy Bypass -File tools_src\run_emulator.ps1 -Bios C:\path\to\scph5500.bin
```

While the game is running, a second PowerShell window can report game-state
and controller transitions without pausing emulation:

```powershell
python -B tools_src\trace_game_state.py --watch
```

## Licensing

`tools_src/` is MIT licensed; see `tools_src/LICENSE`.

No license is asserted over `asm/` or `src/`, which are derived from a
copyrighted retail executable for reverse-engineering research. Game media and
SDK files are not distributed.
