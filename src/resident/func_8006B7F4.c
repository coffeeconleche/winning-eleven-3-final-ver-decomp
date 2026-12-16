#include "common.h"

extern u8 sideEnabled[] __asm__("0x1F8002CF");
extern u8 *current __asm__("0x1F8002F4");
extern s16 position __asm__("0x1F8000F8");
extern s16 otherPosition[] __asm__("0x1F80030C");

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

s32 func_8006B7F4(const u8 *actor)
{
    register u8 *scratch __asm__("$6") = (u8 *)0x1F800000;
    /* The volatile direction gives GCC its measured leaf frame. */
    register volatile s32 direction __asm__("$5");
    register u32 side __asm__("$4");
    register s32 delta __asm__("$2");
    register s32 reference __asm__("$3");
    register s32 other __asm__("$4");
    register u32 otherIndex __asm__("$2");
    register s32 sample __asm__("$2");
    if (sideEnabled[actor[0x398]] == 0)
        return position;

    side = actor[0x399];
    direction = -1;
    if (side == 0)
        direction = 1;
    reference = position;
    delta = *(s16 *)(current + 2) - reference;
    if (delta < 0)
        delta = -delta;
    /* Check distance from the current record before sampling the other side. */
    if (delta >= 0xC01) {
        otherIndex = side ^ 1U;
        __asm__("" : : "r"(otherIndex));
        sample = otherPosition[otherIndex];
        other = sample;
        delta = reference - sample;
        if (delta < 0)
            delta = -delta;
        if (delta >= 0x901) {
            register u32 sign __asm__("$3") = (u32)direction << 16;
            register u32 scaled __asm__("$2");
            KEEP(sign);
            sign = (u32)((s32)sign >> 16);
            scaled = ((sign * 5U) << 9);
            KEEP(scaled);
            position = other - scaled;
        }
    }
    KEEP(scratch);
    {
        register u32 shifted __asm__("$2");
        register s32 scale __asm__("$3");
        register u32 raw __asm__("$2");
        register u32 gate __asm__("$2") = scratch[0x2A9];
        __asm__("" : : "r"(gate));
        if (gate == 0) {
            shifted = (u32)direction << 16;

            shifted = (u32)((s32)shifted >> 16);
            scale = (s32)shifted * 3;
            raw = *(u16 *)(scratch + 0xF8);
            *(u16 *)(scratch + 0xF8) = raw - ((u32)scale << 9);
        }
        raw = *(u16 *)(scratch + 0xF8);
        raw <<= 16;
        KEEP(raw);
        return (s32)raw >> 16;
    }
}
