#include "common.h"

extern u8 D_800FF748[];
extern u32 func_800489A8(void);
extern void func_800676C4(u32, s16, s16, u8);
extern u32 func_80052C6C(u8 *), func_80052D90(u8 *);
extern void func_800512B8(u8 *, u8);
extern u32 func_8005CE30(u8);
extern s32 func_8005C7A0(s16);
extern void func_80049A94(u8 *, u8, u8, s16, s16);
extern void func_80089D00(u8 *, u8, s16, s16);
extern s32 abs(s32);

/* Partial native storage views. The byte selectors are reread after writes
 * and opaque calls; their wider gameplay domains are not assumed here. */
void func_8002B5A4(u8 *actor, s32 cause)
{
    u8 *current = *(u8 **)0x1F8002F4;
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *other;
    s32 x;
    u32 side = actor[0x399];
    s32 currentX = *(s16 *)(current + 2);
    s32 i;
    s32 z, offset;
    u32 squareZ;
    s32 random;
    if ((side ? -currentX : currentX) >= 4363) {
        u32 id;
        u32 mode;
        (*(u8 *)((u32)base + actor[0x398] + 0x8EC8))++;
        { u32 group = actor[0x398];
          u32 kind = actor[0x392];
          u32 address = group * 22 + (u32)base;
          address += 0x88D1;
          address += kind;
          (*(u8 *)address)++; }
        id = actor[0x38D];
        mode = scratch[0x29A];
        base[0xAC4F] = cause;
        base[0xAC4E] = id;
        if (mode == 4) {
            *(s16 *)(scratch + 0xF2) = -576;
            func_800489A8();
            func_800676C4(actor[0x399] ^ 1, (s16)*(u16 *)(scratch + 0xF8),
                         (s16)*(u16 *)(scratch + 0xFC), 0);
        } else {
            s32 position = -10480;
            if (actor[0x399] == 0) position = 10480;
            *(s16 *)(scratch + 0xF8) = position;
            *(u16 *)(scratch + 0xFC) = 0;
        }
        func_800676C4(actor[0x399], (s16)*(u16 *)(scratch + 0xF8),
                     (s16)*(u16 *)(scratch + 0xFC), 0);
        { u8 *pair = scratch;
          pair += actor[0x399] * 2;
          pair[0x31E] = pair[0x322]; }
        { u8 *pair = scratch;
          pair += actor[0x399] * 2;
          pair[0x31F] = pair[0x323]; }
        for (i = 0; i < 2; i++) {
            other = base + (u8)(*(u8 *)((u32)scratch + actor[0x399] * 2 + i + 0x322) % 24U) * 1000;
            if (actor != other && !(u8)func_80052C6C(other)) {
                func_800512B8(other, 1);
                if (scratch[0x29A] != 4) {
                    other[0x396] = 27;
                    other[0x397] = 48;
                }
                break;
            }
        }
        func_800676C4(actor[0x399] ^ 1, (s16)*(u16 *)(scratch + 0xF8),
                     (s16)*(u16 *)(scratch + 0xFC), 0);
        { u8 *pair = scratch;
          pair += (actor[0x399] ^ 1) * 2;
          pair[0x31E] = pair[0x322]; }
        { u8 *pair = scratch;
          pair += (actor[0x399] ^ 1) * 2;
          pair[0x31F] = pair[0x323]; }
        for (i = 0; i < 2; i++) {
            other = base + (u8)(*(u8 *)((u32)scratch + (actor[0x399] ^ 1) * 2 + i + 0x31E) % 24U) * 1000;
            if (!(u8)func_80052D90(other)) {
                func_800512B8(other, 1);
                other[0x396] = 27;
                other[0x397] = 0;
                if (scratch[0x29A] == 4) *(u16 *)(other + 0x3C2) = 255;
                else other[0x397] = 48;
                break;
            }
        }
        other = (u8 *)((u8)func_8005CE30(actor[0x38D]) * 1000 + (u32)base);
        other += 1000;
        for (i = 0; i < 10; i++, other += 1000) {
            u32 otherSide = other[0x399];
            s32 otherX = *(s16 *)(other + 2);
            if ((otherSide ? -otherX : otherX) < -11783) {
                if (abs(*(s16 *)(other + 6)) < 1152 && other[0x396] == 7) {
                    other[0x396] = 26;
                    other[0x397] = 0;
                    random = (s16)func_8005C7A0(128) + 608;
                    if (*(s16 *)(other + 6) < 0) random = -random;
                    *(u16 *)(other + 0x3C6) = random;
                }
            }
        }
    } else {
        func_80049A94(actor, 2, 0, (s16)*(u16 *)(scratch + 0x2B4),
                     (s16)*(u16 *)(scratch + 0x2B6));
    }
    x = *(s16 *)(actor + 2);
    offset = actor[0x399] ? x + 13088 : x - 13088;
    z = *(s16 *)(actor + 6);
    /* The original keeps low-word products and sum, then compares signed.
     * Full signed-halfword coordinates can exceed the signed square range. */
    squareZ = (u32)z * (u32)z;
    if (actor[0x399] == 0) {
        if ((s32)((u32)offset * (u32)(x - 13088) + squareZ) > 0x2A40000) goto wide;
    } else if ((s32)((u32)offset * (u32)(x + 13088) + squareZ) > 0x2A40000) {
wide:
        func_80089D00(actor, 0, *(s16 *)(scratch + 0x30C + actor[0x399] * 2),
                     (s16)*(u16 *)(scratch + 0x2B6));
    }
    *(u32 *)(scratch + 0x2B0) = 4;
    *(u16 *)(scratch + 0x31C) = (u8)(actor[0x399] ^ 1);
}
