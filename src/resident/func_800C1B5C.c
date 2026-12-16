#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define NATIVE_REG(reg) __asm__(reg)
#define KEEP(statement) statement
#else
#define NATIVE_REG(reg)
#define KEEP(statement) ((void)0)
#endif

extern u32 D_800D55A8;
extern u16 D_800D55A4;
extern u32 D_800D55B4;
extern s32 func_800C18DC(s32, ...);
extern void func_800C15B8(void *, u32);

u32 func_800C1B5C(void *data, u32 size)
{
    if (D_800D55A8 == 0) {
        u32 address = D_800D55A4;
        register u32 shift NATIVE_REG("$5") = D_800D55B4;
        register s32 command NATIVE_REG("$4");
        u32 shifted;

        /* Keep the halfword and count loads ahead of the command setup. */
        KEEP(__asm__("" : "=r"(address), "=r"(shift) : "0"(address), "1"(shift)));
        command = 2;
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
        __asm__("sllv %0,%1,%2" : "=r"(shifted) : "r"(address), "r"(shift), "r"(command));
#else
        shifted = address << (shift & 31U);
#endif
        func_800C18DC(command, shifted);
        /* Command 1 consumes no variadic word. */
        func_800C18DC(1);
        func_800C18DC(3, data, size);
    } else {
        func_800C15B8(data, size);
    }
    return size;
}

#undef KEEP
#undef NATIVE_REG
