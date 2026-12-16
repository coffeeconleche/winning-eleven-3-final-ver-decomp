#include "types.h"

extern u8 D_800FF748[];
extern void func_800676C4(u32, s32, s32, u32);
extern s32 func_80052C6C(u8 *);
extern void func_800512B8(u8 *, u32);

void func_80049A94(u8 *actor, u32 mode, u32 activate, s16 x, s16 z)
{
    register u8 *scratch __asm__("$20") = (u8 *)0x1F800000;
    register u8 *records __asm__("$22") = D_800FF748;
    register s16 firstx __asm__("$7") = x;
    register u32 incoming __asm__("$6") = activate;
    u32 idx;
    register u8 *sidebase __asm__("$2");
    u8 *other;
    s32 i;
    /* Keep the record base available across the selection helpers. */
    __asm__("" : : "r"(records));
    scratch[0x2FC] = 0;
    if ((u8)mode != 2) {
        /* Preserve the incoming flag until this call is prepared. */
        __asm__("" : : "r"(incoming));
        func_800676C4(actor[0x399], firstx, (s16)z, 0);
        scratch[0x31E + actor[0x399] * 2] = scratch[0x322 + actor[0x399] * 2];
        scratch[0x31F + actor[0x399] * 2] = scratch[0x323 + actor[0x399] * 2];
        for (i = 0; i < 2; i++) {
            other = records + (u8)(*(u8 *)((u32)scratch + actor[0x399] * 2 + i + 0x322) % 24U) * 1000;
            if (actor != other && (u8)func_80052C6C(other) == 0) {
                other[0x396] = 27;
                *(u16 *)(other + 0x3C2) = 255;
                other[0x397] = 0;
                if ((u8)activate != 0)
                    func_800512B8(other, 1);
                break;
            }
        }
    }
    if ((u8)mode != 0) {
        func_800676C4(actor[0x399] ^ 1, (s16)x, (s16)z, 0);
        idx = (actor[0x399] ^ 1) * 2;
        /* The empty identity retains the freshly computed byte index. */
        __asm__("" : "=r"(idx) : "0"(idx));
        sidebase = scratch + idx;
        sidebase[0x31E] = sidebase[0x322];
        idx = (actor[0x399] ^ 1) * 2;
        /* The empty identity retains the freshly computed byte index. */
        __asm__("" : "=r"(idx) : "0"(idx));
        sidebase = scratch + idx;
        sidebase[0x31F] = sidebase[0x323];
        for (i = 0; i < 2; i++) {
            other = records + (u8)(*(u8 *)((u32)scratch + (actor[0x399] ^ 1) * 2 + i + 0x322) % 24U) * 1000;
            if ((u8)func_80052C6C(other) == 0) {
                other[0x396] = 27;
                *(u16 *)(other + 0x3C2) = 255;
                other[0x397] = 0;
                if ((u8)activate != 0)
                    func_800512B8(other, 1);
                break;
            }
        }
    }
}
