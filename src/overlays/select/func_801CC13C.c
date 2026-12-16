#include "common.h"

/* The reference configuration removes GCC 2.7.2's measured empty register
 * and ordering constraints while retaining the same byte operations.
 * Empty templates generate no instructions. The global byte aliases below
 * describe the existing adjacent bytes, not additional storage. */
#ifdef WE3_FUNC_801CC13C_REFERENCE
#define MATCH_REG(n)
#define MATCH_KEEP(x) ((void)0)
#define MATCH_KEEP_VOL(x) ((void)0)
#define MATCH_USE1(x) ((void)0)
#define MATCH_USE3(x,y,z) ((void)0)
#define MATCH_FENCE() ((void)0)
#define func_801CC13C func_801CC13C_reference
extern u8 D_801D8A28[];
#define STATE0 D_801D8A28[0]
#define byte_801D8A29 D_801D8A28[1]
#define byte_801D8A2A D_801D8A28[2]
#define byte_801D8A2B D_801D8A28[3]
#else
#define MATCH_REG(n) __asm__(n)
#define MATCH_KEEP(x) __asm__("" : "=r" (x) : "0" (x))
#define MATCH_KEEP_VOL(x) __asm__ __volatile__("" : "=r" (x) : "0" (x))
#define MATCH_USE1(x) __asm__ __volatile__("" : : "r" (x))
#define MATCH_USE3(x,y,z) __asm__("" : : "r" (x), "r" (y), "r" (z))
#define MATCH_FENCE() __asm__ __volatile__("" : : : "memory")
extern u8 D_801D8A28;
#define STATE0 D_801D8A28
extern u8 byte_801D8A29 __asm__("D_801D8A28+1");
extern u8 byte_801D8A2A __asm__("D_801D8A28+2");
extern u8 byte_801D8A2B __asm__("D_801D8A28+3");
#endif
typedef struct { u16 half[4]; u8 bytes[12]; } Fields20;
extern u8 D_800FF748[], D_8010A5A8[];

extern u8 D_801D429A, D_801D59A8, D_801D8D8C;
extern s8 D_801D8B14, D_801D8FB8, D_801D92BF, D_801D92F7;
extern u16 D_8010A5A4;
extern u8 *D_801D5844[], *D_801D58B0;
extern s32 D_801D59CC;
extern Fields20 D_801D8DA8;
extern u32 func_8006EE60(u32);
extern void func_800AB620(s32), func_801C3A6C(void), func_801C3EBC(u8);
extern void func_801941E0(u8,u32,Fields20 *,u8,u16,u8);
/* The native call passes full words; this helper consumes their low bytes
 * and halfwords. The reference uses the recovered callee parameter types. */
