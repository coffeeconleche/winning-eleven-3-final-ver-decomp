#include "common.h"

extern void func_800AD3D8(void);
extern void func_800C5A98(void);
extern void func_800ACF08(s32);
extern void func_800ACE68(void);

void func_800C5A24(void)
{
    func_800AD3D8();
    func_800C5A98();
    func_800ACF08(0);
    func_800ACE68();
}
