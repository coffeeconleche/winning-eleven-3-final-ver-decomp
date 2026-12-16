#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern volatile u16 *D_800D558C;

s32 func_800C2DD8(s32 value)
{
    register s32 requested REG("v0") = value;
    register s32 clamped REG("a1") = 0;
    register volatile u16 *port REG("a0");
    register u32 bits REG("v0");
    register u32 previous REG("v1");

    if (requested >= 0) {
        clamped = requested;
        if (clamped >= 0x40)
            clamped = 0x3F;
    }
    port = D_800D558C;
    /* Keep the MMIO base live before forming the replacement field. */
    KEEP(port);
    bits = (u32)clamped & 0x3F;
    previous = port[0x1AA / 2];
    bits <<= 8;
    previous &= 0xC0FF;
    previous |= bits;
    port[0x1AA / 2] = previous;
    return clamped;
}
