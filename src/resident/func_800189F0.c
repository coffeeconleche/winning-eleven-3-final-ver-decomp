#include "common.h"
extern void func_80017564(u32);
extern s32 func_80017684(s32);
extern void func_80019564(u8 *,u32);
extern s32 func_800198E8(s32);
extern void func_80019B1C(void),func_80050380(u32),func_80050510(u32);
extern s32 func_800B6D78(void);
extern void func_80198688(void);
extern u16 D_800E6BF6;
extern s32 D_800E765C,D_800E7668,D_8010A3E8;
extern u8 D_800F106E,D_800F3564,D_800FF748[],D_8010C1D8[],D_8010CE20;
extern u8 *D_8014A000;
extern u8 *D_801A6000[],*D_801A6004[],*D_801A6008[],*D_801A600C,*D_801A6010[],*D_801A6018[],*D_801A6020,*D_801A6024,*D_801A6028[],*D_801A6038[],*D_801A603C,*D_801A6040,*D_801A6064[],*D_801A6114,*D_801A6118;
/* PS1 state dispatch retains the address loaded from its genuine label table.
 * State 4 returns that address (0x800194F4 in the retail image). A future
 * backend must preserve this address-dependent return deliberately.
 *
 * GCC2 register bindings, declaration qualifiers and empty captures preserve
 * actual initialized values and callback/load chronology. Qualified locals
 * retain the old compiler's backing reservations after hard-register binding;
 * these reservations have no runtime body accesses. */
