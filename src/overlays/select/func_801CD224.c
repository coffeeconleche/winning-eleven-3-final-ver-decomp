#include "common.h"

/* Native SELECT state machine. The incoming words are tested as bit masks;
 * observed results are 0, 1 and 2. Addressed objects are partial views.
 *
 * The empty asm sites preserve initialized values, their allocation or their
 * ordering across the measured calls. Tied outputs equal their inputs;
 * input-only sites add no access or instruction. Entry and selector captures
 * retain the observed setup order. Index captures retain the actual index
 * across submissions; scratch and timer captures keep the measured paths
 * distinct. The aid-free local reference describes the same C operations. */
/* Caller-side word/pointer views retain the observed native arguments.
 * The helper bodies determine any subsequent byte or halfword narrowing. */
extern u32 func_8006EC80(u32);
extern void func_800AB620(s32);
extern s32 func_80192720(u32), func_80192848(s32);
extern void func_801929B4(s32);
extern s32 func_80193884(void);
extern void func_801942E0(s32, u8 *, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32);
extern s32 func_801C52E4(u32, s32, s32, u8 *, s32, s32);
extern s32 func_801CE010(u8, s32);
extern s32 func_801CF6A8(s32), func_801CF760(u8);
extern void func_801CF964(void);
extern u8 D_800FF748[];
extern u8 D_8010865C;
extern u16 D_8010A5A4;
extern u8 D_8010A5A8[];
extern s16 D_8010A5B4;

extern u8 *D_801D5844;
extern u8 *D_801D58C4[];
extern u8 *D_801D58E4;
extern u32 D_801D5A48;
extern u8 D_801D5D68;
extern s32 D_801D8C68;
extern u8 D_801D94D0;
extern u8 D_801DA055;
/* Native halfword view: keep the observed separate reads and writes.
 * This qualifier describes access ordering, not hardware volatility. */
extern volatile u16 scratchCounter __asm__("0x1F800294");

