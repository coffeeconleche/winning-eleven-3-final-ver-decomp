#include "common.h"

#define USE(v) __asm__ volatile("" : : "r"(v))

extern u8 *D_8010C2A8[];
/* Retail supplies four argument registers at this call site. */
extern s32 func_800C02B8(s32, u32, u32, u32);

void func_800BCFD8(s32 bank, u32 left, u32 right)
{
    register u32 savedRight __asm__("$8") = right;
    register u32 savedLeft __asm__("$9") = left;
    s32 selected;
    u8 *record;
    register u32 callRight __asm__("$6");

    /* Keep the incoming words for the direct stores and the narrowed call. */
    __asm__("" : "=r"(savedRight), "=r"(savedLeft) : "0"(savedRight), "1"(savedLeft));
    selected = (s16)bank;
    record = *(u8 **)((u32)D_8010C2A8 + selected * 4);
    callRight = savedRight;
    if (*(u32 *)(record + 0x98) != 1) {
        *(u16 *)(record + 0x58) = left;
        *(u16 *)(record + 0x5A) = savedRight;
    } else {
        register u32 callLeft = (u16)savedLeft;
        USE(callRight);
        func_800C02B8(selected, callLeft, (u16)callRight, 1);
    }
}
