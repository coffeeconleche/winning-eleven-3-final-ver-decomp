#include "common.h"

extern const char D_800150A0[];
extern void func_800AD698(const char *, ...);

void func_800B4D04(const s32 *matrix)
{
    /* Keep the return-address save ahead of the three argument loads. */
    __asm__ volatile(".Ldiagnostic_args:" : : : "memory");
    func_800AD698(D_800150A0, matrix[5], matrix[6], matrix[7]);
}
