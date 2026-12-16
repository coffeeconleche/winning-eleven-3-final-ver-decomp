#include "common.h"

extern u8 D_800FF748[];
extern s32 func_8001E6B8(s32);
extern void func_800AB620(s32);
extern void func_8005A1F0(u32,u32);
extern u32 func_80087BF8(void);

#define B(o) (*(u8 *)(scratch+(o)))
#define G(o) (*(u8 *)(global+(o)))
#define SIDE(o) (*(u8 *)(((u32)scratch|(u32)side)+(o)))
#define NOTICE() func_8005A1F0(SIDE(0x2DD),0xFD6)

/* Partial 32-bit guest views, not historical object layouts. side is proved
 * 0/1, so its OR address equals base+index. Full byte*36 addresses require
 * valid guest backing memory. RNG returns signed negative remainders too.
 * The sole empty output is initialized and consumed; no readiness/edge barriers.
 * No consumed result on 57EC4->84928->847DC: the latter calls AB620 before
 * reading v0. This is a caller-side void view, not a historical type claim. */
void func_80057EC4(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *global = D_800FF748;
    u8 side;
    s32 difference, event;
    u32 flags, category;
    s32 status;

    if (B(0x2E1) == 4) return;
    func_800AB620(16);
    {
        u32 initialPhase = B(0x2E2);
        if (initialPhase == 1 || initialPhase == 4)
            side = B(0x2D1)+B(0x2DB) < B(0x2D2)+B(0x2DC);
        else side = 0;
    }
    if (B(0x2CE) == 1)
        difference = SIDE(0x2DB)-*(u8 *)((u32)scratch+(u32)(side^1)+0x2DBU);
    else difference = SIDE(0x2D1)-*(u8 *)((u32)scratch+(u32)(side^1)+0x2D1U);
    {
        s32 introductoryEvent;
        if (B(0x2D1)+B(0x2DB) == B(0x2D2)+B(0x2DC))
            introductoryEvent = func_8001E6B8(5)+0xF28;
        else introductoryEvent = func_8001E6B8(6)+0xF27;
        func_800AB620(introductoryEvent);
    }
    if ((u8)func_80087BF8() != 0 || B(0x2CE) == 1) {
        if (difference < 0) {
            NOTICE();
            event = func_8001E6B8(3)+0xF37;
        } else {
            event = 0xF32;
            if (difference == 0) {
                s32 sample = func_8001E6B8(2);
                __asm__("" : "=r"(sample) : "0"(sample));
                event = sample+0xF3C;
            }
        }
        goto emit;
    }
    if (B(0x2D1)+B(0x2DB) == B(0x2D2)+B(0x2DC)) {
        event = func_8001E6B8(2)+0xF3C;
        goto emit;
    }
    if (difference <= 0) goto nonpositive;
    if (difference < 3) goto positiveSmall;
    {
    u32 phase = B(0x2E1);
    if (phase != 2) goto positiveLargeDefault;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) {
        if ((flags&15) != 0 || G(0xABA8) != 3 || ({
            u32 largeRecordOffset = G(0xABA0)*36;
            *(global+largeRecordOffset+0x8F26U);
        }) >= 3) goto positiveLargeDefault;
        func_800AB620(0xF46);
        NOTICE();
        event = 0xF47;
        goto emit;
    }
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == phase)) goto positiveLargeDefault;
    category = G(0x8F22)>>4;
    if (category == 3) {
        if ((flags&15) != 0) goto positiveLargeDefault;
        NOTICE();
        event = 0xF63;
        goto emit;
    }
    status = G(0xABA9);
    if (status == phase) goto positiveLargeEqual;
    if (status < 3) {
        event = 0xF4F;
        if (status == 1) goto emit;
        goto positiveLargeDefault;
    }
    if (status == 3) goto positiveLargeThree;
    goto positiveLargeDefault;
positiveLargeEqual:
    NOTICE();
    event = 0xF54;
    goto emit;
positiveLargeThree:
    NOTICE();
    event = 0xF5C;
    goto emit;
positiveLargeDefault:
    event = func_8001E6B8(4)+0xF2D;
    goto emit;
    }

positiveSmall:
    /* A byte-minus-byte lies in [-255,255]; this view preserves every value. */
    if ((s16)difference != 1) goto positiveTwo;
    {
    u32 phase = B(0x2E1);
    if (phase != 2) goto positiveOneDefault;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) {
        if ((flags&15) != 0 || G(0xABA8) != 3) goto positiveOneDefault;
        func_800AB620(0xF49);
        NOTICE();
        event = 0xF4A;
        goto emit;
    }
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == phase)) goto positiveOneDefault;
    category = G(0x8F22)>>4;
    if (category == 3) {
        if ((flags&15) != 0) goto positiveOneDefault;
        NOTICE();
        event = 0xF64;
        goto emit;
    }
    status = G(0xABA9);
    if (status == phase) goto positiveOneEqual;
    if (status < 3) {
        event = 0xF4F;
        if (status == 1) goto emit;
        goto positiveOneDefault;
    }
    if (status == 3) goto positiveOneThree;
    goto positiveOneDefault;
