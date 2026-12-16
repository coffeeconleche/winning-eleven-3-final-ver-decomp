#include "common.h"

/* Register ABI: the helper truncates each argument to s16 and returns 0..255. */
extern s32 func_8005B36C(s32, s32, s32, s32);
extern u8 D_8010C330[];

/* Native partial access views; helpers may change the scratch record pointer. */
#define B(n) record[n]
#define H(n) (*(s16 *)(record + (n)))
#define S(n) (*(u16 *)(scratch + (n)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define STAT ((s32)(((*(u32 *)(D_8010C330 + B(0x392) * 12 + B(0x398) * 264) >> 11) & 127) + 100))

s32 func_8008C618(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 reference;
    s32 side;
    u32 delta;
    s32 close;
    u8 *current;
    s16 x;
    u16 z;
    s32 directed;
    s16 recordX, recordZ;
    s32 dx, dz;
    s32 radius;
    s32 stat, scale;
    u32 distance;
    s32 angle;
    u8 facing;
    u32 turn;
    s32 result;

    if (*(s16 *)0x1F80031C >= 24) goto failure;
    reference = CURRENT[0x3A4];
    side = B(0x399) << 7;
    delta = (side - reference) & 255;
    if (delta >= 129U) close = ((reference - side) & 255) < 57;
    else close = (s32)delta < 57;
    if (close) return 0;

    angle = func_8005B36C(H(2), H(6), *(s16 *)(CURRENT + 2), *(s16 *)(CURRENT + 6));
    current = CURRENT;
    if ((u32)((angle - current[0x3A4]) & 255) >= 129U) {
        if (((CURRENT[0x3A4] - func_8005B36C(H(2), H(6), *(s16 *)(current + 2), *(s16 *)(current + 6))) & 255) < 64) return 0;
        /* Retain the measured branch-to-return layout; emits no instructions. */
        __asm__ volatile(""); /* branch_fence_1 */
        goto range;
    } else {
        if (((func_8005B36C(H(2), H(6), *(s16 *)(current + 2), *(s16 *)(current + 6)) - CURRENT[0x3A4]) & 255) < 64) return 0;
    }
range:
    if ((s16)S(0x58) < -(STAT * 548) / 180) goto failure;
    x = S(0x40);
    directed = x;
    if (B(0x399)) directed = -directed;
    if ((s16)directed < -13279) return 0;
    if ((s16)directed < -13087) {
        x = 13088;
        if (!B(0x399)) x = -13088;
    }

    recordX = H(2);
    dx = recordX - x;
    radius = STAT * 576;
    z = S(0x70);
    recordZ = H(6);
    dz = recordZ - (s16)z;
    /* Full-s16 differences can square beyond INT_MAX. Keep the native low word. */
    distance = (u32)((long long)dx * dx) + (u32)((long long)dz * dz);
    if ((u32)((radius / 180 * radius) / 240) < distance) return 0;

    angle = func_8005B36C(recordX, recordZ, x, (s16)z);
    facing = B(0x3AA);
    turn = (facing - angle) & 255;
    if (turn >= 129U) {
        if (((angle - facing) & 255) < 65) return 0;
        /* Retain the second measured branch layout; emits no instructions. */
        __asm__ volatile(""); /* branch_fence_2 */
        B(0x3D1) = 0;
        goto update;
    } else if ((s32)turn < 65) {
failure:
        result = 0;
    } else {
        B(0x3D1) = 0;
update:
        B(0x3AB) = CURRENT[0x3A4] + 128;
        B(0x3AC) = (u32)((angle - func_8005B36C(H(2), H(6), *(s16 *)(CURRENT + 2), *(s16 *)(CURRENT + 6))) & 255) < 129U;
        *(s16 *)(record + 0x3C2) = x;
        *(u16 *)(record + 0x3C4) = S(0x58);
        *(u16 *)(record + 0x3C6) = z;
        stat = STAT;
        /* STAT is 100..227, so all following signed products fit in s32. */
        if ((s16)S(0x58) >= -(stat * 368) / 180) {
            scale = stat * 136;
            if (distance >= (u32)((scale / 180 * scale) / 180)) B(0x396) = 137;
            else B(0x396) = 139;
        } else B(0x396) = 155;
        B(0x397) = 0;
        result = 1;
    }
    return result;
}
