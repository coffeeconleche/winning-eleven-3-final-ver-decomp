#include "common.h"

extern volatile u8 D_800E6B00;
extern s16 D_800E6B4C;
extern u8 D_800E6AF0;
extern u32 func_800B6FCC(u32, void *);
extern u32 func_800B7034(u32, void *, u8 *);
extern void func_800AC074(void);

/* Keep the explicit signed halfword reloads after state writes. */
#define READ_STATE() ({ __asm__ volatile("" : : : "memory"); D_800E6B4C; })

void func_800ACD08(void)
{
    if (func_800B6FCC(1, 0) != 2) {
        s32 state;
        u8 count = D_800E6B00;

        D_800E6B00 = count + 1;
        if (D_800E6B00 < 21)
            return;

        state = READ_STATE();
        if (state == 8) {
            D_800E6B4C = 20;
            state = READ_STATE();
        }
        if (state == 6)
            D_800E6B4C = 7;

        state = D_800E6B4C;
        if (state == 7) {
            func_800AC074();
            state = D_800E6B4C;
        }
        if (state == 30)
            D_800E6B4C = 40;

        state = READ_STATE();
        if (state == 40) {
            D_800E6B4C = 1;
            state = READ_STATE();
        }
        if (state == 0x5C)
            func_800B7034(1, 0, &D_800E6AF0);
        if (READ_STATE() == 20)
            func_800B7034(1, 0, &D_800E6AF0);
    }
    D_800E6B00 = 0;
}
