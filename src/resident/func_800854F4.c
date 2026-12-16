#include "common.h"

/* Partial byte access views of existing PS1 storage, not complete layouts. */
extern u8 D_800FF748[];
extern u8 D_8010A5A8[];
extern u8 D_800EF838;
extern u8 D_800F109C;
extern u8 D_800CA5DC, D_800CA5DD, D_800CA5DE;

extern void func_80051810(void);
extern s32 func_8004FB68(u32);
extern void func_8001CDAC(u8, u16, u32, u16, u16, u8, u8, u16,
    u16, u16, u16, u8, u8, u8, u32, u16);
extern s32 func_8006F87C(u32, s32, s32, s32);
extern s32 func_800525A4(void);
extern s32 func_8006F934(u32, s32, s32, s32);
/* The five-position constructor ABI is observed at the call. Its current
 * body consumes low bytes in positions 1, 3, 4 and 5; position 2 is unused. */
extern void func_80071AF8(u32, u32, u32, u32, u32);
extern u8 *func_8001D004(u16);
extern s32 func_8006F4A8(u32, u32);
extern s32 func_80071D94(s32, s32);
extern s32 func_8006EF90(void);
extern void func_800AB620(s32);
extern void func_8006FCFC(u32);
extern s32 func_8004FBC4(u32);
extern void func_800B53D8(u32);
extern void func_8004FC54(u32);
extern void func_8002247C(void);
extern void func_8001722C(u32);
extern void func_800171C4(u32);
extern void func_800171FC(u32);
extern void func_8004FE30(void);
extern void func_8004FEE8(u32);
extern s32 func_800188B4(s32);
extern void func_80017178(u32);

/* State dispatcher; names and complete native APIs remain unrecovered.
 * Halfword/word views require the original mapped, aligned storage and the
 * packet selected by 0x68 must be writable through byte 0x2D. The input
 * helpers require the original controller-mode domain 0..4. Arithmetic on
 * byte/halfword state wraps through its unsigned store. Calls may mutate
 * aliased state, so retain the actual reloads, including the selection read
 * after 71AF8 and the phase read after each callback. */
void func_800854F4(void)
{
    u8 *bank = D_800FF748;
    u8 *stateData = D_8010A5A8;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *packet;
    u8 choice;
    s32 target;

    func_80051810();
    switch (D_800EF838) {
    case 0:
        if ((scratch[0x2E1] & 0xFF) == 4 && !func_8004FB68(0)) {
            break;
        }
        func_8001CDAC(1, 0x93, 0x40000000, 0, 0, 6, 0, 0x1000,
            0, 0, 0, 0x80, 0x80, 0x80, 0, 1);
        *(u16 *)(scratch + 0x294) = 0;
        D_800EF838++;
        break;
    case 1:
        if (func_8006F87C(1, 0x1000, 0x1000, 0x200)) {
            if (++*(u16 *)(scratch + 0x294) > 400U || func_800525A4()) {
                D_800EF838++;
            }
        }
        break;
    case 2:
        if (func_8006F934(1, 0x1000, 0, 0x400)) {
            D_800F109C = 0;
            func_80071AF8(5, 3, 0x83, 0x84, 0);
            if ((scratch[0x2E3] & 0xFF) == 3 && scratch[0x2F2] != 0) {
                packet = func_8001D004(0x68);
                *(u16 *)(packet + 0x12) = 0x4F;
                *(u16 *)(packet + 0x2A) = 0x4F;
                *(u16 *)(packet + 0x20) = 7;
                *(u16 *)(packet + 0x2C) = 7;
            }
            func_8006F4A8(2, D_800F109C * 18 + 0xFFDF);
            *(u16 *)(scratch + 0x294) = 0;
            D_800EF838++;
        }
        break;
    case 3:
        if ((*(u16 *)(scratch + 0x294))++ >= 8U && !func_80071D94(5, 3)) {
            D_800EF838++;
        }
        break;
    case 4:
        switch (func_8006EF90()) {
        case 0x4000:
            if (D_800F109C >= 2U) {
                goto wrapZero;
            }
            choice = ++D_800F109C;
            /* Measured value identity keeps this completed increment-store
             * separate from the wrap/decrement stores. It emits no code. */
            __asm__("" : "=r"(choice) : "0"(choice));
            func_8006F4A8(2, choice * 18 + 0xFFDF);
            func_800AB620(0x50D);
            break;
        wrapZero:
            choice = 0;
            goto storeChoice;
        case 0x1000:
            if (D_800F109C != 0) {
                choice = --D_800F109C;
                /* Same measured identity for the completed decrement-store. */
                __asm__("" : "=r"(choice) : "0"(choice));
            } else {
                choice = 2;
            storeChoice:
                D_800F109C = choice;
            }
            func_8006F4A8(2, choice * 18 + 0xFFDF);
            func_800AB620(0x50D);
            break;
        case 0x20:
        case 0x800:
            func_800AB620(0x528);
            D_800EF838++;
            break;
        }
        func_8006FCFC(0x36);
        break;
    case 5:
        if (func_8004FBC4(0)) {
            *(u32 *)(scratch + 0x32C) = 0x400;
            func_800B53D8(0x400);
            func_8004FC54(1);
            switch (D_800F109C) {
            case 0:
                func_800AB620(0xE);
                func_8002247C();
                func_8001722C(1);
                func_800171C4(0);
                break;
            case 1:
                scratch[0x29F] = 0;
                D_800EF838++;
                break;
            case 2:
                D_800EF838 = 0;
                func_800171FC(4);
                break;
            }
        }
        break;
    case 6:
        func_8004FE30();
        D_800EF838++;
        break;
    case 7:
        func_8004FEE8(0xA0);
        if (func_800188B4(((stateData[9] >> 2) & 3) + 0xC7)) {
            bank[0xABDA] = 0;
            bank[0xABD8] = 0;
            D_800EF838++;
        }
        break;
    case 8:
        func_800AB620(0x206);
        func_80017178(4);
        D_800CA5DC = 2;
        D_800CA5DD = 0x3C;
        D_800CA5DE = 0;
        target = 0x30;
        if (*(s16 *)(stateData + 0xC) == 0) {
            target = 0x31;
        }
        func_800171C4(target);
        func_800171FC(0);
        bank[0xABDA] = 0;
        break;
    }
}
