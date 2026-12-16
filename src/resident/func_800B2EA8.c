#include "common.h"

/* Copy the four current GTE depth FIFO entries (data registers 16-19).
 * Each output is a word store. The stores leave the GTE registers intact. */
#define GTE_STORE_DEPTHS(a, b, c, d) __asm__ volatile( \
    "swc2 $16,0(%0); swc2 $17,0(%1); swc2 $18,0(%2); swc2 $19,0(%3)" \
    : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")

void func_800B2EA8(void *first, void *second, void *third, void *fourth)
{
    GTE_STORE_DEPTHS(first, second, third, fourth);
}
