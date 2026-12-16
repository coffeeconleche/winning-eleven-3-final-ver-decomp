#include "common.h"

typedef struct {
    u32 previous[4];
    s32 (*displayMask)(u32 command);
} GpuDispatch;

extern u8 D_800CEAC6[];
extern GpuDispatch *D_800CEABC;
extern s32 (*D_800CEAC0)(const char *, ...);
extern char D_80014EF0[];
extern void func_800B10D8(void *output, s32 value, u32 count);

s32 func_800AE49C(s32 display)
{
    register s32 enabled __asm__("$16") = display;
    register u8 *settings __asm__("$17") = D_800CEAC6;
    register u32 command __asm__("$4");
    GpuDispatch *table;

    if (settings[0] >= 2)
        D_800CEAC0(D_80014EF0, enabled);
    /* Disabling display invalidates the cached state before the command. */
    if (!enabled)
        func_800B10D8(settings + 0x6A, -1, 0x14);

    command = 0x03000001U;
    table = D_800CEABC;
    if (enabled)
        command = 0x03000000U;
    return table->displayMask(command);
}
