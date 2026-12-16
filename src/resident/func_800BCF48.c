#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef struct {
    u8 prefix[0x58];
    u16 left;
    u16 right;
    u8 reserved[0x3C];
    u32 active;
    u8 tail[0x14];
} RegisterRow;

extern RegisterRow *D_8010C2A8[];
#if defined(_PSYQ) && defined(__mips__)
/* This retail caller also sets the fourth O32 argument register. */
extern s32 apply_levels(s32, u32, u32, u32) __asm__("func_800C02B8");
#else
extern s32 func_800C02B8(s32, u32, u32);
#endif

void func_800BCF48(u32 group, u32 entry, u32 left, u32 right)
{
    u32 oldGroup = group;
    register u32 sampledLeft MATCH_REG("t1");
    register u32 sampledRight MATCH_REG("t2");
    RegisterRow *row;

    sampledLeft = left;
    __asm__("" : : "r"(oldGroup), "r"(sampledLeft));
    row = &D_8010C2A8[(s16)oldGroup][(s16)entry];

    if (row->active == 1)
        goto apply;
    row->left = left;
    row->right = right;
    return;

apply: {
        register u32 packed MATCH_REG("a0");

        sampledRight = right;
        __asm__("" : : "r"(sampledRight));
        /* Pack the original argument words before narrowing to a signed halfword. */
        packed = entry << 8;
        packed = oldGroup | packed;
#if defined(_PSYQ) && defined(__mips__)
        apply_levels((s16)packed, (u16)sampledLeft, (u16)sampledRight, 1);
#else
        func_800C02B8((s16)packed, (u16)sampledLeft, (u16)sampledRight);
#endif
    }
}
