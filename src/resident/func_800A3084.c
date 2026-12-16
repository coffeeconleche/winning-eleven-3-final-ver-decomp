#include "common.h"

/* The scratchpad addresses and object offsets are native access views.
 * The helper declaration describes its word-register ABI; its body narrows
 * both coordinates and the weight to signed halfwords. */

extern u8 D_8010C1D8[];
extern s32 func_8005A76C(s32 first, u32 second, s32 weight);

void func_800A3084(u8 *object, s16 *x, s16 *y)
{
    s32 action;
    s32 weight;
    register s16 *xptr = x;
    register s16 *yptr = y;
    register u8 *scratch __asm__("$19") = (u8 *)0x1F800000;
    register u8 *descriptor = D_8010C1D8;
    s16 side;
    s16 *target;

    if (scratch[0x29A] != 1)
        return;

    side = object[0x399] == 0 ? 1 : -1;
    switch (descriptor[object[0x398] + 13]) {
    case 0:
        return;
    case 1:
        weight = 2;
        if (*(scratch + object[0x398] + 0x2CF) != 1) {
            if (object[0x399] == 0 && (*(s16 **)(scratch + 0x2F4))[1] < 0) {
                weight = 2;
            } else if (object[0x399] == 1 && (*(s16 **)(scratch + 0x2F4))[1] > 0) {
                goto assign_two;
            } else {
                register s32 raw __asm__("$2") = (*(s16 **)(scratch + 0x2F4))[1];
                register s32 magnitude = raw;
                if (raw < 0)
                    magnitude = -magnitude;
                if (magnitude < 0x110A) {
                assign_two:
                    weight = 2;
                } else {
                    register s32 below = magnitude < 0x1990;

                    if (below)
                        weight = 3;
                    else
                        weight = 4;
                }
            }
        }
        {
            register s32 act = object[0x391];
            if (act >= 17) {
                if (act < 19) break;
                if (act < 25) {
                    register s32 under21 = act < 21;

                    if (!under21) break;
                }
            }
        }
        *yptr = func_8005A76C(*yptr, 0, weight);
        break;

    case 3:
        action = object[0x391];
        if (action < 6) {
            if (action != 0) break;
        }
        weight = *(scratch + object[0x398] + 0x2CF) == 1 ? 2 : 3;
        /* Keep the real scratch base live through the indexed read. */
        __asm__ volatile ("" : : "r"(scratch));
        if (object[0x399] != 0) {
            if (*yptr < 0)
                *yptr = func_8005A76C(*yptr, -0x2100, weight);
        } else {
            if (*yptr > 0)
                *yptr = func_8005A76C(*yptr, 0x2100, weight);
        }
        break;

    case 2:
        action = object[0x391];
        if (action < 6) {
            if (action != 0) break;
        }
        weight = *(scratch + object[0x398] + 0x2CF) == 1 ? 2 : 3;
        /* Keep the real scratch base live through the indexed read. */
        __asm__ volatile ("" : : "r"(scratch));
        if (object[0x399] != 0) {
            if (*yptr > 0)
                *yptr = func_8005A76C(*yptr, 0x2100, weight);
        } else {
            if (*yptr < 0)
                *yptr = func_8005A76C(*yptr, -0x2100, weight);
        }
        break;

    case 5:
        {
            register s32 flag;
            {
                register u8 *base = scratch;
                register u8 *entry;

                {
                    register u32 index = object[0x398];

                    entry = base + index;
                }
                flag = entry[0x2CF];
            }
            {
                register s32 one __asm__("$2") = 1;

                weight = flag == one ? 3 : 1;
            }
        }
        switch (object[0x391]) {
        case 1: case 2: case 3: case 4: case 5:
            target = *(s16 **)(scratch + 0x2F4);
            *yptr = func_8005A76C(*yptr, target[3], weight - 1);
            break;
        case 6: case 7: case 8:
            target = *(s16 **)(scratch + 0x2F4);
            *xptr = func_8005A76C(*xptr, target[1], 1);
            target = *(s16 **)(scratch + 0x2F4);
            *yptr = func_8005A76C(*yptr, target[3], weight - 1);
            break;
        case 17: case 18: case 19: case 20:
        case 21: case 22: case 23: case 24:
            break;
        default:
            weight = (u8)weight;
            target = *(s16 **)(scratch + 0x2F4);
            {
                s32 blended = func_8005A76C(*xptr, target[1], weight - 1);
                register s32 signed_side = (s16)side;
                /* Keep the signed side and the helper result live together. */
                __asm__("" : "=r"(signed_side) : "0"(signed_side), "r"(blended));
                *xptr = blended - signed_side * 768;
            }
            target = *(s16 **)(scratch + 0x2F4);
            *yptr = func_8005A76C(*yptr, target[3], weight);
            break;
        }
        break;

    case 6: {
        register s32 choice;
        switch (object[0x391]) {
        case 6: case 7: case 8:
            choice = 3;
            break;
        case 1: case 2: case 5:
            choice = 5;
            break;
        default:
            return;
        }
        *xptr = func_8005A76C(*xptr,
            ((u32 *)(scratch + 0x314))[object[0x399] ^ 1] - (u32)(side * 512),
            choice);
        break;
    }
    }
}
