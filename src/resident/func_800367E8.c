#include "common.h"

extern void func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8003D274(u8 *, u32, u32);
extern s32 func_8003D99C(u8 *, u8, u8);
extern s32 func_80036230(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, u8, u8, s16);
extern void func_800AB620(s32);
extern void func_8002B5A4(u8 *, s32);
extern void func_8005715C(u8 *);
extern void func_8003DB08(u8 *);
extern void func_800363B8(u8 *);
extern void func_8005BA30(u8 *, s32, s32);
extern u32 D_8010C32C[];

/* Native partial record/scratch views, not recovered original layouts or
 * portable interfaces. All helpers remain opaque and repeated pointer reads
 * across calls are intentional. The signed helper result is bounded by its
 * native body; byte-step products and signed halfword scaling fit s32. */
#define H(off) (*(s16 *)(record + (off)))
#define U(off) (*(u16 *)(record + (off)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))

void func_800367E8(u8 *record)
{
    s32 direction;
    s32 score;
    s32 strength;
    s32 difference;
    s32 amount;
    s32 base;
    s32 high;
    s32 distance;
    u8 *scratch = (u8 *)0x1F800000;

    switch (record[0x397]) {
    case 0:
        func_8005BD1C(record);
        record[0x3AA] = func_8005B7CC(record[0x3B0], record[0x3AA], 12);
        H(0x26) = ((448 - record[0x3AA]) % 256) * 16;
        if (record[0x390] != 0) {
            record[0x397]++;
        }
        break;
    case 1:
        func_8005BD1C(record);
        record[0x3AA] = func_8005B7CC(record[0x3B0], record[0x3AA], 12);
        H(0x26) = ((448 - record[0x3AA]) % 256) * 16;
        U(2) += U(0x3CA);
        U(4) += U(0x3CC);
        U(6) += U(0x3CE);
        if (record[0x390] >= 8) {
            if ((u8)func_8003D274(record, 1, 1) != 0) {
                direction = func_8003D99C(record, record[0x3AB], 0);
                score = func_80036230(record);
                {
                    /* Allocation aids retain the actual index components and
                     * the later constant in the measured native registers. */
                    register u32 shared __asm__("v1") = record[0x392];
                    register u32 otherIndex __asm__("a1") = record[0x398];
                    register u32 firstOffset __asm__("a0");
                    u32 packed;
                    /* Capture both initialized bytes before their scaling. */
                    __asm__("" : : "r"(shared), "r"(otherIndex));
                    firstOffset = shared * 12;
                    shared = otherIndex * 264;
                    firstOffset += shared;
                    packed = *(u32 *)((u8 *)D_8010C32C + firstOffset);
                    shared = 9;
                    base = 164 - func_8001E6B8(shared - ((packed >> 20) & 15));
                }
                difference = direction - CURRENT[0x3A4] - 128;
                distance = difference & 255;
                if ((u32)distance >= 129U) {
                    amount = (s32)(-difference & 255) >> 3;
                } else {
                    amount = (s32)distance >> 3;
                }
                strength = base - amount;
                high = (s32)((u32)score << 16);
                if (record[0x39B] != 0) {
                    strength -= func_8001E6B8(16);
                    /* A tied identity retains the second word-shift after
                     * the optional call; no instructions or clobbers. */
                    __asm__("" : "=r"(score) : "0"(score));
                    high = (s32)((u32)score << 16);
                }
                if (high > 0) {
                    if (func_8001E6B8(2) != 0) {
                        strength -= score;
                    } else {
                        strength -= high >> 17;
                    }
                }
                func_8004B0F0(record, direction & 255, strength & 255, (s16)score);
                *(s16 *)(CURRENT + 0x3CA) = func_8001E6B8(2);
                *(s16 *)(CURRENT + 0x3C8) = 12 - func_8001E6B8(3);
                CURRENT[0x396] = 4;
                func_800AB620(0x507);
                func_8002B5A4(record, 0);
                func_8005715C(record);
            } else {
                record[0x3D1] = 3;
            }
            U(0x3CC) = H(0x3CC) * 3 / 2;
            record[0x397]++;
        }
        break;
    case 2:
        func_8005BD1C(record);
        record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
        H(0x26) = ((448 - record[0x3AA]) % 256) * 16;
        H(2) += H(0x3CA);
        H(6) += H(0x3CE);
        H(4) = H(4) * 8 / 10;
        H(0x3CA) = H(0x3CA) * 9 / 10;
        H(0x3CE) = H(0x3CE) * 9 / 10;
        func_8003DB08(record);
        if (record[0x390] == 15) {
            H(4) = 0;
            if (record[0x39B] != 0 && func_8001E6B8(3) == 0) {
                func_800363B8(record);
                break;
            }
            record[0x397]++;
        }
        break;
    case 3:
        func_8005BD1C(record);
        if (record[0x390] == 0) {
            func_8005BA30(record, 0x24, 0x11);
            record[0x396] = 0x22;
            record[0x397] = 3;
        }
        break;
    }
}
