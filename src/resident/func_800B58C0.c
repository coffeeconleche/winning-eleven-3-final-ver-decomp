#include "common.h"

extern u32 D_800F1078[];
extern void func_800B5978(const volatile u32 *);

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

void func_800B58C0(const volatile u32 *source)
{
    volatile u32 *destination;
    register u32 first __asm__("$2");
    register u32 second __asm__("$3");
    register u32 third __asm__("$5");

    /* Keep the saved return address ahead of the copy setup. */
    __asm__ volatile(".Lcopy_light_matrix:" : : : "memory");
    destination = D_800F1078;
    __asm__("" : "=r"(destination) : "0"(destination));
    COPY_THREE(destination, source, 0);
    COPY_THREE(destination, source, 3);
    first = source[6];
    second = source[7];
    destination[6] = first;
    destination[7] = second;
    func_800B5978(source);
}

#undef COPY_THREE
