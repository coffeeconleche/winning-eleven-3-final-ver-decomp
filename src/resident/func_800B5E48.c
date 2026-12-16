#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern u32 D_800FB5B0[];

void func_800B5E48(u32 *destination, u32 pitch, u32 depth, u32 command)
{
    register u32 *out REG("t1") = destination;
    register const u32 *base REG("t0") = D_800FB5B0;
    u32 first;
    u32 second;
    u32 third;
    u16 *half;

    KEEP(out);
    KEEP(base);
    /* Capture the template in groups of three, three and two words. */
    first = base[0];
    second = base[1];
    third = base[2];
    out[0] = first;
    out[1] = second;
    out[2] = third;
    __asm__ volatile("" : : : "memory");
    first = base[3];
    second = base[4];
    third = base[5];
    out[3] = first;
    out[4] = second;
    out[5] = third;
    __asm__ volatile("" : : : "memory");
    first = base[6];
    second = base[7];
    out[6] = first;
    out[7] = second;

    __asm__ volatile("" : : : "memory");
    half = (u16 *)out;
    /* Select a case with the signed low byte after subtracting 0x58. */
    switch ((s8)(command - 0x58U)) {
    case 0:
    case 32:
        first = 0U - pitch;
        half[4] = depth;
        half[8] = depth;
        half[5] = first;
        half[7] = pitch;
        break;
    case 1:
    case 33:
        first = 0U - pitch;
        half[0] = depth;
        half[8] = depth;
        half[2] = pitch;
        half[6] = first;
        break;
    case 2:
    case 34:
        first = 0U - pitch;
        half[0] = depth;
        half[4] = depth;
        half[1] = first;
        half[3] = pitch;
        break;
    }
}
