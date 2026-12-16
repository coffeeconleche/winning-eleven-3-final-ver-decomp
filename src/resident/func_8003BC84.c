#include "types.h"

extern u8 func_80052A68(u8 *, u32, u32);
extern s32 func_8003D4E8(u8 *, s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
/* Fifth input is the actual outgoing word; the callee reads its low byte.
 * Both flag paths below produce 0/1. This is a native ABI access view. */
extern void func_8005C2AC(u8 *, u8, u8, u8, u32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u8 D_8010C330[];

/* Partial native actor/scratch views, not a complete or portable object API.
 * The sole mapped caller supplies one actor and consumes the 0/1 result.
 * Unsigned products/additions retain the native low-word/halfword wrapping.
 * gcc272-dos -quiet -O2 -G0; natural 72-byte frame with the real saved byte.
 * Register bindings and empty operands below preserve live values only;
 * they emit no instructions and assert no memory clobber or MMIO volatility. */
s32 func_8003BC84(u8 *actor)
{
    register u32 direction __asm__("s4");
    u32 other;
    u32 mode;
    u32 choice;
    u32 delta, low, speed, angle, facing, tailAngle;
    u8 toward;
    s32 decision, dx, dz, rotation;
    s32 selector, divisor;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *point;
    u32 squared;
    u16 x, z, stepX, stepZ;

    if (func_80052A68(actor, 7, 0x14400)) return 0;
    direction = func_8003D4E8(actor, 8);
    if ((u8)(func_8005B36C(*(s16 *)(actor+2), *(s16 *)(actor+6),
                          *(s16 *)0x1F800044, *(s16 *)0x1F800074) - direction) > 128U) {
        delta = direction - func_8005B36C(*(s16 *)(actor+2), *(s16 *)(actor+6),
                                         *(s16 *)0x1F800044, *(s16 *)0x1F800074);
    } else {
        delta = func_8005B36C(*(s16 *)(actor+2), *(s16 *)(actor+6),
                              *(s16 *)0x1F800044, *(s16 *)0x1F800074) - direction;
    }
    if ((u8)delta >= 80U) return 0;
    facing = (*(u8 **)(scratch+0x2F4))[0x3A4];
    low = (facing - direction) & 255;
    if (low > 128U) decision = (s32)((direction - facing) & 255) < 49;
    else decision = (s32)low < 49;
    if (decision) return 0;
    {
        register u32 rawAngle __asm__("v0");
        register u32 towardByte __asm__("t0");
        rawAngle = func_8005B36C(*(s16 *)(actor+2), *(s16 *)(actor+6),
                                *(s16 *)(*(u8 **)(scratch+0x2F4)+2),
                                *(s16 *)(*(u8 **)(scratch+0x2F4)+6));
        toward = rawAngle;
        /* Keep the actual saved angle byte in its observed stack access view. */
        __asm__("" : : "m"(toward));
        low = (rawAngle - direction) & 255;
        if (low > 128U) {
            register u32 reverse __asm__("v0");
            towardByte = toward;
            reverse = direction - towardByte;
            decision = (s32)(reverse & 255) < 33;
        }
        else decision = (s32)low < 33;
        if (decision) return 0;
        towardByte = toward;
        low = (towardByte - direction) & 255;
        if (low <= 128U) goto positive;
        {
            register u32 reverse __asm__("v0") = direction - towardByte;
            if ((s32)(reverse & 255) < 16) goto aligned;
        }
        goto fallback;
positive:
        if ((s32)low >= 16) goto fallback;
aligned:
        if ((u8)delta >= 16U) goto fallback;
            choice = (*(u32 *)(D_8010C330 + actor[0x392] * 12 + actor[0x398] * 264) >> 4) & 1;
            goto complementary;
fallback:
        if (actor[0x38D] == scratch[0x2A9]) {
            choice = (u8)(func_8005B36C(*(s16 *)(actor+2), *(s16 *)(actor+6),
                                      *(s16 *)(*(u8 **)(scratch+0x2F4)+2),
                                      *(s16 *)(*(u8 **)(scratch+0x2F4)+6)) - direction) < 129U;
complementary:
            mode = choice;
            {
                u32 xorInput = choice;
                __asm__("" : "=r"(xorInput) : "0"(xorInput));
                other = xorInput ^ 1;
            }
        } else {
            register u32 flagResult __asm__("v0");
            flagResult = (u8)(direction - (*(u8 **)(scratch+0x2F4))[0x3A4]) < 129U;
            other = flagResult;
            __asm__("" : : "r"(other));
            mode = other;
        }
    }
    func_8005C2AC(actor, 45, 0, (u8)direction, mode);
    /* Real traversal slot and divisor source; the identity is measured. */
    selector = 7;
    __asm__("" : "=r"(selector) : "0"(selector));
    point = (u8 *)((u32)(selector * 2) + (u32)scratch);
    dx = (s16)*(u16 *)(scratch+0xF0) - *(s16 *)(point+0x36);
    squared = (u32)dx * (u32)dx;
    dz = (s16)*(u16 *)(scratch+0xF4) - *(s16 *)(point+0x66);
    divisor = selector + 1;
    speed = func_800B1128(squared + (u32)dz * (u32)dz) / (u32)divisor;
    if (speed > 32U) speed = 32;
    angle = (u8)func_8005B36C((s16)*(u16 *)(scratch+0xF0), (s16)*(u16 *)(scratch+0xF4),
                              *(s16 *)(point+0x36), *(s16 *)(point+0x66));
    *(u16 *)(actor+0x3CA) = func_8001E694(angle, speed);
    *(u16 *)(actor+0x3CE) = func_8001E5A4(angle, speed);
    {
        register u32 product __asm__("t0");
        {
            s32 step = *(s16 *)(actor+0x3CA);
            product = (u32)step * (u32)divisor;
            __asm__("" : : "r"(step));
            *(u16 *)(scratch+0xF0) += product;
        }
        {
            register s32 step __asm__("v0") = *(s16 *)(actor+0x3CE);
            product = (u32)step * (u32)divisor;
        }
        {
            u32 oldZ = *(u16 *)(scratch+0xF4);
            *(u16 *)(scratch+0xF4) = oldZ + product;
        }
    }
    if ((u8)func_8003CEE4(actor, selector, 1, 0, 0x14400)) {
        func_8005BA30(actor, 45, 0);
        tailAngle = func_8005B7CC(toward, actor[0x3AA], 40);
        actor[0x3AA] = tailAngle;
        rotation = 448 - (u8)tailAngle;
        *(u16 *)(actor+0x26) = (rotation % 256) * 16;
        x = *(u16 *)(actor+2);
        stepX = *(u16 *)(actor+0x3CA);
        z = *(u16 *)(actor+6);
        stepZ = *(u16 *)(actor+0x3CE);
        actor[0x3AB] = direction;
        actor[0x3AC] = mode;
        actor[0x3B1] = other;
        actor[0x3D1] = 0;
        *(u16 *)(actor+2) = x + stepX;
        *(u16 *)(actor+6) = z + stepZ;
        return 1;
    }
    return 0;
}
