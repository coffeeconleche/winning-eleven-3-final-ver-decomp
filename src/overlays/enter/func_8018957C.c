#include "common.h"

#if defined(__GNUC__) && __GNUC__ == 2

extern u8 D_800FF748[];
extern u8 D_8010C2A2, D_800E7804, D_801918F4, D_801918F5;
extern s16 D_800E6B84;
extern u16 D_800E6B86;
extern s16 D_8018FDDC[], D_8018FDDE[], D_8018FDE0[], D_8018FDE2[], D_8018FDE4[];

extern void func_80017178(u32);
extern void func_800171DC(void);
extern void func_800171FC(u32);
extern void func_8001720C(void);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern void func_8001F53C(void);
extern void func_8004FAC0(s32, u32);
extern s32 func_8004FB68(u32);
extern s32 func_8004FBC4(u32);
extern void func_8004FC54(u32);
extern void func_80050888(u32);
extern s32 func_800525A4(void);
extern void func_80055974(void);
extern void func_8005ADE4(void);
extern s32 func_80070008(void);
extern void func_800AB620(s32);
extern void func_800B53D8(u32);
extern s32 func_8018A7C4(void);
extern void func_8018F380(void);

/* Helper results and scratch field meanings remain unknown. The scratch
 * addresses are explicit byte offsets; the angle view is sign-extended where
 * the original widens a halfword read. */
