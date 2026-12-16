#include "common.h"

typedef struct {
    u32 xy;
    s16 z;
} Angles;

extern volatile u32 D_800CED64[];

/* These commands operate on the GTE data registers. GPF with SF=1
 * scales the IR vector by IR0, updates MAC/IR and shifts the color FIFO. */
#define WRITE(reg, value) __asm__ volatile("mtc2 %0,$" #reg : : "r"(value) : "memory")
#define READ(value, reg) __asm__ volatile("mfc2 %0,$" #reg : "=r"(value) : : "memory")
#define GPF() __asm__ volatile("gpf 1" : : : "memory")
#define GTE_GAP() __asm__ volatile("nop" : : : "memory")

#define REG(r) __asm__(r)
/* Empty constraints hold the named accumulator or register at the point
 * observed by the alternating CPU and GTE operations. */
#define KEEP(value) __asm__ volatile("" : "=r"(value) : "0"(value))
#define SET(value, expr) do { (value) = (expr); KEEP(value); } while (0)
#define LO(value) __asm__("" : "=l"(value) : "0"(value))
/* Retail uses the trapping R3000 arithmetic opcodes even for bounded lanes. */
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define ADD(out, lhs, rhs) __asm__ volatile("add %0,%1,%2" : "=r"(out) : "r"(lhs), "r"(rhs))
#define SUB(out, lhs, rhs) __asm__ volatile("sub %0,%1,%2" : "=r"(out) : "r"(lhs), "r"(rhs))
#define NEG(out, val) __asm__ volatile("sub %0,$0,%1" : "=r"(out) : "r"(val))
#else
static u32 checked_signed_word(long long value)
{
    if (value < -2147483648LL || value > 2147483647LL)
        __builtin_trap();
    return (u32)value;
}
#define ADD(out, lhs, rhs) ((out) = checked_signed_word((long long)(s32)(lhs) + (s32)(rhs)))
#define SUB(out, lhs, rhs) ((out) = checked_signed_word((long long)(s32)(lhs) - (s32)(rhs)))
#define NEG(out, val) ((out) = checked_signed_word(-(long long)(s32)(val)))
#endif

/* Sign/magnitude table lookup. The packed sign correction uses the original
 * high-positioned low halfword so its signed ADD retains native behavior. */
#define LOOKUP(pair, sign) do { \
    sign = (s32)angle >> 31; \
    ADD(angle, angle, sign); \
    angle = angle ^ (u32)sign; \
    angle = angle << 2; \
    angle = angle & 0x3FFCU; \
    ADD(angle, angle, table); \
    pair = *(volatile u32 *)angle; \
} while (0)
#define CORRECT(pair, sign) do { \
    scratch = (u32)(pair) << 16; \
    pair = (s32)(pair) >> 16; \
    pair = (u32)(pair) << 16; \
    ADD(scratch, scratch, sign); \
    scratch = scratch ^ (u32)sign; \
    scratch = (u32)scratch >> 16; \
    pair = (pair) | scratch; \
} while (0)

