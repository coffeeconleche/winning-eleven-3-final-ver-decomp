#include "common.h"

/* Guest scalar/record views; full historical object and SDK types are provisional.
 * GNU label addresses represent the native 94-slot dispatch table. The bound
 * precedes every computed target load. Empty constraints preserve initialized
 * actual value epochs; three basic fences preserve native state transitions.
 * Unsigned shifts avoid signed-left-shift overflow in the fixed-point projection. */

extern void func_800A9568(void), func_800A95C0(void), func_800A95E8(void);
extern void func_800AA7C4(void), func_800AA9E8(void), func_800AAAD8(void);
extern void func_800AB620(s32), func_800ABC34(void), func_800AC074(void);
extern void func_800AC084(u32), func_800AC160(u32);
extern void func_800ACC80(void), func_800ACD08(void);
extern u32 func_800B6FCC(u32, void *);
extern s32 func_800B6FEC(u32, u8 *);
extern u32 func_800B7034(u32, void *, u8 *);
extern void func_800BCC58(u32, s32, s32), func_800C39B8(u32, s32);
extern u8 D_800CE9D0[], D_800CE9D4[];
extern s32 D_800E6A8C;
extern s32 D_800E6AAC;
extern s32 D_800E6AB0;
extern s32 D_800E6AB4;
extern u8 D_800E6ABA;
extern u16 D_800E6AD6;
extern s16 D_800E6ADC;
extern u8 D_800E6AEA;
extern volatile u8 D_800E6AF0;
extern u8 D_800E6AF1;
extern u8 D_800E6AF8;
extern u8 D_800E6AF9;
extern  u8 D_800E6B00;
extern s32 D_800E6B0C;
extern s16 D_800E6B16;
extern s16 D_800E6B28;
extern s16 D_800E6B44;
extern s16 D_800E6B4C;
extern s16 D_800E6B58;
extern s16 D_800E6B6C;
extern u16 D_800E6B76;
extern s32 D_800E6B9C;
extern s8 D_800E6BA0;
extern s16 D_800E6BA4;
extern volatile u16 D_800E6BB2;
extern u8 D_800E6BD8;
extern s32 D_8010CDDC;

