#include "common.h"
extern void func_800171C4();
extern void func_800171FC();
s32 func_80019B64(s32);
extern void func_8004FC54();
s32 func_8006F07C(s32);
s32 func_8006F0DC(s32, s32);
extern void func_800AB620();
extern void func_8018E538();
s32 func_8018EA8C(s32, s32);
s32 func_8018EAF4(s32, s32, s32);
extern void func_801941E0();
extern void func_801A9A08();
extern void func_801A9C54();
extern void func_801AA7C4();
extern void func_801AB290();
s32 func_801ACE2C(s32);
extern void func_801AD7EC();
s32 func_801AE294(s32);
extern void func_801B8450();
extern void func_801B84D8();
extern void func_801B8708();
extern void func_801B8A20();
extern void func_801B8BB0();
extern void func_801B8CD4();
s32 func_801B8EB8();
extern void func_801B8F38();
extern void func_801B9100();
u32 func_801B9144(u32);
extern u8 D_800FF748[];
extern u8 D_8010A322;
extern volatile u8 D_801D8800;
extern volatile u8 pair_second __asm__("D_801D8800 + 1");
extern u8 D_801D8802;
extern s8 D_801D8A48;
extern u8 * volatile D_801D8A4C;
extern u8 D_801D8B18;
extern s16 D_801D8D78;
extern s16 D_801D8D7A;
extern s16 D_801D8D7C;
extern s16 D_801D8D7E;
extern s8 D_801D8D80;
extern s8 D_801D8D81;
extern s8 D_801D8D82;
extern volatile u8 D_801D8DFB;
extern s8 D_801D8DFC;
extern s8 D_801D9313;
extern u8 D_801D9320;
extern u8 D_801D9321;
extern u8 D_801D9322;
extern s32 D_801DA058;
extern s8 D_801DA2F0;
extern volatile u8 D_801DA333;
extern volatile u8 D_801DA334;
extern u8 D_801DA618;
extern s8 D_801DAD85;
extern s8 D_801DADB6;
extern u8 D_801DAE50;

