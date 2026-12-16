#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
/* GCC 2.7.2 exposes the HI/LO pair in that order through the product
 * constraint. The scalar read transfers LO without storing the pair. */
typedef union {
    unsigned long long full;
    struct { u32 high, low; } word;
} WideProduct;

/* Tie the initialized unsigned product to the HI/LO pair. */
#define PRODUCT(p, a, b) do { \
    (p).full = (unsigned long long)(u32)(a) * (u32)(b); \
    __asm__("" : "=x"((p).full) : "0"((p).full)); \
} while (0)

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

/* The sign branch lands after the delay slot in either case. The ANDI
 * therefore masks the magnitude once and writes only the angle register. */
#define REDUCE_MAGNITUDE(angle) \
    __asm__ __volatile__(".set\tnoreorder\n\t" \
                         "bgez\t%0,1f\n\t" \
                         "andi\t%0,%0,0xfff\n" \
                         "1:\n\t" \
                         ".set\treorder" \
                         : "=r"(angle) : "0"(angle))

/* The table starts at 0x800CED64. Its rounded high half and the signed
 * displacement keep the base and the loaded word in t9. */

#define GETWORD(index, value) do { \
    register u32 bytes __asm__("$24") = (u32)(index) << 2; \
    register u32 page __asm__("$25") = 0x800D0000U; \
    KEEP(page); \
    page += bytes; \
    (value) = *(const volatile u32 *)(page - 0x129CU); \
} while (0)

/* The signed sine occupies the low halfword and the signed cosine the high halfword. */
#define READ_X(angle, sine, cosine) \
    do { \
        register u32 packed __asm__("$25"); \
        register u32 mask __asm__("$25") = (u32)(angle) & 0xFFFU; \
        register s32 word __asm__("$24"); \
        register s32 positive __asm__("$24"); \
        if ((angle) < 0) { \
            (angle) = -(angle); \
            REDUCE_MAGNITUDE(angle); \
            GETWORD(angle, packed); \
            word = (s32)(packed << 16); \
            word >>= 16; \
            (sine) = -word; \
            KEEP(sine); \
            (cosine) = (s32)packed >> 16; \
        } else { \
            GETWORD(mask, packed); \
            positive = (s32)(packed << 16); \
            (sine) = positive >> 16; \
            (cosine) = (s32)packed >> 16; \
        } \
    } while (0)

#define READ_Y(angle, sine, cosine, opposite) \
    do { \
        register u32 packed __asm__("$25"); \
        register u32 mask __asm__("$25") = (u32)(angle) & 0xFFFU; \
        register s32 word __asm__("$12"); \
        register s32 positive __asm__("$14"); \
        if ((angle) < 0) { \
            (angle) = -(angle); \
            REDUCE_MAGNITUDE(angle); \
            GETWORD(angle, packed); \
            word = (s32)(packed << 16); \
            word >>= 16; \
            (sine) = -word; \
            (opposite) = word; \
            KEEP(sine); \
            (cosine) = (s32)packed >> 16; \
        } else { \
            GETWORD(mask, packed); \
            positive = (s32)(packed << 16); \
            (sine) = positive >> 16; \
            KEEP(sine); \
            (opposite) = -(sine); \
            (cosine) = (s32)packed >> 16; \
        } \
    } while (0)

/* Store the previous coefficient before reading the Z table word. */
#define READ_Z(angle, sine, cosine, pending) \
    do { \
        register u32 packed __asm__("$25"); \
        register u32 mask __asm__("$25") = (u32)(angle) & 0xFFFU; \
        register s32 word __asm__("$24"); \
        register s32 positive __asm__("$24"); \
        if ((angle) < 0) { \
            register u32 observed __asm__("$24") = (pending).word.low; \
            KEEP(observed); \
            scaled = (s32)observed >> 12; \
            output[8] = scaled; \
            /* Keep the store before the angle negation. */ \
            __asm__ __volatile__("" : : : "memory"); \
            (angle) = -(angle); \
            REDUCE_MAGNITUDE(angle); \
            GETWORD(angle, packed); \
            word = (s32)(packed << 16); \
            word >>= 16; \
            (sine) = -word; \
            KEEP(sine); \
            (cosine) = (s32)packed >> 16; \
        } else { \
            register u32 observed __asm__("$15") = (pending).word.low; \
            KEEP(observed); \
            scaled = (s32)observed >> 12; \
            output[8] = scaled; \
            GETWORD(mask, packed); \
            positive = (s32)(packed << 16); \
            (sine) = positive >> 16; \
            (cosine) = (s32)packed >> 16; \
        } \
    } while (0)

/* These issue slots preserve the interval before reading the PS1 LO
 * register. The NOPs have no register or memory effects. */
#define WAIT_FOR_LO(product) \
    __asm__ __volatile__("nop" : : "x"((product).full))
#define WAIT_TWICE_FOR_LO(product) \
    __asm__ __volatile__("nop\n\tnop" : : "x"((product).full))

/* Keep the compiler-emitted LO transfer in its retail register. */
#define READ_LOW(dest, product) do { \
    (dest) = (product).word.low; \
    KEEP(dest); \
} while (0)
#define SCALE_Q12(low) ((s32)(low) >> 12)

