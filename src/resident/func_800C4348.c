#include "common.h"

extern u8 *volatile D_800D558C;
extern volatile u32 D_800D5118;

s32 func_800C4348(s32 first, s32 last, u8 *result)
{
    s32 voice;
    u32 one;
    u32 three;
    u32 two;
    u8 *cursor;
    s32 answer;
    s32 reversed;

    /* Clamp the start and end independently before writing any output. */
    if (first < 0)
        first = 0;
    if (first >= 24)
        goto reject;
    if (last >= 24)
        last = 23;
    answer = -3;
    if (last < 0)
        goto exit;
    reversed = last < first;
    __asm__("" : : "r"(reversed));
    voice = first;
    if (!reversed)
        goto scan;
reject:
    answer = -3;
    goto exit;

scan:
    ++last;
    if (voice < last) {
        one = 1;
        three = 3;
        two = 2;
        cursor = (u8 *)((u32)voice + (u32)result);
        do {
            register u32 offset __asm__("$4") = (u32)voice * 16;
            u8 *table = D_800D558C;
            u32 active;
            register u8 *record __asm__("$4");
            u16 mode;
            u32 mask;

            active = D_800D5118;
            record = (u8 *)(offset + (u32)table);
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
            __asm__("sllv %0,%1,%2" : "=r"(mask) : "r"(one), "r"(voice));
#else
            mask = one << ((u32)voice & 31U);
#endif
            active &= mask;
            mode = *(u16 *)(record + 12);

            if (active) {
                if (mode)
                    *cursor = one;
                else
                    *cursor = three;
            } else if (mode) {
                *cursor = two;
            } else {
                *cursor = 0;
            }
            ++voice;
            ++cursor;
        } while (voice < last);
    }
    answer = 0;
exit:
    return answer;
}
