#include "common.h"
/* Empty constraints retain initialized values for the original register schedule. */
extern s32 func_8005B36C(s32, s32, s32, s32);
u32 func_80068554(u8 *record, u32 distance)
{
    register u8 *scratch __asm__("$18");
    u32 angle;
    u32 delta;
    s32 x, z, ref;
    angle = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), *(s16 *)(record + 0x3BC), *(s16 *)(record + 0x3BE));
    scratch = (u8 *)0x1F800000;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    delta = (u8)(angle - record[0x3AA]);
    if (delta > 128) {
        { register s32 a = (u8)(record[0x3AA] - angle);  if (a >= 65) return 0; }
    } else if ((s32)delta >= 65) return 0;
    { register s32 val = *(s16 *)(record + 2);
      if (val < 0) val = -val;

      if (val >= 0x25E3) return 0; }
    if (*((u8 *)((u32)scratch + (u32)record[0x398]) + 0x2CF) == 1) {
        if (record[0x3E1] != 0) return distance > 0x100000;
        switch (record[0x391]) {
        case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
            if (distance > 0x190000) {
                if (record[0x399]) {
                    if (*(s16 *)(record + 2) < *(s16 *)(record + 0x3BC)) return 1;
                } else {
                    { register s32 left = *(s16 *)(record + 2);  if (*(s16 *)(record + 0x3BC) < left) return 1; }
                }
            }
            { register s32 left __asm__("$2") = *(s16 *)(record + 6);
              register s32 right = *(s16 *)(record + 0x3BE);

              z = left - right; }
            if (z < 0) z = -z;
            if (z <= 0x500) return distance > 0x310000;
            return 1;
        case 14: case 15: case 16:
            if (distance > 0x190000) {
                if (record[0x399]) {
                    if (*(s16 *)(record + 2) < *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) + 512) return 1;
                } else {
                    if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2) - 512 < *(s16 *)(record + 2)) return 1;
                }
            }
            return distance > 0x310000;
        case 9: case 10: case 11: case 12: case 13:
            return distance > 0x400000;
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        default: return distance > 0x510000;
        }
    }
    delta = (u8)(angle - ((u32)record[0x399] << 7));
    if (delta > 128) {
        { register s32 a = (u8)(((u32)record[0x399] << 7) - angle);  if (a >= 33) return 0; }
    } else if ((s32)delta >= 33) return 0;
    { register u32 a = scratch[5]; register u32 b = record[0x38D];  if (b == a) return distance > 0x240000; }
    switch (record[0x391]) {
    case 17: case 18: case 21: case 22: case 23: case 24:
        return 0;
    default: return distance > 0x1000000;
    case 14: case 15: case 16: case 19: case 20:
        return distance > 0xC40000;
    case 9: case 10: case 11: case 12: case 13:
        return distance > 0x900000;
    case 1: case 2: case 3: case 4: case 5:
        x = *(s16 *)(record + 2);
        ref = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
        z = x - ref;
        if (z < 0) z = -z;
        if (z < 0x600) return distance > 0x100000;
        if (record[0x399]) { if (-x >= -ref) return distance > 0x790000; return distance > 0x100000; }
        else if (x < ref) return distance > 0x100000;
        return distance > 0x790000;
    case 6: case 7: case 8:
        { register s32 mode = scratch[0x30B]; register s32 four = 4; __asm__("" : "=r"(mode), "=r"(four) : "0"(mode), "1"(four)); if ((u8)mode == four) return distance > 0x100000; }
        if (distance > 0x310000) {
            if (record[0x399]) {
                { register s32 left = *(s16 *)(record + 2);  if (*(s16 *)(record + 0x3BC) < left) return 1; }
            } else if (*(s16 *)(record + 2) < *(s16 *)(record + 0x3BC)) return 1;
        }
        return distance > 0x640000;
    }
}
