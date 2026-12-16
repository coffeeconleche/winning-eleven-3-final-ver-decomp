#include "common.h"

typedef void (*Continuation)(void);

void func_800C5AE4(void)
{
    register volatile u32 *registers __asm__("$3");
    u32 page;
    Continuation next;

    /* The relocated routine enters with its I/O base in v1. */
    __asm__("" : "=r"(registers));
    if (registers[0x1074 / 4] & 0x80) {
        while (registers[0x1044 / 4] & 0x80) {
        }
        /* Keep the address setup after the polling branch delay. */
        __asm__ volatile(".Lsdk_io_ready:" : : : "memory");
        page = 0x10000;
        next = *(Continuation volatile *)(page - 0x2004U);
        /* Continue with the inherited link and untouched stack. */
        __asm__ volatile(".set noreorder\nnop\njr %0\nnop\n.set reorder"
                         : : "r"(next) : "memory");
    }
}
