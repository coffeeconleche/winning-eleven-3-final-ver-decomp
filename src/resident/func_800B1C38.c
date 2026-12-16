#include "common.h"

extern u32 D_800CED64[];

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2

#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define CONSUME(value) __asm__("" : : "r"(value))
/* Even if word negation wraps to INT_MIN, the delay slot masks the index. */
#define NEGATIVE_INDEX(phase) __asm__ volatile( \
    ".set\tnoreorder\n\tbgez %0,.L800B1C38_phase\n\tandi %0,%0,0xFFF\n.L800B1C38_phase:\n\t.set\treorder" \
    : "=r"(phase) : "0"(phase))
/* Reproduce the original HI/LO pipeline. Only each product's low word is used.
 * The live value keeps a pending matrix load or store in its measured slot. */
#define START_PRODUCT(left, right, live) __asm__ volatile( \
    "multu %0,%1" : : "r"(left), "r"(right), "r"(live) : "hi", "lo", "memory")
#define FIRST_PRODUCT(out) __asm__ volatile("mflo %0" : "=r"(out) : : "lo", "memory")
#define READ_NEXT_PRODUCT(out) __asm__ volatile( \
    ".set\tnoreorder\n\tnop\n\tmflo %0\n\tnop\n\tnop\n\t.set\treorder" \
    : "=r"(out) : : "lo", "memory")
#define SECOND_PRODUCT(out, left, right) __asm__ volatile( \
    ".set\tnoreorder\n\tmultu %1,%2\n\tnop\n\tnop\n\tmflo %0\n\t.set\treorder" \
    : "=r"(out) : "r"(left), "r"(right) : "hi", "lo", "memory")

s16 *func_800B1C38(s32 angleArg, s16 *matrix)
{
    register s32 angle REG("t7") = angleArg;
    s16 *result = matrix;
    register u32 index REG("t9");
    register u32 packed REG("t9");
    register u32 scaledIndex REG("t8");
    register u32 cosine REG("t0");
    register u32 sine REG("t1");
    register u32 first REG("t8");
    register u32 second REG("t9");
    register u32 x0 REG("t2"), x1 REG("t3"), x2 REG("t4");
    register u32 y0 REG("t5"), y1 REG("t6"), y2 REG("t7");

    __asm__("" : "=r"(result) : "0"(result), "r"(angle));
    index = (u32)angle & 0xFFF;
    if (angle < 0) {
        register s32 lowHalf REG("t6");
        angle = (s32)(0U - (u32)angle);
        NEGATIVE_INDEX(angle);
        scaledIndex = (u32)angle << 2;
        packed = *(const u32 *)((const u8 *)D_800CED64 + scaledIndex);
        lowHalf = (s32)(packed << 16);
        KEEP(lowHalf);

        sine = (u32)(lowHalf >> 16);
        CONSUME(sine);
        cosine = (u32)((s32)packed >> 16);
    } else {
        register s32 lowHalf REG("t8");
        register s32 signedLow REG("t7");
        scaledIndex = index << 2;
        packed = *(const u32 *)((const u8 *)D_800CED64 + scaledIndex);
        lowHalf = (s32)(packed << 16);
        KEEP(lowHalf);
        signedLow = lowHalf >> 16;
        sine = 0U - (u32)signedLow;
        cosine = (u32)((s32)packed >> 16);
    }

    /* Capture both rows before updating either one in place. */
    x0 = (s32)matrix[0];
    y0 = (s32)matrix[6];
    START_PRODUCT(cosine, x0, y0);
    x1 = (s32)matrix[1];
    __asm__ volatile("" : : "r"(x1) : "memory");
    y1 = (s32)matrix[7];
    FIRST_PRODUCT(first);
    x2 = (s32)matrix[2];
    __asm__ volatile("" : : "r"(x2) : "memory");
    y2 = (s32)matrix[8];
    SECOND_PRODUCT(second, sine, y0);
    second = first - second;
    first = (u32)((s32)second >> 12);
    START_PRODUCT(cosine, x1, first);
    matrix[0] = (s16)first;
    READ_NEXT_PRODUCT(first);
    SECOND_PRODUCT(second, sine, y1);
    second = first - second;
    first = (u32)((s32)second >> 12);
    START_PRODUCT(cosine, x2, first);
    matrix[1] = (s16)first;
    READ_NEXT_PRODUCT(first);
    SECOND_PRODUCT(second, sine, y2);
    second = first - second;
    first = (u32)((s32)second >> 12);
    START_PRODUCT(sine, x0, first);
    matrix[2] = (s16)first;
    READ_NEXT_PRODUCT(first);
    SECOND_PRODUCT(second, cosine, y0);
    second = first + second;
    first = (u32)((s32)second >> 12);
    START_PRODUCT(sine, x1, first);
    matrix[6] = (s16)first;
    READ_NEXT_PRODUCT(first);
    SECOND_PRODUCT(second, cosine, y1);
    second = first + second;
    first = (u32)((s32)second >> 12);
    START_PRODUCT(sine, x2, first);
    matrix[7] = (s16)first;
    READ_NEXT_PRODUCT(first);
    SECOND_PRODUCT(second, cosine, y2);
    second = first + second;
    first = (u32)((s32)second >> 12);
    matrix[8] = (s16)first;
    /* Keep the final store outside the assembler-scheduled return slot. */
    __asm__ volatile(".set\tnoreorder\n\t.set\treorder" : : "r"(result) : "memory");
    return result;
}
#else
s16 *func_800B1C38(s32 angle, s16 *matrix)
{
    u32 phase = (u32)angle;
    u32 packed;
    u32 cosine, sine;
    u32 x0, x1, x2, y0, y1, y2;

    if (angle < 0) {
        phase = 0U - phase;
        packed = D_800CED64[phase & 0xFFF];
        sine = (u32)(s32)(s16)packed;
        cosine = (u32)((s32)packed >> 16);
    } else {
        packed = D_800CED64[phase & 0xFFF];
        sine = 0U - (s32)(s16)packed;
        cosine = (u32)((s32)packed >> 16);
    }

    x0 = (s32)matrix[0];
    y0 = (s32)matrix[6];
    x1 = (s32)matrix[1];
    y1 = (s32)matrix[7];
    x2 = (s32)matrix[2];
    y2 = (s32)matrix[8];
    matrix[0] = (s32)(cosine * x0 - sine * y0) >> 12;
    matrix[1] = (s32)(cosine * x1 - sine * y1) >> 12;
    matrix[2] = (s32)(cosine * x2 - sine * y2) >> 12;
    matrix[6] = (s32)(sine * x0 + cosine * y0) >> 12;
    matrix[7] = (s32)(sine * x1 + cosine * y1) >> 12;
    matrix[8] = (s32)(sine * x2 + cosine * y2) >> 12;
    return matrix;
}
#endif