void func_8018957C(void)
{
    register u8 *base = D_800FF748;
    register u8 *scratch __asm__("$20") = (u8 *)0x1F800000;
    register s32 state __asm__("$3");
    u32 value;
    u32 mode;

    /* This overlay entry receives its dispatch selector in the incoming v1.
     * The empty output observes that actual register; the clobbers constrain
     * the save schedule and emit no instructions.  The reference interface
     * below supplies the same machine input explicitly. */
    __asm__("" : "=r"(state) : : "$18","$19","$21","$31");
    switch (state) {
    case 0: {
        register s32 i __asm__("$21");
        register u8 *p;
        __asm__("" : : "r"(state));
        D_801918F4 = 0x28;
        scratch[0x1EC] = 0;
        scratch[0x1E8] = 0;
        *(u32 *)(scratch + 0x198) = 4;
        scratch[0x2CE] = 0;
        *(u16 *)(base + 0xAC4C) = 0;
        base[0xAC4A] = 0;
        func_800AB620(0x51A);
        i = 0x17;
        func_8001F53C();
        p = base;
        do {
            *p = 0;
            i--;
            p += 1000;
        } while (i >= 0);
        mode = scratch[0x2E3] & 0xFF;
        switch (mode) {
        case 0:
            *(u32 *)(scratch + 0x1F0) = 0x7D80;
            *(u32 *)(scratch + 0x1F4) = -0x1600;
            *(u32 *)(scratch + 0x1FC) = -0x2800;
            *(u32 *)(scratch + 0x200) = -0x600;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0x2C0;
            break;
        case 1:
            *(u32 *)(scratch + 0x1F0) = 0x7F00;
            *(u32 *)(scratch + 0x1F4) = -0x1800;
            *(u32 *)(scratch + 0x1FC) = -0x2C00;
            *(u32 *)(scratch + 0x200) = -0x400;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0x200;
            break;
        case 2:
            *(u32 *)(scratch + 0x1F0) = 0x6400;
            *(u32 *)(scratch + 0x1F4) = -0x840;
            *(u32 *)(scratch + 0x1FC) = 0x2C00;
            *(u32 *)(scratch + 0x200) = -0xA00;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0x200;
            break;
        case 3:
            *(u32 *)(scratch + 0x1F0) = 0x4510;
            *(u32 *)(scratch + 0x1F4) = -0x7F0;
            *(u32 *)(scratch + 0x1FC) = -0x5510;
            *(u32 *)(scratch + 0x200) = 0x12F0;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0xD3;
            break;
        case 4:
            *(u32 *)(scratch + 0x1F0) = 0x289E;
            *(u32 *)(scratch + 0x1F4) = -0x1C0;
            *(u32 *)(scratch + 0x1FC) = -0x4FA7;
            *(u32 *)(scratch + 0x200) = -0xB70;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0x150;
            break;
        case 5:
            *(u32 *)(scratch + 0x1F0) = 0x1DAF;
            *(u32 *)(scratch + 0x1F4) = -0xE90;
            *(u32 *)(scratch + 0x1FC) = -0x4FA7;
            *(u32 *)(scratch + 0x200) = 0x2E0;
            *(u32 *)(scratch + 0x1F8) = 0;
            *(u32 *)(scratch + 0x204) = 0;
            *(u32 *)(scratch + 0x32C) = 0xC7;
            break;
        }        func_800B53D8(*(u32 *)(scratch + 0x32C));
        *(u16 *)(scratch + 0x294) = 0;
        func_80050888(1);
        if (scratch[0x298] == 3) {
            func_800171FC(0x20);
        } else {
            func_800171DC();
        }
        break;
    }
    case 1: {
        u16 counter = *(u16 *)(scratch + 0x294);
        *(u16 *)(scratch + 0x294) = counter + 1;
        if (counter < 5) break;
        if (func_8004FB68(0) && D_800E6B84 == 0) {
            func_800171DC();
        }
        break;
    }
    case 2: {
        s32 result;
        if (scratch[0x2E2] == 4) goto shared;
        result = func_80070008();
        if (result == 1) goto select;
        if (result == 2) goto shared;
        break;
    select:
        func_8004FAC0(0x10, 0);
        func_80017178(3);
        D_8010C2A2 = 0x10;
        break;
    shared:
        func_8005ADE4();
        func_8018F380();
        *(u32 *)(scratch + 0x2F8) = 0xFF;
        scratch[0x331] = 0;
        func_80055974();
        *(u16 *)(scratch + 0x294) = 0;
        func_800171DC();
        break;
    }
    case 3: {
        u16 counter = *(u16 *)(scratch + 0x294);
        *(u16 *)(scratch + 0x294) = counter + 1;
        if (counter >= 0x78 && func_8004FBC4(0)) {
            s32 arg;
            u8 result = func_8001E6B8(2);
            D_801918F5 = result;
            if (result != 0) {
                *(s32 *)(scratch + 0x1F4) = D_8018FDDC[(scratch[0x2E3] & 0xFF) * 5];
                *(u16 *)(scratch + 0x2EA) = D_8018FDDE[(scratch[0x2E3] & 0xFF) * 5];
                *(s32 *)(scratch + 0x200) = D_8018FDE0[(scratch[0x2E3] & 0xFF) * 5];
                *(s32 *)(scratch + 0x32C) = D_8018FDE2[(scratch[0x2E3] & 0xFF) * 5];
                {
                    register u16 val __asm__("$3");
                    val = D_8018FDE4[(scratch[0x2E3] & 0xFF) * 5];
                    *(u16 *)(scratch + 0x2E8) = val;
                }
                {
                    u32 m = scratch[0x2E3] & 0xFF;
                    scratch[0x2E7] = (m == 3) ? 6 : 4;
                }
                *(u32 *)(scratch + 0x1F0) = 0;
                *(u32 *)(scratch + 0x1F8) = 0;
                func_800B53D8(*(u32 *)(scratch + 0x32C));
                arg = 3;
            } else {
                mode = scratch[0x2E3] & 0xFF;
                switch (mode) {
                case 0:
                    *(s32 *)(scratch + 0x1F8) = -0x4800;
                    *(s32 *)(scratch + 0x1F0) = -0x5000;
                    *(s32 *)(scratch + 0x1F4) = -0x100;
                    *(s32 *)(scratch + 0x204) = 0x1800;
                    *(s32 *)(scratch + 0x1FC) = 0x2000;
                    *(s32 *)(scratch + 0x200) = -0x1000;
                    value = 0x400;
                    goto tail;
                case 1:
                case 2:
                    *(s32 *)(scratch + 0x1F8) = -0x4800;
                    *(s32 *)(scratch + 0x1F0) = -0x5000;
                    *(s32 *)(scratch + 0x1F4) = -0x100;
                    *(s32 *)(scratch + 0x204) = 0x400;
                    *(s32 *)(scratch + 0x1FC) = 0x2000;
                    *(s32 *)(scratch + 0x200) = -0x1000;
                    *(s32 *)(scratch + 0x32C) = 0x400;
                    break;
                case 3:
                    *(s32 *)(scratch + 0x1F0) = 0x4970;
                    *(s32 *)(scratch + 0x1F4) = -0x1094;
                    *(s32 *)(scratch + 0x1F8) = 0x1C29;
                    *(s32 *)(scratch + 0x1FC) = -0x44B0;
                    *(s32 *)(scratch + 0x200) = -0x32;
                    *(s32 *)(scratch + 0x204) = -0x3F20;
                    value = 0x112;
                    goto tail;
                case 4:
                    *(s32 *)(scratch + 0x1F0) = -0x8A9;
                    *(s32 *)(scratch + 0x1F4) = -0x150;
                    *(s32 *)(scratch + 0x1F8) = -0x31DE;
                    *(s32 *)(scratch + 0x1FC) = -0x6040;
                    *(s32 *)(scratch + 0x200) = -0xEC0;
                    *(s32 *)(scratch + 0x204) = 0x1311;
                    value = 0x2E0;
                    goto tail;
                case 5:
                    *(s32 *)(scratch + 0x1F0) = -0x1019;
                    *(s32 *)(scratch + 0x1F4) = -0xD70;
                    *(s32 *)(scratch + 0x1F8) = -0x31DE;
                    *(s32 *)(scratch + 0x1FC) = -0x5A80;
                    *(s32 *)(scratch + 0x200) = -0x14E0;
                    *(s32 *)(scratch + 0x204) = 0x2D91;
                    value = 0x127;
                tail:
                    *(s32 *)(scratch + 0x32C) = value;
                    break;
                }
                arg = 2;
            }
            func_80050888(arg);
            func_800B53D8(*(u32 *)(scratch + 0x32C));
            *(u16 *)(scratch + 0x294) = 0;
            func_800171DC();
        }
        if (func_800525A4()) scratch[0x29B] = 0xA;
        break;
    }
    case 4: {
        u16 counter = *(u16 *)(scratch + 0x294);
        if (counter < 5) {
            *(u16 *)(scratch + 0x294) = counter + 1;
            break;
        }
        if (D_801918F5 != 0) {
            s16 raw = *(u16 *)(scratch + 0x2E8);
            u8 divisor = scratch[0x2E7];
            s32 remainder = raw % divisor;
            s32 quotient = raw / divisor;
            register s32 q0 __asm__("$19") = quotient & 0xFF;
            s32 complement;
            register u8 q1;
            register s32 first __asm__("$17");
            s32 second;
            register s32 later;
            /* Preserve call order and reread each divisor and angle after
             * the preceding helper. Local bindings retain the measured
             * argument and result lifetimes. */
            { register s32 a __asm__("$4") = q0; register s32 result; __asm__("" : : "r"(a));
              result = func_8001E694(a, (s16)*(u16 *)(scratch + 0x2EA));
              complement = divisor - remainder;
              q1 = (quotient + 1) & 0xFF;
              { register s32 b __asm__("$4") = q1; register u32 h = *(u16 *)(scratch + 0x2EA);
                 first = result; second = func_8001E694(b,(s16)h); } }
            { register s32 product __asm__("$4") = first * complement;
              register s32 numerator __asm__("$2") = product + second * remainder;
              register s32 denominator = scratch[0x2E7];
              *(s32 *)(scratch + 0x1FC) = numerator / denominator; }
            later = func_8001E5A4(q0, (s16)*(u16 *)(scratch + 0x2EA));
            { register s32 a __asm__("$4") = q1; register u32 h = *(u16 *)(scratch + 0x2EA);
              register s32 keep __asm__("$16");
               keep = later;
              second = (keep * complement + func_8001E5A4(a, (s16)h) * remainder) / (s32)scratch[0x2E7]; }
            *(u16 *)(scratch + 0x2E8) = *(u16 *)(scratch + 0x2E8) + 1;
            *(s32 *)(scratch + 0x204) = second;
        }
        if (func_8004FB68(0)) {
            u16 old = *(u16 *)(scratch + 0x294);
            *(u16 *)(scratch + 0x294) = old + 1;
            if (old >= 0xF1 && D_800E6B86 == 0) {
                func_800171DC();
                scratch[0x29B] = 0x20;
            }
            if (func_800525A4()) scratch[0x29B] = 0x20;
        }
        break;
    }
    case 32:
        value = scratch[0x29B];
        base[0xABDA] = 0;
        scratch[0x29B] = value + 1;
        break;
    case 33:
        if (func_8018A7C4()) scratch[0x29B] = 0xA;
        break;
    case 10:
        if (scratch[0x298] == 3) {
            D_800E7804 = 1;
            scratch[0x298] = 3;
            D_8010C2A2 = 0xE;
        } else if (func_8004FBC4(0)) {
            *(u32 *)(scratch + 0x32C) = 0x400;
            func_800B53D8(0x400);
            func_8004FC54(1);
            func_8001720C();
        }
        break;
    }
}

