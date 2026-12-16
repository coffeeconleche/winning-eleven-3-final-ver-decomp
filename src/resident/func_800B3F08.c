#include "common.h"

/* CTC2 writes the three GTE translation-vector controls, 5 through 7. */
#define WRITE_TRANSLATION(x, y, z) \
    __asm__ volatile(".set noreorder\nctc2 %0,$5\nctc2 %1,$6\nctc2 %2,$7\n.set reorder" \
                     : : "r"(x), "r"(y), "r"(z) : "memory")

void func_800B3F08(const void *matrix)
{
    const u32 *words = matrix;
    register u32 x __asm__("$8") = words[5];
    register u32 y __asm__("$9") = words[6];
    register u32 z __asm__("$10") = words[7];

    WRITE_TRANSLATION(x, y, z);
}

#undef WRITE_TRANSLATION
