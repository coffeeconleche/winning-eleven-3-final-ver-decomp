"""A restricted GNU-2.7 integer-pseudo dialect for CC1 MIPS1 text.

Behavior reference: official binutils-2.7 gas/config/tc-mips.c, the
M_DIV_3/M_REM_3 and M_DIVU_3/M_REMU_3 macro cases (lines 2695-2870),
and opcodes/mips-opc.c MOVE aliases (lines 90-92). The first legal ISA1
MOVE alias is ADDU, not the OR alias preferred by current GNU assemblers.
https://ftp.gnu.org/gnu/binutils/binutils-2.7.tar.gz
Archive SHA256: 3f336a30166b85fa894271b4663a0ec427d797019cda8c468e7ba1b13baa162b
Macro expansion is reimplemented from the documented instruction behavior;
no historical assembler executable is bundled or assumed to have been run.

This is not a complete historical assembler or proof of a game's toolchain.
It expands supported register-divisor macros BEFORE ordinary GNU assembly;
it never reads target instructions, expected hashes, addresses or code sizes.
The remaining CC1 text must use the normal GNU dialect, not ASPSX instruction
translation. Strip COFF debug directives only, e.g. maspsx --passthrough.
"""
from __future__ import annotations

import re

_ALIASES = {
    'zero': 0, 'at': 1, 'v0': 2, 'v1': 3,
    **{f'a{i}': 4 + i for i in range(4)},
    **{f't{i}': 8 + i for i in range(8)},
    **{f's{i}': 16 + i for i in range(8)},
    't8': 24, 't9': 25, 'k0': 26, 'k1': 27,
    'gp': 28, 'sp': 29, 'fp': 30, 's8': 30, 'ra': 31,
}
_PREFIX = '.L__gas27_register_div_'
_DIRECTIVES = frozenset({
    '.file', '.text', '.align', '.globl', '.ent', '.end', '.frame',
    '.mask', '.fmask', '.loc', '.type', '.size', '.def', '.scl', '.val',
    '.endef', '.set', '.section',
})
_LABEL = re.compile(r'[A-Za-z_.$][A-Za-z0-9_.$]*:')
_BRANCHES = frozenset({
    'b', 'bal', 'beq', 'beqz', 'bne', 'bnez', 'bgez', 'bgezal',
    'bgtz', 'blez', 'bltz', 'bltzal', 'j', 'jal', 'jr', 'jalr',
    'blt', 'bltu', 'ble', 'bleu', 'bgt', 'bgtu', 'bge', 'bgeu',
    'bc0f', 'bc0t', 'bc1f', 'bc1t', 'bc2f', 'bc2t', 'bc3f', 'bc3t',
})


def _register_number(operand: str) -> int:
    if not operand.startswith('$'):
        raise ValueError('legacy GNU division requires three GPR operands')
    value = operand[1:]
    if value.isdecimal() and 0 <= int(value) <= 31:
        return int(value)
    if value in _ALIASES:
        return _ALIASES[value]
    raise ValueError(f'unsupported legacy GNU division register: {operand}')


