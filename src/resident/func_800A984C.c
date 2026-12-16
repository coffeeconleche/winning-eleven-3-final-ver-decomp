#include "common.h"

extern s16 D_800E6AA2;
extern u32 D_800F0EE8;
extern u32 D_800F0EEC;
extern u16 D_800F0EF0;
extern u16 D_800F0EF2;
extern volatile u16 D_800CE738[];
extern void func_800C44A8(u32 *);
extern void func_800AB240(s32);

void func_800A984C(s32 rawIndex)
{
    s32 index = rawIndex;
    volatile u16 *entry;
    volatile u16 *table;
    u32 *settings = &D_800F0EE8;

    D_800E6AA2 = (s16)index;
    *settings = 0x800000;
    /* Sign-extend the retained halfword before scaling the lookup index. */
    index = (s16)index;
    D_800F0EEC = 3;
    table = D_800CE738;
    entry = (volatile u16 *)((u32)table + (u32)index * 2U);
    D_800F0EF0 = (u16)((u32)*entry << 7);
    /* The second store uses a fresh read of the same table entry. */
    D_800F0EF2 = (u16)((u32)*entry << 7);
    func_800C44A8(settings);
    func_800AB240(index);
}
