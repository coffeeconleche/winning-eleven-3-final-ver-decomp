#include "common.h"

extern u32 D_800FB5B0[];

/* Keep each original read group ahead of its stores. The source and
 * destination can overlap. */
#define COPY_THREE(dst, src, offset) do { \
    first = (src)[(offset)]; \
    second = (src)[(offset) + 1]; \
    third = (src)[(offset) + 2]; \
    (dst)[(offset)] = first; \
    (dst)[(offset) + 1] = second; \
    (dst)[(offset) + 2] = third; \
} while (0)

void func_800B4978(u32 selector, void *output)
{
    volatile u32 *destination = output;
    const volatile u32 *source = D_800FB5B0;
    register u32 first __asm__("$2");
    register u32 second __asm__("$3");
    register u32 third __asm__("$5");

    /* Materialize both bases before the first group of loads. */
    __asm__("" : "=r"(destination) : "0"(destination));
    __asm__("" : "=r"(source) : "0"(source));
    COPY_THREE(destination + 1, source, 0);
    COPY_THREE(destination + 1, source, 3);
    first = source[6];
    second = source[7];
    destination[7] = first;
    destination[8] = second;
    destination[18] = selector;
    destination[0] = 0;
    /* Values 0 and 1 are sentinels. Other values are record addresses. */
    if (selector >= 2)
        ((u32 *)destination[18])[19] = (u32)destination;
}

#undef COPY_THREE
