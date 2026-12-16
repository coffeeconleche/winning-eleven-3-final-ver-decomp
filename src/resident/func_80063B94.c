#include "common.h"

extern u8 D_8010C1D8[];
extern u8 D_8010C1EC, D_8010C1ED, D_8010C1DB;
extern s32 func_800652EC(u8 *, u32);
extern u32 func_800655BC(u8 *, u32, u32, u32);
extern s32 func_80065440(u8 *, u32, u32, u32);
extern s32 func_8001E6B8(s32);
extern u32 func_8005E09C(u8 *, u32, u32);

#ifdef __GNUC__
#define WE3_REG(name) __asm__(name)
#else
#define WE3_REG(name)
#endif

#define B(o) (actor[(o)])
#define H(o) (*(s16 *)(actor + (o)))
#define U(o) (*(u16 *)(actor + (o)))
#define OTHER (*(u8 **)(scratch + 0x2F4))

void func_80063B94(u8 *record)
{
    register u8 *actor WE3_REG("$17") = record;
    register u8 *scratch = (u8 *)0x1F800000;
    register u8 *settings = D_8010C1D8;
    register s32 selected;
    register s32 candidate;
    register s32 i;
    register s32 sentinel;
    s32 x = H(2);
    s32 z;
    u32 found;

    /* x is a sign-extended halfword, so its magnitude fits in s32. */
#ifdef __GNUC__
    x = __builtin_abs(x);
#else
    if (x < 0) x = -x;
#endif

    if (x >= 0x23E3) {
        z = H(6);
        if (z < 0) z = -z;
        if (z < 0x8B6 && func_800652EC(actor, 0x400)) {
            U(0x3D4) = *(u16 *)(scratch + 0x12 + B(0x398) * 2);
            D_8010C1EC = 0;
            D_8010C1ED = 0;
            D_8010C1DB = 0;
            return;
        }
    }

    found = func_800655BC(actor, B(0x399) << 7, 4, 0x20);
    if ((u8)found != 255) {
        settings[20] = 2;
        settings[21] = 16;
        settings[2] = found;
        return;
    }

    selected = 255;
    i = 0;
    sentinel = 255;
    do {
        switch ((u8)i) {
        case 0: {
            u32 value = B(0x399);
            candidate = value << 7;
            break;
        }
        case 1: {
            register u32 value WE3_REG("$2") = B(0x399);
            register s32 direction WE3_REG("$4");
            register s32 alternate WE3_REG("$3");
            direction = value << 7;
            alternate = direction;
            if (H(6) < 0)
                candidate = direction | 0x20;
            else {
                candidate = alternate - 0x20;
            }
            break;
        }
        case 2: {
            register u32 value WE3_REG("$2") = B(0x399);
            register s32 direction WE3_REG("$4");
            register s32 alternate WE3_REG("$3");
            direction = value << 7;
            alternate = direction;
            if (H(6) < 0)
                candidate = direction - 0x20;
            else {
                candidate = alternate | 0x20;
            }
            break;
        }
        case 3: {
            register u32 value WE3_REG("$2") = B(0x399);
            register s32 direction WE3_REG("$4");
            register s32 alternate WE3_REG("$3");
            direction = value << 7;
            alternate = direction;
            if (H(6) < 0)
                candidate = direction | 0x40;
            else {
                candidate = alternate - 0x40;
            }
            break;
        }
        case 4: {
            register u32 value WE3_REG("$2") = B(0x399);
            register s32 direction WE3_REG("$4");
            register s32 alternate WE3_REG("$3");
            direction = value << 7;
            alternate = direction;
            if (H(6) < 0)
                candidate = direction - 0x40;
            else {
                candidate = alternate | 0x40;
            }
            break;
        }
        }
        if (func_80065440(actor, (u8)candidate, 0x40, 0x240000))
            selected = candidate;
        if ((u8)selected != sentinel)
            break;
        i++;
    } while ((u8)i < 5);
    z = H(6);
    if (z < 0) z = -z;
    if (z >= 0x1D01) {
        u32 side = B(0x399);
        selected = side << 7;
    }

    if (func_8001E6B8(5) == 0) {
        if (settings[19] != 0) {
            {
                u32 no_result;
                found = func_800655BC(actor, B(0x399) << 7, 4, 0x40);
                no_result = (u8)found;
                if (no_result != sentinel) {
                    settings[20] = 2;
                    settings[21] = 16;
                    settings[2] = found;
                    return;
                }
                found = func_800655BC(actor, H(6) < 0 ? 0xC0 : 0x40, 4, 0x38);
                if ((u8)found != no_result) {
                    settings[20] = 2;
                    settings[21] = 16;
                    settings[2] = found;
                    return;
                }
            }
            if (!func_800652EC(actor, 0x400))
                goto choose;
        }
        U(0x3D4) = *(u16 *)(scratch + 0x12 + B(0x398) * 2);
        settings[20] = 0;
        settings[21] = 0;
        settings[3] = 0;
        return;
    }

choose:
    if (B(0x399) == 0 && *(s16 *)(OTHER + 2) < -0x1780)
        goto send;
    if (B(0x399) == 1 && *(s16 *)(OTHER + 2) > 0x1780)
        goto send;
    settings[20] = 0;
    settings[21] = 0;
    return;
send:
    if ((u8)selected != 255)
        func_8005E09C(actor, (u8)selected, 0);
}
