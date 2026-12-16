#include "common.h"

/* COP2 data registers 0-5 hold the packed input coordinates. */
#define GTE_LOAD_THREE(a, b, c) __asm__ volatile( \
    "lwc2 $0, 0(%0); lwc2 $1, 4(%0);" \
    "lwc2 $2, 0(%1); lwc2 $3, 4(%1);" \
    "lwc2 $4, 0(%2); lwc2 $5, 4(%2)" \
    : : "r"(a), "r"(b), "r"(c) : "memory")
#define GTE_LOAD_ONE(a) __asm__ volatile( \
    "lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(a) : "memory")

/* RTPT/RTPS update the projected-coordinate and depth FIFOs and FLAG.
 * NCLIP reads SXY0-2 and writes MAC0; AVSZ4 reads SZ0-3 and writes OTZ. */
#define GTE_RTPT() __asm__ volatile("nop; rtpt" : : : "memory")
#define GTE_RTPS() __asm__ volatile("nop; rtps" : : : "memory")
#define GTE_NCLIP() __asm__ volatile("nclip" : : : "memory")
#define GTE_AVSZ4() __asm__ volatile("avsz4" : : : "memory")
#define GTE_FLAG(value) __asm__ volatile( \
    "cfc2 %0, $31; nop" : "=r"(value) : : "memory")
#define GTE_MAC0(value) __asm__ volatile( \
    "mfc2 %0, $24; nop" : "=r"(value) : : "memory")
#define GTE_OTZ(value) __asm__ volatile( \
    "mfc2 %0, $7; nop" : "=r"(value) : : "memory")

/* These stores write one word per pointer from the coordinate FIFO (12-14)
 * or IR0 (8). The paired FLAG read has IR0's store in its transfer delay. */
#define GTE_STORE_THREE(a, b, c) __asm__ volatile( \
    "swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" \
    : : "r"(a), "r"(b), "r"(c) : "memory")
#define GTE_STORE_LAST(a, b, flag) __asm__ volatile( \
    "swc2 $14, 0(%1); cfc2 %0, $31; swc2 $8, 0(%2)" \
    : "=&r"(flag) : "r"(a), "r"(b) : "memory")

/* Volatile pointer slots keep the caller's stack reads in retail order. */
s32 func_800B2EC8(void *v0, void *v1, void *v2, void *v3,
                  void *volatile xy0, void *volatile xy1, void *volatile xy2, void *volatile xy3,
                  u32 *volatile fog, u32 *volatile depth, u32 *volatile flags)
{
    register u32 first_flags __asm__("$3");
    register s32 area __asm__("$2");
    register void *first_xy __asm__("$8");
    register void *second_xy __asm__("$9");
    register void *third_xy __asm__("$10");

    GTE_LOAD_THREE(v0, v1, v2);
    GTE_RTPT();
    {
        register u32 *out __asm__("$8") = flags;
        GTE_FLAG(first_flags);
        *out = first_flags;
    }
    GTE_NCLIP();
    first_xy = xy0;
    second_xy = xy1;
    third_xy = xy2;
    GTE_MAC0(area);
    if (area > 0) {
        goto visible;
    }
    {
        /* Read the hardware zero register to retain the separate exit branch. */
        register u32 zero __asm__("$0");
        __asm__("" : "=r"(zero) : "i"(0U));
        if (zero == 0) {
            return area;
        }
    }

visible:
    GTE_STORE_THREE(first_xy, second_xy, third_xy);
    GTE_LOAD_ONE(v3);
    GTE_RTPS();
    {
        register void *last_xy __asm__("$8") = xy3;
        register u32 *ir0 __asm__("$9") = fog;
        register u32 *out __asm__("$10") = flags;
        register u32 final_flags __asm__("$11");

        GTE_STORE_LAST(last_xy, ir0, final_flags);
        final_flags |= first_flags;
        *out = final_flags;
    }
    GTE_AVSZ4();
    {
        register u32 *out __asm__("$9") = depth;
        register u32 otz __asm__("$8");
        GTE_OTZ(otz);
        *out = otz;
    }
    return area;
}
