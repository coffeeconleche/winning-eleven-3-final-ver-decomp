/* D_8010A322 is the selector byte at D_800FF748 + 0xABDA.
 * Each unsigned remainder uses a byte count shifted right once as divisor.
 * Counts 0 and 1 take the native break-7 path. The reference configuration
 * calls a non-returning trap hook there; the matching compiler/assembler
 * emits break 7 directly. It imposes no extra bound on the count.
 *
 * Empty constraints preserve initialized register values and observed
 * access/case ordering without emitting instructions or memory accesses.
 * The normal build uses word-wide call-site views where the original passes
 * 0 in a0 to the no-argument func_8018E538, and passes -1 before the callee
 * narrows func_801A98F0's selector to a byte. The reference uses the recovered
 * callee types. Record meanings and other external helper APIs are provisional.
 */
#ifdef WE3_FUNC_801C0958_REFERENCE
#include "common.h"
/* Reference-only trap hook models the native break-7 and must not return. */
extern void func_801C0958_reference_break7(void) __attribute__((noreturn));
static u32 reference_remainder(u32 dividend, u32 divisor) {
    if (divisor == 0) func_801C0958_reference_break7();
    return dividend % divisor;
}
extern u8 D_800FF748[], D_8010A322, D_801D8B18, D_801D8DFB, D_801D8DFC, D_801DA068, D_801DA069, D_801DA06A, D_801DA06B, D_801DA2F0, D_801DAE50;
extern s16 D_801DA5D0, D_801DA5D2, D_801DA5D4, D_801DA5D6;
extern u8 *D_801234E0[];
extern void func_800171C4(u32), func_800171FC(u32), func_800AB620(s32), func_801A8CD0(void), func_801A98F0(u8 *,u8), func_801A9C54(void), func_801C1CD4(u8), func_801C1D94(void), func_801C2064(void), func_801C20A8(void), func_801C2A3C(void), func_801C3150(void);
extern s32 func_80019B64(u8), func_8006F07C(u32), func_8006F0DC(u8,u8), func_801AB6E8(s32), func_801ACE2C(s32), func_801AE294(u8), func_801C16DC(u32);
extern void func_8018E538(void);
extern void func_801C19EC(void (*)(void));
void func_801C0958(void) {
    register u8 *base = D_800FF748;
    register u8 *scratch = (u8 *)0x1F800000;
    s32 sound;
    s32 confirmation;
    s32 selection;
    u32 pair_product;
    u32 pair_product2;
    register u32 next_state;

    switch (D_8010A322) {
    case 0:
        D_801DA2F0 = 1;
        D_801D8B18 = 0;
        if (func_8006F0DC(0x40, 0) != 0) {
            func_801A98F0(D_801234E0[base[0x8F20]], (u8)(base[0x8F22] - 1));
            func_801A9C54();
            {
                register u8 *record = base + (base[0xABA0] * 0x24);
                register u32 value = record[0x8F26];
                record[0x8F26] = value + 1;
            }
            {
                register u8 *record = base + (base[0xABA1] * 0x24);
                register u32 value = record[0x8F26];

                record[0x8F26] = value + 1;
            }
            D_801DA06B = 0;
            D_801DA069 = 0;
            D_801DA06A = 0;
            D_801DA068 = 0;
            D_801DA5D0 = 0;
            D_801DA5D2 = 0;
            D_801DA5D4 = 4;
            D_801DA5D6 = 4;
            func_801C1D94();
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
    default:
        goto done;
    case 1:
        func_801C2064();
        func_801C19EC(func_801C2A3C);
        {
            register u32 previous = base[0xABDA];

            base[0xABD8] = 0;

            next_state = previous + 1;
            goto store_state;
        }
    case 2:
        if (func_8006F07C(0x10) != 0) {
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 3:
        pair_product = base[0x8F20] * (base[0x8F20] - 1);
        D_801DAE50 = 2;
        if (base[0x8F22] == ((s32) (pair_product + (pair_product >> 0x1F)) >> 1)) {
            D_801DAE50 = func_801AB6E8(0x60);
        }
        if (reference_remainder((u32) base[0x8F22], (u32) base[0x8F20] >> 1) == 0) {
            func_801C1CD4((u8) base[0x8F23] >> 4);
            D_801DAE50 = func_801AB6E8(0x61);
        }
        if (D_801DAE50 == 2) {
            func_801AB6E8(-1);
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 4:
        if (func_801C16DC(0) == 2) {
            func_800AB620(0x528);
            base[0xABDA] = (u8) (base[0xABDA] + 1);
        } else {
            D_801DA2F0 = 1;
        }
        func_801C2A3C();
        goto done;
    case 5:
        if (func_8006F0DC(0x40, 0) != 0) {
            if (reference_remainder((u32) base[0x8F22], (u32) base[0x8F20] >> 1) != 0) {
                func_8018E538();
                next_state = 0x1F;
            } else {
                next_state = 0xA;
            }
            goto store_state;
        }
        break;
    case 10:
        D_801DA2F0 = 1;
        func_801C1D94();
        func_801C20A8();
        func_801C19EC(func_801C3150);
        { register u32 prev = base[0xABDA];  next_state = prev + 1; }
        goto store_state;
    case 11:
        if (func_8006F07C(0x10) != 0) {
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 12:
        confirmation = func_801C16DC(1);
        if (confirmation == 1) goto case12_one;
        if (confirmation != 2) goto case12_other;
        sound = 0x528;
        goto case12_call;
case12_one:
        sound = 0x529;
case12_call:
        func_800AB620(sound);
        base[0xABDA] = (u8)(base[0xABDA] + 1);
        goto case12_end;
case12_other:
        D_801DA2F0 = 1;
case12_end:
        func_801C3150();
        goto done;
    case 13:
        if (func_8006F0DC(0x40,0) != 0) {
            register u32 one = 1;
            register u32 result;
            result = D_801DAE50;

            if (result == one) goto case13_one;
            if (result != 2) goto done;
            next_state = 20;
            goto store_state;
case13_one:
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 14:
        func_801C2064();
        func_801C19EC(func_801C2A3C);
        {
            register u32 previous = base[0xABDA];

            base[0xABD8] = 0;

            next_state = previous + 1;
            goto store_state;
        }
    case 15:
        {
            register s32 ready = func_8006F07C(0x10);

            if (ready != 0) { next_state = 4;  goto store_state; }
        }
        break;
    case 20:
        {
            register u32 previous = base[0xABDA];

            D_801DA2F0 = 0;
            base[0xABD8] = 0;
            next_state = previous + 1;
            goto store_state;
        }
    case 21: {
        register s32 result = func_801AE294(0);

        if (result == 1) goto case21_one;
        if (result != 2) goto done;
        next_state = 23;

        goto store_state;
case21_one:
        { register u32 prev = base[0xABDA];  next_state = prev + 1; }
        goto store_state;
    }
    case 22:
        if (func_8006F0DC(0x40, 0) != 0) {
            next_state = 0xA;
            goto store_state;
        }
        break;
    case 23:
        {
            register u32 previous = base[0xABDA];

            base[0xABD8] = 0;

            next_state = previous + 1;
            goto store_state;
        }
    case 24: {
        register s32 result = func_801AE294(1);

        if (result == 1) goto case24_one;
        if (result != 2) goto done;
        next_state = 30;
        goto store_state;
case24_one:

        next_state = 20;
        goto store_state;
    }
    case 30:
        pair_product2 = base[0x8F20] * (base[0x8F20] - 1);
        if (base[0x8F22] == ((s32) (pair_product2 + (pair_product2 >> 0x1F)) >> 1)) {
            next_state = 0x32;
        } else {
            next_state = base[0xABDA] + 1;
        }
        base[0xABDA] = next_state;
        base[0xABD8] = 0;
        goto done;
    case 31:
        scratch[0x2A2] = 0x41;
        func_801A8CD0();
        {
            register u32 previous = base[0xABDA];

            D_801D8DFC = 1;
            base[0xABD8] = 0;

            base[0xABDA] = previous + 1;
        }
        goto done;
    case 32:
        selection = func_801ACE2C((D_801D8DFB != 0) * 2);
        switch (selection) {
        case 2:
            next_state = 0x23;
            goto store_state;
        case 1:
            if (reference_remainder((u32) base[0x8F22], (u32) base[0x8F20] >> 1) == 0) {
                next_state = 0x17;
            } else {
                { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            }
            goto store_state;
        case 3:
            scratch[0x29F] = 0;
            func_800171C4(0xFF);
            goto done;
        }
        break;
    case 33:
        if (func_8006F0DC(0x40, 0) != 0) {
            func_801C2064();
            func_801C19EC(func_801C2A3C);
            {
                register u32 previous = base[0xABDA];

                base[0xABD8] = 0;

                next_state = previous + 1;
                goto store_state;
            }
        }
        break;
    case 34:
        if (func_8006F07C(0x10) != 0) {
            next_state = 4;
            goto store_state;
        }
        break;
    case 35:
        if (func_8006F0DC(0x40, 0) != 0) {
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 36:
        D_801D8DFC = 1;
        D_801D8DFB = 0;
        func_800171FC(1);
        next_state = 0x28;
        goto store_state;
    case 40:
        func_8018E538();
        {
            register u32 previous = base[0xABDA];

            scratch[0x330] = 0;
            scratch[0x29F] = 0;
            D_801DA2F0 = 0;
            next_state = previous + 1;
            goto store_state;
        }
    case 41:
        if (func_80019B64(0xCA) != 0) {
            scratch[0x330] = 1;
            (*(u16 *)(base + 0xABD6)) = 0xFF;
            func_801A8CD0();
            { register u32 prev = base[0xABDA];  next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 42:
        func_800AB620(0x205);
        next_state = 1;
        goto store_state;
    case 50:
        func_800171FC(4);
        next_state = 0x32;
        goto store_state;
    }
    goto done;
store_state:
    base[0xABDA] = next_state;
done: ;
}

#else
#include "common.h"
extern u8 D_800FF748[], D_8010A322, D_801D8B18, D_801D8DFB, D_801D8DFC, D_801DA068, D_801DA069, D_801DA06A, D_801DA06B, D_801DA2F0, D_801DAE50;
extern s16 D_801DA5D0, D_801DA5D2, D_801DA5D4, D_801DA5D6;
extern u8 *D_801234E0[];
extern void func_800171C4(u32), func_800171FC(u32), func_800AB620(s32), func_8018E538(u32), func_801A8CD0(void), func_801A98F0(u8 *,s32), func_801A9C54(void), func_801C1CD4(u8), func_801C1D94(void), func_801C2064(void), func_801C20A8(void), func_801C2A3C(void), func_801C3150(void);
extern s32 func_80019B64(u8), func_8006F07C(u32), func_8006F0DC(u8,u8), func_801AB6E8(s32), func_801ACE2C(s32), func_801AE294(u8), func_801C16DC(u32);
extern void func_801C19EC(void (*)(void));
void func_801C0958(void) {
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    s32 sound;
    s32 confirmation;
    s32 selection;
    u32 pair_product;
    u32 pair_product2;
    u32 next_state;

    switch (D_8010A322) {
    case 0:
        D_801DA2F0 = 1;
        D_801D8B18 = 0;
        if (func_8006F0DC(0x40, 0) != 0) {
            func_801A98F0(D_801234E0[base[0x8F20]], base[0x8F22] - 1);
            func_801A9C54();
            {
                u8 *record = base + (base[0xABA0] * 0x24);
                register u32 value __asm__("$3") = record[0x8F26];
                record[0x8F26] = value + 1;
            }
            {
                u8 *record = base + (base[0xABA1] * 0x24);
                register u32 value __asm__("$3") = record[0x8F26];
                record[0x8F26] = value + 1;
            }
            D_801DA06B = 0;
            D_801DA069 = 0;
            D_801DA06A = 0;
            D_801DA068 = 0;
            D_801DA5D0 = 0;
            D_801DA5D2 = 0;
            D_801DA5D4 = 4;
            D_801DA5D6 = 4;
            func_801C1D94();
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
    default:
        goto done;
    case 1:
        func_801C2064();
        func_801C19EC(func_801C2A3C);
        {
            register u32 previous __asm__("$2") = base[0xABDA];
            __asm__ volatile("" : "=r"(previous) : "0"(previous), "r"(base));
            base[0xABD8] = 0;
            __asm__ volatile("" : : "r"(base));
            next_state = previous + 1;
            goto store_state;
        }
    case 2:
        if (func_8006F07C(0x10) != 0) {
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 3:
        pair_product = base[0x8F20] * (base[0x8F20] - 1);
        D_801DAE50 = 2;
        if (base[0x8F22] == ((s32) (pair_product + (pair_product >> 0x1F)) >> 1)) {
            D_801DAE50 = func_801AB6E8(0x60);
        }
        if (((u8) base[0x8F22] % (u32) ((u8) base[0x8F20] >> 1)) == 0) {
            func_801C1CD4((u8) base[0x8F23] >> 4);
            D_801DAE50 = func_801AB6E8(0x61);
        }
        if (D_801DAE50 == 2) {
            func_801AB6E8(-1);
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 4:
        if (func_801C16DC(0) == 2) {
            func_800AB620(0x528);
            base[0xABDA] = (u8) (base[0xABDA] + 1);
        } else {
            D_801DA2F0 = 1;
        }
        func_801C2A3C();
        goto done;
    case 5:
        if (func_8006F0DC(0x40, 0) != 0) {
            if (((u8) base[0x8F22] % (u32) ((u8) base[0x8F20] >> 1)) != 0) {
                func_8018E538(0);
                next_state = 0x1F;
            } else {
                next_state = 0xA;
            }
            goto store_state;
        }
        break;
    case 10:
        D_801DA2F0 = 1;
        func_801C1D94();
        func_801C20A8();
        func_801C19EC(func_801C3150);
        { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
        goto store_state;
    case 11:
        if (func_8006F07C(0x10) != 0) {
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 12:
        confirmation = func_801C16DC(1);
        if (confirmation == 1) goto case12_one;
        if (confirmation != 2) goto case12_other;
        sound = 0x528;
        goto case12_call;
case12_one:
        sound = 0x529;
case12_call:
        func_800AB620(sound);
        base[0xABDA] = (u8)(base[0xABDA] + 1);
        goto case12_end;
case12_other:
        D_801DA2F0 = 1;
case12_end:
        func_801C3150();
        goto done;
    case 13:
        if (func_8006F0DC(0x40,0) != 0) {
            register u32 one __asm__("$2") = 1;
            register u32 result __asm__("$3");
            result = D_801DAE50;
            if (result == one) goto case13_one;
            if (result != 2) goto done;
            next_state = 20;
            goto store_state;
case13_one:
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 14:
        func_801C2064();
        func_801C19EC(func_801C2A3C);
        {
            register u32 previous __asm__("$2") = base[0xABDA];
            __asm__ volatile("" : "=r"(previous) : "0"(previous), "r"(scratch));
            base[0xABD8] = 0;
            __asm__ volatile("" : : "r"(scratch));
            next_state = previous + 1;
            goto store_state;
        }
    case 15:
        {
            register s32 ready __asm__("$2") = func_8006F07C(0x10);
            if (ready != 0) { next_state = 4; __asm__ volatile("" : : "r"(next_state)); goto store_state; }
        }
        break;
    case 20:
        {
            register u32 previous __asm__("$2") = base[0xABDA];
            D_801DA2F0 = 0;
            base[0xABD8] = 0;
            next_state = previous + 1;
            goto store_state;
        }
    case 21: {
        register s32 result __asm__("$3") = func_801AE294(0);
        if (result == 1) goto case21_one;
        if (result != 2) goto done;
        next_state = 23;
        __asm__ volatile("" : : "r"(next_state));
        goto store_state;
case21_one:
        { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
        goto store_state;
    }
    case 22:
        if (func_8006F0DC(0x40, 0) != 0) {
            next_state = 0xA;
            goto store_state;
        }
        break;
    case 23:
        {
            register u32 previous __asm__("$2") = base[0xABDA];
            __asm__ volatile("" : "=r"(previous) : "0"(previous), "r"(base), "r"(scratch));
            base[0xABD8] = 0;
            __asm__ volatile("" : : "r"(base), "r"(scratch));
            next_state = previous + 1;
            goto store_state;
        }
    case 24: {
        register s32 result __asm__("$3") = func_801AE294(1);
        __asm__ volatile("" : "=r"(result) : "0"(result));
        if (result == 1) goto case24_one;
        if (result != 2) goto done;
        next_state = 30;
        goto store_state;
case24_one:
        __asm__ volatile("" : : "r"(base), "r"(scratch));
        next_state = 20;
        goto store_state;
    }
    case 30:
        pair_product2 = base[0x8F20] * (base[0x8F20] - 1);
        if (base[0x8F22] == ((s32) (pair_product2 + (pair_product2 >> 0x1F)) >> 1)) {
            next_state = 0x32;
        } else {
            next_state = base[0xABDA] + 1;
        }
        base[0xABDA] = next_state;
        base[0xABD8] = 0;
        goto done;
    case 31:
        scratch[0x2A2] = 0x41;
        func_801A8CD0();
        {
            register u32 previous __asm__("$3") = base[0xABDA];
            __asm__("" : "=r"(previous) : "0"(previous));
            D_801D8DFC = 1;
            base[0xABD8] = 0;
            __asm__ volatile("" : : "r"(previous), "m"(D_801D8DFC), "m"(base[0xABD8]));
            base[0xABDA] = previous + 1;
        }
        goto done;
    case 32:
        selection = func_801ACE2C((D_801D8DFB != 0) * 2);
        switch (selection) {
        case 2:
            next_state = 0x23;
            goto store_state;
        case 1:
            if (((u8) base[0x8F22] % (u32) ((u8) base[0x8F20] >> 1)) == 0) {
                next_state = 0x17;
            } else {
                { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            }
            goto store_state;
        case 3:
            scratch[0x29F] = 0;
            func_800171C4(0xFF);
            goto done;
        }
        break;
    case 33:
        if (func_8006F0DC(0x40, 0) != 0) {
            func_801C2064();
            func_801C19EC(func_801C2A3C);
            {
                register u32 previous __asm__("$2") = base[0xABDA];
                __asm__ volatile("" : "=r"(previous) : "0"(previous), "r"(base), "r"(scratch));
                base[0xABD8] = 0;
                next_state = previous + 1;
                goto store_state;
            }
        }
        break;
    case 34:
        if (func_8006F07C(0x10) != 0) {
            next_state = 4;
            goto store_state;
        }
        break;
    case 35:
        if (func_8006F0DC(0x40, 0) != 0) {
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 36:
        D_801D8DFC = 1;
        D_801D8DFB = 0;
        func_800171FC(1);
        next_state = 0x28;
        goto store_state;
    case 40:
        func_8018E538(0);
        {
            register u32 previous __asm__("$2") = base[0xABDA];
            __asm__("" : "=r"(previous) : "0"(previous));
            scratch[0x330] = 0;
            scratch[0x29F] = 0;
            D_801DA2F0 = 0;
            next_state = previous + 1;
            goto store_state;
        }
    case 41:
        if (func_80019B64(0xCA) != 0) {
            scratch[0x330] = 1;
            (*(u16 *)(base + 0xABD6)) = 0xFF;
            func_801A8CD0();
            { register u32 prev __asm__("$2") = base[0xABDA]; __asm__ volatile("" : "=r"(prev) : "0"(prev)); next_state = prev + 1; }
            goto store_state;
        }
        break;
    case 42:
        func_800AB620(0x205);
        next_state = 1;
        goto store_state;
    case 50:
        func_800171FC(4);
        next_state = 0x32;
        goto store_state;
    }
    goto done;
store_state:
    base[0xABDA] = next_state;
done: ;
}

#endif
