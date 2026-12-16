#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

extern s16 D_8010CD54;
extern u16 D_800E7800[], D_800E789C[], D_800FF738[], D_800F0F78[];
extern void func_800AEB98(void *);

void func_800B47C8(void)
{
    register s32 index REG("v0") = D_8010CD54;
    register unsigned long tableOffset REG("v0");
    register u16 *base REG("v1");
    register u32 height REG("a1");
    register s32 xOffset REG("a2"), yOffset REG("a3");
    register u16 *rectangle REG("a0");
    register u32 width REG("v0");
    register s32 x REG("v0"), y REG("v1");

    /* Pin the selector and source address through the load-delay slots. */
    KEEP(index);
    base = D_800FF738;
    KEEP(base);
    height = base[3];
    USE(height);
    /* Convert the signed selector to a byte offset in the PS1 address space. */
    tableOffset = (unsigned long)(long)index * sizeof(u16);
    xOffset = (s16)*(u16 *)((unsigned long)D_800E7800 + tableOffset);
    yOffset = (s16)*(u16 *)((unsigned long)D_800E789C + tableOffset);
    /* Read height, adjustments and width in that order before writing. */
    __asm__ volatile("" : : "r"(xOffset), "r"(yOffset) : "memory");
    width = base[2];
    __asm__ volatile("" : : "r"(xOffset), "r"(yOffset), "r"(width) : "memory");
    rectangle = D_800F0F78;
    KEEP(rectangle);
    rectangle[3] = height;
    rectangle[2] = width;
    x = (s16)base[0];
    y = (s16)base[1];
    x += xOffset;
    y += yOffset;
    rectangle[0] = x;
    rectangle[1] = y;
    func_800AEB98(rectangle);
}
