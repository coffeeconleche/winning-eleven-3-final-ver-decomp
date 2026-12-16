#include "common.h"

extern u32 D_800D58FC[];
extern u32 D_800D5900[];
extern u32 D_800D5940[];
extern u32 D_800D5980[];
extern void func_800C5228(u32 *, u32);

u32 *func_800C4F38(u32 *input)
{
    /* Use the incoming pointer register for both walking source cursors. */
    register u32 *source __asm__("$4") = input;
    u32 *dest = D_800D5900;
    s32 i = 15;

    do {
        u32 word;
        word = *source++;
        --i;
        *dest++ = word;
    } while (i != -1);

    dest = D_800D5940;
    source = input + 16;
    i = 15;
    do {
        u32 word;
        word = *source++;
        --i;
        *dest++ = word;
    } while (i != -1);

    func_800C5228(D_800D58FC, 0x20);
    func_800C5228(D_800D5980, 0x20);
    return input;
}
