#include "common.h"

extern u32 D_800D55DC;
extern u8 *D_800D558C;
extern void (*volatile D_800D55C4)(u32);
extern void func_800C1E10(void);
extern void func_800B6E78(u32, u32);

void func_800C1778(void)
{
    u8 *base;
    u32 i;
    u32 value;
    u32 prefix;
    register void (*callback)(u32) __asm__("$2");

    if (D_800D55DC == 0)
        func_800C1E10();

    base = D_800D558C;
    value = *(volatile u16 *)(base + 0x1AA);
    *(volatile u16 *)(base + 0x1AA) = value & 0xFFCF;

    /* Recheck the control bits while the counter is below 0xF01. */
    i = 0;
    if (!(*(volatile u16 *)(base + 0x1AA) & 0x30))
        goto notify;
    __asm__("" : "=r"(i) : "0"(i));
    ++i;
    do {
        if (i >= 0xF01)
            goto notify;
        value = *(volatile u16 *)(base + 0x1AA);
        ++i;
    } while (value & 0x30);
notify:

    prefix = 0xF0000000U;
    if (D_800D55C4) {
        callback = D_800D55C4;
        callback(prefix);
    } else {
        __asm__("" : "=r"(prefix) : "0"(prefix));
        func_800B6E78(prefix | 9, 32);
    }
}
