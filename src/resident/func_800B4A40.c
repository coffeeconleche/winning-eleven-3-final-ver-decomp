#include "common.h"

/* The helpers share the eight-word matrix snapshot at SP+0x10. */
typedef union MatrixView {
    struct {
        s16 m[3][3];
        s16 unused;
        s32 t[3];
    } narrow;
    u32 words[8];
} MatrixView;

extern MatrixView D_800F0EC0;
extern void func_800B4FA8(void);
extern void func_800B50F8(MatrixView *, const void *);
extern void func_800B504C(void);
extern void func_800B5208(MatrixView *);

void func_800B4A40(const void *input)
{
    MatrixView matrix = D_800F0EC0;

    func_800B4FA8();
    func_800B50F8(&matrix, input);
    func_800B504C();
    func_800B5208(&matrix);
}
