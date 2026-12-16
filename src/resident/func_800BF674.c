#include "common.h"

extern u16 D_800D4F6C[];

/* The R3000 uses the low five count bits. Positive shifts occupy the
 * jump delay slot and land at the common narrowing return. Each shift
 * changes one GPR and leaves memory, HI and LO untouched. */
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_SHIFTS)
#define PITCH_LSHIFT(value, count) __asm__ volatile( \
    ".set\tnoreorder\n" "j .L_pitch_return\n" "sllv %0,%0,%1\n" ".set\treorder" \
    : "=r"(value) : "r"(count), "0"(value))
#define PITCH_RETURN(value) __asm__ volatile(".L_pitch_return:" : : "r"(value))
#define PITCH_RSHIFT(value, count) __asm__("srav %0,%0,%1" : "=r"(value) : "r"(count), "0"(value))
#else
#define PITCH_RETURN(value) ((void)(value))
#define PITCH_LSHIFT(value, count) ((value) <<= ((u32)(count) & 31U))
#define PITCH_RSHIFT(value, count) ((value) >>= ((u32)(count) & 31U))
#endif

u16 func_800BF674(s32 note, s32 fine, u32 baseNote, u32 baseFine)
{
    register s32 signedFine __asm__("$5") = (s16)fine;
    register s32 fineBase __asm__("$7") = (u8)baseFine;
    register s32 sum __asm__("$2") = signedFine + fineBase;
    s32 noteValue = note;
    register s32 coarseFine __asm__("$5");
    s32 tableFine;
    u32 carry;
    s32 reciprocal;
    u32 delta;
    u32 keyBits;
    s32 key;
    s32 octave;
    s32 tableOffset;
    u32 pitch;
    s32 shift;

    /* Bias negative values before shifting so division by eight truncates toward zero. */
    if (sum < 0) {
        sum += 7;
    }
    coarseFine = sum >> 3;
    tableFine = coarseFine;

    carry = 0;
    if (coarseFine >= 16) {
        carry = 1;
        tableFine = coarseFine - 16;
    }

    /* Signed semitone displacement is narrowed before dividing by twelve. */
    reciprocal = 0x2AAAAAAB;
    delta = (u8)baseNote;
    delta -= 60U;

    delta = (u32)noteValue - delta;
    keyBits = carry + delta;
    keyBits <<= 16;
    key = (s32)keyBits >> 16;
    {
        s32 sign;
        register s32 high __asm__("$9");
        /* The pinned compiler projects HI through the low field of a HI/LO-
         * resident union. Keep the initialized product in HI/LO. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
        union { long long value; struct { u32 low; s32 high; } words; } product;
        product.value = (long long)key * reciprocal;
        __asm__("" : : "x"(product.value));
        sign = (s32)keyBits >> 31;
        high = (s32)product.words.low;
        __asm__("" : : "r"(high));
#else
        sign = key >> 31;
        high = (s32)(((long long)key * reciprocal) >> 32);
#endif
        octave = (high >> 1) - sign;
    }
    {
        s32 remainder = key - octave * 12;
        u32 packedIndex;
        tableOffset = (s32)((u32)remainder << 16) >> 12;
        packedIndex = (u32)tableFine << 16;
        tableOffset += (s32)packedIndex >> 16;
    }
    pitch = *(u16 *)((u32)D_800D4F6C + (u32)tableOffset * 2U);

    {
        register u32 shiftBits __asm__("$4") = (u32)(octave - 5) << 16;
        shift = (s32)shiftBits >> 16;
    }
    if (shift > 0) {
        PITCH_LSHIFT(pitch, shift);
    }
    if (shift < 0) {
        pitch = (u16)pitch;
        PITCH_RSHIFT(pitch, 0U - (u32)shift);
    }
    PITCH_RETURN(pitch);
    return (u16)pitch;
}
