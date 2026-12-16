#include "common.h"

extern void func_800BC718(u32, u32);
extern void func_800A95E8(void);
extern void func_800BCBF8(u32);
extern void func_800BDC78(u32);
extern u16 D_800E6B76, D_800E6B82, D_800E6B16;
extern s16 D_800E6B4C;
extern u8 D_800E6BD8, D_800CE845[];

void func_800ABD5C(s32 request)
{
    u32 previous;
    u32 same = 0;

    func_800BC718(0x7F, 0x7F);
    previous = D_800E6B76;
    if (previous != 0) {
        same = previous == (u32)request;
        if (previous >= 0x200U) {
            if (request < 0x200) {
                if (D_800E6B4C >= 3)
                    D_800E6B4C = 8;
                func_800A95E8();
                D_800E6B4C = 0;
            }
        } else if (!same) {
            func_800BCBF8(D_800CE845[32U * D_800E6B82]);
        }
    }

    D_800E6B76 = request;
    D_800E6BD8 = 0;
    D_800E6B16 = 0;
    if (request >= 0x200) {
        /* Keep the 0x400 check after the signed 0x200 branch. */
        __asm__ volatile("" : : "r"(request));
        if (request >= 0x400) {
            func_800BDC78(0x12);
            func_800BDC78(0x13);
            func_800BDC78(0x14);
            func_800BDC78(0x15);
        } else if (request >= 0x300 || !same) {
            D_800E6B4C = 8;
        }
    }
}
