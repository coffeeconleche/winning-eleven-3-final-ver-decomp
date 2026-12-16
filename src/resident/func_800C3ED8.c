#include "common.h"

extern u32 D_800D511C, D_800D55C0;
extern u32 D_800D5114;
extern s32 func_800ACE48(u32);

s32 func_800C3ED8(s32 mode)
{
    s32 ready = 1;
    s32 state;

    if (D_800D511C == ready || D_800D55C0 == ready) {
        return 1;
    }
    /* Mode one waits for any nonzero status and publishes it as one. */
    state = func_800ACE48(D_800D5114);
    if (mode == ready) {
        if (state == 0) {
            do {
                state = func_800ACE48(D_800D5114);
            } while (state == 0);
        }
        state = 1;
    } else if (state != ready) {
        return state;
    }
    D_800D55C0 = state;
    return state;
}
