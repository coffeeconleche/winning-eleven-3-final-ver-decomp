#include "common.h"
extern s32 func_8009D444(u8 *);
extern void func_80068FC0(u8 *, u32, u32);
extern u8 D_8010C1D8[];
extern u32 D_8010C328[];

/* Partial aligned guest-record views; complete historical layouts are unknown.
 * The table nibble may be zero: the matching compiler's ordinary signed DIV
 * emits the retail BREAK7 fault. C arithmetic covers the native nonfaulting
 * domain; a future guest backend must explicitly adapt the integer exception.
 * Pointer-object qualifiers model measured old-GCC declaration backing before
 * GPR rebind, with no runtime local-data accesses or padding objects. Empty
 * captures/identities use initialized values consumed by later ordinary C.
 *
 * Matching-only old-GCC full-product view, following accepted8002ECB0. In this
 * exact source/compiler context the first scalar projection emits MFHI rather
 * than ordinary little-endian field order. The entire signed64 product is
 * initialized; no product constraint or scalar-field spill is retained. This
 * context-sensitive allocation is not a portable C field-layout claim.
 * New compilers and forced WE3_PORTABLE_DIV3 select the ordinary /3 reference.
 * Reverify the actual MULT/SRA/MFHI/SUB/SH and HI/LO lifetimes after changes.
 */
typedef union {
    long long full;
    struct { s32 high; } words;
} ThirdMatchingProduct;

