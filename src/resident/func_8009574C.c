#include "types.h"

/* Guest resident memory views, not recovered historical structures or a host API.
 * Both known callers discard the result; void helper declarations below likewise
 * describe discarded results, not proven historical return types. No helper is
 * supplied an argument that its native body does not consume.
 *
 * The random helper returns a signed remainder, including negative values: the
 * complete nine-case/default switch is retained. The side sign is initialized
 * on every path. Pre-side narrow counts are in [-11,18]; full countdowns for
 * all 256 side-byte values are in [-266,18]. Sign products are in
 * [-640,640], and the coefficient product in [-67192,-29600]. Scratch coordinate
 * addition uses the full helper-result word with unsigned wrapping before the
 * actual halfword store, signed reload and clamp. All guest pointer accesses
 * require the native valid/aligned actor, scratch and table memory domains.
 */

extern u8 D_800FF748[], D_8010C330[], D_800F0EA1;
extern s32 func_8001E6B8(s32);
extern void func_8005C7EC(u8 *);
extern void func_800484F8(s32, s32, u32, u32);
extern s32 func_8005C7A0(s32);

#define B(o) (*(u8 *)(scratch+(o)))
#define S(o) (*(s16 *)(scratch+(o)))
#define H(o) (*(u16 *)(scratch+(o)))
#define P(o) (*(u8 **)(scratch+(o)))
#define RB(o) (*(u8 *)(record+(o)))
#define RH(o) (*(u16 *)(record+(o)))
#define RS(o) (*(s16 *)(record+(o)))
#define FINISH(x) do { RB(0x396) = (x); RB(0x397) = 0; return; } while (0)
#define RW(o) (*(u32 *)(record+(o)))

void func_8009574C(void)
{
    u8 *record;
    u8 *bank;
    u32 scratch;
    s32 sign;
    u32 choice;
    u32 direction;
    s32 mode;
    s32 flags;

    bank = D_800FF748;
    record = bank + (u8)((u32)*(u8 *)0x1F8002AE % 24U) * 1000;
    scratch = 0x1F800000;
    if (B(0x29A) == 8) RB(0x3AB) = 0;
    else RB(0x3AB) = RB(0x399) * 128;
    if ((u8)B(0x29A) == 8 || (sign = -1, RB(0x399) == 0)) sign = 1;
    RW(0x3A0) = 0x30;
    if (RB(0x39A) != 0) {
        choice = func_8001E6B8(9);
        switch (choice) {
        case 0: case 1: RH(0x3D4) = 0xC000; break;
        case 2: case 3: RH(0x3D4) = 0x6000; break;
        case 4: case 5: RH(0x3D4) = 0x8000; break;
        case 6: case 7: RH(0x3D4) = 0x2000; break;
        case 8: RH(0x3D4) = 0; break;
        default: RH(0x3D4) = 0; break;
        }
    } else if ((u8)B(0x2E2) == 2) {
        RH(0x3D6) = H(0x23C);
        RH(0x3D4) = H(0x238);
    } else func_8005C7EC(record);
    RB(0x3D0) = 0xFF;
    flags = RH(0x3D4) & 0xE000;
    RH(0x3C2) = RH(2);
    switch (flags) {
    case 0xC000:
        RB(0x3AC) = 0;
        if (D_800F0EA1 == 0 || D_800F0EA1 == 3) {
            RS(0x3C4) = -0x20;
            RH(0x3C6) = -sign * 0x280;
            H(0x31C) = (s16)(14 - (u8)((u32)RB(0x3B9)/10U)) - RB(0x399);
            FINISH(0x8F);
        } else {
            H(0x31C) = (s16)(18 - (u8)((u32)RB(0x3B9)/10U)) - RB(0x399);
            RH(0x3C6) = -sign * 0x180;
            FINISH(0x93);
        }
    case 0x6000:
        RB(0x3AC) = 1;
        if (D_800F0EA1 == 2 || D_800F0EA1 == 5) {
            RS(0x3C4) = -0x20;
            RH(0x3C6) = sign * 0x280;
            H(0x31C) = (s16)(14 - (u8)((u32)RB(0x3B9)/10U)) - RB(0x399);
            FINISH(0x8F);
        } else {
            H(0x31C) = (s16)(18 - (u8)((u32)RB(0x3B9)/10U)) - RB(0x399);
            RH(0x3C6) = sign * 0x180;
            FINISH(0x93);
        }
    case 0x8000:
        RB(0x3AC) = 0;
        mode = D_800F0EA1;
        if (mode == 0) {
            RS(0x3C4) = -0x200;
            H(0xF2) = -((s32)(((*(u32 *)(D_8010C330 + RB(0x392)*12 + RB(0x398)*264) >> 11) & 127U) + 100U) * 296) / 180;
            func_800484F8(RS(2), RS(6), (RB(0x3B4)-1)&0xFFFF, 2);
            H(0xFC) += (u32)func_8005C7A0(40);
            if (S(0xFC) > 640) H(0xFC) = 640;
            else if (S(0xFC) < -640) S(0xFC) = -640;
            RH(0x3C6) = H(0xFC);
            H(0x31C) = 18 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x8E);
        } else if (mode == 3) {
            RS(0x3C4) = -0x20;
            RH(0x3C6) = -sign * 0x200;
            H(0x31C) = 13 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x8F);
        } else {
            RH(0x3C6) = -sign * 0x180;
            H(0x31C) = 18 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x93);
        }
    case 0x2000:
        RB(0x3AC) = 1;
        if (D_800F0EA1 == 2) {
            RS(0x3C4) = -0x200;
            H(0xF2) = -((s32)(((*(u32 *)(D_8010C330 + RB(0x392)*12 + RB(0x398)*264) >> 11) & 127U) + 100U) * 296) / 180;
            func_800484F8(RS(2), RS(6), (RB(0x3B4)-1)&0xFFFF, 2);
            H(0xFC) += (u32)func_8005C7A0(40);
            if (S(0xFC) > 640) H(0xFC) = 640;
            else if (S(0xFC) < -640) S(0xFC) = -640;
            RH(0x3C6) = H(0xFC);
            H(0x31C) = 18 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x8E);
        } else if (D_800F0EA1 == 5) {
            RS(0x3C4) = -0x20;
            RH(0x3C6) = sign * 0x200;
            H(0x31C) = 13 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x8F);
        } else {
            RH(0x3C6) = sign * 0x180;
            H(0x31C) = 18 - (u8)((u32)RB(0x3B9)/10U);
            FINISH(0x93);
        }
    default:
        if (D_800F0EA1 == 1) {
            direction = P(0x2F4)[0x3A4];
            RB(0x396) = 0x9B; RB(0x397) = 16; direction += 128; RB(0x3AB) = direction; return;
        }
        if (D_800F0EA1 == 4) {
            direction = P(0x2F4)[0x3A4];
            RB(0x396) = 0x89; RB(0x397) = 16; direction += 128; RB(0x3AB) = direction; return;
        }
        H(0x31C) = RB(0x399);
        FINISH(0x96);
    }
}