#ifdef WE3_FUNC_801CC13C_REFERENCE
extern void func_801942E0(u8,u8 *,u16,u16,u16,u8,u8,u8,u8,u8,u16,u8);
#else
extern void func_801942E0(s32,u8 *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
#endif
extern void func_801C4FE0(u32,u32,s32,s32,s32,s32,s32,s32,u8,u8,u8,u32,u32,u32,u8,u8,u8,u8);
extern s32 func_801C52E4(u32,s32,s32,u8 *,s32,s32), func_801D0A20(s32);

void func_801CC13C(void) {
    register u8 **source_ptr MATCH_REG("$18");
    u8 *packet;
    register s32 arg0 MATCH_REG("$4");
    register s32 arg2 MATCH_REG("$6");
    register s32 arg3 MATCH_REG("$7");
    s32 arg4;
    s32 arg9;
    s32 one;
    u8 mode;
    register s32 two MATCH_REG("$2");
    u8 temp_v0_2;

    u8 count1;
    u8 fade1;
    s32 temp_v0_4;
    s32 var_v0_4;
    register u8 choice MATCH_REG("$3");
    u8 temp_v0_3;
    register u8 var_v0 MATCH_REG("$2");

    u8 *base = D_800FF748;
    u8 *input = D_8010A5A8;
    Fields20 *fields;
    u8 *scratch = (u8 *)0x1F800000;
    u32 buttons;
    s32 selector;
    /* This callback may change the scratch selector. */
    buttons = func_8006EE60(0);
    selector = *(u8 *)0x1F80029B;
    fields = &D_801D8DA8;
    D_8010A5A4 = buttons;
    switch (selector) {
    case 0:
        scratch[0x2A2] = 0x84;
        D_801D8D8C = 0;
        D_801D429A = 0x80;
        STATE0 = 0U;
        MATCH_FENCE();
        var_v0 = scratch[0x29B];
        byte_801D8A29 = 4U;
        var_v0 += 1;
        goto block_69;
    case 1:
        func_801C4FE0(3, 0, 0, 0, 0xA8, 0x34, -0x78, -0xE, 0x20, 0x20, 0x60, 0x20, 0x20, 0x60, (s32) STATE0, (s32) byte_801D8A29, 0, 1);
        count1 = STATE0;
        fade1 = D_801D429A;
        count1 += 1;
        fade1 -= 8;
        STATE0 = count1;
        D_801D429A = fade1;
        func_801C3EBC(fade1 & 0xFF);
        if ((u8) D_801D429A < 0x41U) {
            var_v0 = scratch[0x29B];
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 2:
        arg0 = 0;
        arg2 = -0x9C;
        /* Reload the pointer after the first submission. */
        source_ptr = &D_801D58B0;
        MATCH_KEEP(source_ptr);
        arg3 = 0x3E;
        arg4 = 0x138;
        arg9 = 3;
        MATCH_USE3(arg3, arg4, arg9);
        packet = *source_ptr;
        MATCH_KEEP(packet);
        one = 1;
        MATCH_USE1(one);
        D_801D92F7 = 0;
        func_801942E0(arg0, packet, arg2, arg3, arg4, 0, 0, 0, 0, arg9, one, one);
        arg0 = 1;
        MATCH_KEEP(arg0);
        arg2 = -0x80;
        arg3 = -0x12;
        MATCH_USE3(arg0, arg2, arg3);
        packet = *source_ptr;
        func_801942E0(arg0, packet, arg2, arg3, 0x100, 3, 0, 5, 0, 0xC, one, one);
        fields->half[2] = 0xA8;
        fields->half[3] = 0x34;
        fields->bytes[0] = 0x20;
        fields->bytes[1] = 0x20;
        fields->half[1] = 0;
        fields->half[0] = 0;
        fields->bytes[2] = 0x60;
        func_801941E0(1, 0, fields, 0, 3, one);
        D_801D8B14 = 1;
        var_v0 = scratch[0x29B];
        var_v0 += 1;
        goto block_69;
    case 3:
        switch (D_8010A5A4) {
        case 0x8000:
            if (D_801D8D8C != 1) {
                func_800AB620(0x50D);
            }
            D_801D8D8C = 1;
            return;
        case 0x2000:
            if (D_801D8D8C != 0) {
                func_800AB620(0x50D);
            }
            D_801D8D8C = 0;
            return;
        case 0x20:
            func_800AB620(0x528);
            D_801D8B14 = 0;
            scratch[0x29B] = 7;
            byte_801D8A2B = (u8) D_801D8D8C;
            D_801D59A8 = D_801D8D8C;
            byte_801D8A2A = (u8) (D_801D8D8C + 0x1C);
            return;
        case 0x40:
            func_800AB620(0x529);
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 4:
        D_801D8FB8 = 0;
        D_801D92BF = 0;
        D_801D8B14 = 0;
        STATE0 = (u8) byte_801D8A29;
        temp_v0_2 = byte_801D8A29;
        func_801C4FE0(3, 0, 0, 0, 0xA8, 0x34, -0x78, -0xE, 0x20, 0x20, 0x60, 0x20, 0x20, 0x60, (u8)temp_v0_2, (u8)temp_v0_2, 0, 1);
        var_v0 = scratch[0x29B];
        MATCH_KEEP_VOL(var_v0);
        var_v0 += 1;
        goto block_69;
    case 5:
        func_801C4FE0(3, 0, 0, 0, 0xA8, 0x34, -0x78, -0xE, 0x20, 0x20, 0x60, 0x20, 0x20, 0x60, (s32) STATE0, (s32) byte_801D8A29, 0, 1);
        if (STATE0 != 0) {
            STATE0 = (u8) (STATE0 - 1);
        }
        temp_v0_3 = D_801D429A + 8;
        D_801D429A = temp_v0_3;
        func_801C3EBC(temp_v0_3 & 0xFF);
        if ((u8) D_801D429A >= 0x80U) {
            D_801D92F7 = 0;
            var_v0 = scratch[0x29B];
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 6:
        scratch[0x2A2] = 0;
        func_801C3A6C();
        base[0xABDA] = 0;
        scratch[0x29B] = 3;
        scratch[0x29A] = 0x10;
        return;
    case 7:
        if (func_801C52E4(1, 0xA8, 0x34, D_801D5844[byte_801D8A2A], -0x10, 3) & 0xFF) {
            D_801D8D8C = 2;
            MATCH_FENCE();
            D_801D8B14 = 1;
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 8:
        switch (D_8010A5A4) {
        case 0x8000:
            if (D_801D8D8C != 3) {
                func_800AB620(0x50D);
            }
            D_801D8D8C = 3;
            return;
        case 0x2000:
            if (D_801D8D8C != 2) {
                func_800AB620(0x50D);
            }
            D_801D8D8C = 2;
            return;
        case 0x20:
            func_800AB620(0x528);
            mode = D_801D8D8C;
            two = 2;
            if (mode == two) {
                var_v0 = 4;
            } else {
                var_v0 = 0xA;
            }
            scratch[0x29B] = var_v0;
            D_801D8B14 = 0;
            return;
        case 0x40:
            func_800AB620(0x529);
            var_v0 = 4;
            goto block_69;
        }
        break;
    case 10:
        scratch[0x29B] += 1;
        /* fallthrough */
    case 11:
        temp_v0_4 = func_801D0A20(byte_801D8A2B);
        D_801D59CC = temp_v0_4;
        /* The seven entries cover -4 through 2; zero returns and two
         * shares the out-of-range path. */
        switch (temp_v0_4) {
        case 1:
            if (D_801D59A8 == 0) {
                *(u16 *)(input + 0xC) = 0;
                base[0x8F14] = 0U;
                byte_801D8A2A = 0x10U;
            } else {
                *(u16 *)(input + 0xC) = 0;
                byte_801D8A2A = 0xFU;
                base[0x8F14] = (u8) (base[0x8F14] | 3);
            }
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        case 0:
            return;
        case 2:
        default:
            if (D_801D59A8 == 0) {
                var_v0 = 0x1E;
            } else {
                MATCH_FENCE();
                var_v0 = 0x1A;
            }
            byte_801D8A2A = var_v0;
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        case -1:
            byte_801D8A2A = 0x16U;
            var_v0 = scratch[0x29B];
            var_v0 += 1;
            goto block_69;
        case -4:
            byte_801D8A2A = 0x17U;
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        case -2:
            base[0x8F1E] = 0;
            MATCH_FENCE();
            byte_801D8A2A = 0x18U;
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        case -3:
            byte_801D8A2A = 0x19U;
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 12:
        choice = byte_801D8A2A;
        var_v0_4 = choice - 0x19;
        if ((u32) var_v0_4 >= 2U) {
            MATCH_KEEP(choice);
            MATCH_USE1((u32)choice);
            var_v0_4 = 0x1E;
            if ((choice & 0xFF) == var_v0_4) {
                var_v0_4 = -0x10;
            } else {
                var_v0_4 = -8;
            }
        } else {
            var_v0_4 = -0x10;
        }
        if (func_801C52E4(1, 0xA8, 0x34, D_801D5844[byte_801D8A2A], var_v0_4, 2) & 0xFF) {
            var_v0 = scratch[0x29B];
            MATCH_KEEP_VOL(var_v0);
            var_v0 += 1;
            goto block_69;
        }
        break;
    case 13:
        if (D_8010A5A4 & 0xFFF) {
            func_800AB620(0x529);
            byte_801D8A2A = 0x79U;
        }
        if (D_801D59CC == 1) {
            byte_801D8A2A = (u8) (byte_801D8A2A + 1);
        }
        if ((u8) byte_801D8A2A < 0x79U) return;
        var_v0 = 4;
        goto block_69;
    default:
        return;
block_69:
        scratch[0x29B] = var_v0;
        return;
    }
}