s32 func_800189F0(void) {
    static void * const dispatch[11] = {
        &&state0, &&state1, &&state2, &&state3, &&state4, &&state5,
        &&state6, &&state7, &&state8, &&state9, &&state10
    };
    static void *const modeDispatch[6] = {
        &&mode0, &&mode1, &&mode2, &&mode3, &&mode4, &&mode5
    };
    static void *const kindDispatch[7] = {
        &&kind0, &&kind0, &&kind0, &&kindOther, &&kind0, &&kindOther, &&kindOther
    };
    static void *const panelDispatch[6] = {
        &&panelNoop, &&panelNoop, &&panel2, &&panel3, &&panelNoop, &&panelNoop
    };
    u32 dispatchResult;
    register u8 *volatile base __asm__("$20") = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register u8 *state __asm__("$17") = D_8010C1D8;
    u8 **list;
    u32 resourceAddress;
    u32 resourceCommand;
    register volatile s32 panelVariant __asm__("$3");
    u8 *kindResource;
    register u8 *volatile uploadResource __asm__("$4");
    register u8 *volatile selectedResource __asm__("$4");
    u8 *panelResource;
    register volatile s32 command __asm__("$4");
    register u32 row __asm__("$17");
    register volatile u32 secondaryValue __asm__("$3");
    register volatile u32 panelKind __asm__("$3");
    u8 selector;
    u8 scratchMode;

    selector = scratch[0x29F];
    dispatchResult = selector < 11;
    if (!dispatchResult) return dispatchResult;
    dispatchResult = (u32)dispatch[selector];
    goto *(void *)dispatchResult;
    {
        state0:
            dispatchResult = scratch[0x2E1];
            secondaryValue = 1;
            base[0x8F15] = 0U;
            dispatchResult = (u8)dispatchResult;
            if ((dispatchResult != secondaryValue) && ((dispatchResult = base[0x8F1F] & 0x40))) {
                scratchMode = scratch[0x2DE];
                dispatchResult = base[0xABA0];
                if (dispatchResult == scratchMode) {
                    dispatchResult = base[0x8F19];
                    panelVariant = base[0x8F17];
                    scratch[0x2DD] = scratchMode;
                    base[0x8F18] = dispatchResult;
                    base[0x8F16] = panelVariant;
                } else {
                    dispatchResult = scratch[0x2DD];
                    scratch[0x2DE] = dispatchResult;
                }
            } else {
                dispatchResult = scratch[0x2DD];
                base[0x8F16] = 0U;
                base[0x8F18] = 0U;
                scratch[0x2DE] = dispatchResult;
            }
            scratch[0x2E4] = 0;
            func_800B6D78();
            func_80017564(0xBE);
            func_80019564(D_8014A000, 0);
            dispatchResult = 0x24;
            scratch[0x2DE] = dispatchResult;
            func_80198688();
            dispatchResult = scratch[0x2DD];
            scratch[0x2DE] = dispatchResult;
            func_80019B1C();
            D_800F106E = 1;
            D_800E6BF6 = 0;
            dispatchResult = scratch[0x29F];
            secondaryValue = scratch[0x2E1];
            dispatchResult += 1;
            __asm__("" : "=r"(secondaryValue) : "0"(secondaryValue), "r"(dispatchResult));
            secondaryValue = (u8)secondaryValue;
            scratch[0x29F] = dispatchResult;
            dispatchResult = 1;
            if (secondaryValue == dispatchResult) {
                (*(u8 *)0x800E6BF4) = 0U;
                state[0xC] = 0U;
                (*(u8 *)0x800E6BF5) = 0U;
            } else {
                dispatchResult = base[0x8F1F];
                secondaryValue = dispatchResult & 0xF;
                dispatchResult = secondaryValue < 6;
                if (!dispatchResult) goto modeDone;
                dispatchResult = (u32)modeDispatch[secondaryValue];
                goto *(void *)dispatchResult;
                mode0:
                    dispatchResult = 3;
                    scratchMode = 1;
                    (*(u8 *)0x800E6BF4) = dispatchResult;
                    state[0xC] = dispatchResult;
                    (*(u8 *)0x800E6BF5) = scratchMode;
                    secondaryValue = scratch[0x2DD];
                    __asm__("" : "=r"(secondaryValue) : "0"(secondaryValue));
                    dispatchResult = 5;
                    scratch[0x2E3] = dispatchResult;
                    dispatchResult = 2;
                    secondaryValue = (u8)secondaryValue;
                    if (secondaryValue == dispatchResult) {
                        dispatchResult = 0xB5;
                        D_800E6BF6 = dispatchResult;
                    }
                    scratch[0x2E5] = scratchMode;
                    goto modeDone;
                mode1:
                    (*(u8 *)0x800E6BF4) = 1;
                    state[0xC] = 2;
                    (*(u8 *)0x800E6BF5) = 2;
                    goto modeDone;
                mode2:
                    (*(u8 *)0x800E6BF4) = 2;
                    state[0xC] = 1;
                    (*(u8 *)0x800E6BF5) = 3;
                    goto modeDone;
                mode3:
                    (*(u8 *)0x800E6BF4) = 2;
                    state[0xC] = 6;
                    (*(u8 *)0x800E6BF5) = 6;
                    goto modeDone;
                mode4:
                    (*(u8 *)0x800E6BF4) = 2;
                    state[0xC] = 4;
                    (*(u8 *)0x800E6BF5) = 5;
                    goto modeDone;
                mode5:
                    (*(u8 *)0x800E6BF4) = 2;
                    state[0xC] = 5;
                    (*(u8 *)0x800E6BF5) = 4;
                    goto modeDone;
modeDone:
                ;
            }
            dispatchResult = scratch[0x2E5];
            D_8010CE20 = 0;
            if (dispatchResult != 0) {
                dispatchResult = scratch[0x2E3];
                if (dispatchResult == 0) {
                    dispatchResult = 7;
                    D_8010CE20 = dispatchResult;
                }
            }
            dispatchResult = scratch[0x2E1];
            __asm__("" :  : "r"(dispatchResult));
            secondaryValue = 1;
            dispatchResult = (u8)dispatchResult;
            if (dispatchResult != secondaryValue) return 0;
            dispatchResult = base[0xABA8];
            if (dispatchResult != 0) goto done;
            dispatchResult = 2;
            scratch[0x29F] = dispatchResult;
            goto done;
        state1:
            if ((dispatchResult = (u8)func_80017684(0xB))) {
                list = D_801A6000;
                __asm__("" : "=r"(list) : "0"(list));
                func_80019564(list[0], 0);
                dispatchResult = 0x800E0000U;
                dispatchResult = *(u8 *)(dispatchResult + 0x6BF5);
                dispatchResult *= 4;
                resourceAddress = (u32)list + dispatchResult;
                dispatchResult = resourceAddress;
                func_80019564(*(u8 **)(dispatchResult + 4), 0);
                dispatchResult = 0x800E0000U;
                dispatchResult = *(u8 *)(dispatchResult + 0x6BF5);
                dispatchResult *= 4;
                list = (u8 **)((u32)list + dispatchResult);
                func_80019564(list[8], 0);
                secondaryValue = state[0xC];
                dispatchResult = secondaryValue < 7;
                if (!dispatchResult) goto kindOther;
                dispatchResult = (u32)kindDispatch[secondaryValue];
                goto *(void *)dispatchResult;
kind0:
                kindResource = D_801A603C;
                goto kindCall;
kindOther:
                kindResource = D_801A6040;
kindCall:
                func_80019564(kindResource, 0);
                list = D_801A6064;
                __asm__("" : "=r"(list) : "0"(list));
                func_80019564(list[0], 0);
                dispatchResult = scratch[0x2DD];
                dispatchResult *= 4;
                resourceAddress = (u32)list + dispatchResult;
                dispatchResult = resourceAddress;
                func_80019564(*(u8 **)(dispatchResult + 4), 0);
                dispatchResult = 0x800E0000U;
                dispatchResult = *(u8 *)(dispatchResult + 0x6BF4);
                dispatchResult *= 4;
                resourceAddress = (u32)list + dispatchResult;
                dispatchResult = resourceAddress;
                func_80019564(*(u8 **)(dispatchResult - 32), 0);
                dispatchResult = 0x800E0000U;
                dispatchResult = *(u8 *)(dispatchResult + 0x6BF4);
                dispatchResult *= 4;
                list = (u8 **)((u32)list + dispatchResult);
                func_80019564(*(u8 **)((u32)list - 16), 0);
                func_80019564(D_801A6114, 0);
                func_80019564(D_801A6118, 0);
                __asm__("");
                goto advance;
            }

            return 0;
        state2: {
            register u32 stageFlag __asm__("$17");
            u32 rowHeight;
            register u8 **choiceResources __asm__("$16");
            register u8 **tileResources __asm__("$16");
            u32 loopFlag;
            register u32 loopColor __asm__("$18");
            register u8 **borderResources __asm__("$18");
            register u32 borderX __asm__("$17");
            register u8 tileSelector __asm__("$3");
            register u32 uploadMode __asm__("$5");

            __asm__("" : "=r"(base) : "0"(base));
            dispatchResult = scratch[0x2DD];
            if (!(dispatchResult = (u8)func_80017684(dispatchResult * 3 + 0x13))) goto done;
            stageFlag = 1;
            dispatchResult = 0x200;
            D_800F3564 = stageFlag;
            D_800E765C = dispatchResult;
            dispatchResult = base[0x8F15];
            secondaryValue = 0x100;
            D_800E7668 = secondaryValue;
            resourceAddress = (u32)base + dispatchResult;
            dispatchResult = *(u8 *)(resourceAddress + 0x8F16);
            func_80019564(D_801A6000[dispatchResult], 0);

            dispatchResult = 0x240;
            D_800F3564 = stageFlag;
            D_800E765C = dispatchResult;
            dispatchResult = base[0x8F15];
            rowHeight = 0x180;
            D_800E7668 = rowHeight;
            resourceAddress = (u32)base + dispatchResult;
            dispatchResult = *(u8 *)(resourceAddress + 0x8F16);
            func_80019564(D_801A6004[dispatchResult], 0);

            dispatchResult = 0x340;
            D_800E7668 = rowHeight;
            D_800E765C = dispatchResult;
            D_800F3564 = stageFlag;
            dispatchResult = base[0x8F15];
            resourceAddress = (u32)base + dispatchResult;
            secondaryValue = *(u8 *)(resourceAddress + 0x8F18);
            choiceResources = D_801A6000;
            __asm__("" : "=r"(choiceResources) : "0"(choiceResources), "r"(secondaryValue));
            dispatchResult = 1;
            if (secondaryValue == dispatchResult) uploadResource = D_801A6010[0];
            else uploadResource = choiceResources[1];
            func_80019564(uploadResource, 0);

            dispatchResult = 0x180;
            D_800E7668 = dispatchResult;
            dispatchResult = 0x380;
            D_800E765C = dispatchResult;
            dispatchResult = base[0x8F15];
            secondaryValue = 1;
            D_800F3564 = secondaryValue;
            resourceAddress = (u32)base + dispatchResult;
            secondaryValue = *(u8 *)(resourceAddress + 0x8F18);
            dispatchResult = 1;
            if (secondaryValue == dispatchResult) selectedResource = D_801A600C;
            else selectedResource = D_801A6000[0];
            func_80019564(selectedResource, 0);
            func_80050380(0);

            uploadMode = 0;
            row = 0;
            __asm__("");
            rowHeight = 1;
            dispatchResult = 0x1E0;
            D_800F3564 = rowHeight;
            D_800E765C = 0;
            D_800E7668 = dispatchResult;
            dispatchResult = base[0x8F15];
            secondaryValue = 0xFF;
            D_8010A3E8 = secondaryValue;
            resourceAddress = (u32)base + dispatchResult;
            dispatchResult = *(u8 *)(resourceAddress + 0x8F16);
            loopFlag = 1;
            uploadResource = D_801A6008[dispatchResult];
            __asm__ volatile("" :  : "r"(uploadResource));
            loopColor = 0xFF;
            func_80019564(uploadResource, uploadMode);

            dispatchResult = 0x180;
            D_800F3564 = rowHeight;
            D_800E765C = dispatchResult;
            dispatchResult = base[0x8F15];
            secondaryValue = 0x100;
            D_800E7668 = secondaryValue;
            resourceAddress = (u32)base + dispatchResult;
            secondaryValue = *(u8 *)(resourceAddress + 0x8F18);
            tileResources = D_801A6028;
            func_80019564(D_801A6018[secondaryValue], 0);

            do {
                dispatchResult = row & 0xFF;
                D_800F3564 = loopFlag;
                D_800E765C = 0;
                tileSelector = base[0x8F15];
                dispatchResult += 0x1E0;
                D_800E7668 = dispatchResult;
                D_8010A3E8 = loopColor;
                secondaryValue = (u32)base + tileSelector;
                dispatchResult = *(u8 *)(secondaryValue + 0x8F18);
                uploadResource = tileResources[dispatchResult];
                __asm__("" :  : "r"(uploadResource), "r"(row));
                row += 1;
                func_80019564(uploadResource, 0);
                dispatchResult = (row & 0xFF) < 4;
            } while (dispatchResult);

            borderResources = &D_801A6020;
            rowHeight = 1;
            borderX = 0x280;
            uploadResource = borderResources[0];
            __asm__("");
            dispatchResult = 0x100;
            D_800F3564 = rowHeight;
            D_800E765C = borderX;
            D_800E7668 = dispatchResult;
            func_80019564(uploadResource, 0);
            uploadResource = borderResources[0];
            __asm__("");
            dispatchResult = 0x140;
            D_800F3564 = rowHeight;
            D_800E765C = borderX;
            D_800E7668 = dispatchResult;
            func_80019564(uploadResource, 0);

            dispatchResult = 0x1FA;
            uploadResource = D_801A6024;
            __asm__("");
            borderX = 0xFF;
            D_800F3564 = rowHeight;
            D_800E765C = 0;
            D_800E7668 = dispatchResult;
            D_8010A3E8 = borderX;
            func_80019564(uploadResource, 0);
            uploadResource = D_801A6024;
            __asm__("");
            dispatchResult = 0x1FB;
            D_800F3564 = rowHeight;
            D_800E765C = 0;
            D_800E7668 = dispatchResult;
            D_8010A3E8 = borderX;
            func_80019564(uploadResource, 0);
            D_800F106E = rowHeight;
            dispatchResult = scratch[0x29F];
            secondaryValue = scratch[0x2E1];
            dispatchResult += 1;
            __asm__("" : "=r"(secondaryValue) : "0"(secondaryValue), "r"(dispatchResult));
            secondaryValue = (u8)secondaryValue;
            scratch[0x29F] = dispatchResult;
            dispatchResult = 1;
            if (secondaryValue != dispatchResult) return 0;
            dispatchResult = base[0xABA8];
            if (dispatchResult == 0) {
                dispatchResult = 7;
                scratch[0x29F] = dispatchResult;
            }
            goto done;
        }
        state3:
            command = scratch[0x2E3];
            dispatchResult = scratch[0x2E5];
            secondaryValue = scratch[0x2E4];
            __asm__("" : "=r"(command) : "0"(command), "r"(dispatchResult), "r"(secondaryValue));
            command = (u32)command * 4;
            command = (u32)command + 0x9A;
            dispatchResult *= 2;
            command = (u32)command + dispatchResult;
            resourceCommand = secondaryValue + (u32)command;
            command = resourceCommand;
            if ((dispatchResult = (u8)func_80017684(command))) {
            func_80019564(D_801A6000[0], 0);
            func_80019564(D_801A6004[0], 0);
            func_80019564(D_801A6008[0], 0);
            func_80019564(D_801A600C, 0);
            command = 1;
            __asm__("" :  : "r"(command));
            dispatchResult = scratch[0x29F];
            secondaryValue = 1;
            D_800F106E = secondaryValue;
            dispatchResult += 2;
            scratch[0x29F] = dispatchResult;
            func_80050510(command);
            }
            return 0;
        state5:
            if ((dispatchResult = (u8)func_80017684(0xC))) {
                dispatchResult = scratch[0x2E3];
                __asm__("" :  : "r"(dispatchResult));
                panelKind = (u8)dispatchResult;
                dispatchResult = panelKind < 6;
                if (!dispatchResult) goto panelNoop;
                dispatchResult = (u32)panelDispatch[panelKind];
                goto *(void *)dispatchResult;
panel2:
                panelResource = D_801A6008[scratch[0x2E5]];
                goto panelCall;
panel3:
                panelResource = D_801A6000[scratch[0x2E5]];
panelCall:
                func_80019564(panelResource, 0);
panelNoop:
                dispatchResult = scratch[0x2E3];
                __asm__("" :  : "r"(dispatchResult));
                panelVariant = (u8)dispatchResult;
                dispatchResult = 5;
                if ((u32)panelVariant != dispatchResult) {
                    panelVariant = (u32)panelVariant * 2;
                    dispatchResult = scratch[0x2E5];
                    dispatchResult += (u32)panelVariant;
                    func_80019564(D_801A6010[dispatchResult], 0);
                }
                dispatchResult = scratch[0x2E5];
                func_80019564(D_801A6038[dispatchResult], 0);
                goto advance;
            }

            return 0;
        state6:
            command = D_8010CE20;
            dispatchResult = scratch[0x2E3];
            command += 0x92;
            command = dispatchResult + command;
            goto block_62;
        state7:
            secondaryValue = scratch[0x2DD];
            command = D_800E6BF6;
            dispatchResult = secondaryValue * 3 + 0x11;
            command += dispatchResult;
            command &= 0xFFFF;
            dispatchResult = (u8)func_80017684(command);
            if (!dispatchResult) goto done;
            dispatchResult = 1;
            D_800F106E = dispatchResult;
            dispatchResult = scratch[0x29F];
            secondaryValue = scratch[0x2E1];
            dispatchResult += 1;
            __asm__("" : "=r"(secondaryValue) : "0"(secondaryValue), "r"(dispatchResult));
            secondaryValue = (u8)secondaryValue;
            scratch[0x29F] = dispatchResult;
            dispatchResult = 1;
            if (secondaryValue != dispatchResult) return 0;
            dispatchResult = base[0xABA8];
            if (dispatchResult != 0) goto done;
            dispatchResult = 9;
            scratch[0x29F] = dispatchResult;
            goto done;
        state8:
            command = state[0xC] + 0xB3;
block_62:
            if (!(dispatchResult = (u8)func_80017684(command))) goto done;
advance:
            dispatchResult = scratch[0x29F];
            secondaryValue = 1;
            D_800F106E = secondaryValue;
            dispatchResult += 1;
            scratch[0x29F] = dispatchResult;
done:
            return 0;
        state9:
            secondaryValue = (u8)func_80017684(0xA);
            dispatchResult = 0;
            if (secondaryValue) {
                secondaryValue = 1;
                D_800F106E = secondaryValue;
                __asm__("" : "=r"(scratch) : "0"(scratch));
                secondaryValue = scratch[0x29F];
                command = scratch[0x2E1];
                secondaryValue += 1;
                __asm__("" : "=r"(command) : "0"(command), "r"(secondaryValue));
                command = (u8)command;
                scratch[0x29F] = secondaryValue;
                secondaryValue = 1;
                if ((u32)command == secondaryValue) {
                    dispatchResult = base[0xABA8];
                    dispatchResult = dispatchResult < 1;
                }
            }
            return dispatchResult;
        state10:
            dispatchResult = (u8)func_800198E8(1);
            return dispatchResult;

            return 0;
        state4:
        return (s32)dispatchResult;
    }
    return 0;
}