positiveOneEqual:
    NOTICE();
    event = 0xF55;
    goto emit;
positiveOneThree:
    NOTICE();
    event = 0xF5D;
    goto emit;
positiveOneDefault:
    event = func_8001E6B8(3)+0xF31;
    goto emit;
    }

positiveTwo:
    {
    u8 flags;
    u8 phase = B(0x2E1);
    if (phase != 2) goto positiveTwoOther;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) {
        if ((flags&15) != 0 || G(0xABA8) != 3) return;
        NOTICE();
        event = 0xF48;
        goto emit;
    }
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == phase)) return;
    category = G(0x8F22)>>4;
    if (category == 3) {
        NOTICE();
        if ((G(0x8F1F)&15) != 0) return;
        if (func_8001E6B8(2) != 0) event = 0xF62;
        else event = 0xF65;
        goto emit;
    }
    status = G(0xABA9);
    if (status == phase) goto positiveTwoEqual;
    if (status < 3) {
        if (status == 1) goto positiveTwoOne;
        return;
    }
    if (status == 3) goto positiveTwoThree;
    return;
positiveTwoOne:
    if ((flags&15) == 0) {
        NOTICE();
        event = func_8001E6B8(2)+0xF4E;
    } else event = 0xF4F;
    goto emit;
positiveTwoEqual:
    NOTICE();
    if (func_8001E6B8(2) != 0) event = 0xF53;
    else event = 0xF56;
    goto emit;
positiveTwoThree:
    NOTICE();
    if (func_8001E6B8(2) != 0) event = 0xF5B;
    else event = 0xF5E;
    goto emit;
positiveTwoOther:
    if (phase != 0) goto positiveTwoOrdinary;
    if (func_8001E6B8(2) == 0) goto positiveTwoOrdinary;
    NOTICE();
    event = func_8001E6B8(2)+0xF3E;
    goto emit;
positiveTwoOrdinary:
    event = 0xF69;
    goto emit;
    }

nonpositive:
    {
    u8 flags;
    if (difference >= -2) goto nearNegative;
    difference = B(0x2E1);
    if (difference != 2) goto negativeLargeDefault;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) goto negativeLargeDefault;
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == difference)) goto negativeLargeDefault;
    NOTICE();
    {
        u32 rawCategory = G(0x8F22);
        event = 3;
        category = rawCategory>>4;
    }
    if (category == event) { event = 0xF68; goto emit; }
    status = G(0xABA9);
    switch (status) {
    case 1: event = 0xF52; goto emit;
    case 2: event = 0xF58; goto emit;
    case 3: event = 0xF60; goto emit;
    default: goto negativeLargeDefault;
    }
negativeLargeDefault:
    event = func_8001E6B8(2)+0xF3A;
    goto emit;
    }

nearNegative:
    {
    u8 flags;
    if (difference != -1) goto nonpositiveOther;
    difference = B(0x2E1);
    if (difference != 2) goto negativeOneDefault;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) {
        if ((flags&15) == 0 && G(0xABA8) == 1) {
            NOTICE();
            func_800AB620(0xF4D);
        }
        goto negativeOneDefault;
    }
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == difference)) goto negativeOneDefault;
    NOTICE();
    {
        u32 rawCategory = G(0x8F22);
        event = 3;
        category = rawCategory>>4;
    }
    if (category == event) { event = 0xF67; goto emit; }
    status = G(0xABA9);
    switch (status) {
    case 1: event = 0xF51; goto emit;
    case 2: event = 0xF57; goto emit;
    case 3: event = 0xF61; goto emit;
    default: goto negativeOneDefault;
    }
negativeOneDefault:
    event = func_8001E6B8(3)+0xF34;
    goto emit;
    }

nonpositiveOther:
    {
    u8 flags;
    difference = B(0x2E1);
    if (difference != 2) goto nonpositiveOtherDefault;
    flags = G(0x8F1F);
    if ((flags&0x40) == 0) {
        if ((flags&15) != 0 || G(0xABA8) != 1 || ({
            u32 otherRecordOffset = G(0xABA0)*36;
            *(global+otherRecordOffset+0x8F26U);
        }) >= 3) return;
        func_800AB620(0xF4B);
        NOTICE();
        event = 0xF4C;
        goto emit;
    }
    if ((flags&0x60) == 0x40 && (G(0x8F23) == 0 || G(0x8F23) == difference)) return;
    NOTICE();
    {
        u32 rawCategory = G(0x8F22);
        event = 3;
        category = rawCategory>>4;
    }
    if (category == event) { event = 0xF66; goto emit; }
    status = G(0xABA9);
    switch (status) {
    case 1: event = 0xF50; goto emit;
    case 2: event = func_8001E6B8(2)+0xF59; goto emit;
    case 3: event = 0xF5F; goto emit;
    default: return;
    }
nonpositiveOtherDefault:
    if (func_8001E6B8(2) != 0) event = 0xF37;
    else event = 0xF39;
    }
emit:
    func_800AB620(event);
}
