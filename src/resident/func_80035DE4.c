#include "common.h"

/* Native ABI state is explicit here because the failure path stores incoming
 * $s5. The reference form replaces register bindings and zero-instruction
 * constraints with ordinary C state; its caller initializes the state words.
 * The native helper call additionally carries the observed a2=1 residue;
 * 8003D274 reads only a0/a1, so the reference uses its two-argument API.
 * Save slots below preserve actual incoming register values, including $ra.
 * Actor/table layouts, helper APIs outside the inspected call views, and native
 * pointer backing remain provisional; the original aligned accesses are kept. */
extern u32 D_8010C32C[];
extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_80036230(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_800AB620(u32);
extern void func_8002B5A4(u8 *, u32);
extern void func_8005715C(u8 *);

/* Compatible views of the two existing C helper parameter types. */
typedef struct {
    u8 unknown0[0x392];
    u8 byte392;
    u8 unknown393[5];
    u8 byte398;
    u8 unknown399[2];
    u8 byte39B;
    u8 unknown39C[8];
    u8 byte3A4;
    u8 unknown3A5[7];
    u8 byte3AC;
} Resident3D99CView;
typedef struct {
    u16 unknown0;
    s16 value2;
    u8 unknown4[0x396 - 4];
    u8 value396;
    u8 value397;
    u8 unknown398;
    u8 mode399;
} Resident363B8View;
extern u32 func_8003D99C(Resident3D99CView *, u32, u32);
extern void func_800363B8(Resident363B8View *);
#define DIRECTION_HELPER(p,d) func_8003D99C((Resident3D99CView *)(p), (d), 0)
#define RESET_HELPER(p) func_800363B8((Resident363B8View *)(p))

#ifdef WE3_80035DE4_REFERENCE
/* Reference storage is aligned as required by the original halfword loads.
 * The alias types permit mixed-width views; the pointer word is modeled
 * separately so the reference is also defined on a 64-bit host. */
typedef u16 ReferenceU16 __attribute__((__may_alias__));
typedef s16 ReferenceS16 __attribute__((__may_alias__));
extern u8 *volatile reference_scratch2F4;
#define H(p,o) (*(ReferenceU16 *)((p) + (o)))
#define SH(p,o) (*(ReferenceS16 *)((p) + (o)))
#define OTHER reference_scratch2F4
typedef unsigned long SavedPointer;
extern u8 *reg_actor;
extern u32 reg_score;
extern u32 reg_shift;
extern s32 reg_adjustment;
extern u8 *reg_scratch;
extern u32 ambient_s5;
extern u32 ambient_ra;
extern s32 func_8003D274(u8 *, u32);
#define NATIVE_REG(reg)
#define NATIVE_MEMORY(value) ((void)0)
#define NATIVE_CAPTURE2(a,b) ((void)0)
#define NATIVE_CAPTURE_FIELDS(a,b,m) ((void)0)
#define CHECK_HELPER(p) func_8003D274((p), 1)
#define SIGNED_WORD(v) (((v) & 0x80000000U) ? (-1 - (s32)~(v)) : (s32)(v))
#define LOW_SIGNED_HALF(v) (((u32)(v) & 0x8000U) ? ((s32)((u32)(v) & 0xffffU) - 65536) : (s32)((u32)(v) & 0xffffU))
#define BYTE_DIFFERENCE(a,b) ((s32)(a) - (s32)(b))
#else
#define H(p,o) (*(u16 *)((p) + (o)))
#define SH(p,o) (*(s16 *)((p) + (o)))
#define OTHER (*(u8 *volatile *)(scratch + 0x2F4))
typedef u32 SavedPointer;
register u8 *reg_actor __asm__("$16");
register u32 reg_score __asm__("$17");
register u32 reg_shift __asm__("$18");
register s32 reg_adjustment __asm__("$19");
register u8 *reg_scratch __asm__("$20");
register u32 ambient_s5 __asm__("$21");
register u32 ambient_ra __asm__("$31");
extern s32 func_8003D274(u8 *, u32, u32);
/* These constraints preserve the measured snapshot and field-access order.
 * Each operand is an initialized value consumed by the surrounding C. */
#define NATIVE_REG(reg) __asm__(reg)
#define NATIVE_MEMORY(value) __asm__("" : : "m"(value) : "memory")
#define NATIVE_CAPTURE2(a,b) __asm__("" : : "r"(a), "r"(b))
#define NATIVE_CAPTURE_FIELDS(a,b,m) __asm__("" : : "r"(a), "r"(b), "m"(m) : "memory")
#define CHECK_HELPER(p) func_8003D274((p), 1, 1)
#define SIGNED_WORD(v) ((s32)(v))
#define LOW_SIGNED_HALF(v) ((s16)(v))
#define BYTE_DIFFERENCE(a,b) ((a) - (b))
#endif

void func_80035DE4(u8 *input)
{
    volatile SavedPointer saved_s0;
    volatile u32 saved_s1, saved_s2, saved_s3;
    volatile SavedPointer saved_s4;
    volatile u32 saved_s5, saved_ra;
#define actor reg_actor
#define scratch reg_scratch
#define score reg_score
#define adjustment reg_adjustment
    u32 anim;
    register u32 angle NATIVE_REG("$2");
    s32 v1;

    saved_s0 = (SavedPointer)reg_actor;
    reg_actor = input;
    saved_s4 = (SavedPointer)reg_scratch;
    saved_ra = ambient_ra;
    saved_s5 = ambient_s5;
    saved_s3 = reg_adjustment;
    saved_s2 = reg_shift;
    saved_s1 = reg_score;
    NATIVE_MEMORY(saved_s1);
    reg_scratch = (u8 *)0x1F800000;
    switch (actor[0x397]) {
    case 0:
        func_8005BD1C(actor);
        angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], 16);
        actor[0x3AA] = angle;
        H(actor, 0x26) = (((s32)(0x1C0 - (u8)angle) % 256) << 4);
        actor[0x397]++;
        break;
    case 1:
        func_8005BD1C(actor);
        angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], 12);
        actor[0x3AA] = angle;
        {
            register s32 angle_delta NATIVE_REG("$3") = 0x1C0 - (u8)angle;
            register s32 adjusted = angle_delta;
            register s32 quotient;
            if (angle_delta < 0) adjusted = angle_delta + 255;
            quotient = adjusted >> 8;
            H(actor, 0x26) = (angle_delta - (quotient << 8)) << 4;
        }
        {
            register u32 x NATIVE_REG("$3");
            register u32 dx;
            register u32 y NATIVE_REG("$2");
            register u32 dz;
            register u32 z NATIVE_REG("$3");
            register u32 dy;
            x = H(actor, 2);
            dx = H(actor, 0x3CA);
            NATIVE_CAPTURE_FIELDS(x, dx, H(actor, 0x26));
            y = H(actor, 4);
            dz = H(actor, 0x3CE);
            x += dx;

            H(actor, 2) = x;
            z = H(actor, 6);
            dy = H(actor, 0x3CC);
            H(actor, 6) = z + dz;

            anim = actor[0x390];
            H(actor, 4) = y + dy;
            NATIVE_MEMORY(H(actor, 4));
        }
        {
            register u8 *call_actor = actor;
            if (anim != 8) break;
            if ((u8)CHECK_HELPER(call_actor)) {
                {
                    register u32 direction = DIRECTION_HELPER(actor, actor[0x3B2]);
                    register u8 *helper_a0 NATIVE_REG("$4") = actor;

                    ambient_s5 = direction;
                    adjustment = func_80036230(helper_a0);
                }
                {
                    register u32 row NATIVE_REG("$3");
                    register u32 column NATIVE_REG("$5");
                    register u32 entry;
                    register u32 row_offset NATIVE_REG("$4");
                    register u32 column_offset NATIVE_REG("$3");
                    register s32 nine NATIVE_REG("$3");
                    u32 random;

                    row = actor[0x392];
                    column = actor[0x398];
                    NATIVE_CAPTURE2(row, column);
                    row_offset = row * 12;
                    column_offset = column * 264;

                    row_offset += column_offset;

                    entry = *(u32 *)((u8 *)D_8010C32C + row_offset);

                    nine = 9;
                    random = func_8001E6B8(nine - (s32)((entry >> 20) & 15));
                    {
                    register u32 base = 168U - random;
                    register u32 first = actor[0x3A4];
                    register u32 second = actor[0x3AB];
                    register s32 difference NATIVE_REG("$2") = BYTE_DIFFERENCE(first, second);
                    register u32 distance NATIVE_REG("$4");
                    register s32 amount;

                    distance = (u8)difference;
                    if (distance > 128) {
                        amount = (u8)(second - first);
                        amount >>= 3;
                        goto score_ready;
                    }

                    amount = (s32)distance >> 3;
score_ready:
                    score = base - amount;
                    }
                }
                reg_shift = (u32)adjustment << 16;
                if (actor[0x39B]) {
                    score -= (u32)func_8001E6B8(16);

                    reg_shift = (u32)adjustment << 16;
                }
                if (SIGNED_WORD(reg_shift) > 0) {
                    if (func_8001E6B8(2)) score -= (u32)adjustment;
                    else score -= SIGNED_WORD(reg_shift) >> 17;
                }
                func_8004B0F0(actor, (u8)ambient_s5, (u8)score, LOW_SIGNED_HALF(adjustment));
                v1 = func_8001E6B8(2);
                H(OTHER, 0x3CA) = v1;
                v1 = func_8001E6B8(3);
                H(OTHER, 0x3C8) = 12 - (u32)v1;
                OTHER[0x396] = 4;
                func_800AB620(0x507);
                func_8002B5A4(actor, 0);
                func_8005715C(actor);
            } else {
                actor[0x3D1] = 3;
            }
            actor[0x3AB] = ambient_s5;
            H(actor, 0x3CC) = (u16)(SH(actor, 0x3CC) * 3 / 2);
            actor[0x397]++;
        }
        break;
    case 2:
        func_8005BD1C(actor);
        angle = func_8005B7CC(actor[0x3AB], actor[0x3AA], 8);
        actor[0x3AA] = angle;
        H(actor, 0x26) = (((s32)(0x1C0 - (u8)angle) % 256) << 4);
        H(actor, 2) += H(actor, 0x3CA);
        H(actor, 0x3CA) = SH(actor, 0x3CA) * 9 / 10;
        H(actor, 4) -= H(actor, 0x3CC);
        H(actor, 6) += H(actor, 0x3CE);
        H(actor, 0x3CE) = SH(actor, 0x3CE) * 9 / 10;
        if (actor[0x390] >= 15) {
            H(actor, 4) = 0;
            if (actor[0x39B] && func_8001E6B8(3) == 0) {
                RESET_HELPER(actor);
            } else {
                actor[0x397]++;
            }
        }
        break;
    case 3:
        func_8005BD1C(actor);
        if (actor[0x390] >= 24) {
            actor[0x396] = 0;
            actor[0x397] = 0;
        }
        break;
    default:
        break;
    }
    ambient_ra = saved_ra;
    ambient_s5 = saved_s5;
    reg_scratch = (u8 *)saved_s4;
    reg_adjustment = SIGNED_WORD(saved_s3);
    reg_shift = saved_s2;
    reg_score = saved_s1;
    reg_actor = (u8 *)saved_s0;
#undef actor
#undef scratch
#undef score
#undef adjustment
}
