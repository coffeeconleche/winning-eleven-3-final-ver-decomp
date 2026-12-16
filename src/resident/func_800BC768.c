#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef struct {
    s32 mode;
    u32 disable;
    u32 callback;
    u32 previous;
    s8 channel[3];
} AudioState;

extern AudioState D_800D4F4C;
extern u8 D_800BC9D8[], D_800BCA24[];
extern void func_800AD3D8(void);
extern void func_800AD050(u32);
extern s32 func_800ACF18(u32, s32, s32);
extern u32 func_800BA768(s32, u32);
extern void func_800BA7C8(u32);
extern void func_800ACE68(void);

void func_800BC768(s32 alternate)
{
    register s8 *channels MATCH_REG("a1");
    register s8 *cursor MATCH_REG("s0");
    u32 command;
    s32 rate;
    s32 mode;
    s32 delay = 999;
    u32 callback;
    s32 slot;
    register s32 divisor MATCH_REG("a0");

    /* The empty operand keeps the hardware settling loop in the emitted code. */
    __asm__ volatile("" : "=r"(delay) : "0"(delay));
    while (--delay >= 0) {
    }
    command = 0xF2000002U;
    rate = 0x44E8;
    channels = D_800D4F4C.channel;
    __asm__("" : "=r"(channels) : "0"(channels));
    mode = *(s32 *)(channels - 16);
    channels[2] = 6;
    channels[0] = 0;
    channels[1] = 0;
    *(u32 *)(channels - 4) = 0;

    if (mode == 2)
        goto apply;
    if (mode < 3) {
        /* Materialize the upper comparison constant in the range branch slot. */
        register s32 boundary MATCH_REG("v0") = 3;
        __asm__("" : : "r"(boundary));
        if (mode == 0)
            goto mode_zero;
        goto apply_other;
    }
    if (mode == 3)
        goto mode_three;
    if (mode == 5)
        goto mode_five;
    goto apply_other;

mode_zero:
    channels[2] = 0x7F;
    return;
mode_five:
    channels[2] = 0;
    if (alternate == 0) {
        channels[0] = 1;
    } else {
        command = 0xF2000003U;
        rate = 1;
    }
    goto apply;
mode_three:
    rate = 0x89D0;
    goto apply;
apply_other: {
        register u8 *enabled MATCH_REG("v1") = (u8 *)&D_800D4F4C.disable;
        __asm__("" : "=r"(enabled) : "0"(enabled));
        if (*(u32 *)enabled)
            return;
        /* Sample the mode again after checking the disable word. */
        divisor = *(s32 *)(enabled - 4);
        __asm__ volatile("" : : "r"(divisor));
        if (divisor < 70) {
            channels = (s8 *)(enabled - 4);
            {
                register s32 adjusted MATCH_REG("v1") = 0x204CC0 / divisor;
                __asm__("" : : "r"(adjusted));
                rate = adjusted;
            }
            __asm__("" : : "r"(channels));
            channels[0x11] = (u8)channels[0x11] + 1;
        } else {
            {
                register s32 adjusted MATCH_REG("v0") = 0x409980 / divisor;
                __asm__("" : "=r"(adjusted) : "0"(adjusted));
                rate = adjusted;
            }
        }
    }
apply:
    cursor = D_800D4F4C.channel;
    __asm__("" : "=r"(cursor) : "0"(cursor));
    if (cursor[0] != 0) {
        func_800AD3D8();
        func_800BA7C8(*(u32 *)(cursor - 8));
    } else {
        func_800AD3D8();
        func_800AD050(command);
        func_800ACF18(command, (u16)rate, 0x1000);
        slot = cursor[2];
        if (slot == 0) {
            u32 old = func_800BA768(0, 0);
            slot = cursor[2];
            callback = (u32)(unsigned long)D_800BC9D8;
            *(u32 *)(cursor - 4) = old;
        } else {
            callback = (u32)(unsigned long)D_800BCA24;
            if (cursor[1] == 0)
                callback = *(u32 *)(cursor - 8);
        }
        func_800BA768(slot, callback);
    }
    func_800ACE68();
}
