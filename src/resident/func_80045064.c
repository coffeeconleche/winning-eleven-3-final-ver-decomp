#include "common.h"

extern s32 func_8005575C(u8 *);
extern s32 func_80039A5C(u8 *);

#define H(p, n) (*(s16 *)((p) + (n)))
#define U(p, n) (*(u16 *)((p) + (n)))
#define W(p, n) (*(s32 *)((p) + (n)))
#define P(p, n) (*(u8 **)((p) + (n)))
#define SQ(v) ((u32)((long long)(v) * (v)))
/* Preserve the original word negation even for the 0x80000000 bit pattern. */
#define ABS(v) ({ s32 magnitude = (v); \
    if (magnitude < 0) magnitude = (s32)(0U - (u32)magnitude); magnitude; })

/* Partial PS1 byte/halfword/word views, not native structure declarations.
 * Only the low byte of mode is observed. Empty asm below retains measured
 * branch-local value lifetimes and the conditional object-field reload;
 * it emits no instructions and makes no hardware-volatility claim. */
s32 func_80045064(u8 *object, u32 mode)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *slot;
    s32 result;
    u32 buttons;
    register u32 savedButtons __asm__("$6");
    u32 team;
    u32 held;

    if ((U(object, 0x3D4) & U(scratch, 0x12 + object[0x398] * 2)) ||
        func_8005575C(object)) {
        if ((u8)mode) {
            result = H(P(scratch, 0x2F4), 2);
            if (object[0x399]) {
                if (result > 0) {
                    result = 10;
                    goto done;
                }
                result = 4;
                goto done;
            }
            if (result < 0) {
                result = 10;
                goto done;
            }
            result = 4;
            goto done;
        }
        if (H(scratch, 0x4E) >= -127) {
            u8 *other = P(scratch, 0x2F4);

            if (ABS(W(other, 0xC)) < 0x1700 && !scratch[0x2A9] &&
                ABS(H(other, 6)) < 0x12F4) {
                s32 x = H(other, 2);

                if (object[0x399]) {
                    if (-x < 0x21E3) {
                        __asm__("" : : "r"(object));
                        goto action;
                    }
                    goto distance;
                } else if (x < 0x21E3) {
                    goto action;
                }
distance:
                {
                    u8 *nearby = P(scratch, 0x2F4);
                    s32 dx = H(object, 2) - H(nearby, 2);
                    s32 dz = H(object, 6) - H(nearby, 6);

                    if ((s32)(SQ(dx) + SQ(dz)) <= 0x23FFFF) {
                        U(object, 0x3C2) = 0;
                        result = 4;
                        goto done;
                    }
                }
            }
        }
action:
        result = (u8)func_80039A5C(object);
        if (result != object[0x396]) {
            goto done;
        }
    }
    buttons = object[0x3D6];
    savedButtons = buttons;
    if (savedButtons) {
        if ((u8)mode) {
            slot = (u8 *)(object[0x398] * 2 + (u32)scratch);
            if (U(slot, 0x16) & buttons) {
                result = 5;
                goto done;
            }
            if (U(slot, 0x1E) & buttons) {
                result = 6;
                goto done;
            }
            if (U(slot, 0x1A) & buttons) {
                s32 x;

                if (object[0x39A] && H(object, 0x3C2) == 0) {
                    result = 9;
                    goto done;
                }
                x = H(P(scratch, 0x2F4), 2);
                if (object[0x399]) {
                    if (-x >= 0x20E3) {
                        result = 9;
                        goto done;
                    }
                    __asm__("" : : "r"(object));
                    goto objectx;
                } else if (x >= 0x20E3) {
                    result = 9;
                    goto done;
                }
objectx:
                {
                    register s32 ownx __asm__("$4") = H(object, 2);

                    if (object[0x399]) {
                        result = -ownx;
                        if (result < -0x21E2) {
                            result = 10;
                            goto done;
                        }
                        __asm__("" : : "r"(object));
                        result = 8;
                        goto done;
                    }
                    if (ownx < -0x21E2) {
                        result = 10;
                        goto done;
                    }
                    __asm__("" : : "r"(ownx));
                    result = 8;
                    goto done;
                }
            }
        } else {
            u8 *other = P(scratch, 0x2F4);

            if (H(other, 4) < -0x50 || ABS(W(other, 0xC)) >= 0x1701) {
                if (U(scratch, 0x1A + object[0x398] * 2) & buttons) {
                    result = 0x2A;
                    goto done;
                }
            } else {
                team = object[0x398];
                if ((U(scratch, 0x2A + team * 2) & buttons) &&
                    (!scratch[0x2A9] || (scratch + team)[0x2CF] == 1)) {
                    s32 dx = H(object, 2) - H(other, 2);
                    s32 dz = H(object, 6) - H(other, 6);

                    if ((s32)(SQ(dx) + SQ(dz)) <= 0x3FFFFF) {
                        result = 13;
                        goto done;
                    }
                }
            }
            if (U(scratch, 0x16 + object[0x398] * 2) & savedButtons) {
                if (H(P(scratch, 0x2F4), 4) < -0x50) {
                    result = 36;
                    goto done;
                }
            }
        }
    }
    {
        u32 finalTeam = object[0x398];
        s32 firstOffset = finalTeam * 2;
        s32 offset;

        held = U(object, 0x3D4);
        __asm__("" : "=r"(finalTeam) : "0"(finalTeam));
        if (U(scratch, 0x26 + firstOffset) & held) {
            if (!scratch[0x2A9] || (scratch + finalTeam)[0x2CF] == 1) {
                result = 15;
                goto done;
            }
            offset = finalTeam * 2;
            __asm__("" : "=r"(object) : "0"(object));
            held = U(object, 0x3D4);
        } else {
            offset = finalTeam * 2;
        }
        __asm__("" : "=r"(offset) : "0"(offset));
        if (!(U(scratch, 0x22 + offset) & held)) {
            result = 255;
            goto done;
        }
        result = scratch[0x2A9];
        if (result) {
            result = 3;
            goto done;
        }
        result = (scratch + finalTeam)[0x2CF];
        if (result == 0) {
            result = 3;
            goto done;
        }
        result = U(scratch, 0x31C);
        result = (s16)result;
        result = result < 16;
        if (result) {
            result = 255;
            goto done;
        }
        result = 3;
    }
done:
    return result;
}
