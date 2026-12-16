#include "common.h"

extern u8 D_800FF748[];
extern u16 D_8010A5A4;
extern s8 D_801D8A15, D_801D8A17, D_801D8A19;
extern u8 D_801D8A14[], D_801D8A16[], D_801D8A18[];
extern u32 D_801DA058;
extern s32 D_801DA05C, D_801DA060, D_801DA064;
extern void func_800171C4(u32), func_800171DC(void), func_800171FC(u32);
extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
extern void func_8004FD14(u32);
extern u32 func_8006EC80(u32);
extern s32 func_8006F07C(u32), func_8006F0DC(u32, u32);
extern s32 func_8006FAF4(u32, u32, u32);
extern void func_800AB620(s32);
extern s32 func_8018E5EC(s32, s32, s32), func_8018E640(s32, s32, s32);
extern s32 func_8018EBA4(s32, s32, u8), func_8018F188(u8);
extern void func_801CAAFC(void), func_801CACF0(u8);
extern void func_801CADC4(u32, u8, u8, u8);
extern void func_801CAF78(u32), func_801CB14C(void), func_801CB37C(u32);

/* Partial views of existing overlay state. The six case labels are selected
 * by the unsigned scratch byte; all other values take the default return.
 * The native word counter wraps. Byte arrays are the observed side views.
 *
 * INDEX_SUM has the ordinary C reference (side) + ((byte) + (offset)); its
 * scoped intermediate retains the compiler's native addition order. Every
 * use takes a byte value and a nonnegative side offset, so the inner sum is
 * representable as a word.
 *
 * Two local register bindings and three empty identities keep the observed
 * allocation and load order. Each identity's output is tied to the same
 * initialized input; removing it has the reference effect x = x. Other
 * operands are initialized live values and no instructions are emitted.
 * The target compiler uses arithmetic right shifts for signed words. Since
 * only bit zero of each shifted value is tested, the defined bit reference
 * is ((u32)word >> shift) & 1 for both shift counts used here. */
#define INDEX_SUM(side, byte, offset) ({ u32 inner = (byte) + (offset); \
    (side) + inner; })
