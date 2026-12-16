#include "common.h"

extern u8 D_800FF748[];
extern u32 func_80049D58(u8 *);
extern u32 func_8005CE30(u32);
extern void func_80066BD8(u32);
extern void func_800676C4(u32, s16, s16, u32);

void func_800512B8(u8 *actor, u32 selector)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 id;
    u32 value;
    u32 specialValue;
    u32 key, old;
    s32 opposite;
    u8 *slot;
    u8 *cursor;
    u8 *end;
    u8 *other;
    u8 *current;
    u32 offset;

    switch (selector & 255) {
    case 1:
        id = actor[0x38D];
        key = id & 255;
        if (key == 1 || key == 12) break;
        if ((u32)(scratch[0x2E2] - 2) < 2U) {
            if (actor[0x39A] != 1) {
                old = scratch[0x240] & 255;
                if (old != key && scratch[0x241] != key) {
                    if (old == scratch[0x2AA]) scratch[0x241] = id;
                    else scratch[0x240] = id;
                    scratch[0x247] = 10;
                    scratch[0x246] = 10;
                }
            }
        } else {
            slot = scratch + actor[0x398];
            if (slot[0x240] != key) {
                slot[0x240] = id;
                (scratch + actor[0x398])[0x246] = 10;
            }
        }
        break;
    case 0:
        if ((u32)(scratch[0x2E2] - 2) >= 2U) {
            u32 kind = 1;
            u8 *kindSlot;
            kindSlot = scratch + actor[0x398];
            kindSlot[0x242] = kind;
            (scratch + actor[0x398])[0x246] = 0;
        }
        break;
    case 2:
        if ((u32)(scratch[0x2E2] - 2) >= 2U) {
            u32 kind = 2;
            u8 *kindSlot;
            kindSlot = scratch + actor[0x398];
            kindSlot[0x242] = kind;
            (scratch + actor[0x398])[0x246] = 0;
        }
        break;
    case 3:
        if ((u32)(scratch[0x2E2] - 2) < 2U) {
            if (actor[0x39A] == 0) {
                scratch[0x240] = scratch[0x2AD];
                scratch[0x241] = scratch[0x2AE];
            } else {
                {
                    u8 *pair = scratch;
                    pair += (actor[0x399] ^ 1) * 2;
                    scratch[0x240] = pair[0x31E];
                }
                {
                    u8 *pair = scratch;
                    pair += (actor[0x399] ^ 1) * 2;
                    scratch[0x241] = pair[0x31F];
                }
            }
            break;
        }
        (scratch + actor[0x398])[0x240] = actor[0x38D];
        {
            u8 *pair = scratch;
            pair += (actor[0x399] ^ 1) * 2;
            value = pair[0x31E];
        }
        opposite = actor[0x398] ^ 1;
        goto setOpposite;
    case 6:
        if ((u32)(scratch[0x2E2] - 2) < 2U) {
            if (actor[0x39A] != 1) {
                scratch[0x240] = actor[0x38D];
                actor[0x39A] = 0;
                other = base + (u8)((u8)func_80049D58(actor) % 24U) * 1000;
                scratch[0x241] = other[0x38D];
            } else {
                current = *(u8 **)(scratch + 0x2F4);
                func_800676C4(actor[0x399] ^ 1, *(s16 *)(current + 2), *(s16 *)(current + 6), 0);
                {
                    u8 *pair = scratch;
                    pair += (actor[0x399] ^ 1) * 2;
                    scratch[0x240] = pair[0x322];
                }
                {
                    u8 *pair = scratch;
                    pair += (actor[0x399] ^ 1) * 2;
                    scratch[0x241] = pair[0x323];
                }
            }
            break;
        }
        (scratch + actor[0x398])[0x240] = actor[0x38D];
        offset = (actor[0x399] ^ 1) * 2;
        cursor = (u8 *)(offset + (u32)scratch + 0x31E);
        end = (u8 *)(offset + (u32)scratch + 0x320);
        do {
            other = base + (u8)(*cursor % 24U) * 1000;
            cursor++;
            if (other[0] != 0) {
                (scratch + (actor[0x398] ^ 1))[0x240] = other[0x38D];
                goto finish;
            }
        } while ((s32)cursor < (s32)end);
        break;
    case 4:
        if ((u32)(scratch[0x2E2] - 2) < 2U) {
            if (actor[0x39A] != 1) {
                scratch[0x241] = actor[0x38D];
                if ((scratch[0x2E2] & 255) == 2) actor[0x39A] = 0;
                else actor[0x39A] = 2;
            }
        } else {
            (scratch + actor[0x398])[0x240] = actor[0x38D];
        }
        break;
    case 5:
        func_80066BD8(2);
        func_80066BD8(13);
        if ((u32)(scratch[0x2E2] - 2) < 2U) {
            if (actor[0x39A] != 1) {
                scratch[0x240] = actor[0x38D];
                actor[0x39A] = 0;
                {
                    u8 *pair = scratch;
                    pair += actor[0x399] * 2;
                    scratch[0x241] = pair[0x31E];
                }
            } else {
                specialValue = func_8005CE30(actor[0x38D]);
                scratch[0x241] = specialValue;
                if ((scratch[0x2E2] & 255) == 3) {
                    other = base + (u8)((specialValue & 255) % 24U) * 1000;
                    other[0x39A] = 2;
                }
                {
                    u8 *pair = scratch;
                    pair += (actor[0x399] ^ 1) * 2;
                    scratch[0x240] = pair[0x31E];
                }
            }
            break;
        }
        (scratch + actor[0x398])[0x240] = actor[0x38D];
        value = func_8005CE30(actor[0x38D]);
        opposite = actor[0x398] ^ 1;
setOpposite:
        /* Keep the actual opposite-side index opaque to address-bit folding. */
        __asm__("" : "=r"(opposite) : "0"(opposite));
        slot = scratch;
        slot += opposite;
        slot[0x240] = value;
        break;
    }
finish:
    ;
}
