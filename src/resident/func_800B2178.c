typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u32 D_800CED64[];

/* Use the original trapping signed arithmetic and HI/LO operations.
 * The two products stay in HI/LO across the intervening GTE commands. */
#define ADD_WORD(result, left, right) \
    __asm__ volatile("add %0,%1,%2" : "=r"(result) : "r"(left), "r"(right))
#define SUB_WORD(result, left, right) \
    __asm__ volatile("sub %0,%1,%2" : "=r"(result) : "r"(left), "r"(right))
#define NEG_WORD(result, value) \
    __asm__ volatile("sub %0,$0,%1" : "=r"(result) : "r"(value))
#define CPU_MULT(left, right) \
    __asm__ volatile("mult %0,%1" : : "r"(left), "r"(right) : "hi", "lo")
#define CPU_LO(result) \
    __asm__ volatile("mflo %0" : "=r"(result))

/* MTC2 writes IR0..3 (data registers 8..11). MFC2 reads an IR lane.
 * GPF multiplies IR1..3 by IR0, shifts by 12 and allows negative IR results.
 * It updates MAC1..3, IR1..3, FLAG and the RGB FIFO using the current RGBC
 * code byte. The two lead-in NOPs are part of each original GTE sequence.
 * The GTE operations have no memory operands. */
#define GTE_IN(lane, value) \
    __asm__ volatile("mtc2 %0,$" #lane : : "r"(value))
#define GTE_OUT(lane, result) \
    __asm__ volatile("mfc2 %0,$" #lane : "=r"(result))
#define GTE_GPF() __asm__ volatile("nop\n\tnop\n\tgpf 1")

/* Empty tied operands preserve the selected register or a distinct extraction
 * at a boundary where GCC otherwise copies or reuses a previous result. */
#define KEEP_REGISTER(word) __asm__("" : "=r"(word) : "0"(word))

/* The lookup takes an angle in work, returns its sign mask and loads a
 * packed cosine (high half) and sine (low half). */
#define LOOKUP_ANGLE(word, sign) do { \
    sign = work >> 31; \
    ADD_WORD(work, work, sign); \
    work ^= sign; \
    work = ((u32)work << 2) & 0x3FFC; \
    ADD_WORD(work, work, (u32)table); \
    word = *(const u32 *)work; \
} while (0)

/* Apply the angle sign to the sine using the original shifted addition. */
#define SIGN_SINE(word, sign) do { \
    aux = (u32)word << 16; \
    KEEP_REGISTER(aux); \
    word = (s32)word >> 16; \
    KEEP_REGISTER(word); \
    word = (u32)word << 16; \
    ADD_WORD(aux, aux, sign); \
    aux ^= sign; \
    aux = (u32)aux >> 16; \
    word |= aux; \
} while (0)

