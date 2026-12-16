#include "common.h"

extern u8 D_800E6AF8[];
extern s32 func_800B6FEC(u32, u8 *);

s32 func_800A91E4(void)
{
    return func_800B6FEC(1, D_800E6AF8);
}
