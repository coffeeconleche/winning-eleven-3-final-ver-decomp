#include "common.h"

extern volatile u32 *volatile D_800CEB9C;
extern volatile u32 *volatile D_800CEB98;

s32 func_800B0BF8(u32 mode)
{
    volatile u32 *data;

    *D_800CEB9C = 0x10000007U;
    data = D_800CEB98;
    if ((*data & 0x00FFFFFFU) != 2) {
        u32 textureCommand = 0xE1000000U;
        /* Materialize the command high half in the first comparison delay slot. */
        __asm__("" : "=r"(textureCommand) : "0"(textureCommand));
        textureCommand |= 0x1000U;
        *data = (*D_800CEB9C & 0x3FFFU) | textureCommand;
        /* Preserve the port readback after the write. */
        (void)*D_800CEB98;
        return 0;
    }
    if (!(mode & 8))
        return 1;
    *D_800CEB9C = 0x09000001U;
    return 2;
}
