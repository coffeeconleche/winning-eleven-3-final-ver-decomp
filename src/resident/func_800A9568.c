#include "common.h"

extern u8 D_800E6BD9, D_800E6AE8, D_800E6BD4;
extern s32 func_800B7170(u32 command, const u8 *parameter);

void func_800A9568(void)
{
    u8 parameter[2];

    D_800E6BD9 = 0;
    parameter[0] = 0xCB;
    func_800B7170(0xE, parameter);
    /* Read the payload bytes after command 0xE returns. */
    parameter[0] = D_800E6AE8;
    parameter[1] = D_800E6BD4;
    func_800B7170(0xD, parameter);
}
