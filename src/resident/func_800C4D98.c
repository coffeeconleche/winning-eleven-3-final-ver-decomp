#include "common.h"

extern u16 *D_800D558C;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#else
#define MATCHING_PS1 0
#define REG(name)
#define KEEP(v) ((void)(v))
#endif

void func_800C4D98(u32 index, u16 *leftOut, u16 *rightOut)
{
#if MATCHING_PS1
    register u32 base REG("$2") = (u32)D_800D558C;
#endif
    register u32 packed REG("$4") = index;
    register u32 offset REG("$4");
    register u16 *entry REG("$4");
    register u32 left REG("$3");
    register u32 right REG("$4");
    register u32 lowLeft REG("$7");
    register u32 lowRight REG("$3");
    register u32 adjusted REG("$2");
    register u32 bias REG("$2");

    offset = packed << 4;
#if MATCHING_PS1
    entry = (u16 *)(offset + base);
#else
    entry = (u16 *)((u8 *)D_800D558C + offset);
#endif
    KEEP(entry);
    left = entry[0];
    right = entry[1];
#if MATCHING_PS1
    __asm__("" : "=r"(left), "=r"(right) : "0"(left), "1"(right));
#endif
    /* Read both halves before either output store, including aliased outputs. */
    lowLeft = (u16)left;
    if (lowLeft >= 0x4000U) {
        bias = 0x8000U;
        KEEP(bias);
        adjusted = lowLeft - bias;
        *leftOut = adjusted;
    } else {
        *leftOut = left;
    }
    lowRight = (u16)right;
    if (lowRight >= 0x4000U) {
        bias = 0x8000U;
        KEEP(bias);
        adjusted = lowRight - bias;
        *rightOut = adjusted;
    } else {
        *rightOut = right;
    }
}