#else
/* Reference receives v1, scratchpad and table; zero divisor aborts. */
#include <stdlib.h>
static u32 ref_read16(const u8 *p) { return (u32)p[0] | ((u32)p[1] << 8); }
static u32 ref_read32(const u8 *p) { return ref_read16(p) | (ref_read16(p + 2) << 16); }
static void ref_write16(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); }
static void ref_write32(u8 *p, u32 v) { ref_write16(p,v); ref_write16(p + 2,v >> 16); }
static s32 ref_sign16(u32 v) { return v < 0x8000U ? (s32)v : (s32)v - 0x10000; }
static s32 ref_signed32(u32 v) { return v <= 0x7FFFFFFFU ? (s32)v : -1 - (s32)(0xFFFFFFFFU-v); }
static s32 ref_divrem(s32 a, u32 b, int rem) { if (!b) abort(); return rem ? a % (s32)b : a / (s32)b; }


extern u8 D_800FF748[];
extern u8 D_8010C2A2, D_800E7804, D_801918F4, D_801918F5;
extern s16 D_800E6B84;
extern u16 D_800E6B86;


extern void func_80017178(u32);
extern void func_800171DC(void);
extern void func_800171FC(u32);
extern void func_8001720C(void);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern void func_8001F53C(void);
extern void func_8004FAC0(s32, u32);
extern s32 func_8004FB68(u32);
extern s32 func_8004FBC4(u32);
extern void func_8004FC54(u32);
extern void func_80050888(u32);
extern s32 func_800525A4(void);
extern void func_80055974(void);
extern void func_8005ADE4(void);
extern s32 func_80070008(void);
extern void func_800AB620(s32);
extern void func_800B53D8(u32);
extern s32 func_8018A7C4(void);
extern void func_8018F380(void);