void func_801C9F6C(void)
{
    s32 lastRow;
    u32 selectedLine;
    u32 selectedMode;
    u32 color;
    u32 lineArg;
    u32 indexArg;
    u32 indexByte;
    u32 adjustedLine;
    u32 callColor;
    s32 sideIndex;
    s32 navigationSide;
    s32 confirmSide;
    s32 cancelSide;
    s32 sideStride;
    s32 activeStride;
    s32 confirmStride;
    s32 firstButtons;
    s32 secondButtons;
    s32 side;
    u8 *base = D_800FF748;
    u8 *scratch;
    s32 clearMask;
    s32 geom;
    s32 triple;
    register s32 rowScaled __asm__("$4");
    u32 maskedSide;
    u32 oldSide;
    s32 sideFlags;
    u16 firstInput;
    u16 secondInput;
    u16 navigationButtons;
    u16 activeButtons;
    u8 menuRow;
    u8 newMenu;
    u8 newRow;
    u8 chosenRow;
    u32 state;
    register u8 *positionRecord __asm__("$5");
    u8 *activePositionRecord;

    state = *(const u8 *)0x1F80029B;
    scratch = (u8 *)0x1F800000;
    switch (state) {
    case 0:
        func_8004FD14(0);
        *(u16 *)((u8 *)base + 0xABD6) = 0xFF;
        *(s8 *)(scratch + 0x330) = 1;
        func_800171DC();
        D_801DA058 = 0;
        D_801DA05C = 0;
        return;
    case 1:
        if (func_8018F188(1) != 0) {
            func_8001CEE0(0xC, 0x8000, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0xD, 0x8002, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0xE, 0x8001, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0xF, 0x8003, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(6, 0x8004, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(7, 0x8005, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(8, 0x8006, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(9, 0x8007, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0xA, 0x800C, 0, 0, 0, 0x1C, 0x82, 1);
            func_8001CEE0(0xB, 0x800C, 0, 0, 0xB4, 0x1C, 0x82, 1);
            func_8001CEE0(0x10, 0x8008, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0x11, 0x800A, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0x12, 0x8009, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0x13, 0x800B, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0x14, 0x800D, 0, 0, 0, 0x1C, 0, 1);
            func_8001CEE0(0x35, 0x800E, 0, 0, 0, 9, 0, 1);
            func_801CAAFC();
            func_8006FAF4(6, 1, 0x8C);
            func_8006FAF4(8, 1, 0x8C);
            func_801CB14C();
            func_801CAF78(0);
            func_801CAF78(1);
            func_800171DC();
            return;
        }
    default:
        /* Case 1 also returns here when its helper is not ready. */
        return;
    case 2:
        if (func_8006F07C(0x10) != 0) {
            D_801DA064 = 0;
            D_801DA060 = 0;
            D_801DA058 = 0;
            D_801D8A15 = 0;
            D_801D8A14[0] = 0;
            D_801D8A17 = 0;
            D_801D8A16[0] = 0;
            D_801D8A19 = 0;
            D_801D8A18[0] = 0;
            func_800171DC();
            return;
        }
        break;
    case 3:
        func_801CB37C(0);
        func_801CB37C(1);
        side = 0;

        D_801DA058 += 1;
        clearMask = ~0x80;
        do {
            maskedSide = side & 0xFF;
            if (maskedSide != 0) {
                sideFlags = (s32) D_801DA064 >> 7;
            } else {
                sideFlags = (s32) D_801DA060 >> 7;
            }
            sideIndex = side & 0xFF;
            if (!(sideFlags & 1)) {

                positionRecord = base + ((sideIndex + 0xA) * 0x28);

                sideStride = sideIndex * 2;
                *(u16 *)(positionRecord + 0x5DD0) = (u16) (D_801D8A14[sideIndex] * 0xC9);
                geom = D_801D8A16[sideIndex];
                /* Capture the stride after the byte read before computing the
                 * position. The ordinary reference leaves sideStride unchanged. */
                __asm__("" : "=r"(sideStride) : "0"(sideStride), "r"(geom));
                triple = sideStride + sideIndex;
                rowScaled = geom * 5;

                *(u16 *)(positionRecord + 0x5DD2) = (u16)((triple * 15 + rowScaled) * 4);
                func_8006FAF4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), D_801D8A16[sideIndex] + 1, 0x99);
                firstInput = func_8006EC80(sideIndex);
                firstButtons = firstInput & 0xFFFF;
                D_8010A5A4 = firstInput;
                if ((firstButtons == 0x8000) || (firstButtons == 0x2000)) {
                    menuRow = D_801D8A16[sideIndex];
                    if (menuRow != 6) {
                        func_8006FAF4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), menuRow + 1, 0x8C);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 0xC), 0x8C, 0x8D);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), 0x69, 0x6A);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), 0x8C, 0x8D);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 0x10), 0x82, 0x83);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 0x10), 0x8C, 0x8D);
                        func_800AB620(0x50D);
                        newMenu = func_8018E640(D_801D8A14[sideIndex], 0, 1);
                        D_801D8A14[sideIndex] = newMenu;
                        func_8018EBA4(INDEX_SUM(sideStride, (newMenu & 0xFF), 0xC), 0x8D, 0x8C);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), 0x6A, 0x69);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 6), 0x8D, 0x8C);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 0x10), 0x83, 0x82);
                        func_8018EBA4(INDEX_SUM(sideStride, D_801D8A14[sideIndex], 0x10), 0x8D, 0x8C);
                        goto check_navigation;
                    }
                } else {
    check_navigation:
                    navigationButtons = D_8010A5A4;
                    if ((navigationButtons == 0x1000) || (navigationButtons == 0x4000)) {
                        callColor = 0x8C;
                        /* Reference: side remains unchanged; callColor is live. */
                        __asm__("" : "=r"(side) : "0"(side), "r"(callColor));
                        navigationSide = side & 0xFF;
                        func_8006FAF4(INDEX_SUM((navigationSide * 2), D_801D8A14[navigationSide], 6), D_801D8A16[navigationSide] + 1, callColor);
                        func_800AB620(0x50D);
                        selectedMode = D_801D8A14[navigationSide];
                        selectedLine = D_801D8A16[navigationSide];

                        lastRow = 6;
                        if (selectedMode != 0) {
                            lastRow = 5;
                        }
                        newRow = func_8018E5EC(selectedLine, 0, lastRow);
                        D_801D8A16[navigationSide] = newRow;
                        D_801D8A18[navigationSide] = newRow;
                    }
                    if (D_8010A5A4 == 0x20) {
                        if (side & 0xFF) {
                            D_801DA064 |= 0x80;
                        } else {
                            D_801DA060 |= 0x80;
                        }
                        func_800AB620(0x528);
                    }
                    if (D_8010A5A4 == 0x40) {
                        oldSide = side & 0xFF;
                        side += 1;
                        if (!oldSide) {
                            func_800AB620(0x529);
                            func_800171DC();
                            return;
                        }
                        goto test_next_side;
                    }
                    goto next_side;
                }
                return;
            } else {

                activePositionRecord = base + ((sideIndex + 0xA) * 0x28);

                activeStride = sideIndex * 2;
                *(u16 *)(activePositionRecord + 0x5DD0) = (u16) (D_801D8A14[sideIndex] * 0xC9);
                geom = D_801D8A18[sideIndex];

                triple = activeStride + sideIndex;
                rowScaled = geom * 5;

                *(u16 *)(activePositionRecord + 0x5DD2) = (u16)((triple * 15 + rowScaled) * 4);
                func_8006FAF4(INDEX_SUM(activeStride, D_801D8A14[sideIndex], 6), D_801D8A18[sideIndex] + 1, 0x99);
                color = 0x8E;
                indexByte = D_801D8A14[sideIndex];
                lineArg = D_801D8A16[sideIndex];

                indexByte += 6;

                indexArg = activeStride + indexByte;

                adjustedLine = lineArg + 1;
                if (((s32) D_801DA058 >> 4) & 1) {
                    color = 0x99;
                }
                func_8006FAF4(indexArg, adjustedLine, color);
                if (D_801D8A16[sideIndex] == 6) {
                    func_801CACF0(sideIndex);
                    if (sideIndex != 0) {
                        D_801DA064 &= clearMask;
                        side += 1;
                    } else {
                        D_801DA060 &= clearMask;
                        side += 1;
                    }
                } else {
                    secondInput = func_8006EC80(sideIndex);
                    D_8010A5A4 = secondInput;
                    secondButtons = secondInput & 0xFFFF;
                    if ((secondButtons == 0x1000) || (secondButtons == 0x4000)) {
                        func_8006FAF4(INDEX_SUM(activeStride, D_801D8A14[sideIndex], 6), D_801D8A18[sideIndex] + 1, 0x8C);
                        func_800AB620(0x50D);
                        D_801D8A18[sideIndex] = func_8018E5EC(D_801D8A18[sideIndex], 0, 5);
                    }
                    activeButtons = D_8010A5A4;
                    if (activeButtons == 0x20) {
                        callColor = 0x8C;

                        confirmSide = side & 0xFF;
                        confirmStride = confirmSide * 2;
                        func_8006FAF4(INDEX_SUM(confirmStride, D_801D8A14[confirmSide], 6), D_801D8A16[confirmSide] + 1, callColor);
                        func_801CADC4(confirmSide, D_801D8A14[confirmSide], D_801D8A16[confirmSide], D_801D8A18[confirmSide]);
                        chosenRow = D_801D8A18[confirmSide];
                        D_801D8A16[confirmSide] = chosenRow;
                        func_8006FAF4(INDEX_SUM(confirmStride, D_801D8A14[confirmSide], 6), chosenRow + 1, 0x8D);
                        if (confirmSide != 0) {
                            D_801DA064 &= clearMask;
                        } else {
                            D_801DA060 &= clearMask;
                        }
                        func_800AB620(0x528);
                    }
                    if (D_8010A5A4 == 0x40) {
                        callColor = 0x8C;
                        if (side & 0xFF) {
                            D_801DA064 &= clearMask;
                        } else {
                            D_801DA060 &= clearMask;
                        }
                        /* Reference: side remains unchanged; callColor is live. */
                        __asm__("" : "=r"(side) : "0"(side), "r"(callColor));
                        cancelSide = side & 0xFF;
                        func_8006FAF4(INDEX_SUM((cancelSide * 2), D_801D8A14[cancelSide], 6), D_801D8A16[cancelSide] + 1, callColor);
                        D_801D8A16[cancelSide] = D_801D8A18[cancelSide];
                        func_800AB620(0x529);
                    }
    next_side:
                    side += 1;
                }
            }
    test_next_side:
        } while ((u32)(side & 0xFF) < 2U);
        break;
    case 4:
        if (func_8006F0DC(0x40, 1) != 0) {
            D_801DA05C = 0;
            func_800171DC();
            return;
        }
        break;
    case 5:
        if (func_8018F188(0) != 0) {
            *(s8 *)(scratch + 0x2A2) = 0;
            *(s8 *)(scratch + 0x330) = 0;
            func_800171C4(0x10);
            func_800171FC(0);
            *(u8 *)((u8 *)base + 0xABDA) = 0;
        }
        break;
    }
}
