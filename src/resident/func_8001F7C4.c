#include "common.h"

extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
extern u32 D_80105D78, D_80105DA0, D_80105DC8;
extern u8 D_80105DA4;

#if defined(_PSYQ) && defined(__mips__)
#define MATCH_REG(reg) __asm__(reg)
#define ENTER_SHIFT_DELAY() \
    __asm__ volatile(".set\tnoreorder\n.set reorder" : : : "memory")
#define LEAVE_SHIFT_DELAY() __asm__ volatile(".set noreorder" : : : "memory")

/* The three-register SLL spelling assembles to SLLV and exposes the
 * count dependency to the load-delay scheduler. */
#define SHIFT(dest, value, count) \
    __asm__ volatile("sll %0,%1,%2" : "=r"(dest) : "r"(value), "r"(count))
/* This view uses the outgoing argument space already allocated for the
 * other calls. This one site fills argument words 5 through 8 in C. */
register u32 *outgoingArguments __asm__("sp");
extern void set_stamp_register_args(u8, u16, u32, s16) __asm__("func_8001CEE0");
#else
#define MATCH_REG(reg)
#define ENTER_SHIFT_DELAY() ((void)0)
#define LEAVE_SHIFT_DELAY() ((void)0)
#define SHIFT(dest, value, count) ((dest) = (value) << ((u32)(count) & 31U))
#endif

void func_8001F7C4(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 flags;
    u32 count;

    if (*(u8 *)0x1F8002E5 == 0) {
        u32 mode = *(u8 *)0x1F8002E4;
        if (mode != 0) {
            if (mode == 1)
                goto group0_one;
            return;
        }
        {
            register u32 first MATCH_REG("a0") = 0x36;
            register u32 second MATCH_REG("a1") = 0x28;
            register u32 third MATCH_REG("a2") = 0;
            register u32 fourth MATCH_REG("a3") = 0;
            s32 left;
            u32 layer;
            u32 one;
            __asm__("" : : "r"(first), "r"(second), "r"(third), "r"(fourth));
            left = -32;
            layer = 31;
            __asm__("" : : "r"(left), "r"(layer));
            one = 1;
            func_8001CEE0(first, second, third, fourth, left, layer, 0, one);
            func_8001CEE0(0x37, 0x29, 0x01000000U, 0, left, 30, 0, one);
            func_8001CEE0(0x38, 0x2A, 0, 0, left, layer, 0, one);
            count = *(volatile u32 *)scratch;
            SHIFT(one, one, count);
            one--;
            D_80105D78 = one;
            D_80105DA0 = one;
            D_80105DC8 = one;
            return;
        }
    group0_one:
        {
            u32 first = 0x36;
            u32 second = 0x2B;
            u32 third = 0x50000000U;
            u32 fourth = 0;
            u32 layer;
            layer = 31;
            func_8001CEE0(first, second, third, fourth, 0, layer, 0, mode);
            func_8001CEE0(0x38, 0x42, 0, 0, -32, layer, 0, mode);
            /* Suppress MASPSX's NOP and let GNU fill this jump delay.
             * The tab selects MASPSX's mode, and the space passes the
             * second directive to GNU as written. */
            ENTER_SHIFT_DELAY();
            count = *(volatile u32 *)scratch;
            D_80105DA4 = 0;
            SHIFT(flags, mode, count);
            goto shared_mask_store;
        }
    } else {
        u32 mode;
        LEAVE_SHIFT_DELAY();
        mode = *(u8 *)0x1F8002E4;
        if (mode != 0) {
            if (mode == 1)
                goto group1_one;
            return;
        }
        {
            u32 one;
#if defined(_PSYQ) && defined(__mips__)
            register u32 first MATCH_REG("a0") = 0x36;
            register u32 second MATCH_REG("a1") = 0x43;
            register u32 third MATCH_REG("a2") = 0;
            register u32 fourth MATCH_REG("a3") = 0;
            u32 word;

            word = (u32)-32;
            outgoingArguments[4] = word;
            __asm__ volatile("" : : : "memory");
            word = 10;
            one = 1;
            outgoingArguments[5] = word;
            outgoingArguments[6] = 0;
            outgoingArguments[7] = one;
            set_stamp_register_args(first, second, third, fourth);
#else
            one = 1;
            func_8001CEE0(0x36, 0x43, 0, 0, -32, 10, 0, one);
#endif
            count = *(volatile u32 *)scratch;
            SHIFT(one, one, count);
            D_80105D78 = one - 1;
            return;
        }
    group1_one:
        {
            u32 first = 0x36;
            func_8001CEE0(first, 0x2B, 0x50000000U, 0, 0, 31, 0, mode);
            func_8001CEE0(0x38, 0x43, 0, 0, -32, 10, 0, mode);
            count = *(volatile u32 *)scratch;
            D_80105DA4 = 0;
            SHIFT(flags, mode, count);
shared_mask_store:
            __asm__("" : "=r"(flags) : "0"(flags));
            D_80105DC8 = flags - 1;
        }
    }
}
