#include "common.h"

extern u32 D_800D3970;
extern volatile u8 *volatile D_800D3CB4;
extern volatile u8 *volatile D_800D3CC0;
extern void func_800AD3D8(void);
extern void func_800C4E54(u32, u32, u32, u32);
extern void func_800C4E2C(u32);
extern u32 func_800B7450(u32, u32, u32, u32);
extern u32 func_800B7020(u32);
extern void func_800ACE68(void);

void func_800B9658(void)
{
    register u32 arg1 __asm__("$5");
    register u32 arg2 __asm__("$6");
    register u32 arg3 __asm__("$7");

    func_800AD3D8();
    /* The command wrappers forward the raw a2 and a3 callback words. */
    __asm__("" : "=r"(arg1), "=r"(arg2), "=r"(arg3));
    if (D_800D3970 == 1) {
        func_800C4E54(0, arg1, arg2, arg3);
        func_800C4E2C(0);
    } else {
        func_800B7450(0, arg1, arg2, arg3);
        func_800B7020(0);
    }
    *D_800D3CB4 = 0;
    *D_800D3CC0 = 0;
    func_800ACE68();
}
