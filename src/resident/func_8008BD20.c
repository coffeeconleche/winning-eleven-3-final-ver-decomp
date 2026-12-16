#include "common.h"

typedef struct {
    u8 unknown[2];
    s16 half2;
    u8 unknown4[2];
    s16 half6;
    u8 unknown8[0x391];
    u8 byte399;
} Resident533F4View;

extern s32 func_80052C6C(u8 *);
extern u32 func_800495B8(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_800533F4(Resident533F4View *, u32, u32, u32);
extern u32 func_800B1128(u32);

/* Scan ten following records using the original aligned halfword views.
 * Coordinate differences fit s32. The squares, offsets and sums wrap at
 * 32 bits, with the signed halfword conversion applied after func_800B1128.
 * The separately advanced cursors preserve the helper and field-access
 * register allocation. The selected pointer is used only when best is nonzero. */
u32 func_8008BD20(u8 *input)
{
    register u8 *object __asm__("$17") = input;
    u8 *chosen;
    u8 *predicateRecord = object + 1000;
    u32 best = 0;
    s32 index = 0;
    u8 *record = predicateRecord;

    do {
        if ((func_80052C6C(predicateRecord) & 255) == 0) {
            register s32 candidateX __asm__("$5") = *(s16 *)(record + 2);
            register s32 objectX __asm__("$4") = *(s16 *)(object + 2);
            s32 candidateAbs = candidateX;
            s32 objectAbs;

            if (candidateX < 0) {
                candidateAbs = -candidateAbs;
            }
            objectAbs = objectX;
            if (objectX < 0) {
                objectAbs = -objectAbs;
            }
            if (objectAbs >= candidateAbs) {
                register s32 dx __asm__("$2") = objectX - candidateX;
                s32 objectZ;
                register s32 candidateZ __asm__("$3");
                s32 dy;
                register u32 xSquared __asm__("$4");
                register u32 zSquared __asm__("$3");
                u32 distance;

                /* Retain the low products and the two signed-halfword loads. */
                xSquared = (u32)dx * (u32)dx;
                objectZ = *(s16 *)(object + 6);
                candidateZ = *(s16 *)(record + 6);
                __asm__("" : "=r"(objectZ), "=r"(candidateZ) : "0"(objectZ), "1"(candidateZ));
                dy = objectZ - candidateZ;
                zSquared = (u32)dy * (u32)dy;
                distance = xSquared + zSquared;
                {
                    u32 max = 0x2270000U;
                    register u32 bias __asm__("$3") = 0xFFE70000U;
                    /* One unsigned comparison covers the retail distance window. */
                    if (distance + bias <= max) {
                        u32 nearestDistance = func_800495B8(predicateRecord);
                        if (nearestDistance > 0x8FFFFFU) {
                            register s32 originX __asm__("$4") = *(s16 *)(object + 2);
                            s32 originY = *(s16 *)(object + 6);
                            u32 side = object[0x399];
                            s32 candidate = *(s16 *)(record + 2);
                            s32 targetX;
                            u32 heading;

                            if (side != 0) {
                                targetX = candidate - 1024;
                            } else {
                                targetX = candidate + 1024;
                            }
                            {
                                register u32 targetBits __asm__("$2") = (u32)targetX << 16;
                                heading = func_8005B36C(originX, originY, (s32)targetBits >> 16,
                                                       *(s16 *)(record + 6));
                            }
                            if ((func_800533F4((Resident533F4View *)object,
                                    heading & 255, 16, distance) & 255) == 0) {
                                register s32 z __asm__("$2") = *(s16 *)(record + 6);
                                s32 x = *(s16 *)(record + 2);
                                u32 score;
                                u32 sideHeading;
                                u32 delta;

                                if (z < 0) {
                                    z = -z;
                                }
                                z += 0x3320;
                                __asm__("" : "=r"(z) : "0"(z));
                                if (x < 0) {
                                    x = -x;
                                }
                                __asm__("" : "=r"(x) : "0"(x));
                                score = (u32)(z - x);
                                if (score >= best) {
                                    sideHeading = (u32)object[0x399] << 7;
                                    delta = (heading - sideHeading) & 255;
                                    if (delta >= 129U) {
                                        if ((s32)((sideHeading - heading) & 255) >= 8) {
                                            goto setDistance;
                                        }
                                        /* Keep the two directional zero stores on distinct paths. */
                                        __asm__ volatile("");
                                        *(u16 *)(object + 0x3C6) = 0;
                                        goto accept;
                                    }
                                    if ((s32)delta < 8) {
                                        *(u16 *)(object + 0x3C6) = 0;
                                        goto accept;
                                    }
setDistance:
                                        {
                                            u32 value = (func_800B1128(nearestDistance) - 512U) >> 1;
                                            *(u16 *)(object + 0x3C6) = value;
                                            if ((s16)(u16)value >= 3073) {
                                                *(u16 *)(object + 0x3C6) = 3072;
                                            }
                                            value = func_800B1128(distance) >> 1;
                                            if (value < (u32)*(s16 *)(object + 0x3C6)) {
                                                *(u16 *)(object + 0x3C6) = value;
                                            }
                                        }
accept:
                                    chosen = record;
                                    best = score;
                                }
                            }
                        }
                    }
                }
            }
        }
        index++;
        record += 1000;
        predicateRecord += 1000;
    } while (index < 10);
    if (best != 0) {
        return chosen[0x38D];
    }
    return 0;
}
