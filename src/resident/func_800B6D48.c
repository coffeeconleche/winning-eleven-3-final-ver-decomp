#include "common.h"

extern u8 *volatile D_8010CD8C;
extern u32 D_8010CE68;
extern void func_800B95F8(void);

void func_800B6D48(u8 *records, u32 count)
{
    D_8010CD8C = records;
    D_8010CE68 = count;
    func_800B95F8();
}
