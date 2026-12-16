#include "types.h"

/* Matching-only GCC 2.7.2 scalar-union mislowering: this optimized high-first
 * view selects MFHI. An addressed copy instead reads the LOW word first.
 * This intentionally relies on that compiler quirk, not a recovered layout
 * or portable C high-product algorithm. A portable implementation must use
 * (n / 10). No product storage is emitted in this matching build.
 * Here n is a signed halfword times 7, 8 or 9; its signed64 product fits. */
#define DIV10(n) ({ union { long long full; struct { s32 high; u32 low; } words; } product; product.full = (long long)(n) * magic; (product.words.high >> 2) - ((s32)(n) >> 31); })

/* The accepted helper's partial halfword view; this allocates no storage. */
typedef struct {
    u16 unknown0;
    u16 value2;
    u16 value4;
    u16 value6;
    u8 unknown8[0x3BC - 8];
    u16 value3BC;
    u16 value3BE;
} Resident9F554View;

extern u8 D_800FF748[];
extern void func_8005A85C(u8 *, s16 *, s16 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8009F554(Resident9F554View *, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern s16 func_8005A76C(s32, s32, s16);
extern void func_8009F574(void);

/* Existing record/scratch access views only. Complete layouts, allocation
 * bounds and historical APIs are unknown; numeric pointers use guest memory. */
void func_800A3920(void)
{
    u16 x;
    s16 z;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *records = D_800FF748;
    u8 *record = records + 0x3E8;
    s32 count = 0;
    u8 *mode;
    s16 direction;
    s32 signA, signB, signHalf, signFinal;
    s32 selector;
    u8 identifier;
    u16 outX, outZ;
    s32 currentZ;
    s32 adjustedX, nextZ, ballZ;
    u8 *ball;
    register s32 negativeSign __asm__("$22");
    s32 positiveSign;
    s32 magic;

    positiveSign = 1;
    magic = 0x66666667;
    negativeSign = -1;
    mode = records + 0x779;
    do {
        identifier = mode[-4];
        if (identifier != scratch[0x2AD]) {
            direction = -1;
            if (mode[8] == 0) direction = 1;
            if (identifier == positiveSign || identifier == 12) {
                func_8009F554((Resident9F554View *)record, -(direction * 0x3220), 0);
                func_8005BA30(record, 90, 0);
            } else {
                /* Both outputs are written on every helper path. */
                func_8005A85C(record, (s16 *)&x, &z);
                if (*(u8 *)((u32)scratch + mode[7] + 0x2CF) == 0) {
                    switch (mode[0]) {
                    case 17: case 18: case 19: case 20:
                        z = DIV10(z * 8);
                        /* fall through */
                    case 21: case 22: case 23: case 24: case 25:
                        x -= direction * 0x1000;
                        break;
                    case 14: case 15: case 16:
                        x -= direction * 0x1400;
                        break;
                    case 9: case 10: case 11: case 12: case 13:
                        x -= direction * 0x1800;
                        switch (*(u8 *)((u32)scratch + mode[7] + 0x2FD)) {
                        case 0: case 2: case 4: case 6: case 8:
                        case 9: case 11: case 12: case 16:
                            signA = z < 0 ? -1 : 1;
                            if (signA != (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0 ? negativeSign : positiveSign)) {
                                z = DIV10(z * 7);
                            }
                        }
                        break;
                    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                        x -= direction * 0x1300;
                        break;
                    }
                    z = DIV10(z * 9);
                } else {
                    switch (mode[0]) {
                    case 17: case 18: case 19: case 20: case 21:
                    case 22: case 23: case 24: case 25:
                        x += direction * 0x1500;
                        break;
                    case 14: case 15: case 16:
                        x += direction * 0x1800;
                        signB = z < 0 ? -1 : 1;
                        if (signB != (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0 ? negativeSign : positiveSign)) {
                            z = DIV10(z * 7);
                        }
                        break;
                    case 9: case 10: case 11: case 12: case 13:
                        x += direction * 0x1A00;
                        signHalf = z < 0 ? -1 : 1;
                        if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0) goto negative;
                        goto positive;
                    case 6: case 7: case 8:
                        x += direction * 0x1B00;
                        signHalf = z < 0 ? -1 : 1;
                        if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0) {
                        negative:
                            if (signHalf != negativeSign) goto half;
                        } else {
                        positive:
                            if (signHalf != positiveSign) {
                            half:
                                z = (s16)(u16)z / 2;
                            }
                        }
                        break;
                    case 1: case 2: case 3: case 4: case 5:
                        x += direction * 0x1C00;
                        break;
                    }
                }
                func_8005B36C(*(s16 *)(mode - 0x38F), *(s16 *)(mode - 0x38B), (s16)x, z);
                outX = x;
                outZ = z;
                currentZ = *(s16 *)(mode - 0x38B);
                *(u16 *)(mode + 0x2B) = outX;
                *(u16 *)(mode + 0x2D) = outZ;
                signFinal = currentZ < 0 ? -1 : 1;
                if (signFinal == (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0 ? negativeSign : positiveSign)) goto finish;
                selector = mode[0];
                if (selector < 9) goto finish;
                if (selector < 13) goto adjust;
                if (selector >= 16) goto finish;
                if (selector < 14) goto finish;
            adjust:
                adjustedX = func_8005A76C((s16)x, *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) > 0 ? -0x300 : 0x300, 3);
                ball = *(u8 **)(scratch + 0x2F4);
                nextZ = z;
                ballZ = *(s16 *)(ball + 6);
                x = adjustedX;
                z = func_8005A76C(nextZ, ballZ, 2);
            finish:
                func_8009F554((Resident9F554View *)record, (s16)x, z);
                func_8005BA30(record, 1, 0);
            }
        }
        count++;
        mode += 0x3E8;
        record += 0x3E8;
    } while (count < 22);
    func_8009F574();
}
