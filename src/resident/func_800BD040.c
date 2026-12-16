#include "common.h"

extern u8 *D_8010C2A8[];
/* Retail supplies four argument registers at this call site. */
extern s32 func_800C02B8(s32, u32, u32, u32);

void func_800BD040(s32 bank, s32 index, u32 left, u32 right)
{
    register u32 savedLeft __asm__("$9") = left;
    register u32 savedRight __asm__("$10") = right;
    u8 *base = *(u8 **)((u32)D_8010C2A8 + (s16)bank * 4);
    u8 *record = (u8 *)((u32)base + (s16)index * 176);

    if (*(u32 *)(record + 0x98) != 1) {
        *(u16 *)(record + 0x58) = left;
        *(u16 *)(record + 0x5A) = right;
    } else {
        s32 packed = (s16)((u32)bank | ((u32)index << 8));
        func_800C02B8(packed, (u16)savedLeft, (u16)savedRight, 1);
    }
}
