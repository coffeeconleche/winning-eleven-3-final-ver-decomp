#include "common.h"

#if defined(_PSYQ) && defined(__mips__)
#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

/* Only the low word is used. MFLO waits for an unfinished product. */
#define PRODUCT(value, factor) __asm__ volatile( \
    "multu %0,%2\n\tmflo %0" \
    : "=r"(value) : "0"(value), "r"(factor) : "hi", "lo", "memory")
#else
#define REG(name)
#define KEEP(value) ((void)0)
#define PRODUCT(value, factor) ((value) *= (factor))
#endif

#define SCALE_LOW(factor) do { \
    lo = word & 0xFFFFU; \
    KEEP(lo); \
    lo = (u32)((s32)(lo << 16) >> 16); \
    PRODUCT(lo, factor); \
    lo = (u32)((s32)lo >> 12); \
} while (0)

#define SCALE_PAIR(index, lower, upper) do { \
    word = words[index]; \
    SCALE_LOW(lower); \
    lo &= 0xFFFFU; \
    KEEP(lo); \
    hi = (u32)((s32)word >> 16); \
    PRODUCT(hi, upper); \
    hi = (u32)((s32)hi >> 12); \
    hi <<= 16; \
    KEEP(hi); \
    lo |= hi; \
    KEEP(lo); \
    words[index] = lo; \
} while (0)

void *func_800B1348(void *matrix, void *scale)
{
    register u32 *words REG("$4") = matrix;
    const u32 *coefficients = scale;
    register u32 x REG("$11");
    register u32 y REG("$12");
    register u32 z REG("$13");
    register u32 word REG("$8");
    register u32 lo REG("$9");
    register u32 hi REG("$10");

    /* Snapshot the three factors before the first matrix write. */
    x = coefficients[0];
    y = coefficients[1];
    z = coefficients[2];

    KEEP(words);
    SCALE_PAIR(0, x, y);
    SCALE_PAIR(1, z, x);
    SCALE_PAIR(2, y, z);
    SCALE_PAIR(3, x, y);
    word = words[4];
    KEEP(word);
    SCALE_LOW(z);
    /* The final coefficient is stored as a full signed word. */
    words[4] = lo;

    return words;
}
