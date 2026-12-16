#include "common.h"

extern volatile u32 D_800D5578, D_800D5144;
extern volatile u16 *D_800D558C;
extern volatile u16 D_800F0D20[];

/* The PS1 variable shift uses the low five bits of its count.
 * The reference branch masks those bits explicitly. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
#define NATIVE_SHIFT(i) (one << (i))
#else
#define NATIVE_SHIFT(i) (one << ((i) & 31U))
#endif

/* Empty ties and register locals preserve the observed PsyQ allocation.
 * All tied values are initialized; see the local proof for controls. */
u32 func_800C2B18(s32 input_op, u32 input_value, s32 input_low, s32 high)
{
    s32 low = input_low;
    register s32 op = input_op;
    register u32 value __asm__("$8");
    register volatile u16 *base __asm__("$4");
    register u32 result;
    register u32 one __asm__("$11");
    register u32 mask_done;

    __asm__ volatile("" : "=r"(op) : "0"(op), "r"(input_value) : "memory");
    {
        register u32 mode = D_800D5578 & 1;
        __asm__ volatile("" : "=r"(mode) : "0"(mode) : "memory");
        base = mode ? D_800F0D20 : D_800D558C;
        value = input_value;
        __asm__("" : "=r"(value), "=r"(high) : "0"(value), "1"(high));
    }
    {
        register u32 hi __asm__("$3") = base[high];
        register u32 lo __asm__("$2");
        register volatile u16 *at;
        __asm__("" : "=r"(hi), "=r"(low) : "0"(hi), "1"(low));
        at = (volatile u16 *)((u32)low * 2U + (u32)base);
        lo = *at;
        __asm__("" : "=r"(hi), "=r"(lo) : "0"(hi), "1"(lo));
        hi = (hi & 255U) << 16;
        __asm__ volatile("" : "=r"(hi) : "0"(hi) : "$11");
        one = 1;
        __asm__("" : "=r"(low), "=r"(high) : "0"(low), "1"(high));
        result = lo | hi;
    }
    if (op == one)
        goto op_set;
    {
        register s32 cmp = (op < 2);
        register s32 eight __asm__("$2");
        if (cmp) {
            eight = 8;
            __asm__("" : : "r"(eight));
            if (op == 0)
                goto op_clear;
            mask_done = 0xff0000;
            __asm__("" : "=r"(mask_done) : "0"(mask_done));
            mask_done |= 0xffff;
            goto masked_done;
        }
        eight = 8;
        if (op == eight)
            goto op_write;
        mask_done = 0xff0000;
        __asm__("" : "=r"(mask_done) : "0"(mask_done));
        mask_done |= 0xffff;
        goto masked_done;
    }
op_set:
    if (D_800D5578 & 1) {
        D_800F0D20[low] |= value;
        {
            register u32 v = D_800F0D20[high] | ((value >> 16) & 255U);
            register u32 count;
            __asm__("" : "=r"(v), "=r"(low) : "0"(v), "1"(low));
            count = (s32)((u32)low - 198U) >> 1;
            D_800F0D20[high] = v;
            {
                register u32 cur = D_800D5144;
                count = NATIVE_SHIFT(count);
                {
                    register u32 out __asm__("$3") = cur | count;
                    D_800D5144 = out;
                }
            }
        }
    } else {
        volatile u16 *q = D_800D558C;
        q[low] |= value;
        q[high] |= (value >> 16) & 255;
    }
    {
        register u32 mask __asm__("$2") = value & 0xffffff;
        result |= mask;
    }
    goto done;
op_clear:
    if (D_800D5578 & 1) {
        D_800F0D20[low] &= ~value;
        {
            register u32 v = D_800F0D20[high] & ~((value >> 16) & 255U);
            register u32 count;
            __asm__("" : "=r"(v), "=r"(low) : "0"(v), "1"(low));
            count = (s32)((u32)low - 198U) >> 1;
            D_800F0D20[high] = v;
            {
                register u32 cur = D_800D5144;
                count = NATIVE_SHIFT(count);
                {
                    register u32 out __asm__("$3") = cur | count;
                    D_800D5144 = out;
                }
            }
        }
    } else {
        volatile u16 *q = D_800D558C;
        q[low] &= ~value;
        q[high] &= ~((value >> 16) & 255);
    }
    {
        register u32 mask __asm__("$2") = value & 0xffffff;
        result &= ~mask;
    }
    goto done;
op_write:
    if (D_800D5578 & 1) {
        D_800F0D20[low] = value;
        D_800F0D20[high] = (value >> 16) & 255;
        {
            register u32 count;
            __asm__ volatile("" : "=r"(low) : "0"(low) : "memory");
            count = (s32)((u32)low - 198U) >> 1;
            {
                register u32 cur = D_800D5144;
                count = NATIVE_SHIFT(count);
                {
                    register u32 out __asm__("$3") = cur | count;
                    D_800D5144 = out;
                }
            }
        }
    } else {
        volatile u16 *q = D_800D558C;
        q[low] = value;
        q[high] = (value >> 16) & 255;
    }
    {
        register u32 mask __asm__("$2") = 0xffffff;
        result = value & mask;
    }
done:
    mask_done = 0xffffff;
masked_done:
    return result & mask_done;
}