void func_800B2388(const Angles *input, volatile u32 *output)
{
    volatile u32 *incoming = output;
    register u32 angle REG("$8");
    volatile u32 *out;
    register u32 table REG("$3");
    register u32 xy REG("$12");
    register s32 signZ REG("$11"), signY REG("$10"), signX REG("$9");
    register u32 pz REG("$6"), py REG("$5"), px REG("$4");
    register u32 scratch REG("$1");
    register s32 cFirst REG("$8"), sOther REG("$7"), sZ REG("$3");
    register s32 sFirst REG("$14");
    register s32 p1 REG("$8"), p2 REG("$9"), p3 REG("$10");
    register s32 q1 REG("$11"), q2 REG("$12"), q3 REG("$13");
    register u32 r1 REG("$4"), r2 REG("$5"), r3 REG("$6");
    register u32 s2 REG("$14"), s3 REG("$15");
    u32 product;
    register u32 zero REG("$0");

    SET(angle, input->z);
    __asm__("" : "=r"(incoming) : "0"(incoming), "r"(angle));
    /* R3000 register zero supplies the initialized architectural value. */
    __asm__("" : "=r"(zero));
    out = (volatile u32 *)(zero | (u32)incoming);
    SET(table, (u32)D_800CED64);
    xy = input->xy;

    LOOKUP(pz, signZ);
    SET(angle, (s32)xy >> 16);
    LOOKUP(py, signY);
    angle = xy << 16;
    angle = (s32)angle >> 16;
    LOOKUP(px, signX);

    CORRECT(pz, signZ);
    CORRECT(py, signY);
    CORRECT(px, signX);

    /* Two products share IR1-IR3 and use the first angle's two coefficients. */
    /* Preserve the CPU instructions spaced between GTE transfers. */
    __asm__ volatile(".set noreorder" : : : "memory");
    cFirst = (s32)py >> 16;
    WRITE(8, cFirst);
    sOther = px << 16;
    sOther = sOther >> 16;
    WRITE(9, sOther);
    sZ = pz << 16;
    sZ = sZ >> 16;
    WRITE(10, sZ);
    scratch = (s32)pz >> 16;
    WRITE(11, scratch);
    GTE_GAP();
    scratch = (s32)px >> 16;
    GPF();
    product = (s32)scratch * cFirst;
    LO(product);
    READ(p1, 9);
    READ(p2, 10);
    sFirst = py << 16;
    READ(p3, 11);
    SET(sFirst, sFirst >> 16);
    WRITE(8, sFirst);
    WRITE(9, sOther);
    WRITE(10, sZ);
    scratch = (s32)pz >> 16;
    WRITE(11, scratch);
    GTE_GAP();

    GPF();
    __asm__("" : : "l"(product));
    SET(scratch, product);
    scratch = (s32)scratch >> 12;
    *(volatile u16 *)((u32)out + 0x10U) = scratch;

    READ(q1, 9);
    READ(q2, 10);
    READ(q3, 11);
    scratch = (s32)pz >> 16;
    WRITE(8, scratch);
    scratch = (s32)px >> 16;
    WRITE(9, scratch);
    product = (s32)scratch * sFirst;
    LO(product);
    WRITE(10, q1);
    WRITE(11, p1);
    GTE_GAP();
    GPF();
    READ(r1, 9);
    READ(r2, 10);
    READ(r3, 11);

    WRITE(8, sZ);
    WRITE(9, scratch);
    WRITE(10, q1);
    WRITE(11, p1);
    GTE_GAP();
    GPF();

    r1 = r1 & 0xFFFF;
    NEG(sOther, sOther);
    sOther = (u32)sOther << 16;
    r1 = r1 | sOther;
    out[2] = r1;
    READ(scratch, 9);
    SUB(p2, r2, p2);
    READ(s2, 10);
    p2 = (u32)p2 << 16;
    READ(s3, 11);
    ADD(p3, p3, s2);
    p3 = (u32)p3 & 0xFFFF;
    p2 = p2 | p3;
    out[0] = p2;
    /* The second CPU product supplies the low halfword at output +0x4. */
    __asm__("" : : "l"(product));
    SET(p2, product);
    p2 = p2 >> 12;
    p2 = p2 & 0xFFFF;
    scratch = scratch << 16;
    scratch = scratch | p2;
    out[1] = scratch;

    __asm__ volatile(".set reorder" : : : "memory");
    SUB(q3, s3, q3);
    q3 = (u32)q3 & 0xFFFF;
    ADD(q2, r3, q2);
    q2 = (u32)q2 << 16;
    q2 = q2 | q3;
    out[3] = q2;
}

#undef CORRECT
#undef LOOKUP
#undef NEG
#undef SUB
#undef ADD
#undef LO
#undef SET
#undef KEEP
#undef REG
#undef GTE_GAP
#undef GPF
#undef READ
#undef WRITE
