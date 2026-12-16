#include "common.h"

extern volatile u32 *D_800D4EC4;
extern u32 D_800D4EC8[];

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

#if defined(_PSYQ) && defined(__mips__)
#define MAKE_BIT(bit, count) \
    __asm__("sllv %0,%1,%2" : "=r"(bit) : "0"(bit), "r"(count))
#else
#define MAKE_BIT(bit, count) ((bit) <<= ((count) & 31U))
#endif

u32 func_800BB144(u32 index, u32 handler)
{
    u32 channel = index;
    u32 *slot;
    u32 old;
    u32 replacement;
    u32 saved;
    register u32 lowMask MATCH_REG("v0");

    {
        u32 *base;
        base = D_800D4EC8;
        slot = (u32 *)((unsigned long)base + channel * 4U);
    }
    old = *slot;
    replacement = handler;
    saved = old;
    /* Preserve the table word as the equality return value. */
    __asm__("" : "=r"(saved) : "0"(saved));
    if (replacement == old)
        return saved;
    if (replacement == 0)
        goto clear;

    {
        volatile u32 *control = D_800D4EC4;
        u32 value;
        register u32 bit MATCH_REG("v0");
        u32 count;

        lowMask = 0xFFFFFF;

        *slot = replacement;
        value = *control;
        count = channel + 16U;
        value &= lowMask;

        bit = 1;
        MAKE_BIT(bit, count);
        bit |= 0x800000U;
        value |= bit;
        *control = value;
        goto finish;
    }

clear:
    {
        volatile u32 *control = D_800D4EC4;
        u32 value;
        register u32 bit MATCH_REG("v0");
        u32 count;

        lowMask = 0xFFFFFF;

        count = channel + 16U;
        *slot = 0;
        value = *control;
        value &= lowMask;
        value |= 0x800000U;

        bit = 1;
        MAKE_BIT(bit, count);
        /* A null handler clears the channel bit after setting bit 23. */
        *control = value & ~bit;
    }
finish:
    return old;
}
