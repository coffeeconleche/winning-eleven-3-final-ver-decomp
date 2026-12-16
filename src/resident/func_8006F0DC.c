#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

extern s16 D_8010A31E;
extern volatile u8 transition __asm__("0x1F800330");
extern u8 screen __asm__("0x1F800298");
extern volatile u8 pending __asm__("0x1F8002A2");
extern void func_8004FC54(u32);
extern void func_8018E538(u32);

s32 func_8006F0DC(u32 increment, u32 event)
{
    register u32 amount __asm__("$4") = increment;
    register s32 state __asm__("$3") = D_8010A31E;
    /* Retain the signed halfword snapshot across the two sum operations. */
    register volatile s32 current __asm__("$6");
    register s32 code __asm__("$5");
    transition = 1;
    current = state;
    if (state == 255) {
        code = event & 255U;
        KEEP(code);
        switch (code) {
        case 1:
            func_8004FC54(0);
            if (screen == 4) {
                func_8018E538(0);
                pending = 0;
            }
            return 1;
        case 3:
            func_8004FC54(0);
            if (screen == 4) {
                func_8018E538(0);
                pending = 0;
            }
            /* fall through */
        case 2:
            transition = 0;
            break;
        }
        return 1;
    }
    {
        register s32 next __asm__("$2");
        register s32 sum __asm__("$2") = state + (s32)(u8)amount;
        KEEP(sum);
        /* Preserve the original second low-byte extraction in the branch slot. */
        KEEP(amount);
        if (sum < 255) {
            next = (u8)amount;
            KEEP(next);
            next = current + next;
        } else {
            next = 255;
        }
        D_8010A31E = next;
    }
    return 0;
}
