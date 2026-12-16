#include "types.h"

/* Matching-only old SDK count: PS1 masks the low five hardware bits.
 * Raw out-of-range C counts are not ISO-portable. Modern builds select
 * the defined masked form; WE3_PORTABLE_SHIFTS forces it for any build. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_SHIFT_COUNT32(n) ((u32)(n) & 31U)
#endif

extern s32 func_8005CE30(u32);
extern u8 D_800C6D60[], D_800FF748[];

/* Partial guest-memory views, not recovered complete record layouts. */
#define B(p,o) (*(u8 *)((u32)(p) + (o)))
#define H(p,o) (*(s16 *)((u32)(p) + (o)))
#define U(p,o) (*(u16 *)((u32)(p) + (o)))
#define P(p,o) (*(u8 **)((u32)(p) + (o)))
#define W(p,o) (*(u32 *)((u32)(p) + (o)))

s32 func_80043018(u8 *input, s32 angle, u32 distance)
{
    u8 *actor;
    s32 heading;
    u32 range;
    s32 requested;
    u8 *records;
    u8 *scratch;
    register s32 value __asm__("$2");
    register s32 work __asm__("$3");
    register s32 word __asm__("$4");
    u8 rawFacing;
    u32 facing;
    u8 *opponent;

    actor = input;
    word = *(u8 *)0x1F800328;
    heading = angle;
    range = distance;

    requested = heading;
    records = D_800FF748;
    scratch = (u8 *)0x1F800000;

    if (!word) goto no;
    value = *(u8 *)0x1F8002A9;
    if (!value) {
        value = B(actor, 0x3D0);
        if (value) goto no;
        work = B(actor, 0x3B9);
        value = B(D_800C6D60, word);
        work = ((u32)work / 10u) & 255;
        value -= work;
        work = *(s16 *)0x1F80031C;
        value += 2;
        value = value < work;

        if (!value) goto no;
        goto yes;
    }
    value = func_8005CE30(B(actor, 0x38D));
    work = *(u8 *)0x1F8002A9;
    value &= 255;
    if (work == value) goto yes;
    rawFacing = B(actor, 0x399);
    work = *(u8 *)(0x1F80031E + (rawFacing ^ 1u) * 2u);
    word = (u32)work / 24u;
    work = ((u32)work - (u32)word * 24u) & 255;
    value = work * 1000;
    opponent = (u8 *)((u32)value + (u32)records);

    facing = rawFacing & 255;
    value = *(u8 *)0x1F8003D0;
    value >>= WE3_SHIFT_COUNT32(facing);
    value &= 1;
    if (value) goto yes;
    work = *(u8 *)0x1F800328;
    if (work != 1) goto other;
    if (B(actor, 0x396) == 15) {
        work = (s32)(u32)*(u8 **)0x1F8002F4;
        value = H(work, 6);
        if (value < 0) value = -value;
        if (value >= 0x12F4) goto stateOne;
        value = H(work, 2);
        if (facing) {
            value = -value;
            value = value < -0x1BE2;

            if (value) goto yes;
            goto stateOne;
        }
        value = value < -0x1BE2;
        if (!value) goto stateOne;
        goto yes;
    } else {
        word = B(*(u8 **)0x1F8002F4, 0x3A8);
        value = (u32)word - (u32)heading;
        work = value & 255;
        if ((u32)work >= 129u)
            value = (s32)(((u32)heading - (u32)word) & 255) < 80;
        else value = work < 80;
        if (!value) goto no;
    }
stateOne:
    value = H(P(scratch, 0x2F4), 6);
    if (value < 0) value = -value;
    if (value >= 0x11F5) { work = 96; goto final; }
    value = U(scratch, 0x4A);
    value = (s16)value;
    if (B(actor, 0x399)) {
        value = -value;
        value = value < -0x27E2;

        work = 96;
        if (value) goto final;
        goto no;
    }
    if (value >= -0x27E2) goto no;
    work = 96;
    goto final;
other:
    if (B(actor, 0x396) == 15) {
        work = (s32)(u32)*(u8 **)0x1F8002F4;
        value = H(work, 6);
        if (value < 0) value = -value;
        if (value >= 0x12F4) goto otherRange;
        value = H(work, 2);
        if (facing) {
            value = -value;
            value = value < -0x21E2;

            if (value) goto yes;
            goto otherRange;
        }
        value = value < -0x21E2;
        if (!value) goto otherRange;
        goto yes;
    } else {
        word = B(*(u8 **)0x1F8002F4, 0x3A8);
        value = (u32)word - (u32)heading;
        work = value & 255;
        if ((u32)work >= 129u)
            value = (s32)(((u32)heading - (u32)word) & 255) < 116;
        else value = work < 116;
        if (!value) goto no;
    }
otherRange:
    value = range < 640u;
    if (!value) goto yes;
    value = W(opponent, 0x3A0);
    if ((u32)value >= 49u) {
        value = range < 384u;
        if (!value) goto yes;
    }
    value = H(P(scratch, 0x2F4), 6);
    if (value < 0) value = -value;
    if (value >= 0x11F5) { work = 112; goto final; }
    value = U(scratch, 0x4A);
    value = (s16)value;
    if (B(actor, 0x399)) value = -value;
    if (value < -0x27E2) { work = 112; goto final; }

    value = B(actor, 0x399);
    word = U(scratch, 0x4A);
    work = value * 4;
    __asm__("" : "=r"(work) : "0"(work));
    work = (u32)work + (u32)scratch;
    work = (s32)W(work, 0x314);
    word = (s16)word;
    if (value) {
        work = (s32)(0u - (u32)work);
        value = -word;
        value = value < work;

        work = 112;
        if (value) goto final;
        __asm__("" : "=r"(actor) : "0"(actor));
        goto computeWindow;
    } else {
        value = word < work;
        work = 112;
        if (value) goto final;
    }
computeWindow:
    value = H(P(scratch, 0x2F4), 2);
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    /* Matching-only CC1 scalar-union workaround for signed /-26176.
     * words.low is normally the LOW word. In this initialized product handoff
     * context this old compiler scalarizes that field to hardware HI.
     * This is not a portable high-word projection or original layout.
     * Modern builds and WE3_PORTABLE_DIVISION use ordinary division. */
    {
        s32 multiplier;
        union {
            long long full;
            struct { u32 low; s32 high; } words;
        } product;
        s32 high;
        if (B(actor, 0x399)) {
            multiplier = -1606674807;
            value = -value;
        } else {
            multiplier = -1606674807;
        }
        value = __builtin_abs(value - 0x3320);
        value *= 32;
        product.full = (long long)value * multiplier;
        __asm__("" : "=x"(product.full) : "0"(product.full));
        high = (s32)product.words.low;
        work = high + value;
        work >>= 14;
        value >>= 31;
        work = value - work + 72;
    }
#else
    if (B(actor, 0x399)) value = -value;
    value = __builtin_abs(value - 0x3320);
    work = value * 32 / -26176 + 72;
#endif
final:
    word = B(P(scratch, 0x2F4), 0x3A8);
    facing = work & 255;
    value = (u32)requested - (u32)word;
    work = value & 255;
    value = (u32)work < 129u;
    if (value) goto smallDelta;
    value = (u32)word - (u32)requested;
    value &= 255;
    value = (s32)facing < value;

    if (!value) goto yes;
    goto no;
smallDelta:
    value = (s32)facing < work;
    if (value) goto no;
yes:
    return 1;
no:
    return 0;
}
