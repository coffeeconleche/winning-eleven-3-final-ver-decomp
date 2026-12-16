#include "common.h"

extern u8 D_800F106E;
extern u8 scratch29F __asm__("0x1F80029F");
extern u8 *D_80110000;
extern s32 func_80017684(s32 selector);
extern void func_80019564(u8 *data, u32 option);
extern s32 func_800198E8(s32 selector);

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

s32 func_80019B64(u32 selector)
{
    register u32 state __asm__("$5") = scratch29F;
    register s32 key __asm__("$3");
    register s32 result __asm__("$2");
    register u32 next __asm__("$4");

    /* The state-1 dispatch precedes the separate lower and upper checks. */
    switch ((u8)state) {
    case 1:
        goto dispatch;
    default:
        break;
    }
    key = (u8)state;
    result = key < 2;
    if (!result)
        goto higher;
    next = state + 1;
    if (key == 0)
        goto begin;
    goto done;

higher:
    result = 2;
    if (key == result)
        goto finish;
    goto done;

begin:
    {
        register u32 mode __asm__("$3") = 1;
        KEEP(mode);
        D_800F106E = mode;
    }
    scratch29F = next;
    return 0;

dispatch:
    if (func_80017684(selector & 0xFF) & 0xFF) {
        func_80019564(D_80110000, 0);
        D_800F106E = 1;
        scratch29F = scratch29F + 1;
    }
    return 0;

finish:
    return func_800198E8(5) & 0xFF;

done:
    return result;
}
