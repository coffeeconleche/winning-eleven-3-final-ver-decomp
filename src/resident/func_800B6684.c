#include "common.h"

extern s16 D_800D3094[];
extern s16 D_800D2094[];

#define TABLE_HALFWORD(table, index) (*(const s16 *)((u32)(table) + (u32)(index) * 2U))

s32 func_800B6684(s32 angle)
{
    /* The quadrant tests are signed. Table addresses wrap at 32 bits. */
    if (angle < 0x801) {
        if (angle < 0x401)
            return TABLE_HALFWORD(D_800D3094, angle);
        return TABLE_HALFWORD(D_800D3094, 0x800U - (u32)angle);
    }

    if (angle < 0xC01)
        return -TABLE_HALFWORD(D_800D2094, angle);
    return -TABLE_HALFWORD(D_800D3094, 0x1000U - (u32)angle);
}

#undef TABLE_HALFWORD
