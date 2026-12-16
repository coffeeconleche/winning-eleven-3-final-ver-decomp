#include "common.h"

extern u8 D_800FF748[];
extern void func_800676C4(u32, s16, s16, u8);
extern u32 func_80049D94(u8 *);
extern u32 func_80052C6C(u8 *), func_80052D90(u8 *);
extern void func_800512B8(u8 *, u8);
extern u32 func_800489A8(void);
extern s32 func_8001E6B8(s32), func_8005C7A0(s16);
extern s32 abs(s32);

/* Native storage and consumed-call views, not recovered historical types.
 * Coordinates retain all halfword bit patterns; selectors retain all bytes.
 * Byte accesses deliberately allow reloads across scratch writes and calls. */
void func_80035320(u8 *actor, u16 x, u16 z)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *other;
    s32 i;
    s32 pos, offset, delta, random;
    u32 square;

    if (*(s16 *)(actor + 0x3C4) == 2 || *(s16 *)(actor + 0x3C4) == 6) {
        u32 side = actor[0x399];
        *(u16 *)(scratch + 0xFE) = x;
        *(u16 *)(scratch + 0x100) = z;
        *(u16 *)(scratch + 0x31C) = (side ^ 1) + 8;
        func_800676C4(actor[0x399], (s16)x, (s16)z, 0);
        other = base + (u8)((u8)func_80049D94(actor) % 24U) * 1000;
        if (!(u8)func_80052C6C(other)) {
            func_800512B8(other, 1);
            other[0x396] = 27;
            other[0x397] = 0;
            *(u16 *)(other + 0x3C2) = 16;
            scratch[0x31E + actor[0x399] * 2] = other[0x38D];
        }
        func_800676C4(actor[0x399] ^ 1, (s16)x, (s16)z, 0);
        for (i = 0; i < 2; i++) {
            other = base + (u8)(*(u8 *)((u32)scratch + (actor[0x399] ^ 1) * 2 + i + 0x322) % 24U) * 1000;
            if (!(u8)func_80052C6C(other)) {
                other[0x396] = 27;
                other[0x397] = 0;
                *(u16 *)(other + 0x3C2) = 16;
                if (i == 0) func_800512B8(other, 1);
                {
                    u8 *pair = (u8 *)((actor[0x399] ^ 1) * 2 + (u32)scratch);
                    pair += 0x31E;
                    pair[i] = other[0x38D];
                }
            }
        }
    } else {
        *(u16 *)(*(u8 **)(scratch + 0x2F4) + 0x3BC) = 1;
        if (*(s16 *)(actor + 0x3C4) == 0 || *(s16 *)(actor + 0x3C4) == 6)
            *(s16 *)(scratch + 0xF2) = -640;
        else *(s16 *)(scratch + 0xF2) = -512;
        func_800489A8();
        x = *(u16 *)(scratch + 0xF8);
        z = *(u16 *)(scratch + 0xFC);
        if (abs(*(s16 *)(*(u8 **)(scratch + 0x2F4) + 2)) >= 0x3300) {
            x = *(u16 *)(scratch + 0x2B8);
            z = *(u16 *)(scratch + 0x2BA);
        }
        func_800676C4(actor[0x399], (s16)x, (s16)z, 0);
        other = base + (u8)((u8)func_80049D94(actor) % 24U) * 1000;
        if (!(u8)func_80052D90(other)) {
            func_800512B8(other, 1);
            other[0x396] = 27;
            other[0x397] = 0;
            *(u16 *)(other + 0x3C2) = 16;
            {
                u8 *pair = scratch + actor[0x399] * 2;
                pair[0x31E] = other[0x38D];
            }
        }
        if (scratch[0x2E1] == 5) return;
        func_800676C4(actor[0x399] ^ 1, (s16)x, (s16)z, 0);
        {
            u8 *pair = scratch + (actor[0x399] ^ 1) * 2;
            pair[0x31E] = pair[0x322];
        }
        {
            u8 *pair = scratch + (actor[0x399] ^ 1) * 2;
            pair[0x31F] = pair[0x323];
        }
        {
            u8 *pair = scratch + (actor[0x399] ^ 1) * 2;
            other = base + (u8)(pair[0x322] % 24U) * 1000;
        }
        func_800512B8(other, 1);
        if (!(u8)func_80052D90(other)) {
            other[0x396] = 27;
            other[0x397] = 0;
            *(u16 *)(other + 0x3C2) = 16;
        }
        if (scratch[0x29A] == 1 && (func_8001E6B8(4) != 0 || *(s16 *)(actor + 0x3C4) != 0)) return;
        {
            u32 side = actor[0x399];
            u32 opposite = side ^ 1;
            s32 destination = -13344;
            if (side == 0) destination = 13344;
            func_800676C4(opposite, destination, 0, 0);
        }
        {
            u8 *pair = scratch + (actor[0x399] ^ 1) * 2;
            /* Both branches initialize this consumed record index. Binding
             * preserves the native merge register without adding storage. */
            register s32 id __asm__("$3");
            if (pair[0x31E] == pair[0x322]) id = pair[0x323] % 24;
            else id = pair[0x322] % 24;
            other = base + id * 1000;
        }
        pos = *(s16 *)(other + 2);
        offset = actor[0x399] ? pos + 13088 : pos - 13088;
        delta = *(s16 *)(other + 6) - (s16)z;
        /* Full halfword differences can overflow a signed square or sum.
         * Native low-word arithmetic wraps before its signed comparison. */
        square = (u32)delta * (u32)delta;
        if (actor[0x399] == 0) {
            if ((s32)((u32)offset * (u32)(pos - 13088) + square) > 0x8FFFFF) return;
            goto near;
        }
        if ((s32)((u32)offset * (u32)(pos + 13088) + square) <= 0x8FFFFF) {
near:
            if (abs(*(s16 *)(other + 6) - (s16)z) > 2048) return;
            if ((u8)func_80052D90(other)) return;
            random = (s16)func_8005C7A0(128) + 608;
            if (*(s16 *)(other + 6) < 0) random = -random;
            *(u16 *)(other + 0x3C6) = random;
            other[0x396] = 26;
            other[0x397] = 0;
        }
    }
}
