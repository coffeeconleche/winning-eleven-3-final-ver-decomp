#include "common.h"

/* LWC2 reads two packed vector words into the indicated GTE data registers.
 * RTPT and RTPS update the projection FIFOs, IR/MAC and FLAG. The explicit
 * gap separates the last vector load from the projection command. SWC2
 * copies a FIFO or IR word to memory. CFC2 reads FLAG and MFC2 reads SZ3. */
#define GTE_LOAD_VECTOR(reg0, reg1, ptr) \
    __asm__ volatile(".set noreorder\nlwc2 $" #reg0 ",0(%0)\nlwc2 $" #reg1 ",4(%0)\n.set reorder" \
                     : : "r"(ptr) : "memory")
#define GTE_TRANSFORM(command) \
    __asm__ volatile(".set noreorder\nnop\n" command "\n.set reorder" : : : "memory")
#define GTE_STORE(reg, ptr) \
    __asm__ volatile("swc2 $" #reg ",0(%0)" : : "r"(ptr) : "memory")
#define GTE_READ_FLAG(value) \
    __asm__ volatile("cfc2 %0,$31" : "=r"(value) : : "memory")
#define GTE_READ_DEPTH(value) \
    __asm__ volatile("mfc2 %0,$19" : "=r"(value) : : "memory")

s32 func_800B3F38(const void *first, const void *second, const void *third, const void *fourth,
                  u32 *volatile firstXY, u32 *volatile secondXY, u32 *volatile thirdXY,
                  u32 *volatile fourthXY, u32 *volatile ir0, u32 *volatile flags)
{
    /* Volatile stack argument reads stay in two groups after the transforms.
     * Each group uses t0-t2. The second FLAG read reuses t0 after its store. */
    register u32 *out0 __asm__("$8");
    register u32 *out1 __asm__("$9");
    register u32 *out2 __asm__("$10");
    register u32 firstFlags;
    register u32 lastFlags __asm__("$8");
    register s32 depth;

    GTE_LOAD_VECTOR(0, 1, first);
    GTE_LOAD_VECTOR(2, 3, second);
    GTE_LOAD_VECTOR(4, 5, third);
    GTE_TRANSFORM("cop2 0x280030");
    out0 = firstXY;
    out1 = secondXY;
    out2 = thirdXY;
    GTE_STORE(12, out0);
    GTE_STORE(13, out1);
    GTE_STORE(14, out2);
    GTE_READ_FLAG(firstFlags);

    GTE_LOAD_VECTOR(0, 1, fourth);
    GTE_TRANSFORM("cop2 0x180001");
    out0 = fourthXY;
    out1 = ir0;
    out2 = flags;
    GTE_STORE(14, out0);
    GTE_STORE(8, out1);
    GTE_READ_FLAG(lastFlags);
    GTE_READ_DEPTH(depth);
    lastFlags |= firstFlags;
    *out2 = lastFlags;
    /* Keep the FLAG store before the return and put the depth shift in its slot. */
    __asm__ volatile(".Lgte_depth_return:" : : : "memory");
    return depth >> 2;
}

#undef GTE_READ_DEPTH
#undef GTE_READ_FLAG
#undef GTE_STORE
#undef GTE_TRANSFORM
#undef GTE_LOAD_VECTOR