void func_8009E664(u8 *input) {
    register u8 * volatile record __asm__("$16") = input;
    register u8 * volatile state __asm__("$18");
    register u8 * volatile scratch __asm__("$17");
    s16 direction;
    u8 *associated;
    s32 magnitude;
    s32 value;

    s32 frameWord;
    s32 quotient;
    register s32 removed __asm__("$4");
    u32 group;
    u32 heading, sideHeading, delta;
    s32 modeRemainder;
    u32 gate;
    s32 phase;

    gate = func_8009D444(record);
    state = D_8010C1D8;
    scratch = (u8 *)0x1F800000;
    if ((u8)gate == 0) {
        direction = -1;
        if (record[0x399] == 0) direction = 1;
        {
            u32 level;
            s32 dividend;
            level = ({
                u32 player = record[0x392];
                u32 groupByte = record[0x398];
                u32 playerPart = player * 12U;
                u32 groupPart = groupByte * 264U;
                u32 lookupOffset;
                lookupOffset = playerPart + groupPart;
                *(u32 *)((u32)D_8010C328 + lookupOffset);
            });
            dividend = *(s32 *)(scratch + 0x290);
            level &= 15;
            modeRemainder = dividend % (s32)(level * 11);
        }
        if ((u8)(record[0x38D] % 22U) != modeRemainder) {
            {
                s32 target;
                s32 firstCoordinate;
                record[0x39C] = 0;
                associated = *(u8 **)(scratch + 0x2F4);
                magnitude = *(s16 *)(associated + 2);
                firstCoordinate = magnitude;
                __asm__("" :  : "r"(firstCoordinate));
                if (magnitude < 0) magnitude = -magnitude;
                if (magnitude < 0x20E2) {
                    magnitude = firstCoordinate + direction * 0xA00;
                    *(u16 *)(scratch + 0xF8) = magnitude;
                    if (record[0x38D] == D_8010C1D8[4]) {
                        target = (*(s16 *)(associated + 6) + *(s16 *)(record + 6) * 2) / 3;
                    } else {
                        target = (*(s16 *)(associated + 6) + *(s16 *)(record + 6) * 5) / 6;
                    }
                } else {
                    *(u16 *)(scratch + 0xF8) = direction * 0x28E2;
                    target = (*(s16 *)(record + 6) * 2) / 3;
                }
                *(u16 *)0x1F8000FC = target;
            }
            __asm__ __volatile__("" : : "r"(scratch));
            frameWord = *(s32 *)(scratch + 0x290);
            quotient = frameWord / 300;
            group = record[0x398];
            __asm__ __volatile__("" : : "r"(quotient), "r"(group));
            removed = quotient * 300;
            {
                u32 laterLevel = D_8010C328[(record[0x392] * 12U + group * 264U) >> 2];
                __asm__("" :  : "r"(frameWord), "r"(laterLevel));
                phase = frameWord - removed;
                laterLevel &= 15;
                if ((s32)(laterLevel * 2 + 30) < phase) {
                    s32 hardLimit;
                    if (record[0x399] == 0) {
                        hardLimit = *(s32 *)(scratch + 0x318);
                        if (hardLimit < *(s16 *)(scratch + 0xF8)) goto store_hard;
                    }
                    __asm__("" : "=r"(record) : "0"(record));
                    if (record[0x399] == 1) {
                        hardLimit = *(s32 *)(scratch + 0x314);
                        if (*(s16 *)(scratch + 0xF8) < hardLimit) goto store_hard;
                    }
                    goto clamps_done;
                store_hard:
                    *(u16 *)(scratch + 0xF8) = hardLimit;
                    goto clamps_done;
                } else {
                    s32 softLimit;
                    register u32 margin __asm__("$3");
                    u8 *marginAddress;
                    if (record[0x399] == 0) {
                        marginAddress = scratch + group;
                        margin = (u32)marginAddress[0x2FF] * 128 + 640;
                        softLimit = (s32)(*(u32 *)(scratch + 0x318) + margin);
                        if (softLimit < *(s16 *)(scratch + 0xF8)) goto store_soft;
                    }
                    __asm__("" : "=r"(record) : "0"(record));
                    if (record[0x399] == 1) {
                        u32 marginIndex = record[0x398];
                        u32 rawLimit = *(u32 *)(scratch + 0x314);
                        marginAddress = scratch + marginIndex;
                        margin = (u32)marginAddress[0x2FF] * 128 + 640;
                        softLimit = (s32)(rawLimit - margin);
                        if (*(s16 *)(scratch + 0xF8) < softLimit) goto store_soft;
                    }
                    goto clamps_done;
                store_soft:
                    *(u16 *)(scratch + 0xF8) = softLimit;
                }
            }
        clamps_done:
            if (record[0x38D] != state[4]) *(u16 *)(scratch + 0xFC) = *(u16 *)(record + 6);
            func_80068FC0(record, *(s16 *)(scratch + 0xF8), *(s16 *)(scratch + 0xFC));
            return;
        }
        {
            s32 secondCoordinate;
            associated = *(u8 **)(scratch + 0x2F4);
            magnitude = *(s16 *)(associated + 2);
            secondCoordinate = magnitude;
            __asm__("" :  : "r"(secondCoordinate));
            if (magnitude < 0) magnitude = -magnitude;
            if (magnitude < 0x20E2) {
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DIV3)
                s32 factor = 0x55555556;
#endif
                magnitude = secondCoordinate + direction * 0xA00;
                *(u16 *)(scratch + 0xF8) = magnitude;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DIV3)
                {
                    s32 actorZ = *(s16 *)(record + 6);
                    s32 associatedZ = *(s16 *)(associated + 6);
                    s32 numerator;
                    ThirdMatchingProduct product;
                    actorZ *= 2;
                    numerator = associatedZ + actorZ;
                    product.full = (long long)numerator * factor;
                    numerator >>= 31;
                    magnitude = product.words.high - numerator;
                    *(u16 *)(scratch + 0xFC) = magnitude;
                }
#else
                *(u16 *)(scratch + 0xFC) = (*(s16 *)(associated + 6) + *(s16 *)(record + 6) * 2) / 3;
#endif
            } else {
                *(u16 *)(scratch + 0xF8) = direction * 0x28E2;
                *(u16 *)(scratch + 0xFC) = 0;
            }
            func_80068FC0(record, *(s16 *)(scratch + 0xF8), *(s16 *)(scratch + 0xFC));
            heading = record[0x3AA];
            sideHeading = record[0x399] * 128U;
            delta = (u8)(heading - sideHeading);
            if (delta >= 0x81U) {
                magnitude = (sideHeading - heading) & 255;
                if (magnitude < 16) goto close_heading;
            } else if ((s32)delta < 16) {
            close_heading:
                value = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 2);
                if (value < 0) value = -value;
                if (value >= 0x1991) {
                    value = *(s16 *)(record + 2);
                    if (value < 0) value = -value;
                    if (value < 0x23E2) {
                        u32 wordIndex = record[0x398];
                        u32 command = *(u16 *)(record + 0x3D4);
                        command |= *(u16 *)(scratch + 0x22 + wordIndex * 2);
                        *(u16 *)(record + 0x3D4) = command;
                    }
                }
            }
            record[0x39C] = 1;
            if (record[0x38D] != state[4]) {
                record[0x3E2] = 0;
                record[0x3E3] = 0;
            }
        }
    }
}
