#include "common.h"

extern void func_800B8714(void);
extern s32 func_800B8760(void);
extern s32 func_800B8624(void);

s32 func_800B6EC4(s32 mode)
{
    if (mode == 2) {
        func_800B8714();
        return 1;
    }
    if (func_800B8760() != 0)
        return 0;
    /* Mode 1 also checks the audio-register initialization result. */
    if (mode == 1 && func_800B8624() != 0)
        return 0;
    return 1;
}
