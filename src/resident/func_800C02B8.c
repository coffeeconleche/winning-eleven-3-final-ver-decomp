#include "common.h"
extern u8 *D_8010C2A8[];
extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern u8 D_800E78E0[], D_800E78E2[], D_800E78E4[];
extern u8 D_800E78E8[], D_800E78EA[], D_800E78EC[], D_800E78EE[], D_800E78F0[];
extern u8 D_800E81E0[], D_8010A418[], D_8010A41A[];
extern u8 *D_800F20AC, *D_800F1098, *D_800F20B0;
extern s16 D_800F0F70;
extern s32 func_800C0AB8(s32, s32);
/* Three input words; the compatibility a3 passed by callers is not read.
 * Return the signed low16 packed tag. The helper consumes only a0 and a1.
 *
 * The matching branch requires the pinned PsyQ CPP context below. Missing
 * __GNUC_MINOR__ identifies that CPP setup, not CC1: build metadata separately
 * pins GCC 2.8.1 and its hash. Modern compiler contexts use ordinary arithmetic.
 */

#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && \
    !defined(__GNUC_MINOR__) && !defined(WE3_PORTABLE_VOLUME) && \
    !defined(WE3_PORTABLE_LOW_PRODUCTS)
#define C02_MATCHING_ARITHMETIC 1
#else
#define C02_MATCHING_ARITHMETIC 0
#endif

#define H(p, o) (*(u16 *)((u8 *)(p)+(o)))
#define S(p, o) (*(s16 *)((u8 *)(p)+(o)))
#if C02_MATCHING_ARITHMETIC
/* GCC 2.8.1's HI/LO (MD)-pair-resident DI word0 is HI, and word1 is LO.
 * These views rely on this complete function's verified allocation; they are
 * not general DI word-access helpers for GPR pairs or spilled memory objects.
 * Each full product is initialized before its word is consumed; final native
 * bytes prove the actual HI/LO provenance. This is not PS1 memory word order.
 *
 * Correct ordinary references are (u32)full for LO and (u32)((u64)full >> 32)
 * for HI. The fallback uses unsigned low products and ordinary division.
 * Signed32 x signed32 fits s64; its low32 equals the wrapping unsigned product.
 */
#define C02_LOW_PRODUCT(a, b) \
    ({ \
        long long c02FullProduct = (long long) (s32) (a) * (s32) (b); \
        union { \
            long long full; \
            struct { \
                u32 high; \
                u32 low; \
            } words; \
        } c02View; \
        u32 c02Low; \
        c02View.full = c02FullProduct; \
        c02Low = c02View.words.low; \
        c02Low; \
    })
#else
#define C02_LOW_PRODUCT(a, b) ((u32)(a)*(u32)(b))
#endif
#if C02_MATCHING_ARITHMETIC
#define C02_UNSIGNED_QUOTIENT(value, divisor, multiplier, postShift, hreg) \
    ({ \
        u32 c02Numerator = (value); \
        unsigned long long c02Full = (unsigned long long) c02Numerator * (u32) (multiplier); \
        union { \
            unsigned long long full; \
            struct { \
                u32 high; \
                u32 low; \
            } words; \
        } c02View; \
        register u32 c02High __asm__(hreg); \
        __asm__("" : : "x"(c02Full)); \
        c02View.full = c02Full; \
        c02High = c02View.words.high; \
        c02Numerator = (c02Numerator - c02High) >> 1; \
        c02High += c02Numerator; \
        c02High >> (postShift); \
    })
#else
#define C02_UNSIGNED_QUOTIENT(value, divisor, multiplier, postShift, hreg) ((u32)(value)/(divisor))
#endif
#if C02_MATCHING_ARITHMETIC
#define C02_SIGNED_QUOTIENT(value, divisor, multiplier, postShift, nreg, hreg, preg) \
    ({ \
        register s32 c02Numerator __asm__(nreg) = (s32) (value); \
        long long c02Full = (long long) c02Numerator * (s32) (multiplier); \
        union { \
            long long full; \
            struct { \
                s32 high; \
                u32 low; \
            } words; \
        } c02View; \
        register u32 c02High __asm__(hreg); \
        register s32 c02Partial __asm__(preg); \
        __asm__("" : : "x"(c02Full)); \
        c02View.full = c02Full; \
        c02High = (u32) c02View.words.high; \
        __asm__("" : : "r"(c02High)); \
        c02Partial = (s32) (c02High + (u32) c02Numerator) >> (postShift); \
        c02Partial - (c02Numerator >> 31); \
    })
