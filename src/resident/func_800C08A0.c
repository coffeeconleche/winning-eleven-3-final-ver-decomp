#include "common.h"

extern u8 *D_8010C2A8[];
extern volatile s16 D_8010A3DE;

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#else
#define MATCHING_PS1 0
#define REG(name)
#define KEEP(v) ((void)(v))
#endif

s32 func_800C08A0(u32 packed)
{
    register u32 raw REG("$4") = packed;
    register u32 index REG("$2") = (u8)raw;
#if MATCHING_PS1
    register u32 page REG("$3");
#endif
    register u8 *base REG("$3");
    register u32 row REG("$4");
    register u32 offset REG("$2");

#if MATCHING_PS1
    /* D_8010C2A8 is reached through the rounded high half and signed displacement. */
    index <<= 2;
    page = 0x80110000U;
    KEEP(page);
    page += index;
    base = *(u8 *volatile *)(page - 0x3D58U);
#else
    base = D_8010C2A8[index];
#endif
    D_8010A3DE = (s16)raw;
    /* The high byte selects a 176-byte entry within the selected bank. */
    row = raw & 0xFF00U;
    row = (s32)row >> 8;
    offset = row * 11U;
    offset <<= 4;
#if MATCHING_PS1
    base = (u8 *)((u32)base + offset);
#else
    base += offset;
#endif
    return *(const s16 *)(base + 0x58);
}
