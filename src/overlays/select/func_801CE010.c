/* SELECT transfer/menu state machine. Guest addresses and callbacks require
 * the native PS1 memory/ABI adapters when this code is run on a host.
 * Empty matching aids preserve initialized values and emit no instructions. */
#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define MATCH_ASM __asm__ volatile
#else
#define REG_BIND(name)
#define MATCH_ASM(...)
#endif

extern u8 D_800FF748[];
extern s32 func_8006EC80(s32);
extern void func_800AB620(s32);
extern s32 func_800ACEC8(void *, void *);
extern void func_800ACEE8(void *);
extern s32 func_800C5E4C(s32);
extern void func_80192594(s32);
extern s32 func_80192720(s32), func_80192848(s32);
extern void func_801929B4(s32);
extern s32 func_80193884(void);
extern void func_801942E0(s32, u8 *, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32);
extern s32 func_801C52E4(s32, s32, s32, u8 *, s32, s32);
extern s32 func_801CF6A8(s32), func_801CF760(s32);
extern s32 func_801CF918(void), func_801D08F0(u32);
extern u8 D_8010865C;
extern s8 D_80108666;
extern s16 D_8010A5A4;
extern u8 D_8010A5A8[];
extern s16 D_8010A5B4;
extern u8 *D_801D5844;
extern u8 *D_801D58C4[];
extern u8 *D_801D58DC;
extern u8 *D_801D58E0;
extern u8 *D_801D58E4;
extern u8 *D_801D58EC;
extern u8 *D_801D58F4;
extern u8 *D_801D58FC;
extern u8 *D_801D5910;
extern u8 *D_801D5920;
extern u8 *D_801D5964;
extern u8 D_801D59E8[];
extern u32 D_801D5A48;
extern s32 D_801D5A50;
extern u8 D_801D5A54;
extern u8 D_801D5D68;
extern s8 D_801D94D0;
extern u8 D_801DA055;
extern u8 D_801DA2C8[];
extern s32 D_801DADCC;

