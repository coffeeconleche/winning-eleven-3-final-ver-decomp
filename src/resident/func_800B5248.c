#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

extern s16 D_8010CD80;
extern u16 D_800E7800[], D_800E789C[], D_800E81F8[], D_800E8200[];
extern void func_800B47C8(void), func_800B4698(void);

void func_800B5248(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 mode = D_8010CD80;
    register u16 *axis REG("v0");
    USE(mode);
    /* Store the low halfwords as two separate axis pairs. */
    axis = D_800E7800;
    KEEP(axis);
    axis[0] = x0;
    axis[1] = x1;
    axis = D_800E789C;
    KEEP(axis);
    axis[0] = y0;
    axis[1] = y1;
    if (mode != 0) {
        axis = D_800E81F8;
        KEEP(axis);
        axis[0] = 0;
        axis[1] = 0;
        axis = D_800E8200;
        KEEP(axis);
        axis[0] = 0;
        axis[1] = 0;
    } else {
        axis = D_800E81F8;
        KEEP(axis);
        axis[0] = x0;
        axis[1] = x1;
        axis = D_800E8200;
        KEEP(axis);
        axis[0] = y0;
        axis[1] = y1;
    }
    func_800B47C8();
    func_800B4698();
}
