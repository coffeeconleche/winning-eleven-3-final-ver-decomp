#include "common.h"

extern u8 *D_8010C2A8[];
extern void func_800C0930(s32);

void func_800BBB68(s32 bank, s32 index)
{
    register u32 shifted = (u32)bank << 16;
    u8 **table = D_8010C2A8;
    register u8 **slot = (u8 **)((u32)table + ((s32)shifted >> 14));
    register u32 offset = (s16)index * 176;
    register u8 *record = (u8 *)((u32)*slot + offset);
    s32 packed = (s16)((u32)bank | ((u32)index << 8));

    func_800C0930(packed);
    /* The stop helper can replace the bank pointer. The byte store still
     * uses the record captured before the call. */
    record[0x14] = 0;
    offset = (u32)offset + (u32)*slot;
    *(u32 *)(offset + 0x98) &= ~2U;
}
