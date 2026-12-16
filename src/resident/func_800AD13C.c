#include "common.h"

extern void func_800AD588(void);
extern void func_800AD3D8(void);
extern void func_800AD430(void);
extern void func_800ACE68(void);
extern void func_800ACF08(s32);
extern void func_800AD23C(void);
extern void func_800AD398(void *, s32, void *, s32);
extern void func_800AD4E4(void);
extern u32 D_800CEA64;

void func_800AD13C(void *first, s32 firstLength, void *second, s32 secondLength)
{
    func_800AD588();
    func_800AD3D8();
    func_800AD430();
    func_800ACE68();
    func_800ACF08(0);
    func_800AD23C();
    func_800AD398(first, firstLength, second, secondLength);
    func_800AD4E4();

    /* Complete the initialized-state write before restoring the caller registers. */
    D_800CEA64 = 1;
    __asm__ __volatile__("" : : : "memory");
}
