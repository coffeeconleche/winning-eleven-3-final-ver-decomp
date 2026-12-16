#include "types.h"

extern void func_80098428(void);
extern s16 D_800E6D90, D_800E6D92, D_800E6D94;
extern s16 D_800E6DE8, D_800E6DEA, D_800E6DEC;
extern s16 D_800E6DF0, D_800E6DF2, D_800E6DF4;
extern s16 D_800E6DF8, D_800E6DFA, D_800E6DFC;
extern u16 D_800CA754, D_800CA756, D_800CA758;
extern u16 D_800CA75A, D_800CA75C, D_800CA75E;

/* Native signed-halfword access view. Complete record layouts and field meanings
 * remain provisional. Scratch-word subtraction and its absolute value wrap as
 * native words before the signed comparison. Empty constraints retain actual
 * initialized captures. Two operand-free fences retain only measured compiler
 * ordering; none of these sites emit instructions or memory accesses. */
void func_800989C8(s16 *p, u8 reset)
{
    s32 x, distance;
    register s32 z __asm__("$3");
    s32 ax;
    s32 az;
    s32 t;
    s32 y;
    if (reset) func_80098428();
    x = p[1];
    distance = (s32)(*(u32 *)0x1F8001FC - (u32)x);
    if (distance < 0) distance = (s32)(0U - (u32)distance);
    if (distance > 0x2000) return;
    switch (*(u8 *)0x1F8000DE) {
    case 0:
        if (p[2] < -0x266) break;
        if ((u32)(__builtin_abs(x) - 0x3320) >= 0x243) break;
        {
            s32 rawZ = p[3];
            t = __builtin_abs(rawZ) < 0x3B2;
            if (!t) break;
            z = rawZ;
            __asm__("");
            if (x > 0) {
                if (rawZ > 0) {
                    t = z - 0x20;
                    D_800E6DF8 = t;
                    y = (u16)p[2];
                    y -= 5;
                    goto upper;
                } else {
                    t = z + 0x20;
                    D_800E6DF0 = t;
                    y = (u16)p[2];
                    y -= 5;
                    goto lower;
                }
            } else {
                if (rawZ > 0) {
                    t = -z + 0x20;
                    D_800E6DF0 = t;
                    y = (u16)p[2];
                    __asm__("" : : "r"(z));
                    y -= 5;
                    goto lower;
                } else {
                    t = -z - 0x20;
                    D_800E6DF8 = t;
                    y = (u16)p[2];
                    __asm__("" : : "r"(z));
                    y -= 5;
                    goto upper;
                }
            }
        }
    case 1:
        ax = __builtin_abs(x);
        if (ax < 0x3341) break;
        if (p[2] < -0x2CE) break;
        {
        s32 rawZ = p[3];
        az = __builtin_abs(rawZ);
        t = az < 0x3B3;
        z = rawZ;
        if (!t) {
            t = az < 0x592;
            if (!t) break;
            if (x > 0) {
                if (rawZ > 0) { t = z + 0x40; goto setUpper; }
                else t = z - 0x40;
            } else {
                t = -z;
                if (rawZ <= 0) goto upperPlus;
                t -= 0x40;
            }
            D_800E6DF0 = t;
            y = (u16)p[2] - 2;
lower:
            D_800E6DF2 = y;
            D_800E6DF4 = -__builtin_abs(p[1]) + 0x3320;
            break;
upperPlus:
            t += 0x40;
setUpper:
            D_800E6DF8 = t;
            y = (u16)p[2] - 2;
upper:
            D_800E6DFA = y;
            D_800E6DFC = -__builtin_abs(p[1]) + 0x3320;
        } else {
            t = ax < 0x35A6;
            if (!t) {
                if (x > 0) D_800E6D90 = z;
                else {
                    t = -z;
                    D_800E6D90 = t;
                }
                D_800E6D92 = (u16)p[2] - 5;
                t = p[1];
                if (t < 0) t = -t;
                D_800E6D94 = -t + 0x32E0;
                {
                    /* Actual zero-extended halfword snapshots. Initialization of
                     * these three word views retains measured compiler temporaries
                     * and the native 48-byte frame, with no emitted local accesses;
                     * historical local declarations remain unknown. */
                    struct WordSnapshot { u32 value; };
                    struct WordSnapshot a = {D_800CA754};
                    register struct WordSnapshot b __asm__("$3") = {D_800CA756};
                    register struct WordSnapshot c __asm__("$4") = {D_800CA758};
                    register u16 d __asm__("$5") = D_800CA75A;
                    register u16 e __asm__("$6") = D_800CA75C;
                    register u16 f __asm__("$7") = D_800CA75E;
                    D_800E6DF0 = a.value; D_800E6DF2 = b.value; D_800E6DF4 = c.value;
                    D_800E6DF8 = d; D_800E6DFA = e; D_800E6DFC = f;
                }
            } else {
                if ((*(s16 **)0x1F8002F4)[2] < -0x266) {
                    if (x > 0) {
                        D_800E6DE8 = z;
                        __asm__("");
                        y = (u16)p[2];
                        y -= 0x40;
                        goto final;
                    } else {
                        t = -z;
                        D_800E6DE8 = t;
                        y = (u16)p[2];
                        __asm__("" : : "r"(rawZ));
                        y -= 0x40;
                        goto final;
                    }
                }
            }
        }
        }
        break;
    case 2:
        break;
    case 3:
        {
        s32 rawZ;
        s32 copyZ;
        register s32 magX __asm__("$3");
        if (p[2] < -0x27E) break;
        rawZ = p[3];
        t = __builtin_abs(rawZ) < 0x3B3;
        if (!t) break;
        copyZ = rawZ;
        __asm__("" : "=r"(copyZ) : "0"(copyZ));
        magX = __builtin_abs(x);
        t = magX < 0x343D;
        if (t) {
            t = magX < 0x3360;
            if (t) break;
            if (rawZ > 0) D_800E6DE8 = copyZ;
            else {
                t = -copyZ;
                D_800E6DE8 = t;
            }
            y = (u16)p[2] + 0x20;
final:
            D_800E6DEA = y;
            D_800E6DEC = -__builtin_abs(p[1]) + 0x3320;
        }
        }
        break;
    }
}
