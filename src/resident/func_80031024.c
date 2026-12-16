#include "common.h"

extern void func_80054A1C(u8 *);
extern void func_8002C28C(u8 *);
extern u32 func_8004A07C(const u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005BA78(u8 *, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);

#define HALF(p, offset) (*(s16 *)((p) + (offset)))
#define UHALF(p, offset) (*(u16 *)((p) + (offset)))
#define BYTE(p, offset) ((p)[offset])
#define REFERENCE (*(u8 **)(scratch + 0x2F4))
/* Order the first source coordinate before the reference-pointer load.
 * Each invocation reloads the reference after the preceding helper call. */
#define GET_ANGLE(out) do { \
    s32 x = HALF(actor, 2); \
    u8 *ref; \
    s32 z; \
    __asm__ volatile("" : "=r"(x) : "0"(x) : "memory"); \
    ref = REFERENCE; \
    z = HALF(actor, 6); \
    (out) = func_8005B36C(x, z, HALF(ref, 2), HALF(ref, 6)); \
} while (0)

void func_80031024(u8 *actor)
{
    u8 *scratch;
    s32 state;
    register s32 saved_state __asm__("$3");
    u8 *target;
    u32 heading;
    s32 dx, dz;
    register u32 first_square __asm__("$5"), second_square __asm__("$3");
    s32 delta;

    /* The measured frame reserves eight bytes between the outgoing argument
     * area and the saved registers. Its original purpose is unknown. This
     * compiler-only output operand generates no runtime memory access. */
    u32 frame_space;

    func_80054A1C(actor);
    scratch = (u8 *)0x1F800000;
    /* Keep scratchpad base setup ahead of the state read. */
    __asm__("" : : "r"(scratch));
    state = HALF(actor, 0x3CC);
    saved_state = state;
    if (state == 4) {
        BYTE(actor, 0x396) = 4;
        HALF(actor, 0x3C2) = 0;
        /* The original has two distinct stores to this byte. */
        BYTE(actor, 0x3B0) = 0;
        BYTE(actor, 0x3B1) = 0;
        BYTE(actor, 0x3B0) = 0;
        BYTE(actor, 0x3D1) = 0;
        BYTE(actor, 0x397) = 1;
        goto test_heading;
    }
    if (state != 255) {
        BYTE(actor, 0x396) = saved_state;
    } else if (HALF(actor, 0x3CA) == 1) {
        u8 old_heading = BYTE(actor, 0x3AA);
        HALF(actor, 0x3C4) = 4;
        BYTE(actor, 0x3B0) = 0;
        BYTE(actor, 0x396) = 5;
        BYTE(actor, 0x397) = 0;
        BYTE(actor, 0x3A4) = old_heading;
        func_8002C28C(actor);
        goto test_heading;
    } else if (UHALF(actor, 0x38E) == 1) {
        heading = func_8004A07C(actor);
        BYTE(actor, 0x3AA) = func_8005B7CC((u8)heading, BYTE(actor, 0x3AA), 16);
        BYTE(actor, 0x396) = 0;
    } else {
        func_8005BA78(actor, 0x34, BYTE(actor, 0x390));
        BYTE(actor, 0x396) = 1;
    }
    BYTE(actor, 0x397) = 0;

test_heading:
    GET_ANGLE(heading);
    if ((u8)(heading - BYTE(actor, 0x3AA)) >= 0x81) {
        GET_ANGLE(heading);
        if ((s32)((BYTE(actor, 0x3AA) - heading) & 255U) >= 0x40)
            goto nudge;
    } else {
        GET_ANGLE(heading);
        if ((s32)((heading - BYTE(actor, 0x3AA)) & 255U) >= 0x40)
            goto nudge;
    }
    target = REFERENCE;
    {
        register s32 here __asm__("$2") = HALF(actor, 2);
        s32 there = HALF(target, 2);
        __asm__("" : "=r"(here), "=r"(there) : "0"(here), "1"(there));
        dx = here - there;
    }
    {
        s32 here = HALF(actor, 6);
        register s32 there __asm__("$3") = HALF(target, 6);
        __asm__("" : "=r"(here), "=r"(there) : "0"(here), "1"(there));
        dz = here - there;
    }
    /* Preserve both low products and the signed comparison of their
     * wrapping 32-bit sum. */
    first_square = (u32)dx * (u32)dx;
    second_square = (u32)dz * (u32)dz;
    {
        register s32 sum __asm__("$2") = (s32)(first_square + second_square);
        if (sum >= 0x2400)
            return;
    }

nudge:
    __asm__ volatile("" : "=m"(frame_space));
    delta = func_8001E694(BYTE(actor, 0x3AA), 0x40);
    target = REFERENCE;
    UHALF(target, 2) = UHALF(target, 2) + (u32)delta;
    delta = func_8001E5A4(BYTE(actor, 0x3AA), 0x40);
    target = REFERENCE;
    UHALF(target, 6) = UHALF(target, 6) + (u32)delta;
}
