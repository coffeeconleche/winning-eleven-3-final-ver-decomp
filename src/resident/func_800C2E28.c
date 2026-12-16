#include "common.h"

extern volatile u16 *D_800D558C;
extern volatile s32 D_800D5120;
extern s32 D_800D5124;
extern u32 D_800D5128;
extern s32 func_800C2F78(u32);

s32 func_800C2E28(s32 mode)
{
    volatile u16 *registers;
    u16 status;

    if (mode == 0)
        goto disable;
    if (mode == 1)
        goto query;
    goto done;

disable:
    registers = D_800D558C;
    status = registers[0x1AA / 2];
    D_800D5120 = 0;
    status &= 0xFF7F;
    /* Keep this arm's mask in its own jump delay slot. */
    __asm__("" : : "r"(status));
    goto store;

query:
    if (D_800D5124 == mode)
        goto enable;
    if (func_800C2F78(D_800D5128) == 0)
        goto enable;
    registers = D_800D558C;
    status = registers[0x1AA / 2];
    D_800D5120 = 0;
    status &= 0xFF7F;
    goto store;

enable:
    registers = D_800D558C;
    status = registers[0x1AA / 2];
    D_800D5120 = mode;
    status |= 0x80;
store:
    registers[0x1AA / 2] = status;
done:
    return D_800D5120;
}
