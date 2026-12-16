#include "common.h"

/* Access views use observed offsets; the record layout and gameplay meanings
 * are not yet known. The scratchpad address and aligned halfword/word accesses
 * are part of the target ABI. These aids preserve GCC 2.7 register allocation
 * and scheduling while consuming only initialized values. In other compilers
 * the bindings and empty identities disappear, leaving the same C arithmetic. */
#if defined(__GNUC__) && defined(__mips__) && defined(_PSYQ)
#define MATCH_INLINE __inline__
#define MATCH_REG(name) __asm__(name)
#define MATCH_ONE(a) __asm__("" : "=r"(a) : "0"(a))
#define MATCH_USE(a) __asm__("" : : "r"(a))
#else
#define MATCH_INLINE inline
#define MATCH_REG(name)
#define MATCH_ONE(a) ((void)0)
#define MATCH_USE(a) ((void)0)
#endif

extern u8 D_8010C32F[];
extern u8 D_8010C330[];
extern s32 func_8003D4E8(u8 *, s32);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_800494C0(u8 *);
extern s32 func_8001E730(s16);
extern s32 func_8005C454(s16 *, s16, s16);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);

/* The no-op identity retains the native branch result register. */
static MATCH_INLINE s32 negate_adjustment(s32 adjustment)
{
    register s32 v MATCH_REG("$2") = -adjustment;
    MATCH_ONE(v);
    return v;
}

#define H(p, n) (*(s16 *)((p) + (n)))
#define UH(p, n) (*(u16 *)((p) + (n)))

s32 func_80035A5C(u8 *input)
{
    /* Long-lived values and selected temporaries follow the observed allocation. */
    register u8 *actor MATCH_REG("$18") = input;
    u8 *scratch = (u8 *)0x1F800000;
    register s32 attr MATCH_REG("$16");
    register s32 speed MATCH_REG("$17");
    register s32 angle MATCH_REG("$20");
    register s32 value MATCH_REG("$21");
    register s32 adjustment MATCH_REG("$22");
    register s32 six MATCH_REG("$23");
    s32 delta;
    u32 diff;
    register u32 divisor MATCH_REG("$3");
    register s32 step MATCH_REG("$3");
    register s32 first_component MATCH_REG("$2");
    register u32 first ;
    register u32 second ;
    register u32 row ;
    register u8 *call_actor ;

    /* The guard reads the pointed-to record before any helper call. */
    if (*(s32 *)(*(u8 **)(scratch + 0x2F4) + 0xC) < 0)
        goto fail;

    /* Capture the actual input pointer before evaluating the record index. */
    MATCH_ONE(actor);
    call_actor = actor;
    first = ((volatile u8 *)actor)[0x392];
    second = ((volatile u8 *)actor)[0x398];
    row = first * 12;
    row += second * 264;
    attr = D_8010C32F[row] & 15;
    value = func_8003D4E8(call_actor, 9);
    func_8005C2AC(actor, 36, 0, (u8)value, actor[0x3AC]);
    adjustment = attr - 6;
    /* Keep the initialized adjustment live across argument setup. */
    MATCH_USE(adjustment);
    angle = func_8005B36C(H(scratch,0xF0), H(scratch,0xF4),
                          H(scratch,0x46), H(scratch,0x76));
    {
        /* Preserve the original square-input registers and read ordering. */
        register s32 component MATCH_REG("$3");
        register s32 origin MATCH_REG("$4");
        register u32 xsquare MATCH_REG("$5");
        register u32 zsquare MATCH_REG("$3");
        component = H(scratch,0xF0);
        origin = H(scratch,0x46);
        component -= origin;
        xsquare = (u32)component * (u32)component;
        component = H(scratch,0xF4);
        origin = H(scratch,0x76);
        component -= origin;
        zsquare = (u32)component * (u32)component;
        diff = func_800B1128(xsquare + zsquare);
    }
    /* Retain the observed signed division and six-unit update. */
    divisor = 6;
    six = 6;
    /* The identity prevents replacing signed division with a reciprocal. */
    MATCH_ONE(six);
    speed = diff / divisor;
    diff = (actor[0x3A4] - (u32)angle) & 255;
    attr += 26;
    {
        /* Retain signed shifts of the real, masked angular differences. */
        register s32 turn MATCH_REG("$2");
        if (diff > 128) {
            turn = (s32)(((u32)angle - actor[0x3A4]) & 255);
            MATCH_ONE(turn);
            turn >>= 4;
        } else {
            register s32 other MATCH_REG("$3") = (s32)diff;
            MATCH_ONE(other);
            turn = other >> 4;
        }
        attr -= turn;
    }
    if (attr < speed)
        speed = attr;
    H(actor,0x3CA) = func_8001E694((u8)angle, speed);
    H(actor,0x3CE) = func_8001E694((u8)angle, speed);
    H(actor,0x3CC) = (H(scratch,0x5E) - H(scratch,0xF2)) / six;
    if ((u32)func_800494C0(actor) > 0xC3FF)
        goto penalize;
    if ((u8)func_8001E730(actor[0x3B8] - 60) != 0)
        goto penalize;
    speed = -adjustment;
    goto clamp;
penalize:
    speed = negate_adjustment(adjustment) - 4;
clamp:
    func_8005C454((s16 *)(actor + 0x3CC), 20, (s16)speed);
    /* Every vector component is reloaded after the clamp helper. */
    first_component = H(actor,0x3CA);
    step = (u8)six;
    UH(scratch,0xF0) += first_component * step;
    UH(scratch,0xF2) += H(actor,0x3CC) * step;
    {
        s32 product = H(actor,0x3CE) * step;
        /* Bind the actual old scratch value and maximum-distance argument. */
        register u32 old MATCH_REG("$2") = UH(scratch,0xF4);
        register u32 limit MATCH_REG("$3") = 0x14400;
        UH(scratch,0xF4) = old + product;
        if ((u8)func_8003CEE4(actor, 8, 1, 1, limit) == 0)
            goto fail;
    }
    func_8005BA30(actor, 36, 0);
    actor[0x3D1] = 0;
    actor[0x3AC] = (*(u32 *)(D_8010C330 + actor[0x392] * 12 +
                                actor[0x398] * 264) >> 4) & 1;
    /* The volatile byte views retain the native store and fresh read order. */
    ((volatile u8 *)actor)[0x3AA] = func_8005B7CC((u8)value, actor[0x3AA], 12);
    delta = 0x1C0 - ((volatile u8 *)actor)[0x3AA];
    ((volatile u8 *)actor)[0x3A4] = angle;
    H(actor,0x26) = (delta % 256) * 16;
    actor[0x3AB] = value;
    actor[0x3B2] = value;
    return 1;
fail:
    return 0;
}
