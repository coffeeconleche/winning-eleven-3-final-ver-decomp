#include "common.h"

extern u32 func_800BA8B4(u32);
extern void func_800B10D8(void *, u8, u32);
extern s32 func_800B0BF8(u32);
extern volatile u32 *D_800CEBA8;
extern volatile u32 *D_800CEBB8;
extern volatile u32 *volatile D_800CEB9C;
extern u32 D_800CEBCC, D_800CEBBC;
extern volatile u32 D_800CEBC0;
extern u8 D_800E7090[], D_8010A9B8[];

s32 func_800B07F4(u32 flags)
{
    u32 saved = func_800BA8B4(0);
    register u32 cursor __asm__("$3");
    D_800CEBC0 = 0;
    cursor = D_800CEBC0;
    D_800CEBCC = saved;
    D_800CEBBC = cursor;

    /* The low three flag bits select the reset sequence. */
    {
        register s32 mode __asm__("$3") = flags & 7U;
        if (mode == 1)
            goto hardware;
        if (mode < 2) {
            if (mode == 0)
                goto buffers;
            goto finish;
        }
        if (mode == 3)
            goto hardware;
        if (mode != 5)
            goto finish;
    }
buffers:
    *D_800CEBA8 = 0x401;
    *D_800CEBB8 |= 0x800;
    /* GCC schedules this word store in the first clear call delay slot. */
    *(u32 *)D_800CEB9C = 0;
    func_800B10D8(D_800E7090, 0, 0x100);
    func_800B10D8(D_8010A9B8, 0, 0x1800);
    goto finish;
hardware:
    *D_800CEBA8 = 0x401;
    *D_800CEBB8 |= 0x800;
    *D_800CEB9C = 0x02000000;
    *D_800CEB9C = 0x01000000;
finish:
    func_800BA8B4(D_800CEBCC);
    if (flags & 7)
        return 0;
    return func_800B0BF8(flags);
}