void func_800AC27C(void) {
    static void * const stateTargets[94] __asm__("$Ldispatch") = {
        &&state_0, &&state_1, &&finished, &&state_3, &&state_4, &&state_5,
        &&state_6, &&state_7, &&state_8, &&finished, &&state_10, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&state_20, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&state_30, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&state_40, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&state_60, &&state_61, &&state_62, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&state_60, &&state_61, &&state_62, &&state_71,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&state_80, &&finished, &&finished, &&finished,
        &&finished, &&finished, &&finished, &&finished, &&finished, &&finished,
        &&state_90, &&state_91, &&state_92, &&state_93,
    };
    u8 commandParameters[32];
    void *stateTarget;
    register u8 *resultAddress __asm__("$6");
    void *statusAddress;
    register s32 signedVolume __asm__("$3"), product __asm__("$3");
    s32 leftProduct, rightProduct;
    s32 timerWord, timerValue;
    register s32 multiplier __asm__("$4"), copyMultiplier;
    register s32 initialVolume __asm__("$3");
    s32 adjustedProduct;
    s32 volumeArgument, commandResult;
    register u32 rawVolume __asm__("$2"), selected;
    register s32 nextVolume, nextState __asm__("$2");

    if (D_800E6B0C >= 0x3C) {
        D_800E6B0C = 0;
        D_800E6B9C = (u32) D_800E6B9C + 1;
    } else {
        D_800E6B0C = (u32) D_800E6B0C + (u32) D_8010CDDC;
    }
    func_800C39B8(1, D_800E6A8C);
    func_800AA7C4();
    func_800AA9E8();
    if (D_800E6AB0 == 0) {
        D_800E6AAC = (u32) D_8010CDDC * 5 + (u32) D_800E6AAC;
    }
    if (D_800E6AEA == 0) {
        timerValue = D_800E6B4C;
        if ((u32) timerValue >= 94) return;
        __asm__("" : : "r"(timerValue));
        rawVolume = (u32) timerValue * 4;

        stateTarget = ((void * const *) ((u8 *) stateTargets + rawVolume))[0];
        __asm__("" : : "r"(stateTarget));
        goto *stateTarget;
        {
    state_20:
            if (func_800B6FCC(1, 0) == 2) {
                if ((selected = D_800E6B76) >= 0x300U) {
                    func_800AC160(selected);
                    return;
                }
                if (selected >= 0x200U) {
                    func_800AC084(selected);
                    return;
                }
                D_800E6B4C = 0;
                return;
            }
            goto transfer_pending;
    state_10:
            if (func_800B6FCC(1, 0) != 2) {
                goto audio_pending;
            }
            goto completed_hook;
    state_5:
            rawVolume = D_800E6AD6 - 8;
            selected = rawVolume;
            D_800E6AD6 = rawVolume;

            rawVolume <<= 16;

            signedVolume = (s32) rawVolume >> 16;
            if (signedVolume <= 0) {
                D_800E6ADC = 0;
                D_800E6AD6 = 0;
                if (func_800B6FCC(1, 0) == 2) {
                    func_800A95E8();
                    D_800E6B4C = 0xA;
                    return;
                }
                goto transfer_pending;
            }
            goto copy_volume;
    state_90:
            timerValue = D_800E6B0C;

            if (timerValue == 0x1E) {
                commandResult = func_800B7034(1, 0, (u8 *) &D_800E6AF0);
            } else {
                commandResult = -1;
            }
            if (commandResult == 1) {
                __asm__("");
                D_800E6B4C = 3;
                nextState = 0x5B;
                goto reset_counter_state;
            }
            goto finished;
    state_91:
            rawVolume = D_800E6BB2;
            timerValue = (u16) D_8010CDDC;
            __asm__("" : : "r"(rawVolume));
            rawVolume += timerValue;

            D_800E6BB2 = rawVolume;
            rawVolume = D_800E6BB2;
            if (rawVolume >= 0xB5U) {
                __asm__("");
                D_800E6BB2 = 0;
                D_800E6BA0 = 0;
                D_800E6B4C = 0x5C;
                return;
            }
            goto finished;
    state_92:
            if (func_800B6FCC(1, 0) == 2) {
                func_800B7034(1, 0, (u8 *) &D_800E6AF0);
                D_800E6B4C = 0x5D;
                return;
            }
            goto transfer_pending;
    state_93:
            D_800E6BB2 = 0;
            D_800E6B00 = 0;
            D_800E6B4C = 8;
            return;
    state_8:
            func_800AB620(0x520);
            D_800E6B28 = 0;
            rawVolume = (s16) D_800E6AD6;

            initialVolume = (s32) rawVolume;
            if ((s32) rawVolume <= 0) {
                D_800E6ADC = 0;
                D_800E6AD6 = 0;
                if (func_800B6FCC(1, (void *) &D_800E6AF0) == 2) {
                    func_800A95E8();
                    nextState = 0x14;
    reset_counter_state:
                    D_800E6BB2 = 0;
                    D_800E6B4C = nextState;
                    return;
                }
                goto transfer_pending;
            }

            nextVolume = initialVolume - 8;
            D_800E6AD6 = (u16) nextVolume;
            D_800E6ADC = nextVolume;
            signedVolume = (s16) nextVolume;
            multiplier = D_800E6B6C;
            product = signedVolume * multiplier;
            adjustedProduct = product;
            if (product < 0) adjustedProduct = product + 127;
            adjustedProduct = (u32) adjustedProduct << 9;
            volumeArgument = adjustedProduct >> 16;
            func_800BCC58(0, volumeArgument, volumeArgument);
            return;
    state_4:
            timerWord = D_800E6BA4;

            __asm__("" : "=r"(timerValue) : "0"(timerWord));
            if (timerWord < 0x65) {
                timerWord = timerValue + 1;

                D_800E6BA4 = timerWord;
            }
            if (D_800E6BA4 == 0x3C) {
                func_800ABC34();
                D_800E6B28 = 1;
            }
            if (D_800E6BA4 >= 0x5A) {
                D_800E6B28 = 1;
                if (func_800B6FCC(1, (void *) &D_800E6AF0) == 2) {
                    if (!(D_800E6B0C & 3)) {
                        func_800ABC34();
                    }
                    D_800E6B44 = D_800E6B76 - 0x1FE;
                }
                if (func_800B6FEC(1, 0) == 4) {
                    selected = D_800E6B76;
                    rawVolume = selected - 0x200;
                    __asm__("" : : "r"(rawVolume));
                    rawVolume = (D_800CE9D4 + 3)[(s32) rawVolume * 6];

                    if (rawVolume == 0) {
                        func_800AC084(D_800E6B76);
                    } else {
                        D_800E6B4C = 0;
                        func_800A95E8();
                        D_800E6B76 = 0;
                    }
                }
            }
            if (D_800E6BD8 == 1) {
                D_800E6B4C = 0x45;
                return;
            }
    state_3:
            rawVolume = D_800E6B16;

            timerValue = (s32) rawVolume;
            if ((s32) rawVolume != 0) {

                rawVolume = D_800E6AD6 - timerValue;
                D_800E6AD6 = rawVolume;
                if ((s16) rawVolume <= 0) {
                    D_800E6AD6 = 0;
                    D_800E6B16 = 0;
                    func_800A95E8();
                    D_800E6B4C = 0;
                    D_800E6B76 = 0;
                }
                rawVolume = D_800E6AD6;
                multiplier = D_800E6B6C;
                __asm__("" : : "r"(rawVolume));
                signedVolume = (s16) rawVolume;
                product = signedVolume * multiplier;
                D_800E6ADC = rawVolume;
                adjustedProduct = product;
                if (product < 0) adjustedProduct = product + 127;
                adjustedProduct = (u32) adjustedProduct << 9;
                volumeArgument = adjustedProduct >> 16;
                func_800BCC58(0, volumeArgument, volumeArgument);
            }
    state_1:
            rawVolume = (s16) D_800E6AD6;
            multiplier = D_800E6B6C;

            leftProduct = (s32) rawVolume * multiplier;
            if (leftProduct < 0) leftProduct += 127;
            rawVolume = D_800E6ADC;

            rightProduct = (s32) rawVolume * multiplier;
            adjustedProduct = (u32) leftProduct << 9;

            volumeArgument = adjustedProduct >> 16;
            if (rightProduct < 0) rightProduct += 127;
            func_800BCC58(0, volumeArgument, (s32) ((u32) rightProduct << 9) >> 16);
            if ((D_800E6B4C != 4) && (D_800E6AB0 == 1)) {
                multiplier = 1;
                resultAddress = &D_800E6AF8;

                func_800B7034(multiplier, commandParameters, resultAddress);
                statusAddress = &D_800E6AF8;

                func_800B6FCC(1, statusAddress);
                if (D_800E6AF8 != 0) {
                    D_800E6AF0 = D_800E6AF8;
                    D_800E6AF1 = D_800E6AF9;
                    if ((u8) D_800E6AF0 >= 0x10U) {
                        D_800E6B58 = 0xFF;
                    }
                }
                if (D_800E6AF8 & 0x40) {
                    D_800E6B00 += 1;
                } else if (D_800E6AF8 & 0x20) {
                    D_800E6B00 = 0;
                    D_800E6AAC = 0;
                    D_800E6AB0 = 0;
                }
                if ((u8) D_800E6B00 >= 0x2EU) {
                    if (D_800E6B4C == 3) {
                        D_800E6B4C = 0x5A;
                        D_800E6AB0 = 0;
                    } else {
                        D_800E6B4C = 0;
                        D_800E6B00 = 0;
                        func_800AC074();
                    }
                }
            }
            if ((D_800E6BD8 == 1) || (D_800E6ABA == 1)) {
                if (D_800E6B4C != 4) {
                    rawVolume = D_800E6AD6 - 0x10;
                    D_800E6AD6 = rawVolume;
                    if ((s16) rawVolume <= 0) {
                        D_800E6AD6 = 0;
                        D_800E6ABA = 0;
                        D_800E6AB0 = 0;
                        D_800E6B4C = 0;
                        func_800A95E8();
                    }
                    rawVolume = D_800E6AD6;
                    multiplier = D_800E6B6C;
                    __asm__("" : : "r"(rawVolume));
                    signedVolume = (s16) rawVolume;
                    product = signedVolume * multiplier;
                    D_800E6ADC = rawVolume;
                    adjustedProduct = product;
                    if (product < 0) adjustedProduct = product + 127;
                    adjustedProduct = (u32) adjustedProduct << 9;
                    volumeArgument = adjustedProduct >> 16;
                    func_800BCC58(0, volumeArgument, volumeArgument);
                }
            }
            if (D_800E6B4C == 1) {
                if ((D_800E6AB4 <= D_800E6AAC) && (D_800E6BD8 == 0)) {
                    D_800E6B4C = 0;
                    goto completed_hook;
                }
                return;
    completed_hook:
                func_800AC074();
                return;
            } else if (D_800E6B4C == 3) {
                if (D_800E6AB4 <= D_800E6AAC) {
                    D_800E6B4C = 0;
                    D_800E6B58 = 0;
                    selected = D_800E6B76;
                    rawVolume = selected - 0x300;
                    __asm__("" : : "r"(rawVolume));
                    rawVolume = (D_800CE9D0 + 1)[(s32) rawVolume * 0xC];

                    if (rawVolume == 0) {
                        D_800E6AB0 = 1;
                        func_800AC160(D_800E6B76);
                        return;
                    }
                    goto stop_audio;
                }
            }
            return;
    state_6:
            if (func_800B6FCC(1, 0) == 2) {
                func_800A95E8();
                D_800E6B4C = 7;
                return;
            }
            goto transfer_pending;
    state_7:
            if (func_800B6FCC(1, 0) != 2) {
                goto transfer_pending;
            }
            goto completed_hook;
    state_30:
            if (func_800B6FCC(1, 0) == 2) {
                D_800E6B00 = 0;
                func_800A95C0();
                D_800E6B4C = 0x28;
                return;
            }
            goto transfer_pending;
    state_40:
            if (func_800B6FCC(1, 0) == 2) {
                func_800A9568();
                rawVolume = (s16) D_800E6AD6;
                multiplier = D_800E6B6C;

                product = (s32) rawVolume * multiplier;
                nextState = 3;

                D_800E6B4C = nextState;
                goto stereo_volume;
            }
            goto transfer_pending;
    transfer_pending:
            func_800ACD08();
            return;
    state_60:
    state_68:
            rawVolume = D_800E6AD6 - 0xC;
            selected = rawVolume;
            D_800E6AD6 = rawVolume;

            rawVolume <<= 16;

            signedVolume = (s32) rawVolume >> 16;
            if (signedVolume < 0xD) {
                D_800E6ADC = 0;
                D_800E6AD6 = 0;
                if (func_800B6FCC(1, 0) == 2) {
                    func_800A95E8();
                    D_800E6B4C = (u16) D_800E6B4C + 1;
                    return;
                }
                goto audio_pending;
            }
            goto copy_volume;
    audio_pending:
            func_800ACC80();
            return;
    copy_volume:
            copyMultiplier = D_800E6B6C;

            product = signedVolume * copyMultiplier;
            D_800E6ADC = (s16) selected;
    mono_volume:
            adjustedProduct = product;
            if (product < 0) adjustedProduct = product + 127;
            adjustedProduct = (u32) adjustedProduct << 9;
            volumeArgument = adjustedProduct >> 16;
            func_800BCC58(0, volumeArgument, volumeArgument);
            return;
    state_62:
    state_70:
            rawVolume = D_800E6AD6 + 0xC;
            timerValue = rawVolume;

            D_800E6AD6 = rawVolume;
            rawVolume <<= 16;

            rawVolume = (s32) rawVolume >> 16;

            if ((s32) rawVolume >= 0x75) {
                D_800E6ADC = 0x75;
                D_800E6AD6 = 0x75;
                if (D_800E6B4C == 0x3E) {
                    D_800E6B4C = 3;
                } else {
                    D_800E6B4C = 4;
                }
            } else {
                D_800E6ADC = timerValue;
            }
            rawVolume = (s16) D_800E6AD6;
            multiplier = D_800E6B6C;

            product = (s32) rawVolume * multiplier;
    stereo_volume:
            leftProduct = product;
            if (leftProduct < 0) leftProduct += 127;
            rawVolume = D_800E6ADC;

            rightProduct = (s32) rawVolume * multiplier;
            adjustedProduct = (u32) leftProduct << 9;

            volumeArgument = adjustedProduct >> 16;
            if (rightProduct < 0) rightProduct += 127;
            func_800BCC58(0, volumeArgument, (s32) ((u32) rightProduct << 9) >> 16);
            return;

    state_61:
    state_69:
            if (func_800B6FCC(1, 0) == 2) {
                func_800ABC34();
                if (D_800E6B4C == 0x45) {
                    __asm__("");
                    D_800E6B4C = 0x47;
                    return;
                }
            }
            goto finished;
    state_71:
    stop_audio:
            func_800A95E8();
            return;
    state_80:
            func_800AAAD8();
            return;
    state_0:
            D_800E6AB0 = 2;
            goto finished;
        }
    }
    finished:
    return;
}