s32 func_801CE010(u8 arg0, s32 arg1) {
    s32 buttonsSnapshot;
    s32 transferFailure;
    s32 previous;
    s32 status;
    s32 progress;
    s32 messageIndex;
    s32 result;
    u16 counterC0;
    u16 counterE8;
    u16 counter20;
    u16 counter90;
    u16 counterA0;
    u16 buttons80;
    u16 buttonsB0;
    u16 buttonsE0;
    u16 buttonsF0;
    u8 retryCount;
    u32 nextMessageState;
    u32 nextProgressState;

    u8 *base;
    u8 *config;
    u8 *scratch;
    s32 savedFlags = arg1;
    s32 flags;
    s32 cancelMode;
    s32 cancelOne;
    s32 dispatchState;
    u8 openingFlags, oldState, oldBaseFlags;
    u8 finishedMode, confirmFlags;
    result = 0;
    {
        register s32 buttons REG_BIND("$4") = func_8006EC80(0);
        MATCH_ASM("" : "=r"(buttons) : "0"(buttons));
        buttonsSnapshot = buttons;
    }
    {
        register s32 copy REG_BIND("$17") = savedFlags;
        MATCH_ASM("" : "=r"(copy) : "0"(copy));
        flags = copy;
    }
    config = D_8010A5A8;
    base = D_800FF748;
    scratch = (u8 *)0x1F800000;
    dispatchState = D_801DA055;
    D_8010A5A4 = buttonsSnapshot;
    switch (dispatchState) {
    case 0x0:
        D_801DA055 = 0x10;
        /* fallthrough */
    case 0x10:
        openingFlags = base[0x8F14];
        D_801D5A50 = 0;
        if (openingFlags != 0) {
            oldState = D_801DA055;
            *(u16 *)(scratch + 0x294) = 0x3CU;
            D_801DA055 = oldState + 1;
            goto finish;
        } else {
            goto reset_transfer;
        }
    default:
        goto finish;
    case 0x11:
        if (func_801C52E4(1, 0xD0, 0x34, D_801D5844, -8, 0) & 0xFF) {
            D_801DA055 = 0x20;
        }
        *(u16 *)(scratch + 0x294) -= 1;
        goto finish;
    case 0x18:
        *(u16 *)(scratch + 0x294) = 0x30U;
        D_801DA055 = 0x20;
        goto finish;
    case 0x20:
        counter20 = *(u16 *)(scratch + 0x294);
        if (counter20 == 0) {
            previous = func_80192848(0);
            status = func_801CF6A8(previous);
            switch (status) {
            case 0x1:
                if (previous >= 0xE) {
                    messageIndex = 0x20;
                    if ((u32) (*(u8 *)(scratch + 0x29A) - 0x30) < 2U) {
                        nextMessageState = 0xE8;
                    } else {
                        messageIndex = 9;
                        goto message_B0;
                    }
                    goto show_selected_message;
                } else {
                    oldBaseFlags = base[0x8F14];
                    cancelMode = *(u8 *)(scratch + 0x29A);
                    base[0x8F14] = oldBaseFlags | 8;
                    if (cancelMode == 0x30) {
                        D_801DA055 = 0x40;
                    } else {
                        if (flags & 1) {
                            func_801942E0(0, D_801D58FC, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                        }
                        if (flags & 2) {
                            func_801942E0(1, D_801D58FC, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                        }
                        D_801DA055 = 0xF0;
                    }
                    goto finish;
                }
                break;
            case 0x11:
                if (*(u8 *)(scratch + 0x29A) != 0x30) {
                    D_801DA055 = 0x30;
                    goto finish;
                }
                {
                    if (flags & 1) {
                        func_801942E0(0, D_801D5910, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                    }
                    if (flags & 2) {
                        func_801942E0(1, D_801D5910, -0x9C, -0x10, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                    }
                    D_801DA055 = 0xE0;
                }
                goto finish;
            case -0x3:
                if (flags & 1) {
                    func_801942E0(0, D_801D58DC, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (flags & 2) {
                    func_801942E0(1, D_801D58DC, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                D_801DA055 = 0x70;
                goto finish;
            case -0x2:
                D_80108666 = 0;
                messageIndex = 8;
                if (!(arg0 & 0xFF)) {
                    messageIndex = 0xF;
                    nextMessageState = 0xA0;
                    goto show_selected_message;
                }
message_B0:
                nextMessageState = 0xB0;
show_selected_message:
                D_801DA055 = nextMessageState;
                if (flags & 1) {
                    func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (flags & 2) {
                    func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                *(u16 *)(scratch + 0x294) = 0;
                break;
            default:
                goto reset_transfer;
            }
        } else {
            *(u16 *)(scratch + 0x294) = counter20 - 1;
        }
        goto finish;
    case 0x30:
        if (D_8010865C != 0) {
            if (D_8010865C & 8) {
                register u8 *transfer REG_BIND("$16") = D_801D59E8;
                MATCH_ASM("" : : "r"(transfer));
                while (func_800ACEC8(transfer, D_801DA2C8) != 0) {
                    func_800ACEE8(transfer);
                }
            }
            D_801DA055 = 0x40;
            goto finish;
        }
        goto reset_transfer;
    case 0x40:
        messageIndex = 5;
        if (D_801D5D68 == 1) {
            messageIndex = 0x1A;
        }
        if (savedFlags & 1) {
            func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
        }
        if (savedFlags & 2) {
            func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
        }
        func_801929B4(0);
        D_801DADCC = func_801D08F0(base[0x8F14]);
        D_801DA055 = 0x50;
        D_801D5A48 = 0;
        goto finish;
    case 0x50:
        D_801D5A48 += 1;
        progress = func_801CF918();
        switch (progress) {
        case 0x0:
            break;
        case 0x1:
            func_801929B4(0);
            nextProgressState = D_801DA055 + 1;
            goto store_progress_state;
        default:
        case -0x1:
            func_800AB620(0x512);
            if (flags & 1) {
                func_801942E0(0, D_801D58EC, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58EC, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            /* Distinct empty tails retain the native callback/branch blocks. */
            MATCH_ASM("");
            nextProgressState = 0xB0;
            goto store_progress_state;
        case -0x2:
            base[0x8F1E] = 0;
            if (flags & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            MATCH_ASM("" : : "r"(flags));
            nextProgressState = 0xB0;
            goto store_progress_state;
        case -0x3:
            if (flags & 1) {
                func_801942E0(0, D_801D58DC, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58DC, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            nextProgressState = 0x70;
store_progress_state:
            D_801DA055 = nextProgressState;
            break;
        }
        if ((u32) (D_801DA055 - 0x50) >= 2U) {
            D_801D5A48 = 0;
        }
        goto finish;
    case 0x51:
        D_801D5A48 += 1;
        messageIndex = func_801CF760(1);
        switch (messageIndex) {
        case 0x0:
            break;
        case 0x1:
            D_801DA055 = 0;
            result = 1;
            break;
        default:
        case -0x4:
        case -0x3:
        case -0x1:
            func_800AB620(0x512);
            if (messageIndex == -4) {
                messageIndex = 0x25;
            } else {
                messageIndex = 0xA;
            }
            if (flags & 1) {
                func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            goto followup_rejected;
        case -0x2:
            base[0x8F1E] = 0;
            if (flags & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
followup_rejected:
            D_801DA055 = 0xB0;
            break;
        }
        if (D_801DA055 != 0x51) {
            D_801D5A48 = 0;
        }
        goto finish;
    case 0x70:
        func_80192594(0);
        while (func_80192720(0) == 0) {}
        D_801DA055 = 0x80;
        goto finish;
    case 0x80:
        if (func_80193884() != 0) {
            if (savedFlags & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (savedFlags & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            D_801DA055 = 0xB0;
            goto finish;
        }
        buttons80 = *(u16 *)(scratch + 0x234);
        if (buttons80 & 0x800) {
            func_800AB620(0x528);
            if (savedFlags & 1) {
                func_801942E0(0, D_801D58E0, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (savedFlags & 2) {
                func_801942E0(1, D_801D58E0, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            *(u16 *)(scratch + 0x294) = 8U;
            D_801DA055 = 0x90;
            goto finish;
        }
        if (buttons80 & 0x20) {
            func_800AB620(0x528);
            D_801DA055 = 0x10;
            goto finish;
        }
        if (buttons80 & 0x40) {
            func_800AB620(0x529);
            {
                /* Capture the actual compared byte before the real constant. */
                s32 cancelArg = arg0 & 0xFF;
                register s32 one REG_BIND("$18");
                MATCH_ASM("" : : "r"(cancelArg));
                one = 1;
                MATCH_ASM("" : "=r"(one) : "0"(one), "r"(cancelArg));
                cancelOne = one;
                messageIndex = 0xB;
                if (cancelArg == cancelOne) {
                    goto return_back;
                }
            }
            cancelMode = D_801D5D68;
            goto cancel_compare;
        }
        goto finish;
    case 0x90:
        counter90 = *(u16 *)(scratch + 0x294) - 1;
        *(u16 *)(scratch + 0x294) = counter90;
        if (!(counter90 & 0xFFFF)) {
            if (func_800C5E4C(0) == 1) {
                D_801DA055 = 0x10;
                goto finish;
            }
            *(u16 *)(scratch + 0x294) = 1U;
            retryCount = D_801D5A54 + 1;
            D_801D5A54 = retryCount;
            if ((u32) (retryCount & 0xFF) >= 4U) {
                D_801D5A54 = 0;
                func_800AB620(0x512);
                if (savedFlags & 1) {
                    func_801942E0(0, D_801D5964, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (savedFlags & 2) {
                    func_801942E0(1, D_801D5964, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                D_801D5A50 = 1;
                D_801DA055 = 0xB0;
                goto finish;
            }
        }
        goto finish;
    case 0xA0:
        if (buttonsSnapshot & 0xFFF) {
            func_800AB620(0x528);
            *(u16 *)(scratch + 0x294) = 0x78U;
        }
        counterA0 = *(u16 *)(scratch + 0x294) + 1;
        *(u16 *)(scratch + 0x294) = counterA0;
        if ((u32) (counterA0 & 0xFFFF) >= 0x79U) {
            goto reset_transfer;
        }
        goto finish;
reset_transfer:
        D_801DA055 = 0;
        result = 2;
        goto finish;
    case 0xB0:
        if (func_80193884() != 0) {
            if (savedFlags & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (savedFlags & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            D_801D5A50 = 0;
        }
        buttonsB0 = *(u16 *)(scratch + 0x234);
        if (buttonsB0 & 0x20) {
            func_800AB620(0x528);
            transferFailure = D_801D5A50;
            if (transferFailure == 1) {
                if (flags & 1) {
                    func_801942E0(0, D_801D58E0, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, transferFailure);
                }
                if (flags & 2) {
                    func_801942E0(1, D_801D58E0, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, transferFailure);
                }
                *(u16 *)(scratch + 0x294) = 8U;
                D_801D5A50 = 0;
                D_801DA055 = 0x90;
            } else {
                *(u16 *)(scratch + 0x294) = 0x20U;
                D_801DA055 = 0xC0;
            }
            goto finish;
        }
        if (buttonsB0 & 0x40) {
            func_800AB620(0x529);
            if ((*(u8 *)(scratch + 0x29A) & 0xFF) != 0x13) {
                if (((*(s16 *)(config + 12)) == 2) || (messageIndex = 0xB, (D_801D5D68 == 1))) {
                    messageIndex = 0x17;
                }
                if (flags & 1) {
                    func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (flags & 2) {
                    func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                goto cancel_wait;
            }
            goto return_back;
        }
        goto finish;
    case 0xC0:
        counterC0 = *(u16 *)(scratch + 0x294);
        if (counterC0 != 0) {
            *(u16 *)(scratch + 0x294) = counterC0 - 1;
            goto finish;
        }
        D_801DA055 = 0x10;
        goto finish;
    case 0xE0:
        if (func_80193884() == 0) {
            buttonsE0 = *(u16 *)(scratch + 0x234);
            if (buttonsE0 & 0x800) {
                func_800AB620(0x528);
                goto confirm_transfer;
            } else if (buttonsE0 & 0x20) {
                func_800AB620(0x528);
                D_801DA055 = 0x18;
                D_801D94D0 = 0x50;
                result = 8;
            } else if (buttonsE0 & 0x40) {
                func_800AB620(0x529);
                if (savedFlags & 1) {
                    func_801942E0(0, D_801D5920, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (savedFlags & 2) {
                    func_801942E0(1, D_801D5920, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                goto cancel_wait;
            }
        } else {
            D_801DA055 = 0xF0;
            goto finish;
        }
        goto finish;
    case 0xE8:
        if (buttonsSnapshot & 0xFFF) {
            func_800AB620(0x528);
            *(u16 *)(scratch + 0x294) = 0x78U;
        }
        counterE8 = *(u16 *)(scratch + 0x294) + 1;
        *(u16 *)(scratch + 0x294) = counterE8;
        if ((u32) (counterE8 & 0xFFFF) >= 0x79U) {
            if (*(u8 *)(scratch + 0x29A) == 0x31) {
                messageIndex = 0xB;
            } else {
                messageIndex = 0xD;
                if (D_8010A5B4 == 2) {
                    messageIndex = 3;
                }
            }
            if (flags & 1) {
                func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            *(u16 *)(scratch + 0x294) = 0U;
            if ((*(u8 *)(scratch + 0x29A) & 0xFF) == 0x30) {
                D_801D94D0 = 0x30;
                result = 2;
            } else {
                D_801DA055 = 0xA0;
                goto finish;
            }
        }
        goto finish;
    case 0xF0:
        if (func_80193884() != 0) {
            if (savedFlags & 1) {
                func_801942E0(0, D_801D58F4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58F4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            D_801DA055 = 0xB0;
            goto finish;
        }
        if (*(u16 *)(scratch + 0x234) & 0x800) {
            func_800AB620(0x528);
            D_801D5D68 = 1;
confirm_transfer:
            confirmFlags = D_8010865C;
            D_801DA055 = 0x30;
            D_8010865C = confirmFlags | 8;
            goto finish;
        }
        buttonsF0 = *(u16 *)(scratch + 0x234);
        if (buttonsF0 & 0x20) {
            func_800AB620(0x528);
            *(u16 *)(scratch + 0x294) = 0x30U;
            D_801DA055 = 0xC0;
            goto finish;
        }
        if (buttonsF0 & 0x40) {
            func_800AB620(0x529);
            messageIndex = 0xB;
            if ((*(u8 *)(scratch + 0x29A) & 0xFF) == 0x13) {
                goto return_back;
            }
            goto prepare_cancel;
return_back:
            return 3;
prepare_cancel:
            cancelMode = D_801D5D68;
            {
                register s32 one REG_BIND("$18") = 1;
                MATCH_ASM("" : "=r"(one) : "0"(one));
                cancelOne = one;
            }
cancel_compare:
            if (cancelMode == cancelOne) {
                messageIndex = 0x17;
            }
            if (flags & 1) {
                func_801942E0(0, D_801D58C4[messageIndex], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, cancelOne);
            }
            if (flags & 2) {
                func_801942E0(1, D_801D58C4[messageIndex], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, cancelOne);
            }
cancel_wait:
            *(u16 *)(scratch + 0x294) = 0U;
            D_801DA055 = 0xA0;
            goto finish;
        }
        goto finish;
    }
finish:
    if (result == 1) {
        finishedMode = D_801D5D68;
        base[0x8F14] = 0;
        *(s16 *)(config + 12) = 0;
        if (finishedMode == result) {
            D_801D5D68 = finishedMode + 1;
        }
    }
    return result;
}
