#include "types.h"
/* Two actual arguments; this caller consumes only the result low byte. */
extern u32 func_800658D0(u8 *, u32);
/* Four low signed-halfword coordinates; result is masked to 255. */
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u8 D_800FF748[], D_8010C32E[];
extern u8 D_801025D8, D_8010C1DC;

/* Partial mapped views, not complete record layouts or table ownership.
 * Remaining initialized-value bindings and empty identities are measured
 * allocation/order aids; they emit no instructions or clobbers. */
void func_800A18D4(void) {
    /* This real byte remains live across the angle callbacks. */
    u8 near;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *row, *field;
    u8 *reference;
    u32 mode, side, commands;
    register u32 count __asm__("$20");
    register u32 rosterId __asm__("$3");
    u32 selectedId;
    register u32 selectedByte __asm__("$2");
    register u32 reducedId __asm__("$2");
    u32 referenceOffset;
    u32 identifier;
    u32 group;
    s32 state;
    s32 threshold;
    register s32 partial __asm__("$8");
    s32 firstMagnitude;
    register s32 nearMagnitude __asm__("$4");
    u32 slot;
    u32 packedOffset;
    u32 modeValue;
    u32 bias;
    s32 best;
    u32 selection;
    u8 *selectionRow, *stateRow, *sideRow, *groupRow;
    register u8 *associated __asm__("$2");
    u32 angle;
    s16 direction;

    mode = scratch[0x29A];
    if (mode != 1) return;
    row = base + 0x2AF8;
    if (scratch[0x2CF + D_801025D8] != 0) row = base + 0x55F0;
    rosterId = scratch[0x31E + row[0x399] * 2];
    rosterId = (u8)(rosterId % 24U);
    scratch[5] = func_800658D0(base + rosterId * 1000, 2);
    side = row[0x399];
    if ((side == 0 && *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) >= 0xBC1) ||
        (side == mode && *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) < -0xBC0)) {
        firstMagnitude = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6);
        if (firstMagnitude < 0) firstMagnitude = -firstMagnitude;
        count = 0;
        if (firstMagnitude >= 0x12F4) return;
        commands = 0;
        do {
            if (row[0x3E2] == 16) commands++;
            count++;
            row -= 1000;
        } while ((u8)count < 10U);
        selectedByte = scratch[0x2A9];
        selectedId = (u8)selectedByte;
        best = 0x03100000;
        if ((u8)selectedId == 0) return;
        row = base + 0x2AF8;
        reducedId = (u8)(selectedId % 24U);
        referenceOffset = reducedId * 1000;
        associated = *(u8 **)(scratch + 0x2F4);
        __asm__ volatile("" : "=r"(associated) : "0"(associated));
        reference = base + referenceOffset;
        __asm__("" : "=r"(reference) : "0"(reference));
        nearMagnitude = *(s16 *)(associated + 2);
        selection = base[0x2E90];
        if (nearMagnitude < 0) nearMagnitude = -nearMagnitude;
        nearMagnitude = nearMagnitude < 0x23E2;
        near = nearMagnitude;
        selectionRow = scratch;
        selectionRow += selection;
        if (selectionRow[0x2CF] != 0) row = base + 0x55F0;
        stateRow = scratch;
        stateRow += row[0x398];
        state = stateRow[0x2FF];
        switch (state) {
        case 0:
            if ((u8)commands == 0) return;
            break;
        case 1:
            if (state == (u8)commands) return;
            break;
        case 2:
        default:
            if ((u8)commands == 2) return;
            break;
        }
        direction = -1;
        if (row[0x399] == 0) direction = 1;
        count = 0;
        field = row + 0x3DA;
        do {
            identifier = field[-0x4D];
            if ((u8)identifier != scratch[0x2A9] && row[0] != 0 &&
                (sideRow = scratch, sideRow += field[-0x41] * 2,
                 (u8)identifier != sideRow[0x31E]) &&
                (u8)identifier != scratch[6] &&
                (u8)identifier != scratch[7] &&
                (u8)identifier != scratch[8]) {
                if (near == 1) {
                    group = field[-0x42];
                    partial = (reference[0x39A] & 1) * 12;
                    __asm__("" : "=r"(partial) : "0"(partial));
                    slot = field[-0x48];
                    partial += 35;
                    packedOffset = slot * 12;
                    packedOffset += group * 264;
                    partial -= *(u16 *)(D_8010C32E + packedOffset) & 15;
                    groupRow = scratch;
                    groupRow += group;
                    modeValue = groupRow[0x2FF];
                    bias = modeValue * 5;
                    threshold = partial + bias;
                    angle = func_8005B36C(*(s16 *)(reference + 2), *(s16 *)(reference + 6),
                                         *(s16 *)(field - 0x3D8), *(s16 *)(field - 0x3D4));
                    if ((u8)(angle - reference[0x3AA]) >= 0x81U) {
                        angle = func_8005B36C(*(s16 *)(reference + 2), *(s16 *)(reference + 6),
                                             *(s16 *)(field - 0x3D8), *(s16 *)(field - 0x3D4));
                        if ((s32)(u8)(reference[0x3AA] - angle) >= (s32)threshold) {
                            count++;
                            goto advance;
                        }
                    } else {
                        angle = func_8005B36C(*(s16 *)(reference + 2), *(s16 *)(reference + 6),
                                             *(s16 *)(field - 0x3D8), *(s16 *)(field - 0x3D4));
                        if ((s32)(u8)(angle - reference[0x3AA]) >= (s32)threshold) goto next;
                    }
                    /* Low-word squares and sum wrap before signed comparison. */
                    {
                        s32 deltaWord;
                        register s32 referenceWord __asm__("$3");
                        register u32 firstSquare __asm__("$4");
                        register u32 total __asm__("$3");
                        deltaWord = *(s16 *)(field - 0x3D8);
                        referenceWord = *(s16 *)(reference + 2);
                        deltaWord -= referenceWord;
                        firstSquare = (u32)deltaWord * (u32)deltaWord;
                        deltaWord = *(s16 *)(field - 0x3D4);
                        referenceWord = *(s16 *)(reference + 6);
                        deltaWord -= referenceWord;
                        total = (u32)deltaWord * (u32)deltaWord;
                        total = firstSquare + total;
                        if ((s32)total < best) {
                            D_8010C1DC = field[-0x4D];
                            best = (s32)total;
                            goto clear;
                        }
                    }
                } else {
                    s32 candidateX;
                    s32 candidateZ;
                    register s32 absoluteZ __asm__("$2");
                    register s32 deltaWord __asm__("$2");
                    u32 firstSquare;
                    register u32 secondSquare __asm__("$8");
                    candidateX = *(s16 *)(field - 0x3D8);
                    if (candidateX * direction >= 0x1BE3) {
                        candidateZ = *(s16 *)(field - 0x3D4);
                        absoluteZ = candidateZ;
                        if (candidateZ < 0) absoluteZ = -absoluteZ;
                        if (absoluteZ < 0x12F4) {
                            deltaWord = candidateX - *(s16 *)(reference + 2);
                            firstSquare = (u32)deltaWord * (u32)deltaWord;
                            deltaWord = candidateZ - *(s16 *)(reference + 6);
                            secondSquare = (u32)deltaWord * (u32)deltaWord;
                            firstSquare += secondSquare;
                            if ((s32)firstSquare < best) {
                                best = (s32)firstSquare;
                                D_8010C1DC = identifier;
clear:
                                field[0] = 0;
                            }
                        }
                    }
                }
            }
next:
            count++;
advance:
            field -= 1000;
            row -= 1000;
        } while ((u8)count < 10U);
        row = base + (u8)(D_8010C1DC % 24U) * 1000;
        row[0x3E2] = 16;
        row[0x3E3] = 0;
    }
}
