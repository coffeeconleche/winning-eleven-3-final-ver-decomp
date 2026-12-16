#include "common.h"

#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

/* Replace the packed rotation matrix in GTE control registers 0 through 4. */
#define gte_SetRotWords(a, b, c, d, e) __asm__ __volatile__( \
    "ctc2 %0, $0; ctc2 %1, $1; ctc2 %2, $2; ctc2 %3, $3; ctc2 %4, $4" \
    : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e) : "memory")

/* Load V0 through data registers 0 and 1. MVMVA uses the rotation matrix,
 * a zero addend, a 12-bit shift, and signed IR saturation. */
#define gte_RotateV0(xy, z) __asm__ __volatile__( \
    "mtc2 %0, $0; mtc2 %1, $1; nop; mvmva 1, 0, 0, 3, 0" \
    : : "r"(xy), "r"(z) : "memory")

#define gte_ReadIR(a, b, c) __asm__ __volatile__( \
    "mfc2 %0, $9; mfc2 %1, $10; mfc2 %2, $11" \
    : "=r"(a), "=r"(b), "=r"(c) : : "memory")
#define gte_ReadIR12(a, b) __asm__ __volatile__( \
    "mfc2 %0, $9; mfc2 %1, $10" : "=r"(a), "=r"(b) : : "memory")
/* Store the final IR3 word, including the high halfword. */
#define gte_StoreIR3(out) __asm__ __volatile__("swc2 $11, 16(%0)" : : "r"(out) : "memory")

u32 *func_800B11B8(const u32 *left, u32 *right)
{
    u32 *out = right;
    register u32 xy REG("$8");
    register u32 upper REG("$9");
    register u32 z REG("$10");
    register u32 firstX REG("$11");
    register u32 firstY REG("$12");
    register u32 firstZ REG("$13");
    register u32 secondX REG("$14");
    register u32 secondY REG("$15");
    register u32 secondZ REG("$24");
    const u16 *halves = (const u16 *)right;

    xy = left[0];
    upper = left[1];
    z = left[2];
    firstX = left[3];
    firstY = left[4];
    gte_SetRotWords(xy, upper, z, firstX, firstY);

    /* The right matrix columns start at byte offsets 0, 2, and 4. */
    xy = halves[0];
    upper = right[1];
    z = right[3];
    __asm__ volatile(".set\tnoat" : : "r"(xy), "r"(upper), "r"(z) : "$1", "memory");
    {
        register u32 mask REG("$1") = 0xFFFF0000U;
        upper &= mask;
    }
    __asm__ volatile(".set\tat" : : "r"(upper));
    xy |= upper;
    gte_RotateV0(xy, z);

    xy = halves[1];
    upper = right[2];
    z = (s32)(s16)halves[7];
    upper <<= 16;
    xy |= upper;
    gte_ReadIR(firstX, firstY, firstZ);
    gte_RotateV0(xy, z);

    xy = halves[2];
    upper = right[2];
    z = right[4];
    __asm__ volatile(".set\tnoat" : : "r"(xy), "r"(upper), "r"(z) : "$1", "memory");
    {
        register u32 mask REG("$1") = 0xFFFF0000U;
        upper &= mask;
    }
    __asm__ volatile(".set\tat" : : "r"(upper));
    xy |= upper;
    gte_ReadIR(secondX, secondY, secondZ);
    gte_RotateV0(xy, z);

    /* Preserve the IR results across passes and write packed words in order. */
    firstX &= 0xFFFFU;
    secondX <<= 16;
    secondX |= firstX;
    out[0] = secondX;
    __asm__ volatile("" : "=r"(firstZ), "=r"(secondZ) : "0"(firstZ), "1"(secondZ) : "memory");
    firstZ &= 0xFFFFU;
    secondZ <<= 16;
    secondZ |= firstZ;
    out[3] = secondZ;
    gte_ReadIR12(xy, upper);
    xy &= 0xFFFFU;
    firstY <<= 16;
    xy |= firstY;
    out[1] = xy;
    __asm__ volatile("" : "=r"(secondY), "=r"(upper) : "0"(secondY), "1"(upper) : "memory");
    secondY &= 0xFFFFU;
    upper <<= 16;
    upper |= secondY;
    out[2] = upper;
    gte_StoreIR3(out);
    __asm__ __volatile__("" : "=r"(out) : "0"(out) : "memory");
    return out;
}
