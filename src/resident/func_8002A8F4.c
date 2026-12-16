#include "common.h"
typedef signed long long s64;

extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8005C7A0(s32);
extern s32 func_8001E6B8(s32);
extern u32 func_800533F4(u8 *, u32, u32, u32);

/* Source-level value carrier; not a recovered historical API. */
typedef struct { s32 value; } NativeMagnitude;
#define B(o) record[o]
#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define BALL (*(u8 **)(scratch + 0x2F4))
#define BS(o) (*(s16 *)(BALL + (o)))
#define IF_BITS(mask, label) do { register u32 masked __asm__("$2") = bits & (mask); if (masked) goto label; } while (0)
#define SUBMIT(result, heading) do { u8 *submission_record = record; __asm__("" : "=r"(distance), "=r"(submission_record) : "0"(distance), "1"(submission_record)); selected_heading = (u8)(heading); result = func_800533F4(submission_record, selected_heading, 12, distance); } while (0)
#define AIM(result, target) do { s32 axis = offset; u8 *ball = BALL; result = func_8005B36C(*(s16 *)(ball + 2), *(s16 *)(ball + 6), axis, (s16)(target)); } while (0)

u32 func_8002A8F4(u8 *incoming)
{
    u8 *record = incoming;
    u8 *scratch = (u8 *)0x1F800000;
    s16 offset;
    s16 z;
    s32 x;
    s32 x2;
    register s32 random1 __asm__("$16");
    s32 z2;
    register s32 random2 __asm__("$2");
    s32 selected_offset;
    register u32 aim __asm__("$20");
    register u32 selected_heading __asm__("$16");
    register u32 initial_aim __asm__("$5");
    u32 distance;
    u32 zproduct;
    register u32 bits __asm__("$3");
    u32 raw_initial;
    u32 delta, submitted;
    {
        s32 early = BS(2);
        if (B(0x399)) {
            s32 magnitude = -early;
            if (magnitude < 0x2F21) {
                __asm__("" : "=r"(record) : "0"(record));
                goto begin;
            }
            goto edge;
        }
        if (early < 0x2F21) goto begin;
edge:
        {
            s32 magnitude = BS(6);
            register s32 early_z __asm__("$3") = magnitude;
            __asm__("" : "=r"(early_z) : "0"(early_z));
            if (magnitude < 0) magnitude = -magnitude;
            if (magnitude < 0x400) {
            H(0x3C4) = early_z;
            return (B(0x399) << 7) & 0x80;
            }
        }
    }
begin:
    offset = -0x3300;
    if (B(0x399) == 0) offset = 0x3300;
    {
    s32 axis = offset;
    u8 *ball = BALL;
    raw_initial = func_8005B36C(*(s16 *)(ball + 2), *(s16 *)(ball + 6), axis, 0);
    }
    {
    u32 current = B(0x3AA);

    initial_aim = raw_initial;

    delta = (initial_aim - current) & 255;
    if (delta >= 0x81) {
        u32 reverse = (current - initial_aim) & 255;

        if ((s32)reverse < 0x40) {
            __asm__("" : "=r"(initial_aim) : "0"(initial_aim));
            goto aligned;
        }
        goto divergent;
    }
    if ((s32)delta < 0x40) goto aligned;
    }
divergent:
    if (B(0x3AA) >= 0x80) z = -(func_8005C7A0(0x80) + 0x2A0);
    else z = func_8005C7A0(0x80) + 0x2A0;
    {
    NativeMagnitude magnitude = { S(6) };
    s32 result = magnitude.value;
    if (result < 0) result = -result;
    if (result < 0x400) goto finish;
    }
    if (func_8001E6B8(2)) goto finish;
    {
    s32 source_z = S(6);
    s32 scaled = (s16)z;
    if (source_z * scaled <= 0) goto finish;
    {
    s32 product = scaled * (func_8001E6B8(0x10) + 0xE0);

    z = product / 256;
    }
    }
    goto finish;
aligned:
    {
    u32 current = B(0x399) << 7;
    delta = (initial_aim - current) & 255;
    if (delta >= 0x81) {
        if ((s32)((current - initial_aim) & 255) < 0x38) {
            __asm__("" : "=r"(initial_aim) : "0"(initial_aim));
            goto trial;
        }
        goto direct;
    }
    if ((s32)delta < 0x38) goto trial;
    }
direct:
    H(0x3C4) = 0;
    return (u8)initial_aim;
trial:
    if (scratch[0x2E1] == 5) goto fallback;
    {
        u32 side = B(0x399);
        s32 first_x;
        register s32 first_edge __asm__("$6");
        s32 second_edge;
        s32 first_z;
        __asm__("" : "=r"(side) : "0"(side));
        first_x = S(2);
        first_edge = first_x + 0x3320;
        if (side == 0) first_edge = first_x - 0x3320;
        __asm__("" : "=r"(first_x) : "0"(first_x));
        first_z = S(6);
        zproduct = (u32)((s64)first_z * first_z);
        if (*(volatile u8 *)(record + 0x399)) second_edge = first_x + 0x3320;
        else second_edge = first_x - 0x3320;

        {
        u32 product = (u32)((s64)first_edge * second_edge);
        distance = product + zproduct;
        }
    }
    SUBMIT(submitted, initial_aim);
    if (!(u8)submitted) {
        H(0x3C4) = 0;
        return selected_heading;
    }
    {
    s32 trial_random = func_8005C7A0(0x80);
    s32 axis = offset;
    u8 *ball;
    __asm__("" : "=r"(trial_random), "=r"(axis) : "0"(trial_random), "1"(axis));
    trial_random += 0x2A0;
    ball = BALL;
    aim = func_8005B36C(*(s16 *)(ball + 2), *(s16 *)(ball + 6), axis, (s16)trial_random);

    }
    {
    u32 side = B(0x399);
    __asm__("" : "=r"(side) : "0"(side));
    x = S(2);
    x2 = x + 0x3320;
    if (side == 0) x2 = x - 0x3320;

    }
    {
    s32 first = func_8005C7A0(0x80);
    s32 radius = 0x80;
    __asm__("" : "=r"(radius) : "0"(radius));
    random1 = first;
    random2 = func_8005C7A0(radius);
    }
    random1 = (s16)random1;

    random2 = (s16)random2;
    {
    s32 base = S(6) - 0x2A0;
    random1 = base - random1;
    z2 = base - random2;
    }
    zproduct = (u32)((s64)random1 * z2);
    {
    register s32 second_edge __asm__("$2") = B(0x399);
    if (second_edge) second_edge = x + 0x3320;
    else second_edge = x - 0x3320;
    distance = (u32)((s64)x2 * second_edge) + zproduct;
    }
    SUBMIT(submitted, aim);
    if (!(u8)submitted) {
        selected_offset = func_8005C7A0(0x80) + 0x2A0;
        goto selected;
    }
    {
    s32 trial_random = func_8005C7A0(0x80);
    s32 axis = offset;
    u8 *ball;

    trial_random = -(trial_random + 0x2A0);
    ball = BALL;
    aim = func_8005B36C(*(s16 *)(ball + 2), *(s16 *)(ball + 6), axis, (s16)trial_random);

    }
    {
    u32 side = B(0x399);
    __asm__("" : "=r"(side) : "0"(side));
    x = S(2);
    x2 = x + 0x3320;
    if (side == 0) x2 = x - 0x3320;

    }
    {
    s32 first = func_8005C7A0(0x80);
    s32 radius = 0x80;
    __asm__("" : "=r"(radius) : "0"(radius));
    random1 = first;
    random2 = func_8005C7A0(radius);
    }
    random1 = (s16)random1 + 0x2A0;

    random2 = (s16)random2 + 0x2A0;
    {
    s32 base = S(6);
    random1 = base + random1;
    z2 = base + random2;
    }
    zproduct = (u32)((s64)random1 * z2);
    {
    register s32 second_edge __asm__("$2") = B(0x399);
    if (second_edge) second_edge = x + 0x3320;
    else second_edge = x - 0x3320;
    distance = (u32)((s64)x2 * second_edge) + zproduct;
    }
    SUBMIT(submitted, aim);
    if (!(u8)submitted) {
        selected_offset = -(func_8005C7A0(0x80) + 0x2A0);
selected:
        H(0x3C4) = selected_offset;
        return selected_heading;
    }
fallback:
    if (B(0x39A)) {
        switch (func_8001E6B8(9)) {
        case 0: case 1: case 2:
            if (S(6) > 0) goto positive;
            goto negative;
        case 3: case 4: case 5: case 6: case 7:
            if (S(6) > 0) goto negative;
            goto positive;
        case 8: goto center;
        }
        goto center;
    }
    if (scratch[0x2E6] >= 5) {
        bits = scratch[0x28C];
        IF_BITS(1, scratch_positive);
        IF_BITS(4, scratch_negative);
        if (func_8001E6B8(3) || S(0x3C2)) goto scratch_center;
        if (func_8001E6B8(2) == 0) goto scratch_negative;
scratch_positive:
        z = func_8005C7A0(0x80) + 0x2A0;
        goto scratch_sign;
scratch_negative:
        z = -(func_8005C7A0(0x80) + 0x2A0);
        goto scratch_sign;
scratch_center:
        {
        s16 bound = ((s16)func_8005C7A0(0x80) * 2 + 0x540) / 3;
        z = func_8005C7A0((s16)bound);
        }
scratch_sign:
        if (scratch[0x2E7] == 0x80) {
            s32 reverse = (s16)z;

            z = -reverse;
        }
        goto finish;
    }
    if (B(0x399) == 0) {
        bits = H(0x3D4);
        IF_BITS(0x9000, positive);
        IF_BITS(0x6000, negative);
        if (func_8001E6B8(3) || S(0x3C2)) goto center;
        {
        s32 choice = func_8001E6B8(2);
        if (choice != 0) {

            goto positive;
        }
        goto negative;
        }
    } else {
        bits = H(0x3D4);
        IF_BITS(0x3000, positive);
        IF_BITS(0xC000, negative);
        if (func_8001E6B8(3) || S(0x3C2)) goto center;
        if (func_8001E6B8(2) == 0) goto negative;
    }
positive:
    z = func_8005C7A0(0x80) + 0x2A0;
    goto finish;
negative:
    z = -(func_8005C7A0(0x80) + 0x2A0);
    goto finish;
center:
    {
    s16 bound = ((s16)func_8005C7A0(0x80) * 2 + 0x540) / 3;
    z = func_8005C7A0((s16)bound);
    }
finish:
    AIM(aim, z);
    {
    register u32 result __asm__("$2") = (u8)aim;

    H(0x3C4) = z;
    return result;
    }
}
