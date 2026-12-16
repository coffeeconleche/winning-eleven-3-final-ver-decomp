#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MEM() __asm__ __volatile__("" : : : "memory")

extern s32 func_800BA518(s32);
extern u32 func_800BA8B4(u32);
extern s32 func_800AD698(const char *, ...);
extern volatile u32 *D_800CEBA0, *D_800CEBA8, *D_800CEBB8;
extern volatile u32 *volatile D_800CEB9C;
extern u32 D_800CEBCC, D_800CEBBC, D_800CEBD0, D_800CEBD4;
extern volatile u32 D_800CEBC0;
extern char D_80015008[];

s32 func_800B0AB4(void)
{
    s32 now = func_800BA518(-1);
    u32 saved, cursor;
    /* The counter advances only while the signed deadline has not passed. */
    if (now <= (s32)D_800CEBD0) {
        register u32 *counter __asm__("$3") = &D_800CEBD4;
        register u32 before __asm__("$2");
        register u32 attempts __asm__("$4");
        KEEP(counter);
        before = *counter;
        /* Keep the comparison on the old value and increment modulo 2^32. */
        attempts = before;
        __asm__("" : "=r"(before) : "0"(before), "r"(attempts));
        *counter = before + 1U;
        if ((s32)attempts <= 0xF0000)
            goto success;
    }
    {
        register volatile u32 *port __asm__("$6") = D_800CEB9C;
        register const char *format __asm__("$4");
        register u32 firstStatus __asm__("$2");
        register u32 pending __asm__("$5");
        register u32 cursorBefore __asm__("$3");
        register volatile u32 *dma __asm__("$2");
        u32 dmaAddress;
        __asm__("" : "=r"(port) : "0"(port) : "$4");
        format = D_80015008;
        __asm__("" : : "r"(port), "r"(format));
        /* Keep the initial status read separate from the diagnostic argument. */
        firstStatus = *port;
        __asm__("" : : "r"(firstStatus) : "memory");
        pending = D_800CEBBC;
        dma = D_800CEBA0;
        cursorBefore = D_800CEBC0;
        dmaAddress = *dma;
        pending -= cursorBefore;
        func_800AD698(format, pending & 0x3F, *port, *D_800CEBA8, dmaAddress);
    }
    /* Save the interrupt mask while repairing the queue and resetting the GPU. */
    saved = func_800BA8B4(0);
    D_800CEBC0 = 0;
    cursor = D_800CEBC0;
    D_800CEBCC = saved;
    D_800CEBBC = cursor;
    *D_800CEBA8 = 0x401;
    *D_800CEBB8 |= 0x800;
    *D_800CEB9C = 0x02000000;
    *D_800CEB9C = 0x01000000;
    func_800BA8B4(D_800CEBCC);
    return -1;
success:
    MEM();
    return 0;
}