void *func_800B1488(void *angles, void *matrix)
{
    register const s16 *input __asm__("$4") = angles;
    register volatile u16 *output __asm__("$5") = matrix;
    register void *result __asm__("$2");
    register s32 sx __asm__("$11");
    register s32 cx __asm__("$8");
    register s32 sy __asm__("$14");
    register s32 cy __asm__("$9");
    register s32 sz __asm__("$13");
    register s32 cz __asm__("$10");
    register s32 current __asm__("$15");
    register s32 scaled __asm__("$14");
    register u32 low __asm__("$24");
    register u32 negated __asm__("$25");
    WideProduct first, second;
    register s32 minusSy __asm__("$12");

    /* The signed angles are read as halfwords, even when buffers overlap. */
    current = input[0];
    result = matrix;
    READ_X(current, sx, cx);
    current = input[1];
    READ_Y(current, sy, cy, minusSy);
    PRODUCT(first, cy, sx);
    current = input[2];
    output[2] = sy;
    /* Leave the first product in LO across the angle load and halfword store. */
    __asm__ __volatile__("" : "=x"(first.full) : "0"(first.full) : "memory");
    low = first.word.low;
    KEEP(low);
    negated = 0U - low;
    scaled = (s32)negated >> 12;
    PRODUCT(second, cy, cx);
    output[5] = scaled;
    READ_Z(current, sz, cz, second);
    {
        register u32 work6 __asm__("$14");
        register u32 work7 __asm__("$15");
        register u32 work8 __asm__("$24");
        register u32 work9 __asm__("$25");
        WideProduct staged;

        /* Use the Z cosine for the middle pair and the Z sine for the last pair. */
        PRODUCT(staged, cz, cy);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work6 = SCALE_Q12(work7);
        output[0] = work6;
        PRODUCT(staged, sz, cy);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work6 = 0U - work7;
        KEEP(work6);
        work7 = SCALE_Q12(work6);
        PRODUCT(staged, cz, minusSy);
        output[1] = work7;
        WAIT_FOR_LO(staged);
        READ_LOW(work7, staged);
        work8 = SCALE_Q12(work7);
        PRODUCT(staged, work8, sx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work6 = SCALE_Q12(work7);
        PRODUCT(staged, sz, cx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work9 = SCALE_Q12(work7);
        work7 = work9 - work6;
        KEEP(work7);
        PRODUCT(staged, work8, cx);
        output[3] = work7;
        WAIT_FOR_LO(staged);
        READ_LOW(work6, staged);
        work7 = SCALE_Q12(work6);
        PRODUCT(staged, sz, sx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work6, staged);
        work9 = SCALE_Q12(work6);
        work6 = work9 + work7;
        KEEP(work6);
        PRODUCT(staged, sz, minusSy);
        output[6] = work6;
        WAIT_FOR_LO(staged);
        READ_LOW(work7, staged);
        work8 = SCALE_Q12(work7);
        PRODUCT(staged, work8, sx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work6 = SCALE_Q12(work7);
        PRODUCT(staged, cz, cx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work7, staged);
        work9 = SCALE_Q12(work7);
        work7 = work9 + work6;
        KEEP(work7);
        PRODUCT(staged, work8, cx);
        output[4] = work7;
        WAIT_FOR_LO(staged);
        READ_LOW(work6, staged);
        work7 = SCALE_Q12(work6);
        PRODUCT(staged, cz, sx);
        WAIT_TWICE_FOR_LO(staged);
        READ_LOW(work6, staged);
        work9 = SCALE_Q12(work6);
        work6 = work9 - work7;
        KEEP(work6);
        /* The final halfword is Q12(cz * sx) minus Q12(Q12(sz * -sy) * cx). */
        output[7] = work6;
        return result;
    }
}
#else

/* Portable form of the same low-word Q12 arithmetic. */
extern volatile u32 D_800CED64[];

#define Q12(a, b) ((s32)((u32)(a) * (u32)(b)) >> 12)
#define Q12_NEG(a, b) ((s32)(0U - (u32)(a) * (u32)(b)) >> 12)

#define READ_PAIR(angle, sine, cosine) \
    do { \
        u32 packed; \
        if ((angle) < 0) { \
            packed = D_800CED64[(0U - (u32)(angle)) & 0xFFFU]; \
            (sine) = -(s32)(s16)packed; \
        } else { \
            packed = D_800CED64[(u32)(angle) & 0xFFFU]; \
            (sine) = (s16)packed; \
        } \
        (cosine) = (s32)packed >> 16; \
    } while (0)

void *func_800B1488(void *angles, void *matrix)
{
    const volatile s16 *input = angles;
    volatile u16 *output = matrix;
    s32 sx, cx, sy, cy, sz, cz;
    s32 x, y, z;
    s32 product;

    x = input[0];
    READ_PAIR(x, sx, cx);
    y = input[1];
    READ_PAIR(y, sy, cy);
    z = input[2];

    output[2] = sy;
    output[5] = Q12_NEG(cy, sx);
    output[8] = Q12(cy, cx);

    READ_PAIR(z, sz, cz);
    output[0] = Q12(cz, cy);
    output[1] = Q12_NEG(sz, cy);
    product = Q12(cz, -sy);
    output[3] = Q12(sz, cx) - Q12(product, sx);
    output[6] = Q12(sz, sx) + Q12(product, cx);
    product = Q12(sz, -sy);
    output[4] = Q12(cz, cx) + Q12(product, sx);
    output[7] = Q12(cz, sx) - Q12(product, cx);
    return matrix;
}
#endif