#define C02_SIGNED_QUOTIENT_WITH_SIGN(value, divisor, multiplier, postShift, signValue, nreg, hreg) \
    ({ \
        register s32 c02Numerator __asm__(nreg) = (s32) (value); \
        long long c02Full = (long long) c02Numerator * (s32) (multiplier); \
        union { \
            long long full; \
            struct { \
                s32 high; \
                u32 low; \
            } words; \
        } c02View; \
        register u32 c02High __asm__(hreg); \
        __asm__("" : : "x"(c02Full)); \
        c02View.full = c02Full; \
        c02High = (u32) c02View.words.high; \
        __asm__("" : : "r"(c02High)); \
        ((s32) (c02High + (u32) c02Numerator) >> (postShift)) - (signValue); \
    })
#else
#define C02_SIGNED_QUOTIENT(value, divisor, multiplier, postShift, nreg, hreg, preg) ((s32)(value)/(divisor))
#define C02_SIGNED_QUOTIENT_WITH_SIGN(value, divisor, multiplier, postShift, signValue, nreg, hreg) ((s32)(value)/(divisor))
#endif
s32 func_800C02B8(s32 packed, u32 leftWord, u32 rightWord)
{
    /* Actual 4-byte cursor object: its qualified register declaration has
     * natural declaration backing/alignment in the pinned compiler. */
    register u8 * volatile record __asm__("$17");
    u8 *leftOutput;
    s32 savedPacked;
    register u32 initialLeft __asm__("$2");
    s32 rawPacked = packed;
    u32 tableOffset;
    register u32 row __asm__("$2");
    register u8 *bank __asm__("$3");
    register s32 channel __asm__("$18");
    s32 offset;
    u32 left;
    u32 initialRight;
    register u32 level __asm__("$5");
    u16 right;
    s32 lane;
    register s32 first __asm__("$4");
    register s32 scaled __asm__("$3");
    u8 *sample;
    u8 pan;
    u32 nextChannel;
#if C02_MATCHING_ARITHMETIC
    s32 squareMultiplier;
#endif
    tableOffset = (rawPacked & 255) * 4U;
    __asm__("" : "=r"(rawPacked) : "0"(rawPacked), "r"(tableOffset));
    row = ((rawPacked & 0xFF00) >> 8) * 11U;
    bank = *(u8 **) ((u8 *) D_8010C2A8 + tableOffset);
    __asm__("" :  : "r"(row));
    record = bank + row * 16U;
    H(record, 0x58) = leftWord;
    initialLeft = *(volatile u16 *) (record + 0x58);

    savedPacked = rawPacked;
    H(record, 0x5A) = rightWord;
    if (initialLeft >= 127U) H(record, 0x58) = 127;
    if (H(record, 0x5A) >= 127U) H(record, 0x5A) = 127;
    channel = 0;
    if (D_800FB578 > 0) {
        do {
            u32 bit;
            {
                u32 counterBits = (u32) channel << 16;

                lane = (s32) counterBits >> 16;
            }

            bit = 1;

#if C02_MATCHING_ARITHMETIC && defined(__mips__)
            /* PS1 SLLV; the portable branch masks the count explicitly. */
            if (!(D_800D4F0C & (bit << lane))) {
#else
            if (!(D_800D4F0C & (bit << ((u32) lane & 31U)))) {
#endif
                {
                    s32 halfOffset = lane * 27;

                    offset = halfOffset * 2;
                }

                if (S(D_800E78E8, offset) == (s16) savedPacked &&
                    S(D_800E78F0, offset) == *(s8 *) (record + 0x26)) {
                    func_800C0AB8(S(D_800E78F0, offset), S(D_800E78EA, offset));
                    {
                        s32 pitchIndex = S(D_800E78E4, offset);
                        s32 channelLevel = S(D_800E78E0, offset);
                        s32 bankLevel = S(record, 0x60 + pitchIndex * 2);

                        first = C02_SIGNED_QUOTIENT(C02_LOW_PRODUCT(channelLevel, bankLevel), 127, 0x81020409U, 6, "$3", "$7", "$4");
                    }

                    {
                        u8 *masterBase = D_800F20AC;
                        u32 factor = (u32) first * 16383U;
                        scaled = (s32) C02_LOW_PRODUCT(masterBase[0x18], factor);
                    }
                    {
                        s32 instrumentIndex;
                        u8 *instrumentBase;
                        u8 *instrumentAddress;
#if C02_MATCHING_ARITHMETIC
                        s32 q2Multiplier = (s32) 0x82061029U;
                        long long q2FullProduct;
                        union {
                            long long full;
                            struct {
                                s32 high;
                                u32 low;
                            } words;
                        } q2View;
                        register u32 q2High __asm__("$7");
                        register s32 q2Partial __asm__("$5");
#endif
                        u32 instrumentVolume;
                        u32 rawLevel;
                        s32 sampleIndex;
#if C02_MATCHING_ARITHMETIC
                        long long rawFullProduct;
                        union {
                            long long full;
                            struct {
                                u32 high;
                                u32 low;
                            } words;
                        } rawView;
#endif
                        u32 levelProduct;
                        s32 quotient;
#if C02_MATCHING_ARITHMETIC
                        q2FullProduct = (long long) scaled * q2Multiplier;
#endif
                        instrumentIndex = S(D_800E78EC, offset) * 16;
                        instrumentBase = D_800F1098;
                        instrumentAddress = (u8 *) ((u32) instrumentIndex + (u32) instrumentBase);
                        __asm__("" : : "r"(instrumentAddress));
#if C02_MATCHING_ARITHMETIC
                        instrumentVolume = instrumentAddress[1];

                        q2View.full = q2FullProduct;
                        q2High = (u32) q2View.words.high;
                        __asm__("" : : "r"(q2High));
                        q2Partial = (s32) (q2High + (u32) scaled) >> 13;

                        scaled >>= 31;
                        first = q2Partial - scaled;
#else
                        quotient = scaled / 16129;
                        instrumentVolume = instrumentAddress[1];
                        first = quotient;
#endif
#if C02_MATCHING_ARITHMETIC
                        rawFullProduct = (long long) first * (s32) instrumentVolume;
#else
                        rawLevel = (u32) first * instrumentVolume;
#endif
                        /* The pending low product is read after this real
                         * sample address is complete, before its next multiply. */
                        sampleIndex = S(D_800E78EA, offset) * 16 + S(D_800E78EE, offset);
                        sample = (u8 *) ((u32) (sampleIndex * 32) + (u32) D_800F20B0);
#if C02_MATCHING_ARITHMETIC
                        rawView.full = rawFullProduct;
                        rawLevel = rawView.words.low;
                        __asm__("" : : "r"(rawLevel));
#endif
                        levelProduct = C02_LOW_PRODUCT(rawLevel, sample[2]);
                        level = C02_UNSIGNED_QUOTIENT(levelProduct, 16129U, 0x040C2051U, 13, "$3");
                    }
                    {
                        u32 leftProduct = C02_LOW_PRODUCT(level, H(record, 0x58));
                        u32 rightProduct;
                        __asm__("" : "=r"(leftProduct), "=r"(level) : "0"(leftProduct), "1"(level));
                        rightProduct = C02_LOW_PRODUCT(level, H(record, 0x5A));
                        __asm__("" :  : "r"(leftProduct));
                        left = C02_UNSIGNED_QUOTIENT(leftProduct, 127U, 0x02040811U, 6, "$4");
                        initialRight = C02_UNSIGNED_QUOTIENT(rightProduct, 127U, 0x02040811U, 6, "$5");
                    }
                    pan = sample[3];
                    if (pan < 64U) {
                        u32 product = C02_LOW_PRODUCT(initialRight, pan);
                        initialRight = C02_UNSIGNED_QUOTIENT(product, 63U, 0x04104105U, 5, "$3");
                    } else {
                        u32 product = C02_LOW_PRODUCT(left, ((u32) 127 - pan));
                        left = C02_UNSIGNED_QUOTIENT(product, 63U, 0x04104105U, 5, "$3");
                    }
                    /* First pan uses full u32 products. Only later native
                     * consumers discard the high16 bits. */
                    right = initialRight;
                    {
                        u16 halfLeft = left;
                        register s32 stagePan __asm__("$3");
                        stagePan = D_800F1098[(*(s16 *) (0x800E78ECU + (u32) ((s16) channel * 54))) * 16 + 4];

                        /* Only this arm has pan 0..63 and product 0..4128705.
                         * The else arm retains the full byte and may be negative. */
                        if (stagePan < 64U) {
                            s32 product = (s32) C02_LOW_PRODUCT((u16) right, stagePan);
                            right = C02_SIGNED_QUOTIENT_WITH_SIGN(product, 63, 0x82082083U, 5, ((s32) ((u16) right * stagePan) >> 31), "$2", "$8");
                        } else {
                            s32 product = (s32) C02_LOW_PRODUCT((u16) halfLeft, (127 - stagePan));
                            halfLeft = C02_SIGNED_QUOTIENT(product, 63, 0x82082083U, 5, "$2", "$8", "$3");
                        }
                        stagePan = D_800E78E2[(s16) channel * 54];

                        if (stagePan < 64U) {
                            s32 product = (s32) C02_LOW_PRODUCT((u16) right, stagePan);
                            right = C02_SIGNED_QUOTIENT_WITH_SIGN(product, 63, 0x82082083U, 5, ((s32) ((u16) right * stagePan) >> 31), "$2", "$8");
                        } else {
                            s32 product = (s32) C02_LOW_PRODUCT((u16) halfLeft, (127 - stagePan));
                            halfLeft = C02_SIGNED_QUOTIENT(product, 63, 0x82082083U, 5, "$2", "$8", "$3");
                        }
                        if (D_800F0F70 == 1) {
                            if ((u16) halfLeft < (u16) right) halfLeft = right;
                            else right = halfLeft;
                        }
#if C02_MATCHING_ARITHMETIC
                        /* One initialized factor, consumed by both squares'
                         * final quotients; the earlier definition is loop-invariant. */
                        squareMultiplier = (s32) 0x80020009U;
#endif
                        {
                            register u32 leftSquare __asm__("$2") = C02_LOW_PRODUCT((u16) halfLeft, (u16) halfLeft);
                            u32 rightSample = (u16) right;
                            register u32 rightSquare __asm__("$3");
                            register s32 leftResult __asm__("$4");
                            s32 rightResult;
#if C02_MATCHING_ARITHMETIC
                            long long leftFullProduct;
                            long long rightFullProduct;
                            union {
                                long long full;
                                struct {
                                    s32 high;
                                    u32 low;
                                } words;
                            } leftView, rightView;
                            register s32 leftHigh __asm__("$9");
                            register s32 rightHigh __asm__("$7");
                            register s32 rightFinal __asm__("$2");
#endif
                            register s32 outputChannel __asm__("$6");
                            register u32 outputOffset __asm__("$5");
                            u8 *leftAddress;
                            u8 *rightBase;
                            u8 *rightAddress;
                            __asm__("" :  : "r"(leftSquare));
                            rightSquare = C02_LOW_PRODUCT(rightSample, rightSample);
                            __asm__("" :  : "r"(leftSquare));
#if C02_MATCHING_ARITHMETIC
                            /* Consume left HI before starting the right full
                             * product. The right product remains pending to its store. */
                            leftFullProduct = (long long) (s32) leftSquare * squareMultiplier;
                            __asm__("" : : "x"(leftFullProduct));
                            leftView.full = leftFullProduct;
                            leftHigh = leftView.words.high;
#else
                            leftResult = (s32) leftSquare / 16383;
#endif
#if C02_MATCHING_ARITHMETIC
                            rightFullProduct = (long long) (s32) rightSquare * squareMultiplier;
                            __asm__("" : : "x"(rightFullProduct));
#else
                            rightResult = (s32) rightSquare / 16383;
#endif
                            outputChannel = (s16) channel;
                            outputOffset = (u32) outputChannel * 16U;
                            rightBase = D_8010A41A;
#if C02_MATCHING_ARITHMETIC
                            __asm__("" : "=r"(leftHigh), "=r"(rightBase) : "0"(leftHigh), "1"(rightBase));
                            leftResult = ((s32) ((u32) leftHigh + leftSquare) >> 13) - ((s32) leftSquare >> 31);
#endif
                            leftOutput = D_8010A418;
                            leftAddress = leftOutput + outputOffset;
                            rightAddress = (u8 *) (outputOffset + (u32) rightBase);

                            H(leftAddress, 0) = leftResult;
#if C02_MATCHING_ARITHMETIC
                            rightView.full = rightFullProduct;
                            rightHigh = rightView.words.high;
                            __asm__("" : : "r"(rightHigh));
                            rightFinal = (s32) ((u32) rightHigh + rightSquare) >> 13;

                            rightSquare = (u32) ((s32) rightSquare >> 31);
                            rightFinal -= (s32) rightSquare;

                            H(rightAddress, 0) = rightFinal;
#else
                            H(rightAddress, 0) = rightResult;
#endif
                            __asm__("" :  : "r"(leftOutput), "r"(outputChannel));
                        }
                    }
                    D_800E81E0[(s16) channel] |= 3;
                }
            }
            {
                nextChannel = (u32) channel + 1U;
                channel = nextChannel;
                __asm__("" : "=r"(nextChannel) : "0"(nextChannel));
            }
        } while ((s16) nextChannel < D_800FB578);
    }
    {
        s32 result = (s16) savedPacked;
        __asm__("" : : "r"(result));
        return result;
    }
}
