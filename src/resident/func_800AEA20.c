#include "common.h"

typedef struct {
    u32 preceding_words[11];
    s32 (*transfer)(u32 *, s32);
} CallbackTable;

extern u8 D_800CEAC6;
extern s32 (*D_800CEAC0)(char *, ...);
extern CallbackTable *D_800CEABC;
extern char D_80014F90[];
extern u32 D_800CEB70[], D_800CEB84;

u32 *func_800AEA20(u32 *command, s32 count)
{
    u32 mask;
    u32 *tag;
    u32 link;

    if (D_800CEAC6 >= 2) {
        D_800CEAC0(D_80014F90, command, count);
    }
    /* The diagnostic can change the active callback table. */
    D_800CEABC->transfer(command, count);

    /* Build the packet links from the low 24 bits of the native addresses. */
    mask = 0xFFFFFFU;
    tag = &D_800CEB84;
    link = (u32)D_800CEB70;
    *tag = (link & mask) | 0x04000000U;
    *command = (u32)tag & mask;
    return command;
}
