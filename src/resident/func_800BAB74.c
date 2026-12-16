#include "common.h"

extern u32 D_800D3DF0[];
extern volatile u16 *D_800D4E7C;
extern void func_800ACF08(u32);
extern void func_800BA728(u32, u32);

u32 func_800BAB74(u32 event_arg, u32 handler_arg)
{
    u32 event = event_arg;
    register u32 handler __asm__("$18") = handler_arg;
    register u8 *table __asm__("$5");
    u32 *slot;
    u32 previous;
    register u8 *state __asm__("$6");
    volatile u16 *enabled;
    u32 bits;
    register u32 result __asm__("$2");
    register u32 saved __asm__("$3");

    table = (u8 *)D_800D3DF0;
    __asm__("" : "=r"(table) : "0"(table));
    slot = (u32 *)(event * 4 + (u32)table);
    previous = *slot;
    result = previous;
    if (handler == previous)
        goto result_ready;
    if (*(u16 *)((u32)table - 4) == 0)
        goto done;
    state = (u8 *)((u32)table - 4);
    __asm__("" : "=r"(state) : "0"(state));

    enabled = D_800D4E7C;
    saved = *enabled;
    *enabled = 0;
    __asm__ volatile("" : "=r"(saved) : "0"(saved) : "memory");
    bits = saved & 0xFFFF;

    /* R3000 SLLV uses the low five bits even for an unbounded event word. */
    if (handler) {
        u32 mask = 1;
        u32 old_bits;

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
        __asm__("sllv %0,%1,%2" : "=r"(mask) : "0"(mask), "r"(event));
#else
        mask <<= event & 31U;
#endif

        *slot = handler;
        old_bits = *(u16 *)(state + 0x30);
        bits |= mask;
        *(u16 *)(state + 0x30) = old_bits | mask;
    } else {
        register u32 mask __asm__("$2") = 1;
        register u32 old_bits __asm__("$3");

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
        __asm__("sllv %0,%1,%2" : "=r"(mask) : "0"(mask), "r"(event));
#else
        mask <<= event & 31U;
#endif
        mask = ~mask;

        __asm__("" : "=r"(handler) : "0"(handler));
        *slot = 0;
        old_bits = *(u16 *)(table + 0x2C);
        bits &= mask;
        old_bits &= mask;
        __asm__("" : "=r"(old_bits) : "0"(old_bits));
        *(u16 *)(table + 0x2C) = old_bits;
    }

    if (event == 0) {
        register u32 disabled __asm__("$16") = handler == 0;

        func_800ACF08(disabled);
        func_800BA728(3, disabled);
    }
    if (event == 4)
        func_800BA728(0, handler == 0);
    if (event == 5)
        func_800BA728(1, handler == 0);
    if (event == 6)
        func_800BA728(2, handler == 0);

    enabled = D_800D4E7C;
    *enabled = bits;
done:
    result = previous;
result_ready:
    return result;
}
