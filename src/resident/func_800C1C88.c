#include "common.h"

extern u8 *D_800D558C;
extern u32 D_800D55B0;
extern u32 D_800D55B4;
extern u32 D_800D55B8;
extern u32 D_800D55BC;

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define PSYQ_REG(name) __asm__(name)
#else
#define PSYQ_REG(name)
#endif

u32 func_800C1C88(s32 index, u32 value)
{
    u32 adjusted = value;
    u32 shifted;
    s32 slot = index;
    register u32 halfword PSYQ_REG("$3");
    u32 result;
    u32 count;
    s32 halfwordQuery;

    if (D_800D55B0) {
        u32 divisor = D_800D55B8;
#if !(defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2)
        if (divisor == 0)
            __builtin_trap();
#endif
        if (adjusted % divisor) {
            u32 mask = D_800D55BC;
            /* Retain the rounding mask load before the wrapping add. */
            adjusted += divisor;
            adjusted &= ~mask;
        }
    }
    count = D_800D55B4;
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
    /* R3000 SRLV reads only the low five bits of the count. */
    __asm__("srlv %0,%1,%2" : "=r"(shifted) : "r"(adjusted), "r"(count));
#else
    shifted = adjusted >> (count & 31U);
#endif
    /* The two query indices skip the store and share its return sequence. */
    halfword = shifted;
    if (slot == -2)
        goto adjusted_only;
    /* Use v0 for the comparison before it takes the return value. */
    halfwordQuery = -1;
    if (slot != halfwordQuery)
        goto store;
    result = (u16)halfword;
    goto done;

adjusted_only:
    result = adjusted;
    goto done;
store: {
        /* Preserve the base load and the scaled-index delay-slot pairing. */
        register u8 *base PSYQ_REG("$4") = D_800D558C;
        register u32 offset PSYQ_REG("$3");
        result = adjusted;
        offset = (u32)slot * 2U;
        offset += (u32)base;
        *(u16 *)offset = (u16)shifted;
    }

done:
    return result;
}

#undef PSYQ_REG
