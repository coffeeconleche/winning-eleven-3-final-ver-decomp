#include "common.h"

extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern u8 D_800E78E8[];
extern s16 D_8010A3E2;
extern void func_800BFD18(s32);

void func_800C0930(s32 target)
{
    u32 index = 0;
    s32 count = D_800FB578;

    if (count > 0) {
        u32 bit = 1;
        register u32 raw_target __asm__("$2") = (u32)target << 16;
        s32 wanted;
        u32 row;

        wanted = (s32)raw_target >> 16;
        do {
            u32 busy;
            u32 mask;
            u32 offset;

            row = (u8)index;
            busy = D_800D4F0C;
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
            /* R3000 SLLV uses the low five bits of the count. */
            __asm__("sllv %0,%1,%2" : "=r"(mask) : "r"(bit), "r"(row));
#else
            mask = bit << (row & 31U);
#endif
            if (busy & mask)
                goto next;
            offset = row * 54;
            if (*(s16 *)((u32)D_800E78E8 + offset) == wanted) {
                D_8010A3E2 = (u8)index;
                func_800BFD18(0);
            }
        next:
            ++index;
            /* The stop helper can change the signed entry count. */
        } while ((u8)index < D_800FB578);
    }
}
