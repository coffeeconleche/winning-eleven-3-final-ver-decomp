#include "common.h"

typedef struct {
    u32 field_00;
    u16 field_04;
    u16 field_06;
    u32 field_08;
    u32 field_0c;
} AudioInitState;

extern void func_800BA738(void);
extern void func_800C1338(u32 mode);
extern void func_800C12C0(void);
extern void func_800C1C44(u32 offset, u32 value, u32 shift);
extern u16 D_800D5148[24];
extern AudioInitState D_800D5130;
extern u32 D_800D5118, D_800D511C, D_800D5120, D_800D5124, D_800D5128;
extern u32 D_800D5140, D_800D5144, D_800D5578, D_800D55A8;
extern u32 D_800D55EC, D_800D55F0, D_800D55F4, D_800D55FC;

void func_800C11D8(u32 mode)
{
    u32 init;
    u32 value;
    AudioInitState *state;

    func_800BA738();
    func_800C1338(mode);

    init = 0xC000;
    if (mode == 0) {
        s32 index;
        u32 cursor;
        index = 23;
        /* The guest cursor decrements after the final halfword store. */
        cursor = (u32)(D_800D5148 + 23);
        do {
            *(u16 *)cursor = init;
            --index;
            cursor -= 2;
        } while (index >= 0);
    }

    func_800C12C0();
    state = &D_800D5130;
    value = D_800D55FC;
    D_800D5120 = 0;
    D_800D5124 = 0;
    state->field_00 = 0;
    state->field_04 = 0;
    state->field_06 = 0;
    state->field_08 = 0;
    state->field_0c = 0;
    D_800D5128 = value;
    func_800C1C44(0xD1, value, 0);

    D_800D55EC = 0;
    D_800D55F0 = 0;
    D_800D55F4 = 0;
    D_800D511C = 0;
    D_800D55A8 = 0;
    D_800D5118 = 0;
    D_800D5144 = 0;
    D_800D5140 = 0;
    D_800D5578 = 0;
    /* Keep the register restores below the last global clear. */
    __asm__("");
}
