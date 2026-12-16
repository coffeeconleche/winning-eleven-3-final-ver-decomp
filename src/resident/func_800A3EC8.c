#include "common.h"

/* Scratch/current-record field names describe accesses, not a recovered API.
 * State switches deliberately fall through; all coordinate updates narrow
 * back to signed halfwords before the final clamps.
 *
 * The initialized register views below preserve old-GCC address/operand
 * ordering. The scratch identity emits no instructions; its consumed output
 * retains the base across the helper call. Per-site omission controls are
 * archived with the independent byte proof. No instruction assembly is used.
 */
extern void func_8005A85C(u8 *, s16 *, s16 *);
extern s16 func_8005A76C(s32, s32, s16);

#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define CURRENT_X (*(s16 *)(CURRENT + 2))
#define CURRENT_Y (*(s16 *)(CURRENT + 6))
#define SIDE_BYTE(offset) (((u8 *)0x1F800000)[actor[0x398] + (offset)])
#define FACING_TOWARD (((actor[0x399] == 0) && (CURRENT_X > 0)) || ((actor[0x399] == 1) && (CURRENT_X < 0)))
#define FACING_AWAY (((actor[0x399] == 0) && (CURRENT_X < 0)) || ((actor[0x399] == 1) && (CURRENT_X > 0)))

void func_800A3EC8(u8 *actor, s16 *out_x, s16 *out_y)
{
    s16 x, y;
    s16 sign = -1;
    s32 magnitude;
    register u8 *scratch __asm__("$18") = (u8 *)0x1F800000;

    if (actor[0x399] == 0) sign = 1;
    __asm__ ("" : "=r"(scratch) : "0"(scratch));
    func_8005A85C(actor, &x, &y);
    if (SIDE_BYTE(0x2CF) == 0) {
        switch (actor[0x391]) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            if (FACING_TOWARD) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) x += sign * 0x900;
                else if (magnitude >= 0x1991) x += sign * 0x480;
            }
            { register u8 *sideAddress __asm__("$2") = scratch + actor[0x398];
              x += sideAddress[0x2FF] * (((s32)((u32)(s32)sign << 16) >> 7)); }
            break;
        case 9: case 10: case 11: case 12: case 13:
            { s32 step = sign * 0x280;
              { register u8 *sideAddress __asm__("$4") = scratch + actor[0x398];
                x += sideAddress[0x2FF] * step; } }
        case 14: case 15: case 16:
            if (FACING_TOWARD) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) x += sign * 0x600;
                else if (magnitude >= 0x1991) x += sign * 0x300;
            }
            break;
        case 19: case 20:
            { s32 step = sign * 0x300;
              { register u8 *sideAddress __asm__("$4") = scratch + actor[0x398];
                x += sideAddress[0x2FF] * step; } }
            if (((actor[0x399] == 0) && (CURRENT_X >= 0xBC1)) || ((actor[0x399] == 1) && (CURRENT_X < -0xBC0))) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x23E3) x += ((s32)((u32)(s32)sign << 16) >> 4);
                else if (magnitude >= 0x1991) x += sign * 0xB00;
                else x += sign * 0x600;
            }
        case 17: case 18: case 21: case 22: case 23: case 24: case 25:
            if (FACING_TOWARD) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) x += sign * 0x300;
                else if (magnitude >= 0x1991) x += sign * 0x180;
            }
            break;
        }
        if (actor[0x391] < 5U) goto clamp;
    } else {
        switch (actor[0x391]) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            if (FACING_AWAY) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) x -= sign * 0x600;
                else if (magnitude >= 0x1991) x -= sign * 0x300;
            }
            break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            if (FACING_AWAY) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) x -= sign * 0x500;
                else if (magnitude >= 0x1991) x -= sign * 0x280;
            }
        case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            if (FACING_AWAY) {
                register s32 coordinate __asm__("$2") = CURRENT_X;
                magnitude = coordinate;
                if (coordinate < 0) magnitude = -magnitude;
                if (magnitude >= 0x20E3) {
                    x -= ((s32)((u32)(s32)sign << 16) >> 6);
                    y = y / 2;
                } else if (magnitude >= 0x1991) {
                    s32 scaled_y = y * 3;
                    x -= ((s32)((u32)(s32)sign << 16) >> 7);
                    y = scaled_y / 4;
                }
            }
            break;
        }
    }
    {
        s16 blended_x = func_8005A76C(x, CURRENT_X, 1);
        s32 target_y = CURRENT_Y;
        x = blended_x;
        y = func_8005A76C(y, target_y, 1);
    }
clamp:
    if (__builtin_abs((s32)x) >= 0x32F1) x = x > 0 ? 0x32F0 : -0x32F0;
    if (__builtin_abs((s32)y) >= 0x20D1) y = y > 0 ? 0x20D0 : -0x20D0;
    *out_x = x;
    *out_y = y;
}
