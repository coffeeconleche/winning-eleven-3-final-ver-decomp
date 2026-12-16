#include "common.h"

#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

/* The five packed words replace the GTE rotation matrix, control registers 0-4. */
#define gte_SetRotWords(m0, m1, m2, m3, m4) __asm__ __volatile__( \
    "ctc2 %0, $0; ctc2 %1, $1; ctc2 %2, $2; ctc2 %3, $3; ctc2 %4, $4" \
    : : "r"(m0), "r"(m1), "r"(m2), "r"(m3), "r"(m4))

/* Each pass writes IR1-IR3 and runs MVMVA using the rotation matrix with
 * zero addend. MAC1-MAC3 hold the three word results of each pass. */
#define gte_RotateIR(x, y, z, command) __asm__ __volatile__( \
    "mtc2 %0, $9; mtc2 %1, $10; mtc2 %2, $11; nop; " command \
    : : "r"(x), "r"(y), "r"(z))
#define gte_ReadMAC(x, y, z) __asm__ __volatile__( \
    "mfc2 %0, $25; mfc2 %1, $26; mfc2 %2, $27" \
    : "=r"(x), "=r"(y), "=r"(z))

/* Split into signed high and low parts. Use wrapping negation even for INT_MIN. */
#define SPLIT(high, low) do { \
    if ((s32)(low) < 0) { \
        (low) = 0U - (low); \
        KEEP(low); \
        (high) = 0U - (u32)((s32)(low) >> 15); \
        (low) &= 0x7FFFU; \
        (low) = 0U - (low); \
    } else { \
        __asm__ __volatile__("" : : "r"(low)); \
        (high) = (u32)((s32)(low) >> 15); \
        (low) &= 0x7FFFU; \
    } \
} while (0)

#define SCALE(value) do { \
    if ((s32)(value) < 0) { \
        (value) = 0U - (value); \
        KEEP(value); \
        (value) <<= 3; \
        KEEP(value); \
        (value) = 0U - (value); \
    } else { \
        (value) <<= 3; \
    } \
} while (0)

u32 *func_800B4E48(const u32 *matrix, const u32 *vector, u32 *result)
{
    register u32 x REG("$8");
    register u32 y REG("$9");
    register u32 z REG("$10");
    register u32 highX REG("$11");
    register u32 highY REG("$12");
    register u32 highZ REG("$13");

    x = matrix[0];
    y = matrix[1];
    z = matrix[2];
    highX = matrix[3];
    highY = matrix[4];
    gte_SetRotWords(x, y, z, highX, highY);

    x = vector[0];
    y = vector[1];
    z = vector[2];
    /* GNU as uses PC-relative branches for these local jumps in PIC mode.
     * Restore non-PIC assembly before the rest of the resident text. */
    __asm__ __volatile__(".option pic2");
    SPLIT(highX, x);
    SPLIT(highY, y);
    SPLIT(highZ, z);

    gte_RotateIR(highX, highY, highZ, "mvmva 0, 0, 3, 3, 0");
    gte_ReadMAC(highX, highY, highZ);
    gte_RotateIR(x, y, z, "mvmva 1, 0, 3, 3, 0");

    /* Recombine the two MAC passes with word-width wrapping. */
    SCALE(highX);
    SCALE(highY);
    SCALE(highZ);
    __asm__ __volatile__(".option pic0");
    gte_ReadMAC(x, y, z);

    x += highX;
    y += highY;
    z += highZ;
    {
        register u32 *out REG("$6") = result;
        out[0] = x;
        out[1] = y;
        out[2] = z;
        __asm__ __volatile__("" : "=r"(out) : "0"(out) : "memory");
        return out;
    }
}
