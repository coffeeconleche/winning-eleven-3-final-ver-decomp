#include "common.h"

s32 func_800A8B24(void)
{
    register u32 page __asm__("$3") = 0x1F800000U;
    register s32 state __asm__("$3");
    register const s16 *position __asm__("$5");
    register u32 secondPage __asm__("$5");
    register s32 vertical __asm__("$4");
    s32 horizontal;
    register s32 limit __asm__("$3");

    /* Keep the scratchpad page separate from its low displacement. */
    __asm__("" : "=r"(page) : "0"(page));
    state = *(const s16 *)(page + 0xE0);
    if (state == 2)
        goto skip;
    if (state != 4)
        goto check;
skip:
    {
        register s32 result __asm__("$2") = 0;
        return result;
    }
check:
    /* Materialize the vertical limit before loading the other page offset. */
    limit = 0x372;
    secondPage = 0x1F800000U;
    __asm__("" : "=r"(secondPage) : "0"(secondPage), "r"(limit));
    position = *(const s16 **)(secondPage + 0x2F4);
    vertical = position[3];
    if (vertical < 0)
        vertical = -vertical;
    if (vertical > limit)
        return 0;

    horizontal = position[2];
    if (horizontal < 0)
        horizontal = -horizontal;
    return horizontal < 0x287;
}