s32 func_801CD224(s32 incoming0, s32 incoming1) {
    register s32 arg0;
    register s32 incomingCapture;
    register s32 arg1;
    register s32 mask __asm__("$18");
    register u8 *statebase;
    u8 *base;
    register u8 *scratch;
    register u32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    register u32 modeRead __asm__("$5");
    register u32 state30Value;
    s32 temp_v1_2;
    register s32 index;
    register s32 var_s5 __asm__("$21");
    register s32 one __asm__("$20");
    u32 timerValue;
    register u32 lastFlag __asm__("$2");
    u16 temp_v0_5;
    u16 temp_v0_6;
    u16 temp_v0_7;
    u16 temp_v1_3;
    u16 temp_v1_4;
    register u32 var_v0_2 __asm__("$2");
    u8 var_v0_3;

    arg1 = incoming1;
    incomingCapture = incoming0;
    arg0 = incomingCapture;
    __asm__ ("" : "=r" (arg0) : "0" (arg0));
    var_s5 = 0;
    temp_v0 = func_8006EC80(0);
    mask = arg1;
    statebase = D_8010A5A8;
    base = D_800FF748;
    modeRead = D_801D94D0;
    __asm__ volatile ("" : "=r" (modeRead) : "0" (modeRead));
    state30Value = 0x30;
    __asm__ volatile ("" : "=r" (state30Value) : "0" (state30Value));
    D_8010A5A4 = temp_v0;
    __asm__ volatile ("" : "=r" (modeRead) : "0" (modeRead));
    temp_v1 = modeRead & 0xFF;
    if (temp_v1 == state30Value) goto state30;
    scratch = (u8 *)0x1F800000;
    __asm__ volatile ("" : : "r" (scratch));
    if (temp_v1 < 0x31) {
        one = 1;
        if (temp_v1 == one) goto state1;
        if (temp_v1 < 2) {
            if (temp_v1 == 0) goto state0;
            goto tail;
        }
        if (temp_v1 == 0x10) goto state10;
        if (temp_v1 == 0x20) goto state20;
        goto tail;
    }
    if (temp_v1 == 0x51) goto state51;
    if (temp_v1 < 0x52) {
        if (temp_v1 == 0x40) goto state40;
        if (temp_v1 == 0x50) goto state50;
        goto tail;
    }
    if (temp_v1 == 0xE8) goto stateE8;
    if (temp_v1 == 0xF0) goto stateF0;
    goto tail;
    /* The comparisons above select these bodies directly. The wrapper keeps
     * their native fallthrough and shared exits in source order. */
    switch (0) {
    case 0x0: state0:
        D_801D5A48 = 0;
        D_801D94D0 = 1;
        /* fallthrough */
    case 0x1: state1:
        temp_v0_2 = func_80192848(0);
        D_801D8C68 = temp_v0_2;
        temp_v0_3 = func_801CF6A8(temp_v0_2);
        if (temp_v0_3 == -2) goto helperNeg2;
        if (temp_v0_3 < -1) {
            if (temp_v0_3 == -3) goto block_40;
            goto block_94;
        }
        index = 1;
        if (temp_v0_3 == index) goto helperOne;
        if (temp_v0_3 != 17) goto block_94;
        goto helper17;
        switch (0) {
        case 17: helper17:
            if (mask & 1) {
                func_801942E0(0, D_801D58C4[0], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, index);
            }
            if (mask & 2) {
                func_801942E0(1, D_801D58C4[0], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, index);
            }
            func_801929B4(0);
            var_v0_2 = 0x10;
            goto block_138;
        case 1: helperOne:
            if (D_801D8C68 >= 0xE) {
                if ((u32) (*(u8 *)(scratch + 0x29A) - 0x30) < 2U) {
                    D_801D94D0 = 0xE8;
                    index = 0x20;
                } else {
                    index = 9;
                    D_801DA055 = 0xB0;
                }
                if (mask & 1) {
                    func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (mask & 2) {
                    func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                *(u16 *)(scratch + 0x294) = 0U;
                func_801929B4(0);
                do {

                } while (func_80192720(0) == 0);
            } else {
                goto block_40;
            }
            break;
        case -3:
block_40:
            if ((arg0 & 1) == 0) {
                *(u8 *)(base + 0x8F14) = (u8) (*(u8 *)(base + 0x8F14) | 8);
                index = 0xE;
                if (*(s16 *)(statebase + 0xC) == 2) {
                    index = 4;
                }
                if (mask & 1) {
                    func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (mask & 2) {
                    func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                var_v0_2 = 0xF0;
                goto block_138;
            } else {
                goto block_94;
            }
            break;
        case -2: helperNeg2:
            *(s8 *)(base + 0x8F1E) = 0;
            if (!(arg0 & 1)) {
                index = 0xD;
                if (*(s16 *)(statebase + 0xC) == 2) {
                    index = 0x18;
                }
                if (mask & 1) {
                    func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (mask & 2) {
                    func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                }
                var_v0_2 = 0x30;
                __asm__ volatile ("" : "=r" (scratch) : "0" (scratch));
                *(u16 *)(scratch + 0x294) = 0U;
                goto block_138;
            }
            goto block_94;
        default:
            goto block_94;
        }
        break;
    case 0x10: state10:
        D_801D5A48 += 1;
        index = func_801CF760(0);
        /* -4, -3 and -1 share the default error path; 0 is a no-op. */
        switch (index) {
        case 0:
            break;
        case 1:
            D_801D94D0 = 0;
            var_s5 = 1;
            break;
        case -2:
            *(s8 *)(base + 0x8F1E) = 0;
            if (mask & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (mask & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            var_v0_3 = 0x40;
            goto block_73;
        default:
        case -4:
        case -3:
        case -1:
            func_800AB620(0x512);
            if (arg0 & 1) {
                D_801D94D0 = 0;
                var_s5 = 2;
            } else {
                if (index == -4) {
                    index = 0x24;
                } else {
                    index = 0xA;
                }
                if (mask & 1) {
                    func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
                }
                if (mask & 2) {
                    func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                    __asm__ volatile ("" : : "r" (index));
                }
                var_v0_3 = 0xF0;
block_73:
                D_801D94D0 = var_v0_3;
            }
            break;
        }
        if (D_801D94D0 != 0x10) {
            D_801D5A48 = 0;
        }
        break;
    case 0x20: state20:
        temp_v1_2 = func_801CE010(2, 0xFF) & 0xFF;
        if (temp_v1_2 == 2) goto state20Two;
        if (temp_v1_2 < 3) {
            if (temp_v1_2 == one) goto state20One;
            goto tail;
        }
        if (temp_v1_2 == 8) goto state20Eight;
        goto tail;
        switch (0) {
        case 1: state20One:
            D_801D94D0 = 0;
            D_801D5D68 = 2;
            var_s5 = 1;
            break;
        case 2: state20Two:
            D_801D5D68 = 0;
            index = 0xD;
            if (D_8010A5B4 == temp_v1_2) {
                index = 3;
            }
            if (arg1 & 1) {
                func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, one);
            }
            if (arg1 & 2) {
                func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, one);
                __asm__ volatile ("" : : "r" (index));
            }
            scratchCounter = 0U;
            var_v0_2 = 0x30;
            goto block_138;
        case 8: state20Eight:
            timerValue = 0x3C;
            scratchCounter = timerValue;
            __asm__ volatile ("" : : "r" (timerValue));
            var_v0_2 = 0x50;
            goto block_138;
        }
        break;
    case 0x30: state30:
        {
            register u32 masked = temp_v0 & 0xFFF;
            if (masked) {
                func_800AB620(0x528);
                scratchCounter = 0x78U;
            }
        }
        temp_v0_5 = scratchCounter + 1;
        scratchCounter = temp_v0_5;
        if ((u32) (temp_v0_5 & 0xFFFF) >= 0x79U) {
block_94:
            D_801D94D0 = 0;
            var_s5 = 2;
        }
        break;
    case 0x40: state40:
        temp_v1_3 = *(u16 *)0x1F800234;
        if (temp_v1_3 & 0x20) {
            func_800AB620(0x528);
            timerValue = 0x30;
            scratchCounter = timerValue;
            __asm__ volatile ("" : : "r" (timerValue));
            var_v0_2 = 0x50;
            goto block_138;
        }
        if (temp_v1_3 & 0x40) {
            func_800AB620(0x529);
            index = 0xD;
            if (D_8010A5B4 == 2) {
                index = 3;
            }
            if (arg1 & 1) {
                func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (arg1 & 2) {
                func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            scratchCounter = 0x14U;
            var_v0_2 = 0x30;
            goto block_138;
        }
        break;
    case 0x50: state50:
        temp_v0_6 = scratchCounter;
        if (temp_v0_6 != 0) {
            scratchCounter = (u16) (temp_v0_6 - 1);
        } else {
            var_v0_2 = modeRead + 1;
            goto block_138;
        }
        break;
    case 0x51: state51:
        if (func_801C52E4(1, 0xD0, 0x34, D_801D5844, -8, 0) & 0xFF) {
            var_v0_2 = 1;
            goto block_138;
        }
        break;
    case 0xE8: stateE8:
        {
            register u32 masked = temp_v0 & 0xFFF;
            if (masked) {
                func_800AB620(0x528);
                scratchCounter = 0x78U;
            }
        }
        temp_v0_7 = scratchCounter + 1;
        scratchCounter = temp_v0_7;
        if ((u32) (temp_v0_7 & 0xFFFF) >= 0x79U) {
            index = 0xD;
            if (D_8010A5B4 == 2) {
                index = 3;
            }
            if (arg1 & 1) {
                func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (arg1 & 2) {
                func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            scratchCounter = 0x14U;
            __asm__ volatile ("" : : "r" (index));
            var_v0_2 = 0x30;
            goto block_138;
        }
        break;
    case 0xF0: stateF0:
        if (func_80193884() != 0) {
            if (arg1 & 1) {
                func_801942E0(0, D_801D58E4, -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (arg1 & 2) {
                func_801942E0(1, D_801D58E4, -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
            }
            var_v0_2 = 0x40;
            goto block_138;
        }
        temp_v1_4 = *(u16 *)0x1F800234;
        if (temp_v1_4 & 0x20) {
            func_800AB620(0x528);
            timerValue = 0x30;
            scratchCounter = timerValue;
            var_v0_2 = 0x50;
            goto block_138;
        }
        if (temp_v1_4 & 0x40) {
            func_800AB620(0x529);
            index = 0xD;
            if (D_8010A5B4 == 2) {
                index = 3;
            }
            if (mask & 1) {
                func_801942E0(0, D_801D58C4[index], -0x9C, 0x3E, 0x138, 0, 0, 0, 0, 3, 0, 1);
            }
            if (mask & 2) {
                func_801942E0(1, D_801D58C4[index], -0x9C, -8, 0x138, 3, 0, 0, 0, 0xC, 0, 1);
                __asm__ volatile ("" : : "r" (index));
            }
            var_v0_2 = 0x30;
            *(u16 *)(scratch + 0x294) = 0U;
            goto block_138;
        }
        if (temp_v1_4 & 0x800) {
            func_800AB620(0x528);
            D_801D5D68 = 1;
            D_8010865C |= 8;
            func_801929B4(0);
            lastFlag = 0x10;
            D_801DA055 = lastFlag;
            var_v0_2 = 0x20;
            goto block_138;
        }
        break;
    }
    goto tail;
block_138:
    D_801D94D0 = var_v0_2;
tail:
    __asm__ volatile ("" : : "r" (mask));
    if (*(s16 *)(statebase + 0xC) == 2) {
        func_801CF964();
    }
    if (var_s5 == 1) {
        *(s16 *)(statebase + 0xC) = 0;
        *(u8 *)(base + 0x8F14) = 0U;
        return var_s5;
    }
    if (var_s5 == 2) {
        *(s16 *)(statebase + 0xC) = 1;
    }
    return var_s5;
}
