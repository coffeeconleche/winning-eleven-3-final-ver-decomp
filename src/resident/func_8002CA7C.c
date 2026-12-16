#include "common.h"

/* The pool has native 1000-byte records; the complete layout remains unknown.
 * The caller supplies an actor pointer and a word whose low byte is used in
 * angular differences. The return is an observed zero-or-record byte view. */
extern u8 D_800FF748[];
extern u32 func_80054BA4(u8 *, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8005CE14(u32);
extern s32 func_80052C6C(u8 *);
extern void func_80067860(u32, s32, s32, u32, u32, u32);
extern u32 func_80049D94(u8 *);

#ifdef WE3_8002CA7C_REFERENCE
/* Reference state supplies the scratch pointer explicitly and uses aligned
 * mixed-width alias views. Native addresses and complete backing are external. */
typedef u16 ReferenceU16 __attribute__((__may_alias__));
typedef s16 ReferenceS16 __attribute__((__may_alias__));
typedef u32 ReferenceU32 __attribute__((__may_alias__));
extern u8 *reference_other;
#define H(p,o) (*(ReferenceU16 *)((p)+(o)))
#define SH(p,o) (*(ReferenceS16 *)((p)+(o)))
#define W(p,o) (*(ReferenceU32 *)((p)+(o)))
#define SCRATCH_OTHER reference_other
static s32 reference_signed_half(u32 value)
{
    value &= 0xFFFFU;
    return (value & 0x8000U) ? (s32)value - 65536 : (s32)value;
}
#define SIGNED_HALF(v) reference_signed_half(v)
#define NATIVE_REG(r)
#define CAPTURE_ZERO(v) ((void)0)
#else
#define H(p,o) (*(u16 *)((p)+(o)))
#define SH(p,o) (*(s16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))
#define SCRATCH_OTHER (*(u8 **)0x1F8002F4)
#define SIGNED_HALF(v) ((s16)(v))
#define NATIVE_REG(r) __asm__(r)
/* Preserve the distinct zero-return path with an initialized actor value.
 * The reference form has the same behavior without this code-generation hint. */
#define CAPTURE_ZERO(v) __asm__ volatile ("" : : "r"(v))
#endif
/* Squared signed-halfword differences fit s64; retain each low word and the
 * modulo-32-bit sum, including values above INT_MAX. */
#define SQ(v) ((u32)((long long)(v) * (v)))

u32 func_8002CA7C(u8 *actor, u32 initial_direction)
{
    u8 *records = D_800FF748;
    u8 *selected;
    register u8 *cursor;
    u8 *base;
    s32 i;
    s32 x, z;
    s32 dx, dz;
    u32 distance;
    register u32 direction = initial_direction;
    register u32 best;
    u32 delta;
    u32 score;
    s16 index;

    if (actor[0x39A]) {
        if (actor[0x38D] == 1 || actor[0x38D] == 12) return actor[0x3C2];
        index = SIGNED_HALF(func_80054BA4(actor, actor[0x3C2]));
        H(actor, 0x3C2) = index;
        selected = records + (index % 24) * 1000;
        x = SIGNED_HALF(H(selected, 2) + W(selected, 8) * 3U);
        z = SIGNED_HALF(H(selected, 6) + W(selected, 0x10) * 3U);
        direction = func_8005B36C(SH(actor, 2), SH(actor, 6), x, z);
    }
    best = 0xFFFFFFFFU;
    base = records + ((u8)func_8005CE14(actor[0x38D]) % 24U) * 1000;
    cursor = base;
    for (i = 0; i < 11; i++, cursor += 1000, base += 1000) {
        if (actor == base) continue;
        if ((u8)func_80052C6C(base) && cursor[0x396] != 6) continue;
        {
            register u8 *point;
            register s32 px;
            register s32 pz;
            {
                u32 vx = W(cursor, 8);

                {
                    register u32 startx = H(cursor, 2);
                    point = SCRATCH_OTHER;
                    px = SIGNED_HALF(startx + vx * 3U);
                }
            }
            dx = SH(point, 2) - px;
            pz = SIGNED_HALF(H(cursor, 6) + W(cursor, 0x10) * 3U);
            dz = SH(point, 6) - pz;
            distance = SQ(dx) + SQ(dz);
            {
                /* Keep the angle in its native live register. */
                register u32 result_angle NATIVE_REG("$4") = func_8005B36C(SH(actor, 2), SH(actor, 6), px, pz);
                u32 forward = result_angle - direction;
                if ((u8)forward <= 128) result_angle = forward;
                else result_angle = direction - result_angle;
                delta = result_angle;
            }
        }
        if (SH(actor, 0x3C4) != 1) {
            if ((u8)delta >= 65 || distance > 0x04000000U) continue;
            if (distance <= 0x0008FFFFU) {
                cursor[0x396] = 27;
                cursor[0x397] = 64;
                continue;
            }
        } else {
            if ((u8)delta >= 65 || distance > 0x04000000U) continue;
        }
        if (cursor[0x3D2]) delta += 16;
        if ((u8)delta <= 16) score = distance;
        else if ((u8)delta < 32) score = distance * 4U;
        else score = ((delta & 0xF0) + 16U) * distance;
        if (score <= best) {
            selected = cursor;
            best = score;
        }
    }
    if (best != 0xFFFFFFFFU) goto selected_result;
    if (!actor[0x39A]) goto zero_result;
    func_80067860(actor[0x399], SH(actor, 2), SH(actor, 6), actor[0x3AA], 48, 0x01000000);
    selected = records + ((u8)func_80049D94(actor) % 24U) * 1000;

    {
        u32 actor_id = actor[0x38D];

        {
            register u32 result = selected[0x38D];
            if (actor_id == result) {
                result = 0;
                return result;
            }
        }
    }
    H(actor, 0x3C4) = 0;
    goto selected_result;
zero_result:
    CAPTURE_ZERO(actor);
    return 0;
selected_result:
    return selected[0x38D];
}