void func_801B5A7C(void) {
    s32 var_a0;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    register u32 temp_v1_2 __asm__("$3");
    register u32 temp_v1_3 __asm__("$3");
    s32 temp_v1_4;
    s32 var_a0_3;
    register u32 selectedFirst __asm__("$3");
    u32 selectedSecond;
    register s32 timer __asm__("$3");
    register u8 *colour0 __asm__("$4");
    u16 *fields;
    register u8 *descriptorCB __asm__("$4");
    register u32 tieSaved __asm__("$6"), thirdA __asm__("$3"), thirdB __asm__("$4"), thirdC __asm__("$2");
    register u32 colour __asm__("$2");
    register u32 rowByte __asm__("$3");
    register u32 rowIndex __asm__("$2");
    register u8 *lookupCursor __asm__("$2");
    register u32 nativeOne __asm__("$3"), argument0 __asm__("$4"), argument1 __asm__("$5");
    register u8 *descriptor __asm__("$2");
    register u8 *descriptor65 __asm__("$4");
    register u32 second65 __asm__("$2"), second66 __asm__("$4");
    register u32 var_v0_2 __asm__("$2");
    u32 score0, score1;
    u32 temp_a0;
    register u32 temp_a0_2 __asm__("$4");
    register u32 flag __asm__("$2"), field __asm__("$4");
    register u32 leftA __asm__("$2"), leftB __asm__("$3"), rightA __asm__("$2"), rightB __asm__("$3");
    register u32 initial0 __asm__("$2"), initial1 __asm__("$3"), initial2 __asm__("$5");
    register u32 addLeft __asm__("$4"), addRight __asm__("$5");
    u32 temp_a1;
    u32 temp_a2;
    u32 temp_a3;
    u32 temp_v0_10;
    register u32 temp_v0_3 __asm__("$2");
    register u32 temp_v0_6 __asm__("$2");
    register u32 temp_v1 __asm__("$3");
    u32 var_a0_2;
    register u32 var_a1 __asm__("$5");
    register u32 var_v0_3 __asm__("$2");
    register u32 var_v0_4 __asm__("$2");
    register u32 var_v0_5 __asm__("$2");
    register u32 var_v0_6 __asm__("$2");
    register u32 var_v1 __asm__("$3");
    register u32 var_v1_2 __asm__("$3");
    register u32 var_v1_3 __asm__("$3");
    register u32 var_v1_4 __asm__("$3");
    register u32 var_v1_5 __asm__("$3");
    register u8 *temp_v0 __asm__("$2");
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *temp_v0_5;

    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;

    D_801D8A48 = 0;
    switch (D_8010A322) {
    case 0x0:
        func_801B8708(0);
        func_8004FC54(0);
        scratch[0x2A2] = 0;
        base[0xABDA] = 0xA;
        return;
    default:
        return;
    case 0xA:
        base[0x8F23] = 0;
        D_801DADB6 = 0;
        D_801D8B18 = 0;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0xB:
        func_801B8CD4();
        if (D_801DA618 != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        func_801B8A20();
        func_801B8BB0(1, 2);
        func_801B8BB0(5, 3);
        func_801B84D8(0);
        return;
    case 0xC:
        base[0x8F15] = 0U;
        func_801A9A08();
        base[0xABA7] = 0U;
        base[0xABA5] = 0U;
        base[0xABA6] = 0U;
        base[0xABA4] = 0U;
        base[0xABA3] = 0U;
        base[0xABA2] = 0U;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0xD:
        if ((scratch[0x2E2] & 0xFF) == 4) {
            base[0xABDA] = 0x28;
        } else {
            base[0xABDA] = 0x14;
        }
        return;
    case 0x14:
        D_801DA2F0 = 1;
        func_801B9100();
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x15:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x17:
        if (func_8006F0DC(0x40, 1) != 0) {
            base[0xABDA] = 0x1E; return;
        }
        break;
    case 0x1E:
        if (!(base[0x8F1F] & 0x20)) {
            var_v0_2 = func_801B9144(0);
            __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
            D_801D8802 = var_v0_2;
            var_v1 = base[0xABDA] + 1;
            base[0xABDA] = var_v1;
            return;
        }
        base[0xABDA] = 0x28; return;
    case 0x1F:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x20:
        func_801B8450(0);
        var_v0_2 = func_8018EAF4(1, 1, 0);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        goto block_106;
    case 0x21:
        func_801B8450(-1);
        if (func_8006F0DC(0x40, 1) != 0) {
            if (D_801DAE50 == 2) {
                base[0xABDA] = 0x28;
            } else {
                base[0xABDA] = 0x14;
            }
            return;
        }
        break;
    case 0x28:
        func_801B84D8(0);
        if ((scratch[0x2E2] & 0xFF) == 4) {
            if (!(base[0x8F1F] & 0x20)) {
                func_801AA7C4(0);
            } else {
                func_801AA7C4(1);
            }
            base[0xABDA] = 0x32; return;
        }
        if (!(base[0x8F1F] & 0x20)) {
            func_801AB290(0);
            return;
        }
        goto block_57;
    case 0x32:
        base[0x8F23] = 1;
        func_801B8708(0);
        func_801B8CD4();
        base[0x8F15] = 0U;
        func_801A9A08();
        score0 = scratch[0x2D1];
        score1 = scratch[0x2D2];
        temp_a0 = scratch[0x2D3];
        temp_a1 = scratch[0x2D7];
        temp_a2 = scratch[0x2D4];
        temp_a3 = scratch[0x2D8];
        base[0xABA2] = score0;
        base[0xABA3] = score1;
        base[0xABA4] = temp_a0;
        base[0xABA6] = temp_a1;
        base[0xABA5] = temp_a2;
        base[0xABA7] = temp_a3;
        func_801A9C54();
        temp_v0 = base + (base[0xABA0] * 0x24);
        temp_v0[0x8F26] = (u8) (temp_v0[0x8F26] + 1);
        temp_v0_2 = base + (base[0xABA1] * 0x24);
        temp_v0_2[0x8F26] = (u8) (temp_v0_2[0x8F26] + 1);
        temp_v0 = base + base[0xABA0] * 0x24;
        temp_v0[0x8F37] = D_801D8A4C[0x5];
        temp_v0 = base + base[0xABA1] * 0x24;
        temp_v0[0x8F37] = D_801D8A4C[0x5];
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x33:
        func_801B84D8(0);
        if (base[0x8F1F] & 0x20) {
            temp_v0_3 = ((volatile u8 *)scratch)[0x2D1];
            __asm__("" : "=r"(temp_v0_3) : "0"(temp_v0_3));
            addLeft = ((volatile u8 *)scratch)[0x2DB];
            __asm__("" : "=r"(addLeft) : "0"(addLeft));
            temp_v1 = ((volatile u8 *)scratch)[0x2D2];
            __asm__("" : "=r"(temp_v1) : "0"(temp_v1));
            addRight = ((volatile u8 *)scratch)[0x2DC];
            __asm__("" : "=r"(addRight) : "0"(addRight));
            temp_v0_3 += addLeft;
            temp_v1 += addRight;
            D_801DA333 = temp_v0_3;
            D_801DA334 = temp_v1;
            if ((u32) (temp_v0_3 & 0xFF) >= (u32) (temp_v1 & 0xFF)) {
                var_v0_3 = base[0xABA0];
                var_v1_2 = base[0xABA1];
            } else {
                var_v0_3 = base[0xABA1];
                var_v1_2 = base[0xABA0];
            }
            D_801D8800 = var_v0_3;
            pair_second = var_v1_2;
            D_801D8A4C[0x6] = 3;
            D_801D8A4C[0x7] = (u8) D_801D8800;
            D_801D8A4C[0x8] = (u8) pair_second;
            rowIndex = pair_second;
            __asm__("" : "=r"(rowIndex) : "0"(rowIndex));
            lookupCursor = base + rowIndex;
            rowByte = lookupCursor[0xAB80];
            lookupCursor = base + rowByte * 0x24;
            if (!(lookupCursor[0x8F24] & 0xC0)) {
                base[0x8F21] = (u8) (base[0x8F21] - 1);
            }
        }
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x34:
        if ((scratch[0x2E2] & 0xFF) == 4) {
            if (!(base[0x8F1F] & 0x20)) {
                base[0xABDA] = 0x5A;
            } else {
                base[0xABDA] = 0xA0;
            }
        } else {
            base[0xABDA] = base[0xABDA] + 1;
        }
        return;
    case 0x35:
        if (!(base[0x8F1F] & 0x20)) {
            base[0xABDA] = 0x3C;
        } else {
            base[0xABDA] = 0x82;
        }
        return;
    case 0x3C:
        var_v0_2 = func_801B9144(1);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        D_801D8802 = var_v0_2;
        var_v1 = base[0xABDA] + 1;
        base[0xABDA] = var_v1; return;
    case 0x3D:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x3E:
        func_801B8450(1);
        goto block_105;
    case 0x3F:
        func_801B8450(-1);
        if (func_8006F0DC(0x40, 1) != 0) {
            base[0xABDA] = 0x46; return;
        }
        break;
    case 0x46:
        base[0x8F23] = 2;
        func_801B8CD4();
        base[0x8F15] = 1U;
        func_801A9A08();
        var_v0_2 = func_801B9144(2);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        D_801D8802 = var_v0_2;
        base[0xABDA] = 0x50; return;
    case 0x50:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x51:
        func_801B8450(2);
        goto block_105;
    case 0x52:
        func_801B8450(-1);
        if (func_8006F0DC(0x40, 1) != 0) {
            base[0xABDA] = 0x5A; return;
        }
        break;
    case 0x5A:
        func_801B84D8(0);
        if ((scratch[0x2E2] & 0xFF) == 4) {
            func_801AA7C4(0);
            base[0xABDA] = 0x64; return;
        }
block_57:
        func_801AB290(1);
        return;
    case 0x64:
        base[0x8F23] = 3;
        func_801B8708(0);
        func_801B8CD4();
        base[0x8F15] = 1U;
        func_801A9A08();
        func_801A9C54();
        temp_v0_4 = base + (base[0xABA0] * 0x24);
        temp_v0_4[0x8F26] = (u8) (temp_v0_4[0x8F26] + 1);
        temp_v0_5 = base + (base[0xABA1] * 0x24);
        temp_v0_5[0x8F26] = (u8) (temp_v0_5[0x8F26] + 1);
        temp_v0 = base + base[0xABA0] * 0x24;
        temp_v0[0x8F37] = D_801D8A4C[0x5];
        temp_v0 = base + base[0xABA1] * 0x24;
        temp_v0[0x8F37] = D_801D8A4C[0x5];
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x65:
        if ((scratch[0x2E2] & 0xFF) == 4) {
            if (func_801B8EB8() != 0) {
                D_801DA333 = scratch[0x2D1];
                D_801DA334 = scratch[0x2D2];
                __asm__("" : : : "$4", "memory");
                func_801AA7C4(2);
                scratch[0x2D1] += D_801DA333;
                scratch[0x2D2] += D_801DA334;
                D_801DA333 = scratch[0x2D1];
                D_801DA334 = scratch[0x2D2];
            }
            if ((u8) D_801DA333 >= (u8) D_801DA334) {
                var_v0_4 = base[0xABA0];
                var_v1_3 = base[0xABA1];
            } else {
                var_v0_4 = base[0xABA1];
                var_v1_3 = base[0xABA0];
            }
            D_801D8800 = var_v0_4;
            pair_second = var_v1_3;
            D_801D8A4C[0x6] = 3;
            descriptor = D_801D8A4C;
            selectedFirst = D_801D8800;
            descriptor[0x7] = selectedFirst;
            descriptor65 = D_801D8A4C;
            second65 = pair_second;
            __asm__("" : "=r"(second65) : "0"(second65));
            base[0xABA0] = selectedFirst;
            descriptor65[0x8] = second65;
            base[0xABA1] = second65;
            base[0xABDA] = 0xA0;
        } else {
            base[0xABDA] = base[0xABDA] + 1;
        }
        return;
    case 0x66:
        initial0 = ((volatile u8 *)scratch)[0x2D3];
        __asm__("" : "=r"(initial0) : "0"(initial0));
        initial1 = ((volatile u8 *)scratch)[0x2D4];
        __asm__("" : "=r"(initial1) : "0"(initial1));
        temp_a0_2 = ((volatile u8 *)base)[0xABA2];
        __asm__("" : "=r"(temp_a0_2) : "0"(temp_a0_2));
        initial0 += initial1;
        temp_a0_2 += initial0;
        D_801DA333 = temp_a0_2;
        initial1 = ((volatile u8 *)scratch)[0x2D7];
        __asm__("" : "=r"(initial1) : "0"(initial1));
        initial2 = ((volatile u8 *)scratch)[0x2D8];
        __asm__("" : "=r"(initial2) : "0"(initial2));
        initial0 = ((volatile u8 *)base)[0xABA3];
        __asm__("" : "=r"(initial0) : "0"(initial0));
        initial1 += initial2;
        initial0 += initial1;
        temp_v0_6 = initial0;
        D_801DA334 = temp_v0_6;
        if ((temp_a0_2 & 0xFF) == (temp_v0_6 & 0xFF)) {
            leftA = ((volatile u8 *)scratch)[0x2D3];
            __asm__("" : "=r"(leftA) : "0"(leftA));
            leftB = ((volatile u8 *)scratch)[0x2D4];
            __asm__("" : "=r"(leftB) : "0"(leftB));
            temp_v1_2 = leftB + leftA;
            __asm__("" : "=r"(temp_v1_2) : "0"(temp_v1_2));
            flag = ((volatile u8 *)base)[0x8F15];
            __asm__("" : "=r"(flag) : "0"(flag));
            field = ((volatile u8 *)base)[0xABA2];
            __asm__("" : "=r"(field) : "0"(field));
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            /* Compiler CFG aid for native 801B65A0: the adjacent names below
             * merge before CSE, so their unsigned difference becomes zero
             * before flow analysis. This emits no address, data, or instruction;
             * ordinary reference code omits this entire guarded annotation. */
            __asm__ volatile("" : : "g"((u32)&&weighted_right - (u32)&&weighted_alias));
#endif
            if (flag == 0) {
                flag = temp_v1_2 * 2;
                __asm__ volatile("" : "=r"(flag) : "0"(flag));
                flag = field * 2;
                goto weighted_left;
            }
            flag = temp_v1_2 * 2;
weighted_right:
weighted_alias:
            var_a0_2 = field + flag;
            goto left_done;
weighted_left:
            var_a0_2 = flag + temp_v1_2;
left_done:;
            rightA = ((volatile u8 *)scratch)[0x2D7];
            __asm__("" : "=r"(rightA) : "0"(rightA));
            rightB = ((volatile u8 *)scratch)[0x2D8];
            __asm__("" : "=r"(rightB) : "0"(rightB));
            D_801DA333 = var_a0_2;
            temp_v1_3 = rightB + rightA;
            __asm__("" : "=r"(temp_v1_3) : "0"(temp_v1_3));
            flag = ((volatile u8 *)base)[0x8F15];
            __asm__("" : "=r"(flag) : "0"(flag));
            field = ((volatile u8 *)base)[0xABA3];
            __asm__("" : "=r"(field) : "0"(field));
            if (flag == 0) {
                flag = temp_v1_3 * 2;
                var_a1 = field + flag;
            } else {
                flag = field * 2;
                var_a1 = flag + temp_v1_3;
            }
            tieSaved = D_801DA333;
            __asm__("" : "=r"(tieSaved) : "0"(tieSaved));
            D_801DA334 = var_a1;
            if ((tieSaved & 0xFF) == (var_a1 & 0xFF)) {
                thirdA = ((volatile u8 *)scratch)[0x2D5];
                __asm__("" : "=r"(thirdA) : "0"(thirdA));
                thirdB = ((volatile u8 *)scratch)[0x2D6];
                __asm__("" : "=r"(thirdB) : "0"(thirdB));
                thirdC = ((volatile u8 *)scratch)[0x2DB];
                __asm__("" : "=r"(thirdC) : "0"(thirdC));
                thirdA += thirdB;
                thirdC += thirdA;
                thirdC = tieSaved + thirdC;
                D_801DA333 = thirdC;
                thirdA = ((volatile u8 *)scratch)[0x2D9];
                __asm__("" : "=r"(thirdA) : "0"(thirdA));
                thirdB = ((volatile u8 *)scratch)[0x2DA];
                __asm__("" : "=r"(thirdB) : "0"(thirdB));
                thirdC = ((volatile u8 *)scratch)[0x2DC];
                __asm__("" : "=r"(thirdC) : "0"(thirdC));
                thirdA += thirdB;
                thirdC += thirdA;
                thirdC = var_a1 + thirdC;
                D_801DA334 = thirdC;
            }
        }
        if ((u8) D_801DA333 >= (u8) D_801DA334) {
            var_v0_5 = base[0xABA0];
            var_v1_4 = base[0xABA1];
        } else {
            var_v0_5 = base[0xABA1];
            var_v1_4 = base[0xABA0];
        }
        D_801D8800 = var_v0_5;
        pair_second = var_v1_4;
        D_801D8A4C[0x6] = 3;
        descriptor = D_801D8A4C;
        selectedFirst = D_801D8800;
        descriptor[0x7] = selectedFirst;
        descriptor = D_801D8A4C;
        second66 = pair_second;
        __asm__("" : "=r"(second66) : "0"(second66));
        base[0xABA0] = selectedFirst;
        descriptor[0x8] = second66;
        base[0xABA1] = second66;
        rowIndex = pair_second;
        __asm__("" : "=r"(rowIndex) : "0"(rowIndex));
        lookupCursor = base + rowIndex;
        rowByte = lookupCursor[0xAB80];
        lookupCursor = base + rowByte * 0x24;
        if (!(lookupCursor[0x8F24] & 0xC0)) {
            base[0x8F21] = (u8) (base[0x8F21] - 1);
        }
        base[0xABDA] = 0x6E; return;
    case 0x6E:
        var_v0_2 = func_801B9144(3);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        D_801D8802 = var_v0_2;
        var_v1 = base[0xABDA] + 1;
        base[0xABDA] = var_v1; return;
    case 0x6F:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x70:
        func_801B8450(3);
        goto block_105;
    case 0x71:
        func_801B8450(-1);
        if (func_8006F0DC(0x40, 1) != 0) {
            base[0xABDA] = 0x78; return;
        }
        break;
    case 0x78:
        if (func_801B8EB8() != 0) {
            var_v0_2 = func_801B9144(4);
            __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
            D_801D8802 = var_v0_2;
            var_v1 = base[0xABDA] + 1;
            base[0xABDA] = var_v1; return;
        }
        base[0xABDA] = 0x82;
        return;
    case 0x79:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x7A:
        var_v0_2 = func_8018EAF4(1, 1, 0);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        goto block_106;
    case 0x7B:
        if (func_8006F0DC(0x40, 1) != 0) {
            if (D_801DAE50 == 2) {
                base[0xABDA] = 0x82;
            } else {
                base[0xABDA] = 0x6E;
            }
            return;
        }
        break;
    case 0x82:
        func_801B9100();
        D_801DADB6 = 1;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x83:
        if (func_8006F07C(0x10) != 0) {
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0x84:
        if ((D_801D8B18 != 1) && (D_801D8DFB != 1) && !(base[0x8F1F] & 0x20)) {
            var_v0_2 = func_8018EAF4(1, 2, 0);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
        } else {
            goto block_105;
        }
        goto block_106;
    case 0x16:
block_105:
        var_v0_2 = func_8018EA8C(1, 0);
        __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
block_106:
        base[0xABDA] = (u8)(base[0xABDA] + var_v0_2);
        return;
    case 0x85:
        if (func_8006F0DC(0x40, 1) != 0) {
            base[0xABDA] = 0x8C; return;
        }
        break;
    case 0x86:
        if (func_8006F0DC(0x40, 1) != 0) {
            if (func_801B8EB8() != 0) {
                func_801B9144(4);
                base[0xABDA] = 0x79;
            } else {
                base[0xABDA] = 0x6E;
            }
            return;
        }
        break;
    case 0x8C:
        base[0xABD8] = 0;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x8D:
        temp_v0_7 = func_801AE294(0);
        if (temp_v0_7 != 1) {
            if (temp_v0_7 == 2) {
                base[0xABDA] = 0x96; return;
            }
        } else {
            base[0xABDA] = 0x82; return;
        }
        break;
    case 0x96:
        base[0xABD8] = 0;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0x97:
        temp_v0_8 = func_801AE294(1);
        if (temp_v0_8 != 1) {
            if (temp_v0_8 == 2) {
                base[0xABDA] = 0xA0; return;
            }
        } else {
            base[0xABDA] = 0x8C; return;
        }
        break;
    case 0xA0:
        if ((base[0x8F21] == 0) || (D_801D8B18 == 1)) {
            base[0xABDA] = 0xC8;
        } else if ((D_801D8A4C[0x4] == 0xFF) && (D_801D8DFB == 0)) {
            base[0xABDA] = 0xBE;
        } else {
            func_801B84D8(0);
            base[0xABDA] = base[0xABDA] + 1;
        }
        return;
    case 0xA1:
        if ((scratch[0x2E2] & 0xFF) == 4) {
            base[0xABDA] = 0xAC;
        } else {
            base[0xABDA] = 0xAA;
        }
        return;
    case 0xAA:
        var_v1 = base[0xABDA];
        D_801D8DFC = 1;
        goto block_156;
    case 0xAB:
        temp_v0_9 = func_801ACE2C((D_801D8DFB != 0) * 2);
        switch (temp_v0_9) {
        default:
            return;
        case 1:
            base[0xABDA] = 0x96; return;
        case 2:
            base[0xABDA] = base[0xABDA] + 1; return;
        case 3:
            func_801B8708(1);
            scratch[0x29F] = 0;
            goto block_173;
        }
        break;
    case 0xAC:
        if (func_8006F0DC(0x40, 0) != 0) {
            D_801D8DFC = 1;
            D_801D8DFB = 0;
            D_801D8DFB = 0;
            base[0xABDA] = 0xAU;
            base[0x8F22] = (u8) (base[0x8F22] + 1);
            return;
        }
        break;
    case 0xB4:
        func_8018E538(0);
        scratch[0x330] = 0;
        func_801B8708(0);
        var_v1 = base[0xABDA];
        D_801DADB6 = 1;
        scratch[0x29F] = 0;
        goto block_157;
    case 0xB5:
        if (func_80019B64(0xCA) != 0) {
            scratch[0x330] = 1;
            *(u16 *)(base + 0xABD6) = 0xFF;
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0xB6:
        func_800AB620(0x205);
        base[0xABDA] = 0x82; return;
    case 0xBE:
        var_v0_2 = func_8006F0DC(0x10, 1);
        nativeOne = 1;
        if (var_v0_2 != 0) {
            D_801DA2F0 = 0;
            D_801DAD85 = nativeOne;
            rowIndex = D_801D8800;
            __asm__("" : "=r"(rowIndex) : "0"(rowIndex));
            lookupCursor = base + rowIndex;
            rowByte = lookupCursor[0xAB80];
            lookupCursor = base + rowByte * 0x24;
            rowByte = lookupCursor[0x8F25];
            rowIndex = base[0x8F1F];
            scratch[0x2A2] = 0;
            scratch[0x2DD] = rowByte;
            if (!(rowIndex & 0xF) && ((((volatile u8 *)scratch)[0x2DD] & 0xFF) == 2)) {
                base[0xABE2] = (u8) (base[0xABE2] | 1);
            }
            func_800AB620(7);
            base[0xABD8] = 0;
            base[0xABDA] = base[0xABDA] + 1; return;
        }
        break;
    case 0xBF:
        func_801AD7EC();
        return;
    case 0xC8:
        argument0 = 4;
        argument1 = 0x60000000;
        __asm__("" : "=r"(argument0), "=r"(argument1) : "0"(argument0), "1"(argument1));
        D_801D8DFB = 1;
        D_801D8DFC = 0;
        scratch[0x2A2] = 0x41;
        fields = (u16 *)&D_801D8D78;
        fields[0] = 0;
        D_801D8D7C = 0x190;
        D_801D8D7E = 0xF0;
        D_801D8D7A = 0;
        D_801D8D80 = 0;
        D_801D8D81 = 0;
        D_801D8D82 = 0;
        func_801941E0(argument0, argument1, fields, 1, 1, 1);
        D_801DA058 = 0;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0xC9:
        timer = D_801DA058;
        __asm__("" : "=r"(timer) : "0"(timer));
        if (timer < 0x10) {
            timer += 1;
            colour0 = &D_801D9320;
            colour = *colour0;
            D_801DA058 = timer;
            *colour0 = colour + 2;
            var_v0_6 = D_801D9321 + 2;
            var_v1_5 = D_801D9322 + 2;
            goto block_176;
        }
        D_801D9320 = 0x20;
        D_801D9321 = 0x20;
        D_801D9322 = 0x20;
        var_v1 = base[0xABDA];
block_156:
        base[0xABD8] = 0;
block_157:
        var_v1 = var_v1 + 1;
        base[0xABDA] = var_v1; return;
    case 0xCA:
        argument0 = 4;
        argument1 = 0x60000000;
        __asm__("" : "=r"(argument0), "=r"(argument1) : "0"(argument0), "1"(argument1));
        D_801D8B18 = 1;
        fields = (u16 *)&D_801D8D78;
        fields[0] = 0;
        D_801D8D7C = 0x190;
        D_801D8D7E = 0xF0;
        D_801D8D80 = 0x20;
        D_801D8D81 = 0x20;
        D_801D8D82 = 0x20;
        D_801D8D7A = 0;
        func_801941E0(argument0, argument1, fields, 1, 1, 1);
        scratch[0x2A2] = 0x41;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0xCB:
        var_a0_3 = 3;
        if (!(base[0x8F1F] & 0xF)) {
            var_a0_3 = 1;
        }
        temp_v1_4 = func_801ACE2C(var_a0_3) & 0xFF;
        switch (temp_v1_4) {
        case 2:
            func_800171FC(2);
            descriptorCB = D_801D8A4C;
            if (descriptorCB[0x4] == 0xFF) {
                temp_v0_10 = descriptorCB[0x7];
                D_801D8800 = temp_v0_10;
                base[0xABA8] = temp_v0_10;
                func_801B8F38(descriptorCB);
                D_801DA2F0 = 0;
                base[0xABDA] = 0x1E;
            } else {
                func_801B84D8(0);
                base[0xABDA] = 0xA;
            }
            return;
        case 1:
            D_801DA058 = 0;
            base[0xABDA] = base[0xABDA] + 1; return;
        case 3:
            scratch[0x29F] = 0;
            func_801B8708(1);
block_173:
            func_800171C4(0xFF);
            return;
        }
        break;
    case 0xCC:
        timer = D_801DA058;
        __asm__("" : "=r"(timer) : "0"(timer));
        if (timer < 0x10) {
            timer += 1;
            colour0 = &D_801D9320;
            colour = *colour0;
            D_801DA058 = timer;
            *colour0 = colour - 2;
            var_v0_6 = D_801D9321 - 2;
            var_v1_5 = D_801D9322 - 2;
block_176:
            D_801D9321 = var_v0_6;
            D_801D9322 = var_v1_5;
            return;
        }
        D_801D9313 = 0;
        base[0xABDA] = base[0xABDA] + 1; return;
    case 0xCD:
        base[0xABDA] = 0x96; return;
    }
}
