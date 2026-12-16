#include "common.h"

extern u8 D_8010A3CA[];
extern u16 D_800D4F6C[];

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

u32 func_800BF498(void)
{
    register u8 *state __asm__("$2") = D_8010A3CA;
    u32 target;
    s32 fine;
    register u32 base __asm__("$2");
    s32 difference;
    s32 quotient;
    s32 remainder;
    u32 fraction;
    u32 pitch;
    s32 octave;

    /* Keep the input base and byte values live for the original load sequence. */
    KEEP(state);
    target = state[0];
    fine = (s8)state[15];
    base = state[14];
    KEEP(target);
    KEEP(base);
    {
        s32 signedNote = (s8)target;
        s32 adjusted = (s8)base - 60;
        difference = signedNote - adjusted;
    }

    /* Bias the negative fine byte before taking its unsigned bucket. */
    if (fine < 0)
        fine += 7;
    fraction = (u32)fine >> 3;

    /* Signed division by 12, with the sign correction rounding toward zero. */
    {
        u32 wide;
        s32 signedDelta;
        s32 scale = 0x2AAAAAAB;
        register s32 quotientHigh __asm__("$3");
        s32 correction;
        union {
            long long full;
            struct {
                s32 registerHigh;
                u32 registerLow;
            } registers;
        } product;

        wide = (u32)difference << 16;
        signedDelta = (s32)wide >> 16;
        product.full = (long long)signedDelta * scale;
        KEEP(signedDelta);
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        /* DOS CC1 maps word zero of this register pair to HI. */
        quotientHigh = product.registers.registerHigh;
#else
        quotientHigh = (s32)(product.full >> 32);
#endif
        quotientHigh >>= 1;
        correction = (s32)wide >> 31;
        quotient = quotientHigh - correction;
        remainder = signedDelta - quotient * 12;
    }

    {
        u32 scaled;
        u32 fractionWord;

        if ((u16)fraction >= 16U)
            fraction = 15;
        scaled = (u32)remainder << 16;
        scaled = (s32)scaled >> 12;
        fractionWord = (u16)fraction;
        scaled += fractionWord;
        scaled <<= 1;
        KEEP(scaled);
        {
            /* D_800D4F6C is the table origin. The signed offset can be negative. */
            register u32 page __asm__("$3") = (u32)D_800D4F6C - 0x4F6CU;

            page += scaled;
            pitch = *(u16 *)(page + 0x4F6CU);
        }
    }

    octave = (s16)(quotient - 5);
    if (octave > 0) {
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        /* The PS1 masks variable shift counts to five bits. */
        __asm__("sllv %0, %0, %2" : "=r"(pitch) : "0"(pitch), "r"(octave));
#else
        pitch <<= (u32)octave & 31U;
#endif
    } else if (octave < 0) {
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        pitch = (u16)pitch;
        octave = -octave;
        __asm__("srav %0, %0, %2" : "=r"(pitch) : "0"(pitch), "r"(octave));
#else
        pitch = (s32)(u16)pitch >> ((0U - (u32)octave) & 31U);
#endif
    }
    return (u16)pitch;
}