/* Helper results and scratch field meanings remain unknown. The scratch
 * addresses are explicit byte offsets; the angle view is sign-extended where
 * the original widens a halfword read. */
void func_8018957C_reference(s32 state, u8 *scratch, const u8 *table)
{
    register u8 *base = D_800FF748;


    u32 value;
    u32 mode;
    switch (state) {
    case 0: {
        register s32 i;
        register u8 *p;
        D_801918F4 = 0x28;
        scratch[0x1EC] = 0;
        scratch[0x1E8] = 0;
        ref_write32(scratch + 0x198, 4);
        scratch[0x2CE] = 0;
        ref_write16(base + 0xAC4C, 0);
        base[0xAC4A] = 0;
        func_800AB620(0x51A);
        i = 0x17;
        func_8001F53C();
        p = base;
        do {
            *p = 0;
            i--;
            p += 1000;
        } while (i >= 0);
        mode = scratch[0x2E3] & 0xFF;
        switch (mode) {
        case 0:
            ref_write32(scratch + 0x1F0, 0x7D80);
            ref_write32(scratch + 0x1F4, -0x1600);
            ref_write32(scratch + 0x1FC, -0x2800);
            ref_write32(scratch + 0x200, -0x600);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0x2C0);
            break;
        case 1:
            ref_write32(scratch + 0x1F0, 0x7F00);
            ref_write32(scratch + 0x1F4, -0x1800);
            ref_write32(scratch + 0x1FC, -0x2C00);
            ref_write32(scratch + 0x200, -0x400);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0x200);
            break;
        case 2:
            ref_write32(scratch + 0x1F0, 0x6400);
            ref_write32(scratch + 0x1F4, -0x840);
            ref_write32(scratch + 0x1FC, 0x2C00);
            ref_write32(scratch + 0x200, -0xA00);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0x200);
            break;
        case 3:
            ref_write32(scratch + 0x1F0, 0x4510);
            ref_write32(scratch + 0x1F4, -0x7F0);
            ref_write32(scratch + 0x1FC, -0x5510);
            ref_write32(scratch + 0x200, 0x12F0);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0xD3);
            break;
        case 4:
            ref_write32(scratch + 0x1F0, 0x289E);
            ref_write32(scratch + 0x1F4, -0x1C0);
            ref_write32(scratch + 0x1FC, -0x4FA7);
            ref_write32(scratch + 0x200, -0xB70);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0x150);
            break;
        case 5:
            ref_write32(scratch + 0x1F0, 0x1DAF);
            ref_write32(scratch + 0x1F4, -0xE90);
            ref_write32(scratch + 0x1FC, -0x4FA7);
            ref_write32(scratch + 0x200, 0x2E0);
            ref_write32(scratch + 0x1F8, 0);
            ref_write32(scratch + 0x204, 0);
            ref_write32(scratch + 0x32C, 0xC7);
            break;
        }        func_800B53D8(ref_read32(scratch + 0x32C));
        ref_write16(scratch + 0x294, 0);
        func_80050888(1);
        if (scratch[0x298] == 3) {
            func_800171FC(0x20);
        } else {
            func_800171DC();
        }
        break;
    }
    case 1: {
        u16 counter = ref_read16(scratch + 0x294);
        ref_write16(scratch + 0x294, counter + 1);
        if (counter < 5) break;
        if (func_8004FB68(0) && D_800E6B84 == 0) {
            func_800171DC();
        }
        break;
    }
    case 2: {
        s32 result;
        if (scratch[0x2E2] == 4) goto shared;
        result = func_80070008();
        if (result == 1) goto select;
        if (result == 2) goto shared;
        break;
    select:
        func_8004FAC0(0x10, 0);
        func_80017178(3);
        D_8010C2A2 = 0x10;
        break;
    shared:
        func_8005ADE4();
        func_8018F380();
        ref_write32(scratch + 0x2F8, 0xFF);
        scratch[0x331] = 0;
        func_80055974();
        ref_write16(scratch + 0x294, 0);
        func_800171DC();
        break;
    }
    case 3: {
        u16 counter = ref_read16(scratch + 0x294);
        ref_write16(scratch + 0x294, counter + 1);
        if (counter >= 0x78 && func_8004FBC4(0)) {
            s32 arg;
            u8 result = func_8001E6B8(2);
            D_801918F5 = result;
            if (result != 0) {
                ref_write32(scratch + 0x1F4, ref_sign16(ref_read16(table + 0 + (u32)scratch[0x2E3] * 10U)));
                ref_write16(scratch + 0x2EA, ref_sign16(ref_read16(table + 2 + (u32)scratch[0x2E3] * 10U)));
                ref_write32(scratch + 0x200, ref_sign16(ref_read16(table + 4 + (u32)scratch[0x2E3] * 10U)));
                ref_write32(scratch + 0x32C, ref_sign16(ref_read16(table + 6 + (u32)scratch[0x2E3] * 10U)));
                {
                    register u16 val;
                    val = ref_sign16(ref_read16(table + 8 + (u32)scratch[0x2E3] * 10U));
                    ref_write16(scratch + 0x2E8, val);
                }
                {
                    u32 m = scratch[0x2E3] & 0xFF;
                    scratch[0x2E7] = (m == 3) ? 6 : 4;
                }
                ref_write32(scratch + 0x1F0, 0);
                ref_write32(scratch + 0x1F8, 0);
                func_800B53D8(ref_read32(scratch + 0x32C));
                arg = 3;
            } else {
                mode = scratch[0x2E3] & 0xFF;
                switch (mode) {
                case 0:
                    ref_write32(scratch + 0x1F8, -0x4800);
                    ref_write32(scratch + 0x1F0, -0x5000);
                    ref_write32(scratch + 0x1F4, -0x100);
                    ref_write32(scratch + 0x204, 0x1800);
                    ref_write32(scratch + 0x1FC, 0x2000);
                    ref_write32(scratch + 0x200, -0x1000);
                    value = 0x400;
                    goto tail;
                case 1:
                case 2:
                    ref_write32(scratch + 0x1F8, -0x4800);
                    ref_write32(scratch + 0x1F0, -0x5000);
                    ref_write32(scratch + 0x1F4, -0x100);
                    ref_write32(scratch + 0x204, 0x400);
                    ref_write32(scratch + 0x1FC, 0x2000);
                    ref_write32(scratch + 0x200, -0x1000);
                    ref_write32(scratch + 0x32C, 0x400);
                    break;
                case 3:
                    ref_write32(scratch + 0x1F0, 0x4970);
                    ref_write32(scratch + 0x1F4, -0x1094);
                    ref_write32(scratch + 0x1F8, 0x1C29);
                    ref_write32(scratch + 0x1FC, -0x44B0);
                    ref_write32(scratch + 0x200, -0x32);
                    ref_write32(scratch + 0x204, -0x3F20);
                    value = 0x112;
                    goto tail;
                case 4:
                    ref_write32(scratch + 0x1F0, -0x8A9);
                    ref_write32(scratch + 0x1F4, -0x150);
                    ref_write32(scratch + 0x1F8, -0x31DE);
                    ref_write32(scratch + 0x1FC, -0x6040);
                    ref_write32(scratch + 0x200, -0xEC0);
                    ref_write32(scratch + 0x204, 0x1311);
                    value = 0x2E0;
                    goto tail;
                case 5:
                    ref_write32(scratch + 0x1F0, -0x1019);
                    ref_write32(scratch + 0x1F4, -0xD70);
                    ref_write32(scratch + 0x1F8, -0x31DE);
                    ref_write32(scratch + 0x1FC, -0x5A80);
                    ref_write32(scratch + 0x200, -0x14E0);
                    ref_write32(scratch + 0x204, 0x2D91);
                    value = 0x127;
                tail:
                    ref_write32(scratch + 0x32C, value);
                    break;
                }
                arg = 2;
            }
            func_80050888(arg);
            func_800B53D8(ref_read32(scratch + 0x32C));
            ref_write16(scratch + 0x294, 0);
            func_800171DC();
        }
        if (func_800525A4()) scratch[0x29B] = 0xA;
        break;
    }
    case 4: {
        u16 counter = ref_read16(scratch + 0x294);
        if (counter < 5) {
            ref_write16(scratch + 0x294, counter + 1);
            break;
        }
        if (D_801918F5 != 0) {
            s32 raw = ref_sign16(ref_read16(scratch + 0x2E8));
            u32 divisor = scratch[0x2E7];
            s32 remainder = ref_divrem(raw, divisor, 1);
            s32 quotient = ref_divrem(raw, divisor, 0);
            u32 q0 = (u32)quotient & 0xFF, q1 = ((u32)quotient + 1U) & 0xFF;
            s32 complement = (s32)divisor - remainder;
            s32 first = func_8001E694(q0, ref_sign16(ref_read16(scratch + 0x2EA)));
            s32 second = func_8001E694(q1, ref_sign16(ref_read16(scratch + 0x2EA)));
            s32 numerator = ref_signed32((u32)first * (u32)complement + (u32)second * (u32)remainder);
            s32 result = ref_divrem(numerator, scratch[0x2E7], 0);
            ref_write32(scratch + 0x1FC, (u32)result);
            first = func_8001E5A4(q0, ref_sign16(ref_read16(scratch + 0x2EA)));
            second = func_8001E5A4(q1, ref_sign16(ref_read16(scratch + 0x2EA)));
            numerator = ref_signed32((u32)first * (u32)complement + (u32)second * (u32)remainder);
            result = ref_divrem(numerator, scratch[0x2E7], 0);
            ref_write16(scratch + 0x2E8, ref_read16(scratch + 0x2E8) + 1U);
            ref_write32(scratch + 0x204, (u32)result);
        }
        if (func_8004FB68(0)) {
            u16 old = ref_read16(scratch + 0x294);
            ref_write16(scratch + 0x294, old + 1);
            if (old >= 0xF1 && D_800E6B86 == 0) {
                func_800171DC();
                scratch[0x29B] = 0x20;
            }
            if (func_800525A4()) scratch[0x29B] = 0x20;
        }
        break;
    }
    case 32:
        value = scratch[0x29B];
        base[0xABDA] = 0;
        scratch[0x29B] = value + 1;
        break;
    case 33:
        if (func_8018A7C4()) scratch[0x29B] = 0xA;
        break;
    case 10:
        if (scratch[0x298] == 3) {
            D_800E7804 = 1;
            scratch[0x298] = 3;
            D_8010C2A2 = 0xE;
        } else if (func_8004FBC4(0)) {
            ref_write32(scratch + 0x32C, 0x400);
            func_800B53D8(0x400);
            func_8004FC54(1);
            func_8001720C();
        }
        break;
    }
}

#endif
