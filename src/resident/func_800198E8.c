#include "common.h"

extern s32 func_80017684(s32);
extern void func_80017564(u32);
extern u16 D_800C6A40[];
extern u32 D_80014D30, D_80014D34, D_80014D38, D_80014D3C;
extern u32 D_80014D40, D_80014D44, D_80014D48, D_80014D4C;
extern u32 D_80014D50, D_80014D54, D_80014D58;

s32 func_800198E8(s32 entry)
{
    /* The retail prologue initializes a local copy of these eleven words.
     * The copied values are unused by the subsequent dispatch. */
    u32 staged[11] = {
        D_80014D30, D_80014D44, D_80014D54, D_80014D3C,
        D_80014D40, D_80014D34, D_80014D48, D_80014D38,
        D_80014D4C, D_80014D50, D_80014D58
    };
    register s32 selector __asm__("$15") = entry;

    switch ((u8)selector) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9: {
        register u32 slot __asm__("$2") = (u8)selector * 2U;

        return (u8)func_80017684(*(u16 *)((u32)D_800C6A40 + slot));
    }
    case 2: case 6:
    default: {
        register u32 slot __asm__("$2") = (u8)selector * 2U;

        func_80017564(*(u16 *)((u32)D_800C6A40 + slot));
        return 1;
    }
    }
}
