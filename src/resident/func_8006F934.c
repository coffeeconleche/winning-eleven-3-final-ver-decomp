#include "common.h"

extern u8 D_80105508[];

s32 func_8006F934(u32 selector, s32 firstTarget, s32 secondTarget, u32 step)
{
    register s32 firstDone = 0;
    register s32 secondDone = 0;
    u8 *entry = D_80105508 + (u8)selector * 40;
    s16 first;
    s16 second;
    register s32 stillAbove __asm__("$2");
    register u32 laterStep __asm__("$10") = step;
    register s32 rawTarget __asm__("$9") = firstTarget;
    register s32 target __asm__("$5") = firstTarget;

    /* Keep the full first target for the clamp and narrow only for comparison. */
    first = *(s16 *)(entry + 0x1E);
    __asm__("" : "=r"(rawTarget), "=r"(target) : "0"(rawTarget), "1"(target));
    /* The provisional word update narrows before the target comparison. */
    if (!(first > (s16)target) ||
        (first = (u32)first - step, *(s16 *)(entry + 0x1E) = first,
         !(first > (s16)target))) {
        *(volatile s16 *)(entry + 0x1E) = rawTarget;
        firstDone = 1;
    }
    /* The second update uses the saved step and keeps its comparison in v0. */
    second = *(s16 *)(entry + 0x20);
    if (!(second > (s16)secondTarget) ||
        (second = (u32)second - laterStep, *(s16 *)(entry + 0x20) = second,
         !(stillAbove = (second > (s16)secondTarget)))) {
        *(volatile s16 *)(entry + 0x20) = secondTarget;
        secondDone = 1;
    }
    return secondDone & firstDone;
}
