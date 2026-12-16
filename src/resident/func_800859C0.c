#include "common.h"
extern u8 D_800EF838, D_8010A322, D_8010A320, D_80108667, D_8010866B, D_8010A5B1;
extern u8 D_800CA5DC, D_800CA5DD, D_800CA5DE;
extern u8 D_8010A5A8[], D_800FF748[];
extern s32 func_8004FBC4(u32);
extern void func_800B53D8(u32);
extern void func_8004FE30(void);
extern void func_8004FEE8(u32);
extern s32 func_800188B4(s32);
extern void func_80017178(u32), func_800171C4(u32), func_800171FC(u32);
extern void func_800AB620(s32);

void func_800859C0(void)
{
    u8 *data = D_8010A5A8;
    u8 *bank = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u32 state = D_800EF838;
    u32 mode;
    u32 kind;
    u32 choice;
    if (state == 1) goto case1;
    if ((s32)state < 2) {
        if (state == 0) goto case0;
        goto finish;
    }
    if (state == 2) goto case2;
    goto finish;
case0:
        if (func_8004FBC4(0)) {
            *(u32 *)(scratch + 0x32C) = 0x400;
            func_800B53D8(0x400);
            func_8004FE30();
            D_800EF838++;
        }
        goto finish;
case1:
        func_8004FEE8(0xA0);
        mode = scratch[0x2E1];
        {
        u32 arg;
        if (mode == 1 || mode == 2) arg = 0xCA;
        else {
            /* The fixed register preserves gcc 2.7.2 argument scheduling. */
            register u32 option __asm__("$4") = D_8010A5B1;
            arg = ((option >> 2) & 3) + 0xC7;
        }
        if (func_800188B4(arg)) {
            D_8010A322 = 0;
            D_8010A320 = 0;
            D_800EF838++;
        }
        }
        goto finish;
case2:
        func_80017178(4);
        mode = scratch[0x2E1];
        if (mode == 1) goto modeOne;
        if (mode != 2) goto modeOther;
        {
            u32 flags;
            u32 top;
            func_800AB620(0x205);
            flags = D_80108667;
            top = flags >> 6;
            kind = flags;
            if (top & 1) {
                func_800171C4(0x22);
                func_800171FC(1);
                if (D_8010866B == 0) D_8010A322 = 50;
                else D_8010A322 = 100;
            } else {
                if ((kind & 15) == 0) {
                    func_800171C4(0x21);
                    func_800171FC(1);
                } else {
                    func_800171C4(0x23);
                    func_800171FC(3);
                }
                D_8010A322 = 0;
            }
            *(u16 *)(bank + 0xABD6) = 0;
            goto common;
        }
modeOne:
        {
            func_800AB620(0x205);
            func_800171C4(0x20);
            func_800171FC(1);
            D_8010A322 = 20;
            goto common;
        }
modeOther:
        func_800171C4(0);
common:
        D_800CA5DC = scratch[0x29A];
        D_800CA5DD = scratch[0x29B];
        D_800CA5DE = bank[0xABDA];
        choice = 0x30;
        if (*(s16 *)(data + 0xC) == 0) choice = 0x31;
        func_800171C4(choice);
        func_800171FC(0);
        bank[0xABDA] = 0;
        goto finish;
finish:
    return;
}
