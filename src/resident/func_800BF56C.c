#include "common.h"

extern volatile u8 D_8010A3CF[];
extern u8 *volatile D_800F20B0;
extern volatile u16 D_800D4F6C[];

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define NATIVE_PITCH 1
#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#else
#define NATIVE_PITCH 0
#define REG(name)
#define KEEP(value) ((void)(value))
#endif

#define LOW(v) ((s32)(v) >> 16)

u32 func_800BF56C(u32 note, u32 fraction)
{
    register u8 *record REG("$3");
    register u32 rawNote REG("$8");
    register s32 total REG("$2");
    register s32 bucket REG("$5");
    register s32 fine REG("$7");
    register u32 carry REG("$6");
    register s32 magic REG("$4");
    register s32 step REG("$3");
    register s32 high REG("$9");
    register s32 octave REG("$4");
    register u32 pitch REG("$3");
    register s32 shift REG("$2");
    register u32 wide REG("$2");
    long long product;

    {
        register volatile u8 *state REG("$3") = D_8010A3CF;
        register u32 column REG("$2");
        register s32 bank REG("$3");

        /* The signed state bytes select a 32-byte parameter record. */
        KEEP(state);
        column = state[5];
        bank = *(s8 *)state;
#if NATIVE_PITCH
        __asm__("" : "=r"(column), "=r"(bank) : "0"(column), "1"(bank));
#endif
        column = (u32)((s32)(column << 24) >> 24);
        wide = (column + (u32)bank * 16U) << 16;
        {
            register u8 *base REG("$3") = D_800F20B0;
            register s32 offset REG("$2") = (s32)wide >> 11;
#if NATIVE_PITCH
            record = (u8 *)((u32)offset + (u32)base);
#else
            record = base + offset;
#endif
        }
    }
    {
        register u32 substep REG("$2") = ((volatile u8 *)record)[5];
        register u32 narrowed REG("$5") = (u16)fraction;
#if NATIVE_PITCH
        __asm__("" : "=r"(narrowed), "=r"(substep) : "0"(narrowed), "1"(substep));
#endif
        total = narrowed + substep;
    }
#if NATIVE_PITCH
    __asm__("" : "=r"(note) : "0"(note), "r"(total));
#endif
    rawNote = note;
    if (total < 0)
        total += 7;
    bucket = total >> 3;
    fine = bucket;
    carry = 0;
    {
        register s32 small REG("$2") = bucket < 16;
        if (!small) {
            carry = 1;
            fine = bucket - 16;
        }
    }
    /* Signed reciprocal division by 12 uses HI and a sign correction. */
    magic = 0x2AAA0000;
    magic |= 0xAAAB;
    {
        register u32 recordNote REG("$3") = ((volatile u8 *)record)[4];
        register u32 adjusted REG("$2") = rawNote + 60U;

#if NATIVE_PITCH
        __asm__("" : "=r"(adjusted) : "0"(adjusted), "r"(recordNote));
#endif
        adjusted -= recordNote;
        wide = (carry + adjusted) << 16;
    }
    step = LOW(wide);
    product = (long long)step * magic;
    {
        s32 productHigh;
        register s32 correction REG("$2") = (s32)wide >> 31;
#if NATIVE_PITCH
        __asm__("" : "=h"(productHigh) : "x"(product), "r"(correction));
#else
        productHigh = (s32)(product >> 32);
#endif
        high = productHigh;
        KEEP(high);
        octave = (high >> 1) - correction;
    }
    {
        register u32 multiple REG("$2") = (u32)octave * 12U;
        step = (s32)((u32)step - multiple);
        step = (s32)((u32)step << 16) >> 12;
        {
            register s32 column REG("$2") = (s16)fine;
            step += column;
        }
        step = (s32)((u32)step << 1);
    }
    octave = (s32)((u32)(octave - 5) << 16);
    shift = (s32)octave >> 16;
#if NATIVE_PITCH
    __asm__ __volatile__("" : "=r"(shift) : "0"(shift));
#endif
#if NATIVE_PITCH
    pitch = *(volatile u16 *)((u32)D_800D4F6C + (u32)step);
#else
    pitch = *(volatile u16 *)((volatile u8 *)D_800D4F6C + step);
#endif
    /* The PS1 masks variable shift counts to their low five bits. */
    if (shift > 0) {
#if NATIVE_PITCH
        __asm__("sllv %0, %0, %2" : "=r"(pitch) : "0"(pitch), "r"(shift));
#else
        pitch <<= (u32)shift & 31U;
#endif
    } else if (shift < 0) {
        pitch = (u16)pitch;
#if NATIVE_PITCH
        shift = -shift;
        __asm__("srav %0, %0, %2" : "=r"(pitch) : "0"(pitch), "r"(shift));
#else
        pitch = (s32)pitch >> ((0U - (u32)shift) & 31U);
#endif
    }
    return (u16)pitch;
}
