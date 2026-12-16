#include "common.h"

/* COP2 control registers 0 through 4 receive the five packed rotation
 * words. The operands are read from GPRs and the transfers write no
 * CPU memory. The memory clobber keeps the C loads before the transfers. */
#define GTE_LOAD_ROTATION(a, b, c, d, e) __asm__ volatile( \
    "ctc2 %0,$0; ctc2 %1,$1; ctc2 %2,$2; ctc2 %3,$3; ctc2 %4,$4" \
    : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e) : "memory")

void func_800B3ED8(void *source)
{
    const u32 *words = source;
    register u32 r0 __asm__("$8") = words[0];
    register u32 r1 __asm__("$9") = words[1];
    register u32 r2 __asm__("$10") = words[2];
    register u32 r3 __asm__("$11") = words[3];
    register u32 r4 __asm__("$12") = words[4];

    GTE_LOAD_ROTATION(r0, r1, r2, r3, r4);
}