void *func_800B2178(void *angles, void *matrix)
{
    /* This leaf uses caller-saved registers for the lookup and four GTE
     * passes. Reused bindings have disjoint lifetimes at the transfers. */
    register u32 *out;
    register s32 work __asm__("t0");
    register s32 aux __asm__("at");
    register const u32 *table;
    register u32 xy __asm__("t4");
    register s32 xSign __asm__("t1");
    register s32 ySign __asm__("t2");
    register s32 zSign __asm__("t3");
    register u32 x __asm__("a0");
    register u32 y;
    register u32 z __asm__("a2");
    register s32 sineY;
    register s32 sineZ __asm__("v1");
    register s32 sineX __asm__("t6");
    register s32 passA1;
    register s32 passA2 __asm__("t1");
    register s32 passA3 __asm__("t2");
    register s32 passB1 __asm__("t3");
    register s32 passB2 __asm__("t4");
    register s32 passB3 __asm__("t5");
    register s32 passC1;
    register s32 passC2;
    register s32 passC3;
    register s32 passD2 __asm__("t6");
    register s32 passD3 __asm__("t7");

    __asm__ volatile("or %0,$0,%1" : "=r"(out) : "r"(matrix));
    work = *(const s16 *)((const char *)angles + 4);
    KEEP_REGISTER(work);
    table = D_800CED64;
    KEEP_REGISTER(table);
    xy = *(const u32 *)angles;
    LOOKUP_ANGLE(z, zSign);
    work = (s32)xy >> 16;
    KEEP_REGISTER(work);
    LOOKUP_ANGLE(y, ySign);
    work = (u32)xy << 16;
    work >>= 16;
    LOOKUP_ANGLE(x, xSign);
    /* The next block uses the assembler temporary as a CPU scratch register. */
    __asm__ volatile(".set noat");
    SIGN_SINE(z, zSign);
    SIGN_SINE(y, ySign);
    SIGN_SINE(x, xSign);

    /* A = cos(x) * (sin(y), sin(z), cos(z)), in GTE fixed point. */
    work = (s32)x >> 16;
    GTE_IN(8, work);
    sineY = (s16)y;
    GTE_IN(9, sineY);
    sineZ = (s16)z;
    GTE_IN(10, sineZ);
    aux = (s32)z >> 16;
    GTE_IN(11, aux);
    GTE_GPF();

    aux = (s32)y >> 16;
    CPU_MULT(aux, work);
    GTE_OUT(9, passA1);
    GTE_OUT(10, passA2);
    sineX = (s32)(x << 16);
    GTE_OUT(11, passA3);
    /* B uses the same three lanes and sin(x) as the scale. */
    sineX >>= 16;
    GTE_IN(8, sineX);
    GTE_IN(9, sineY);
    GTE_IN(10, sineZ);
    KEEP_REGISTER(z);
    aux = (s32)z >> 16;
    GTE_IN(11, aux);
    GTE_GPF();

    CPU_LO(aux);
    aux >>= 12;
    *(u16 *)((char *)out + 16) = aux;
    GTE_OUT(9, passB1);
    GTE_OUT(10, passB2);
    GTE_OUT(11, passB3);
    /* C = cos(z) * (cos(y), B1, A1). */
    KEEP_REGISTER(z);
    aux = (s32)z >> 16;
    GTE_IN(8, aux);
    KEEP_REGISTER(y);
    aux = (s32)y >> 16;
    GTE_IN(9, aux);
    CPU_MULT(aux, sineX);
    GTE_IN(10, passB1);
    GTE_IN(11, passA1);
    GTE_GPF();

    GTE_OUT(9, passC1);
    GTE_OUT(10, passC2);
    GTE_OUT(11, passC3);
    /* D reuses the same lanes and scales them by sin(z). */
    GTE_IN(8, sineZ);
    GTE_IN(9, aux);
    GTE_IN(10, passB1);
    GTE_IN(11, passA1);
    GTE_GPF();

    /* Write the matrix in the original order, packing adjacent halfwords. */
    ADD_WORD(passA2, passC2, passA2);
    out[1] = ((u32)passA2 << 16) | (u16)sineY;
    GTE_OUT(9, aux);
    passC1 = (u16)passC1;
    NEG_WORD(aux, aux);
    aux = (u32)aux << 16;
    aux |= passC1;
    out[0] = aux;
    GTE_OUT(10, passD2);
    CPU_LO(aux);
    GTE_OUT(11, passD3);
    SUB_WORD(passA3, passA3, passD2);
    aux >>= 12;
    NEG_WORD(aux, aux);
    passA3 = (u16)passA3;
    aux = (u32)aux << 16;
    aux |= passA3;
    out[2] = aux;
    __asm__ volatile(".set at");
    SUB_WORD(passB2, passB2, passC3);
    passB2 = (u16)passB2;
    ADD_WORD(passB3, passB3, passD3);
    passB2 |= (u32)passB3 << 16;
    out[3] = passB2;
    return out;
}

