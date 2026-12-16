#include "common.h"

typedef union {
    u32 words[0x41A];
    u16 initialized;
} BootstrapState;

extern BootstrapState D_800D3DEC;
extern volatile u16 *D_800D4E78, *D_800D4E7C;
extern volatile u32 *D_800D4E80;
extern u32 *D_800D4E74;
extern void func_800BADD4(u32 *, u32);
extern s32 func_800BAE48(u32 *);
extern void func_800BA9A4(void);
extern void func_800BAE38(u32 *);
extern u32 func_800BAE58(void);
extern u32 func_800BAF78(void);
extern void func_800BAE00(u32 *);
extern void func_800ACE68(void);

void *func_800BA8CC(void)
{
#ifdef __mips__
    register u8 *base __asm__("s0") = (u8 *)&D_800D3DEC;
#else
    u8 *base = (u8 *)&D_800D3DEC;
#endif
    volatile u16 *mirror;
    volatile u16 *control;
    u32 *dispatch;
    u32 entry;

    /* Keep the state base live across the initialization branch. */
    __asm__("" : "=r"(base) : "0"(base));
    if (((BootstrapState *)base)->initialized)
        return 0;
    mirror = D_800D4E78;
    control = D_800D4E7C;
    *control = 0;
    *mirror = *control;
    *D_800D4E80 = 0x33333333;
    func_800BADD4((u32 *)base, 0x41A);
    if (func_800BAE48((u32 *)base + 0xE))
        func_800BA9A4();

    /* The BIOS setup uses a new base at state offset 0x3C. */
    base = (u8 *)(D_800D3DEC.words + 0xF);
    __asm__("" : "=r"(base) : "0"(base));
    *(u32 *)base = (u32)(unsigned long)(base + 0xFDC);
    func_800BAE38((u32 *)(base - 4));
    *(u16 *)(base - 0x3C) = 1;
    entry = func_800BAE58();
    D_800D4E74[5] = entry;
    entry = func_800BAF78();
    dispatch = D_800D4E74;
    dispatch[1] = entry;
    func_800BAE00(dispatch);
    base -= 0x3C;
    func_800ACE68();
    return base;
}
