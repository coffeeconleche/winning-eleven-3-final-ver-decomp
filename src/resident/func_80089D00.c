#include "common.h"

/* Partial native access views, not complete record layouts. Coordinates are
 * signed16 captures; squared distances retain low-word wraparound. The eight
 * words copied within scratch are one observed 32-byte block. */

extern u8 D_800FF748[];
extern s32 func_8005CE14(u32);
extern s32 func_8005CE30(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8008A144(u8 *);
extern void func_800AB620(s32);
extern void func_8004F58C(u32);
extern void func_800171C4(u32);

typedef struct NativeWords8 { u32 words[8]; } NativeWords8;

void func_80089D00(u8 *object, u32 selection, s32 targetXInput, s32 targetZInput)
{
    s32 targetX = targetXInput;
    s32 targetZ = targetZInput;
    u8 *bank = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *candidate;
    u8 *tail;
    u32 heading;
    s32 sideHeading;
    u32 difference;
    s32 allowed;
    s32 count;
    s32 index;
    s32 coordinate;
    s32 dx, dz;
    s32 initialIndex;
    if (scratch[0x29A] != 1 || scratch[0x2E1] == 5 ||
        object[0x38D] != scratch[0x2AA]) return;
    heading = (*(u8 **)(scratch + 0x2F4))[0x3A4];
    sideHeading = object[0x399] << 7;
    difference = (sideHeading - heading) & 255;
    if (difference >= 129) allowed = (s32)((heading - sideHeading) & 255) < 64;
    else allowed = (s32)difference < 64;
    selection &= 255;
    if (!allowed) return;
    if (selection) {
        initialIndex = 0;
        count = 1;
        candidate = bank + (u8)(selection % 24U) * 1000;
    } else {
        count = 10;
        candidate = bank + ((u8)func_8005CE14(object[0x38D]) * 1000 + 1000);
        initialIndex = 0;
    }
    index = initialIndex;
    tail = candidate + 0x398;
    for (; index < count; index++, tail += 1000, candidate += 1000) {
        if (!candidate[0] || object == candidate) continue;
        if (!object[0x399]) {
            coordinate = *(s16 *)(tail - 0x396);
            if (coordinate < 0) continue;
            allowed = coordinate < *(s16 *)(object + 2);
        } else {
            coordinate = *(s16 *)(tail - 0x396);
            if (coordinate > 0) continue;
            allowed = *(s16 *)(object + 2) < coordinate;
        }
        if (allowed) continue;
        if (((func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
            *(s16 *)(tail - 0x396), *(s16 *)(tail - 0x392)) -
            (*(u8 **)(scratch + 0x2F4))[0x3A4]) & 255) >= 129) {
            if ((s32)(((*(u8 **)(scratch + 0x2F4))[0x3A4] -
                func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
                *(s16 *)(tail - 0x396), *(s16 *)(tail - 0x392))) & 255) >= 48) continue;
        } else {
            if ((s32)((func_8005B36C(*(s16 *)(object + 2), *(s16 *)(object + 6),
                *(s16 *)(tail - 0x396), *(s16 *)(tail - 0x392)) -
                (*(u8 **)(scratch + 0x2F4))[0x3A4]) & 255) >= 48) continue;
        }
        dx = *(s16 *)(tail - 0x396) - (s16)targetX;
        dz = *(s16 *)(tail - 0x392) - (s16)targetZ;
        if ((s32)((u32)dx * (u32)dx + (u32)dz * (u32)dz) > 0x8FFFFF) continue;
        if (!(func_8008A144(candidate) & 255)) continue;
        func_800AB620(0x518);
        *(u16 *)(scratch + 0x2BC) = *(u16 *)(tail - 0x396);
        *(u16 *)(scratch + 0x2BE) = *(u16 *)(tail - 0x392);
        if ((s16)*(u16 *)(scratch + 0x2BC) >= 0x32A1)
            *(s16 *)(scratch + 0x2BC) = 0x32A0;
        if ((s16)*(u16 *)(scratch + 0x2BC) < -0x32A0)
            *(s16 *)(scratch + 0x2BC) = -0x32A0;
        if ((s16)*(u16 *)(scratch + 0x2BE) >= 0x2081)
            *(s16 *)(scratch + 0x2BE) = 0x2080;
        if ((s16)*(u16 *)(scratch + 0x2BE) < -0x2080)
            *(s16 *)(scratch + 0x2BE) = -0x2080;
        scratch[0x2AD] = tail[-0xB];
        scratch[0x2AE] = func_8005CE30(tail[-0xB]);
        *(NativeWords8 *)(scratch + 0x210) = *(NativeWords8 *)(scratch + 0x1F0);
        scratch[0x2F0] = 0;
        (bank + tail[0])[0x8ECA]++;
        func_8004F58C(3);
        func_800171C4(12);
        *(u16 *)(scratch + 0x294) = 7;
        return;
    }
}
