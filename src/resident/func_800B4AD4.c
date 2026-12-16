#include "common.h"

extern u32 D_800F0EC0[];
extern u32 *func_800B11B8(const u32 *, u32 *);
extern void func_800B5208(const volatile u32 *);

void func_800B4AD4(u32 *matrix)
{
    func_800B5208(func_800B11B8(D_800F0EC0, matrix));
}
