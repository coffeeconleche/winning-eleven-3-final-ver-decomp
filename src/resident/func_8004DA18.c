#include "common.h"
extern u8 D_800FF748[];
extern u8 scratch2A9 __asm__("0x1F8002A9");
extern u8 scratch332 __asm__("0x1F800332");
extern u8 scratch2CF[] __asm__("0x1F8002CF");
extern s32 scratch2B0 __asm__("0x1F8002B0");
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern u32 func_80052D90(u8 *);
extern void func_80055EEC(u8 *);
extern void func_80056694(u8 *);
extern void func_80056764(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_8005BA30(u8 *,u32,u32);
extern void func_800676C4(u32,s32,s32,u32);

/* Native existing-storage access views only. Full layouts, ownership and
 * gameplay field meanings are not established. Signed halfword differences
 * are squared and summed modulo32, then compared by signed interpretation.
 * The amount expression likewise wraps before the native signed clamp.
 * Helper calls consume only their reviewed actual argument registers; no
 * incidental a1 residues are declared as formal parameters. */

u32 func_8004DA18(u8 *input) {
    /* Allocation aid for the captured incoming record. */
    register u8 *record __asm__("s1") = input;
    u8 *scratch = (u8 *)0x1F800000;
    s32 firstDistance;
    u32 firstSquare;
    s16 otherZ;
    s16 otherX;
    s32 squareX;
    s32 dx;
    s32 dz;
    s32 pointDx;
    s32 pointDz;
    s32 lastDx;
    s32 lastDz;
    s32 amount;
    s32 result;
    s32 close;
    s8 state;
    u32 difference;
    u32 lastDifference;
    /* Allocation aid for the actual initial scratch byte. */
    register u8 selected __asm__("a0");
    u8 recordAngle;
    u8 lastAngle;
    u8 pointAngle;
    u8 lastFacing;
    u8 identifier;
    u8 *lastPoint;
    u8 *anglePoint;
    u8 *selectorPoint;
    u8 *point;
    u8 *other = D_800FF748;

    selected = scratch2A9;
    if (selected != *(u8 *)(record + 0x38D)) {
        scratch332 = 0;
        if (selected != 0) {
            other += (((scratch2A9 % 24) & 0xFF) * 0x3E8);
            if ((*(u8 *)(other + 0x397) == 4) && (*(u8 *)(other + 0x3D0) != 0)) {
returnOne:
                /* Keep this observed return path distinct; no clobber or code. */
                __asm__ volatile ("" : : "r"(other));
                return 1;
            }
            amount = (u32)*(s32 *)(record + 0x3A0) + ((u32) *(u32 *)(*(u8 **)(scratch + 0x2F4) + 0x3A0) >> 8) + func_8001E6B8(8);
            if (amount >= 0x51) {
                amount = 0x50;
            } else if (amount < 0x2C) {
                amount = 0x2C;
            }
            func_8004B0F0(record, *(u8 *)(record + 0x3AA), amount, 1);
            *(u16 *)(scratch+0x31C) = 0;
            if (!(func_80052D90(other) & 0xFF)) {
                *(s8 *)(other + 0x3D1) = 0;
                otherX = *(s16 *)(other + 2);
                dx = *(s16 *)(record + 2) - otherX;
                firstSquare = (u32)dx * (u32)dx;
                otherZ = *(s16 *)(other + 6);
                dz = *(s16 *)(record + 6) - otherZ;
                firstDistance = (s32)(firstSquare + (u32)dz * (u32)dz);
                point = *(u8 **)(scratch+0x2F4);
                if (*(s16 *)(point + 4) >= -0x80) {
                    pointDx = otherX - *(s16 *)(point + 2);
                    pointDz = otherZ - *(s16 *)(point + 6);
                    if (((s32)(((u32)pointDx * (u32)pointDx) + ((u32)pointDz * (u32)pointDz)) <= 0xC3FF) || firstDistance <= 0xE0FF) {
                        *(s8 *)(other + 0x396) = 0x10;
                        *(u8 *)(other + 0x397) = 0U;
                        recordAngle = *(u8 *)(record + 0x3A4);
                        pointAngle = (*(u8 **)(scratch + 0x2F4))[0x3A4];
                        difference = (pointAngle - recordAngle) & 0xFF;
                        if (difference >= 0x81U) {
                            close = ((recordAngle - pointAngle) & 0xFF) < 0x28;
                        } else {
                            close = (s32) difference < 0x28;
                        }
                        if (close != 0) {
                            if ((u32) ((func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), *(s16 *)(other + 2), *(s16 *)(other + 6)) - *(u8 *)(record + 0x3A4)) & 0xFF) >= 0x81U) {
                                if ((s32)((*(u8 *)(record + 0x3A4) - func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), *(s16 *)(other + 2), *(s16 *)(other + 6))) & 0xFF) >= 0x61) {
                                    return 1;
                                }
                                goto changeRecord;
                            }
                            result = 1;
                            if ((s32)((func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), *(s16 *)(other + 2), *(s16 *)(other + 6)) - *(u8 *)(record + 0x3A4)) & 0xFF) < 0x61) {
                                goto changeRecord;
                            }
                            return result;
                        }
changeRecord:
                        anglePoint = *(u8 **)(scratch+0x2F4);
                        *(s8 *)(record + 0x3AC) = (s8) ((u32) ((func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), *(s16 *)(anglePoint + 2), *(s16 *)(anglePoint + 6)) - *(u8 *)(record + 0x3AA)) & 0xFF) < 0x81U);
                        func_8005BA30(record, 0x19, 8);
                        *(s8 *)(record + 0x396) = 0xC;
                        *(s8 *)(record + 0x397) = 0;
                        *(s16 *)(record + 0x3CC) = 0;
                        goto returnOne;
                    }
                    state = 0x18;
                    goto changeState;
                }
                state = 0x18;
                goto changeState;
            }
            goto finish;
        }
        if (scratch2B0 == 1) {
            if (scratch2CF[*(u8 *)(record+0x398)] == 0) {
                func_80055EEC(record);
            } else {
                func_80056694(record);
            }
        }
        selectorPoint = *(u8 **)(scratch+0x2F4);
        func_800676C4(*(u8 *)(record + 0x399) ^ 1, *(s16 *)(selectorPoint + 2), *(s16 *)(selectorPoint + 6), 0);
        {
            u32 offset = (*(u8 *)(record + 0x399) ^ 1) * 2;
            other += (((*(u8 *)((u32)scratch + offset + 0x322) % 24) & 0xFF) * 0x3E8);
        }
        if (!(func_80052D90(other) & 0xFF)) {
            lastFacing = *(u8 *)(other + 0x3AA);
            lastAngle = *(u8 *)(other + 0x3A4);
            lastDifference = (lastFacing - lastAngle) & 0xFF;
            if (lastDifference >= 0x81U) {
                if (((lastAngle - lastFacing) & 0xFF) < 0x40) {

                } else {
                    goto checkLastDistance;
                }
            } else if ((s32) lastDifference >= 0x40) {
checkLastDistance:
                lastPoint = *(u8 **)(scratch+0x2F4);
                lastDx = *(s16 *)(other + 2) - *(s16 *)(lastPoint + 2);
                squareX = (u32)lastDx * (u32)lastDx;
                lastDz = *(s16 *)(other + 6) - *(s16 *)(lastPoint + 6);
                if (((s32)((u32)squareX + ((u32)lastDz * (u32)lastDz)) <= 0xC3FF) && (*(s16 *)(lastPoint + 4) >= -0x74)) {
                    if (func_8001E6B8(4) == 0) {
                        *(s8 *)(other + 0x3D1) = 0;
                        state = 0x10;
changeState:
                        *(s8 *)(other + 0x396) = state;
                        *(s8 *)(other + 0x397) = 0;
                    }
                }
            }
        }
        goto finish;
    }
    scratch332 = (u8) (scratch332 + 1);
    func_80056764(record);
finish:
    (*(u8 **)(scratch + 0x2F4))[0x396] = 3;
    identifier = *(u8 *)(record + 0x38D);
    result = 0;
    scratch[0x2A9] = identifier;
    scratch[0x2A8] = identifier;
    return result;
}
