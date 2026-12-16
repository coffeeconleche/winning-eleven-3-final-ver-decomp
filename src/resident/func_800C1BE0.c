#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern u16 D_800D55A4;
extern u32 D_800D55B4;
extern s32 func_800C18DC(s32, ...);

u32 func_800C1BE0(void *data, u32 size)
{
    register void *buffer REG("s1") = data;
    register u32 bytes REG("s0") = size;
    register u32 address REG("v0");
    register u32 shift REG("a1");
    register s32 command REG("a0");
    register u32 shifted REG("a1");

    /* Keep the buffer capture between the two saved-register stores. */
    KEEP(buffer);
    address = D_800D55A4;
    shift = D_800D55B4;
    command = 2;
#if defined(_PSYQ) && defined(__mips__)
    /* The hardware masks the count to five bits. The volatile intrinsic
     * keeps the link save ahead of the first call's shift delay slot. */
    __asm__ volatile("sllv %0,%1,%2" : "=r"(shifted) : "r"(address), "0"(shift), "r"(command));
#else
    shifted = address << (shift & 31U);
#endif
    func_800C18DC(command, shifted);
    func_800C18DC(0);
    /* The final mode consumes both captured values. */
    func_800C18DC(3, buffer, bytes);
    return bytes;
}
