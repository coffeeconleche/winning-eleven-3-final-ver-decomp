#include "common.h"

/* The relocated entry receives its pointer in v1 and its bits in v0. */
void func_800C5AB8(void)
{
    register volatile u16 *registers __asm__("$3");
    register u32 bits __asm__("$2");
    register u32 oldControl __asm__("$15");
    register u32 merged __asm__("$24");
    register u32 updated __asm__("$25");
    register u32 remaining __asm__("$8");

    /* Capture the two registers supplied by this nonstandard entry. */
    __asm__("" : "=r"(registers), "=r"(bits));
    oldControl = registers[5];
    /* This dead t0 write is the retail halfword load delay. */
    __asm__ volatile("lui $8,0" : : "r"(oldControl) : "$8");
    merged = oldControl | bits;
    updated = merged | 0x12U;
    registers[5] = updated;
    __asm__ volatile(".Lsdk_before_delay:" : : : "memory");
    remaining = 0x28;
    do {
        __asm__ volatile(".Lsdk_delay:" : : : "memory");
        --remaining;
    } while (remaining != 0);
}
