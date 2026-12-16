#include "common.h"

extern s32 func_8006F07C(u32);
extern void func_8004FE30(void), func_800171A0(void);
extern void func_8004FEE8(u32);
extern s32 func_800189F0(void), func_801CDB48(void);
extern void func_800AB620(s32), func_80017564(u32);
extern s32 func_800B6D78(void), func_800198E8(s32);
extern void func_80019564(u8 *, u32), func_801CD244(void);
extern u8 D_800FF748[];
extern u8 *D_801A6000[];
extern u8 phase_byte __asm__("0x1F80029A");

void func_80016F88(void)
{
    u32 phase = phase_byte;
    u8 *pool = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;

    /* The unsigned phase byte selects one of six handlers. */
    switch (phase) {
    case 0:
        if (func_8006F07C(0x10)) {
            scratch[0x2E4] = 0;
            pool[0x8F15] = 0;
            func_8004FE30();
            func_800171A0();
        }
        break;
    case 1:
        func_8004FEE8(0x150);
        if ((u8)func_800189F0()) {
            register u32 mode __asm__("$2");
            u32 special;
            func_800171A0();
            mode = scratch[0x2E1];
            special = 1;
            /* Preserve the low-byte comparison after the state advance. */
            __asm__("" : "=r"(mode), "=r"(special) : "0"(mode), "1"(special));
            if ((u8)mode == special && pool[0xABA8] == 0) {
                func_800171A0();
            } else {
                func_800B6D78();
            }
        }
        break;
    case 2:
        if (func_801CDB48()) {
            func_800AB620(0xE);
            func_800AB620(0xF);
            *(u16 *)(scratch + 0x294) = 0;
            func_800171A0();
            *(u32 *)(scratch + 0x198) = 0;
            *(u32 *)(scratch + 0x19C) = 1;
            /* Keep these stores before the branch to the common epilogue. */
            __asm__ volatile("" : : : "memory");
        }
        break;
    case 3: {
        u8 **group;
        func_800B6D78();
        func_80017564(0xE);
        group = D_801A6000;
        func_80019564(*group, 0);
        func_80017564(0xC4);
        func_80019564(*group, 0);
        func_800198E8(10);
        func_800171A0();
        break;
    }
    case 4:
        func_800B6D78();
        func_800AB620(0x202);
        func_800171A0();
        *(u32 *)(scratch + 0x19C) = 2;
        /* As in case 2, keep the state store outside the delay slot. */
        __asm__ volatile("" : : : "memory");
        break;
    case 5:
        func_801CD244();
        break;
    }
}
