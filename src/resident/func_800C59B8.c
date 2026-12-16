#include "common.h"

extern void func_800ACF08(u32);
extern void func_800AD3D8(void);
extern u32 func_800AD094(void);
extern void func_800C5A88(s32 mode);
extern void func_800C5C54(void), func_800C5B50(void);
extern void func_800C5BE4(void), func_800ACE68(void);

void func_800C59B8(s32 mode)
{
    func_800ACF08(0);
    func_800AD3D8();
    /* A zero status forces mode zero before the shared helper sequence. */
    if (func_800AD094() == 0)
        mode = 0;
    func_800C5A88(mode);
    func_800C5C54();
    func_800C5B50();
    func_800C5BE4();
    func_800ACE68();
}
