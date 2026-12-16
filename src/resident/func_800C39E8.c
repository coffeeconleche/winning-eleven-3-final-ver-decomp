#include "common.h"

#ifdef __mips__
#define MATCH_REG(name) __asm__(name)
#else
#define MATCH_REG(name)
#endif

#if defined(_PSYQ) && defined(__mips__)
/* R3000 variable shifts mask the count to five bits. */
#define SHIFT_LEFT(result, value, count) \
    __asm__("sllv %0,%1,%2" : "=r"(result) : "r"((u32)(value)), "r"(count))
#else
#define SHIFT_LEFT(result, value, count) ((result) = (u32)(value) << ((count) & 31U))
#endif

extern int func_800C18DC(int mode, ...);
extern s32 func_800C2F78(u32);
extern void func_800C3B88(u32);
extern volatile u32 D_800D55A8, D_800D55C4;
extern u32 D_800D55B4;
extern volatile u32 D_800D55FC[];
extern u32 D_800D5178[], D_800D5114;

s32 func_800C39E8(u32 mode)
{
    /* Preserve the saved callback word and its conditional stack reload. */
    volatile u32 saved = 0;
    u32 restore = 0;
    u32 start;
    u32 remaining;
    u32 held;
    register u32 more MATCH_REG("s3");
    u32 bytes;

    if (mode >= 10 || func_800C2F78(D_800D55FC[mode]) != 0)
        return -1;

    {
        u32 window = 0x10000U;
        if (mode == 0) {
            u32 shift = D_800D55B4;
            u32 head = 16U;
            u32 tail;
            SHIFT_LEFT(remaining, head, shift);
            tail = 0xFFF0U;
            SHIFT_LEFT(start, tail, shift);
        } else {
            register u32 offset MATCH_REG("a0") = D_800D55FC[mode];
            register u32 shift MATCH_REG("v1") = D_800D55B4;
            window -= offset;
            SHIFT_LEFT(remaining, window, shift);
            /* The count shift precedes the start-address shift. */
            __asm__ volatile("" : : "r"(remaining));
            SHIFT_LEFT(start, offset, shift);
        }
    }

    held = D_800D55A8;
    if (held == 1) {
        D_800D55A8 = 0;
        restore = 1;
    }

    /* The first chunk starts with the repeat flag set on both paths. */
    more = 1;
    if (D_800D55C4 != 0) {
        saved = D_800D55C4;
        D_800D55C4 = 0;
    }

    do {
        bytes = 0x400;
        if (remaining < 0x401) {
            bytes = remaining;
            more = 0;
        }
        func_800C18DC(2, start);
        func_800C18DC(1);
        func_800C18DC(3, (u32)D_800D5178, bytes);
        {
            /* Capture the helper argument before advancing both cursors. */
            u32 channel = D_800D5114;
            __asm__("" : : "r"(channel));
            remaining -= 0x400;
            start += 0x400;
            func_800C3B88(channel);
        }
    } while (more != 0);

    if (restore)
        D_800D55A8 = held;
#ifdef __mips__
    /* End the repeat-flag lifetime before materializing the return zero. */
    __asm__("" : : : "s3");
#endif
    if (saved != 0)
        D_800D55C4 = saved;
    return 0;
}