def expand_gas27_integer_pseudos(assembly: str) -> str:
    """Expand register DIV/REM and MOVE, preserving surrounding assembler modes.

    Fail closed on immediate divisors, macro AT inputs, literal-zero macro
    divisors, zero-result REM aliases, unsupported modes/directives, generated
    data, compound statements and DIV/REM macros in explicit delay slots.
    Zero-destination DIV/DIVU are real instructions and remain untouched.
    Historical GAS also has raw zero-destination REM aliases, but those are
    deliberately unsupported here. All other pseudos use the normal GNU
    assembler: this is not a complete GNU 2.7 emulator.
    The implementation is deliberately limited; unsupported compiler output
    must get its own validated dialect support instead of silently falling
    back to a different assembler's arithmetic behavior.
    """
    if _PREFIX in assembly:
        raise ValueError('reserved legacy GNU division label prefix in input')
    result = ['.set\treorder']
    noreorder = False
    noat = False
    nomacro = False
    delay_slot = False
    serial = 0
    for line in assembly.splitlines():
        statement = line.partition('#')[0].strip()
        words = statement.split(None, 1)
        op = words[0] if words else ''
        if not statement or _LABEL.fullmatch(statement):
            result.append(line)
            continue
        if ';' in statement or op != op.lower():
            raise ValueError('compound or uppercase legacy GNU statements are unsupported')
        if op.startswith('.'):
            if op not in _DIRECTIVES:
                raise ValueError(f'unsupported legacy GNU text directive: {op}')
        elif ':' in statement:
            raise ValueError('compound legacy GNU statements are unsupported')
        if op == '.set' and len(words) == 2:
            mode = words[1].strip()
            if mode in ('reorder', 'noreorder'):
                noreorder = mode == 'noreorder'
            elif mode in ('at', 'noat'):
                noat = mode == 'noat'
            elif mode in ('macro', 'nomacro'):
                nomacro = mode == 'nomacro'
            else:
                raise ValueError(f'unsupported legacy GNU assembler mode: {mode}')
        elif op == '.set':
            raise ValueError('missing legacy GNU assembler mode')
        if op == '.section' and words[1:] != ['.text']:
            raise ValueError('legacy GNU integer-pseudo profile is text-only')
        if op.startswith('.'):
            result.append(line)
            continue
        in_delay_slot = delay_slot
        delay_slot = noreorder and op in _BRANCHES
        if op == 'move':
            operands = [value.strip() for value in words[1].split(',')] if len(words) == 2 else []
            if len(operands) != 2:
                raise ValueError('legacy GNU MOVE requires two GPR operands')
            for value in operands:
                _register_number(value)
            result.append(f'addu\t{operands[0]},{operands[1]},$zero')
            continue
        if op not in ('div', 'divu', 'rem', 'remu'):
            result.append(line)
            continue
        operands = [value.strip() for value in words[1].split(',')] if len(words) == 2 else []
        if len(operands) != 3:
            raise ValueError('legacy GNU division requires three GPR operands')
        numbers = [_register_number(value) for value in operands]
        if numbers[0] == 0:
            if op not in ('div', 'divu'):
                raise ValueError('zero-destination legacy REM aliases are unsupported')
            result.append(line)
            continue
        if in_delay_slot:
            raise ValueError('legacy GNU division macros cannot occupy explicit delay slots')
        if nomacro:
            raise ValueError('legacy GNU division macros require macro mode')
        if numbers[2] == 0:
            raise ValueError('literal-zero legacy division macros are unsupported')
        if 1 in numbers[1:]:
            raise ValueError('legacy GNU division macro inputs cannot use AT')
        dest, left, right = operands
        prefix = _PREFIX + str(serial)
        serial += 1
        unsigned = op.endswith('u')
        instruction = 'divu' if unsigned else 'div'
        transfer = 'mfhi' if op.startswith('rem') else 'mflo'
        result.extend([
            '.set\tnoreorder', '.set\tnoat',
            f'{instruction}\t$zero,{left},{right}',
            f'bne\t{right},$zero,{prefix}_nonzero',
            'nop', 'break\t7', prefix + '_nonzero:',
        ])
        if not unsigned:
            result.extend([
                'addiu\t$at,$zero,-1',
                f'bne\t{right},$at,{prefix}_range',
                'lui\t$at,0x8000',
                f'bne\t{left},$at,{prefix}_range',
                'nop', 'break\t6', prefix + '_range:',
            ])
        # Historical GAS restores the surrounding mode BEFORE result transfer.
        # The transfer is not a memory load; a GPR consumer needs no extra NOP.
        result.extend([
            '.set\tnoat' if noat else '.set\tat',
            '.set\tnoreorder' if noreorder else '.set\treorder',
            f'{transfer}\t{dest}',
        ])
    if delay_slot:
        raise ValueError('unfilled explicit legacy GNU branch delay slot')
    # A substituted function must not leak reorder mode into its ASM neighbour.
    # GAS flushes pending branch/HI-LO hazards at this normal mode boundary.
    result.append('.set\tnoreorder')
    return '\n'.join(result) + '\n'
