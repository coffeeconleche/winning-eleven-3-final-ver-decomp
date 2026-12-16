#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern char D_8001504C[];
extern void func_800AD698(const char *);

u8 *func_800B3578(void *packet, void *row, u32 selector, u32 words)
{
    u8 *out = packet;
    register u8 *descriptor REG("s2") = row;
    u32 length = words;
    register u32 copy REG("s3");
    u32 difference;
    register u32 width REG("v0");
    u32 *head;
    u32 oldLink;

    register u32 sel REG("a2") = selector;

    __asm__("" : "=r"(out) : "0"(out));
    KEEP(descriptor);
    KEEP(length);
#ifdef __mips__
    __asm__("" : : : "s3");
#endif
    width = *(u32 *)(descriptor + 8);
    __asm__("" : "=r"(sel) : "0"(sel), "r"(width));
    sel &= 0xFFFF;
    difference = sel - width;
    copy = length;
    if ((s32)difference < 0)
        func_800AD698(D_8001504C);
    /* Resolve the list head after the diagnostic path rejoins. */
    head = (u32 *)(unsigned long)*(u32 *)(descriptor + 4);
    width = difference << 2;
    head = (u32 *)((unsigned long)head + (unsigned long)(s32)width);
    width = 4 * (u8)copy + 4;
    oldLink = *head;
    {
        u8 *end = out + width;
        /* Store the sampled link before replacing the head and clearing its high byte. */
        *(u32 *)out = oldLink;
        out[3] = length;
        *head = (u32)(unsigned long)out;
        ((u8 *)head)[3] = 0;
        return end;
    }
}
