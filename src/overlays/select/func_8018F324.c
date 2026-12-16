#include "common.h"
/*
 * The dispatcher uses the incoming s3 in state 2 when no direction button
 * initializes it.  The native register declarations below model that ABI
 * state; the reference form supplies it as an explicit argument.
 */
#ifdef WE3_8018F324_REFERENCE
#define AFTER_CALL(v) ((void)0)
#else
#define AFTER_CALL(v) __asm__ volatile ("" : : "m"(v))
#endif
#ifdef WE3_8018F324_REFERENCE
#define CAPTURE_SCRATCH_BYTE(p) ((u32)*(u8 *)(p))
#else
#define CAPTURE_SCRATCH_BYTE(p) __extension__ ({ register u32 byte_capture __asm__("$2"); byte_capture = *(u8 *)(p); __asm__ ("" : "=r"(byte_capture) : "0"(byte_capture)); byte_capture & 0xFF; })
#endif
#ifdef WE3_8018F324_REFERENCE
#define SCRATCH_BYTE_IS(p, c) ((u32)*(u8 *)(p) == (u32)(c))
#else
#define SCRATCH_BYTE_IS(p, c) __extension__ ({ register u32 byte_value __asm__("$2"); u32 byte_limit; byte_value = *(u8 *)(p); byte_limit = (c); __asm__ ("" : "=r"(byte_value), "=r"(byte_limit) : "0"(byte_value), "1"(byte_limit)); (byte_value & 0xFF) == byte_limit; })
#endif
#define M2C_FIELD(base, type, off) (*(type)((u32)(base) + (u32)(off)))
extern s32 func_8001CEE0();
extern u8 *func_8001D004();
extern s32 func_800219F4();
extern s32 func_8004FD14();
extern s32 func_8006EC80();
extern s32 func_8006F07C();
extern s32 func_8006F0DC();
extern s32 func_8006F1EC();
extern s32 func_800AB620();
extern s32 func_800ACEC8();
extern s32 func_800ACEE8();
extern s32 func_800BA518();
extern s32 func_800C5E4C();
extern s32 func_8018E2C0();
extern s32 func_8018E3B4();
extern s32 func_8018E4F0();
extern s32 func_80191E44();
extern s32 func_80191E80();
extern s32 func_80192174();
extern s32 func_80192334();
extern s32 func_80192428();
extern s32 func_80192594();
extern s32 func_80192720();
extern s32 func_80192848();
extern s32 func_801929B4();
extern s32 func_80192A30();
extern s32 func_801930F4();
extern s32 func_80193884();
extern s32 func_80193990();
extern s32 func_80193EA0();
extern s32 func_80193FB4();
extern s32 func_801940EC();
extern s32 func_801941E0();
extern s32 func_801942E0();
extern s32 func_801B8708();
extern u8 D_800AD638;
extern u8 D_800FF748;
extern u8 D_8010A322;
extern s16 D_8010A5A4;
extern u8 D_8010A5A8;
extern s32 D_8011D614;
extern s32 D_8011D618;
extern s32 D_8011D634;
extern s32 D_8011D638;
extern s32 D_8011D63C;
extern s32 D_8011D640;
extern s32 D_8011D644;
extern s32 D_8011D648;
extern s32 D_8011D64C;
extern s32 D_8011D650;
extern s32 D_8011D720;
extern s32 D_8011D724;
extern s32 D_801D1AFC;
extern s8 D_801D1B00;
extern s8 D_801D1B11;
extern s8 D_801D1B19;
extern u8 D_801D1B1A;
extern u8 D_801D1B1B;
extern u8 D_801D1B1C;
extern s32 D_801D1B20;
extern u8 D_801D1B24;
#ifndef WE3_8018F324_REFERENCE
extern u8 state72_attempt_byte __asm__("D_801D1B24+1");
#else
#define state72_attempt_byte M2C_FIELD(&D_801D1B24, u8 *, 1)
#endif
extern u8 D_801D58C4;
extern s32 D_801D590C;
extern s32 D_801D5948;
extern s32 D_801D595C;
extern u32 D_801D5A48;
extern s32 D_801D7D40;
extern u8 D_801D7D44;
extern s32 D_801D7D4C;
extern s32 D_801D7D50;
extern u8 D_801D7D54;
extern u16 D_801D7D56;
extern u8 D_801D7D58;
extern u8 D_801D7D60;
extern u8 D_801D7D68;
extern u8 D_801D7D78;
extern u8 D_801D7D80;
extern u8 D_801D7DA0;
extern s32 D_801D8A74;
extern s32 D_801D8C68;
extern u8 D_801D8D90;
extern u8 D_801D8DA8;
extern s8 D_801D8DBD;
extern u8 D_801D8DFC;
extern s8 D_801D8FB8;
extern s8 D_801D93BB;
extern u8 D_801DA070;
extern u8 D_801DA2C8;

/*
 * Preserve the incoming callee-saved registers and return address explicitly:
 * s3 can be read before this dispatcher assigns it.
 */
#ifndef WE3_8018F324_REFERENCE
register s32 native_r16 __asm__("$16");
register s32 native_r17 __asm__("$17");
register s32 native_r18 __asm__("$18");
register s32 native_r19 __asm__("$19");
register s32 native_r20 __asm__("$20");
register s32 native_r21 __asm__("$21");
register s32 native_r22 __asm__("$22");
register s32 native_r23 __asm__("$23");
register s32 native_r31 __asm__("$31");
#endif
#ifdef WE3_8018F324_REFERENCE
void func_8018F324(s32 reference_incoming_s3) {
#else
void func_8018F324(void) {
#endif
    register u8 *work __asm__("$20");
#ifndef WE3_8018F324_REFERENCE
    s32 saved_r16;
    s32 saved_r17;
    s32 saved_r18;
    s32 saved_r19;
    s32 saved_r20;
    s32 saved_r21;
    s32 saved_r22;
    s32 saved_r23;
    s32 saved_r31;
#endif

    register u8 *scratch __asm__("$21");
    register u8 *pair __asm__("$17");
    register u8 *rect1 __asm__("$22");
    register u8 *rect0 __asm__("$16");
    register u32 button_mask __asm__("$23");
    u32 phase_21;
    register u32 state21_value __asm__("$2");
    s32 selector_91;
    register s32 two_select91 __asm__("$8");
    u32 marker_91;
    register s32 state90_index __asm__("$16");
    register s32 call_a0 __asm__("$4");
    register s32 call_a1 __asm__("$5");
    register s32 call_a2 __asm__("$6");
    register s32 call_a3 __asm__("$7");
    register s32 state0_24 __asm__("$2");
    register s32 state0_128 __asm__("$2");
    register u32 d0_type __asm__("$2");
    register s32 d0_one __asm__("$17");
    register u8 *rect_arg __asm__("$6");
    register s32 state0_one __asm__("$16");
    register s32 state0_three __asm__("$17");
    register s32 state0_28 __asm__("$18");
    register s32 state0_six __asm__("$19");
    register s32 state0_four __asm__("$17");
    register s32 state_block28 __asm__("$19");
    register s32 state_block4096 __asm__("$17");
    register s32 state_block128 __asm__("$16");
    register s32 state_block3 __asm__("$18");

    register s32 two_91 __asm__("$16");
    register u32 loaded_phase __asm__("$2");
    u32 state24_mode;
    u32 state24_six;
    u32 state2_initial;
    s32 state2_index;
    register u32 state2_shift __asm__("$2");
    u32 state2_low;
    u32 state2_buttons;
    register u32 state2_mode __asm__("$2");
    register u32 state2_advanced __asm__("$2");
    register s32 state2_current __asm__("$2");
    register s32 state9b_result __asm__("$2");
    u32 state9b_buttons;
    u32 state61_buttons;
    u32 state91_buttons;
    s32 state3_index;
    u32 state3_last;
    u32 rect_width;
    u32 rect_height;
    register s32 choice __asm__("$4");
    u32 selector;
    u8 initial_mode;
    u8 persisted_mode;
    s16 temp_a0_2;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 temp_v0_3;
    register s32 first_result __asm__("$4");
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1;
    u32 scan_low;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_a1;
    register s32 state30_arg0 __asm__("$4");
    register s32 state30_arg2 __asm__("$6");
    register s32 state30_arg3 __asm__("$7");
    s32 state_call_arg;
    s32 state_call_width;
    register s32 var_s0_3 __asm__("$16");
    u32 state2_one;
    register s32 var_s0_4 __asm__("$16");
    register s32 var_s0_5 __asm__("$16");
    register s32 var_s0_6 __asm__("$16");
#ifdef WE3_8018F324_REFERENCE
    s32 var_s3 = reference_incoming_s3;
#else
    register s32 var_s3 __asm__("$19") = native_r19;
#endif
    s32 var_v0_2;
    register s32 var_v0_3 __asm__("$2");
    s32 var_v0_6;
    s32 selected_mode;
    u32 temp_a1;
    u32 temp_a2_2;
    register u32 input_marker __asm__("$2");
    u32 state_input_arg0;
    u32 state_input_arg1;
    u32 state_input_timer;
    s8 var_v0_13;
    register u16 temp_s2_2 __asm__("$18");
#ifndef WE3_8018F324_REFERENCE
    register u16 native_s2_snapshot __asm__("$18");
#endif
    u16 temp_v0_10;
    register u32 temp_v0_8 __asm__("$2");
    register u32 temp_v0_9 __asm__("$2");
    s32 state4_index;
    u32 temp_v1_3;
    u32 state4_test;
    u16 temp_v1_4;
    u32 temp_v1_7;
    u32 state71_test;
    register u32 var_v0 __asm__("$2");
    u8 temp_v0_12;
    u32 state72_attempt;
    s32 state72_arg0;
    register u32 var_v0_10 __asm__("$2");
    register u32 var_v0_11 __asm__("$2");
    u8 var_v0_12;
    register u32 var_v0_4 __asm__("$2");
    u8 var_v0_5;
    register u32 var_v0_8 __asm__("$2");
    u8 var_v1;
    register u8 *temp_v0_13 __asm__("$2");

    selector = D_8010A322;
#ifndef WE3_8018F324_REFERENCE
    saved_r20 = native_r20;
#endif
    work = &D_800FF748;
#ifndef WE3_8018F324_REFERENCE
    saved_r21 = native_r21;
#endif
    scratch = (u8 *)0x1F800000;
#ifndef WE3_8018F324_REFERENCE
    saved_r17 = native_r17;
#endif
    pair = &D_8010A5A8;
#ifndef WE3_8018F324_REFERENCE
    saved_r22 = native_r22;
#endif
    rect1 = &D_801D8DA8;
#ifndef WE3_8018F324_REFERENCE
    saved_r16 = native_r16;
#endif
    rect0 = &D_801D8D90;
#ifndef WE3_8018F324_REFERENCE
    saved_r23 = native_r23;
#endif
    button_mask = 0x20;
#ifndef WE3_8018F324_REFERENCE
    saved_r31 = native_r31;
#endif
#ifndef WE3_8018F324_REFERENCE
    saved_r19 = native_r19;
    saved_r18 = native_r18;
#endif
    if (selector >= 241) goto selector_default;
#ifndef WE3_8018F324_REFERENCE
    __asm__ ("" : "=r"(work), "=r"(scratch) : "0"(work), "1"(scratch));
#endif
    switch (selector) {                           /* switch 1 */
    case 0x0:                                       /* switch 1 */
        D_801D8DBD = 0;
        func_8004FD14(0);
        func_8006F1EC();
        *(u8 *)(scratch + 0x330) = 1;
        M2C_FIELD(work, s16 *, 0xABD6) = 0xFF;
        D_801D5A48 = 0;
        initial_mode = *(u8 *)(scratch + 0x2E1);
        *(u8 *)(scratch + 0x2A2) = 0x82;
        M2C_FIELD(&D_801D7D44, u8 *, 0) = 0U;
        M2C_FIELD(&D_801D7D44, u8 *, 1) = 0U;
        if ((initial_mode & 0xFF) == 6) {
            func_8001CEE0(4, 0x5005, 0, 0, 0, 0x18, 0, 1);
            M2C_FIELD(work, s32 *, 0x5E60) = 3;
            D_801D8DFC = 0;
        } else {
            func_8001CEE0(4, 0x5006, 0, 0, 0, 0x18, 0, 1);
            M2C_FIELD(work, s32 *, 0x5E60) = 3;
        }
        call_a0 = 5;
        call_a1 = 0x300C;
        call_a2 = 0;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        state0_24 = 0x18;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_24) : "0"(state0_24));
#endif
        state0_one = 1;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_one) : "0"(state0_one));
#endif
        func_8001CEE0(call_a0, call_a1, call_a2, call_a3, 0, state0_24, 0, state0_one);
        call_a0 = 1;
        call_a1 = 0x5001;
        call_a2 = 0;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        state0_three = 3;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_three) : "0"(state0_three));
#endif
        state0_28 = 28;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_28) : "0"(state0_28));
#endif
        M2C_FIELD(work, s32 *, 0x5E88) = state0_three;
        func_8001CEE0(call_a0, call_a1, call_a2, call_a3, 0, state0_28, 0, state0_one);
        M2C_FIELD(work, s32 *, 0x5DE8) = state0_three;
        func_8001CEE0(3, 0x5004, 0, 0, 0, 0x17, 0, state0_one);
        M2C_FIELD(work, s32 *, 0x5E38) = state0_three;
        call_a0 = 6;
        call_a1 = 0x5002;
        call_a2 = 0;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        state0_six = 6;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_six) : "0"(state0_six));
#endif
        func_8001CEE0(call_a0, call_a1, call_a2, call_a3, state0_one, state0_six, 0, state0_one);
        M2C_FIELD(work, s32 *, 0x5EB0) = state0_three;
        func_8001CEE0(0xF, 0x5003, 0, 0, 0, 0x1B, 0, state0_one);
        M2C_FIELD(work, s32 *, 0x6018) = state0_three;
        func_8001CEE0(0x10, 0x5000, 0, 0, 0, state0_28, 0, state0_one);
        M2C_FIELD(work, s32 *, 0x6040) = state0_three;
        func_80193FB4(0x35, 0x5009, 0, 0, 0, 9, 0xBA, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, state0_six, state0_one);
        call_a0 = 0;
        call_a1 = 0;
        call_a2 = (s32)rect1;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        M2C_FIELD(rect1, s16 *, 0) = -0xA9;
        M2C_FIELD(rect1, s16 *, 2) = 0x33;
        M2C_FIELD(rect1, s16 *, 4) = 0x154;
        M2C_FIELD(rect1, s16 *, 6) = 0x2C;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "m"(M2C_FIELD(rect1, s16 *, 6)));
#endif
        state0_128 = 0x80;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_128) : "0"(state0_128));
#endif
        state0_four = 4;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state0_four) : "0"(state0_four));
#endif
        M2C_FIELD(rect1, s8 *, 8) = 0;
        M2C_FIELD(rect1, s8 *, 9) = 0;
        M2C_FIELD(rect1, u8 *, 0xA) = state0_128;
        func_801940EC(call_a0, call_a1, (u8 *)call_a2, call_a3, state0_four, state0_one);
        call_a0 = 1;
        call_a1 = 0;
        call_a2 = (s32)rect1;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        M2C_FIELD((u8 *)call_a2, s16 *, 0) = 0x15;
        M2C_FIELD((u8 *)call_a2, s16 *, 2) = -0x45;
        M2C_FIELD((u8 *)call_a2, s16 *, 4) = 0x97;
        M2C_FIELD((u8 *)call_a2, s16 *, 6) = 0x5D;
        func_801940EC(call_a0, call_a1, (u8 *)call_a2, call_a3, state0_four, state0_one);
        persisted_mode = M2C_FIELD(work, u8 *, 0x8F1E);
        M2C_FIELD(work, s8 *, 0xAC20) = 0;
        M2C_FIELD(work, s8 *, 0xAC21) = 0;
        *(u16 *)(scratch + 0x294) = 0x30U;
        D_801D7D56 = persisted_mode;
        func_80192594(0);
        func_801929B4(0);
        D_801D7D40 = 2;
        goto block_336;
    case 0x1:                                       /* switch 1 */ {
    register s32 var_s0 __asm__("$16");
    register s32 var_s1 __asm__("$17");
    register s32 var_s3_2 __asm__("$19");
    register u32 scan_size __asm__("$22");
    u32 name_pointer;
    register s32 result_a0 __asm__("$4");
    s32 temp_v0_4;
    register u8 *temp_a2 __asm__("$6");
    s32 state1_resource;
    u8 *state1_good_node;
    register u8 *state1_bad_node __asm__("$2");
    register s32 temp_s2 __asm__("$18");
    register s32 var_s0_2 __asm__("$16");
    s32 state1_one;
    s32 state1_reciprocal;

    s16 temp_a0;
        var_v0 = *(u16 *)(scratch + 0x294);
        if (var_v0 == 0) {
            var_v0_2 = 0x230;
            D_801D7D54 = 0;
            M2C_FIELD(&D_801D7D44, u8 *, 1) = 0U;
            do {
                *(u8 *)((u32)&D_801DA070 + var_v0_2) = 0;
                var_v0_2 -= 0x28;
            } while (var_v0_2 >= 0);
            M2C_FIELD(work, s8 *, 0x5DEC) = 1;
            M2C_FIELD(work, s8 *, 0x656C) = 0;
            func_80193EA0();
            temp_v0_2 = func_80192848(0);
            D_801D8C68 = temp_v0_2;
            var_s0 = 0;
            if (temp_v0_2 == 0) {
                func_80192594(0);
                do {
                    temp_v0_3 = func_80192720(0);
                    D_801D7D4C = temp_v0_3;
                    first_result = temp_v0_3;
                } while (temp_v0_3 == 0);
                if (first_result == -2) {
                    goto state_result_minus2;
                }
                if (first_result < -1) {
                    if (first_result == -3) {
                        goto state_result_minus3;
                    }
                    goto abi_restore_regs;
                }
                if (temp_v0_3 == -1) {
                    goto state_result_minus1;
                }
                var_s0 = 0;
                if (temp_v0_3 == 1) {
                    goto block_23;
                }
                goto abi_restore_regs;
state_result_minus3:
                D_801D7D54 = 1;
                var_s0 = 0;
                if (D_801D8DFC != 0) {
                    goto block_23;
                }
                func_80192594(0);
                var_v0_3 = 0x50;
                goto block_56;
state_result_minus2:
                AFTER_CALL(D_801D8C68);
                var_v0_3 = 0x60;
                goto block_56;
state_result_minus1:
#ifndef WE3_8018F324_REFERENCE
                __asm__ volatile ("" : : "r"(temp_v0_3));
#endif
                var_v0_3 = 0x90;
                goto block_56;
            } else {
block_23:
                scan_size = 0x100;
                var_s1 = 0;
                var_s3_2 = 0x30;
                D_801D7D50 = 0;
                D_801D7D58 = 0;
loop_24:
                name_pointer = (u32)&D_801D1B11;
                *(u8 *)name_pointer = var_s3_2;
                if (func_800ACEC8((s8 *)(name_pointer - 0x11), &D_801DA2C8) != 0) {
                    func_801929B4(0);
                    do {
                        temp_v0_4 = func_80192A30(0, 0, &D_801D1B00, D_801D1AFC, scan_size, 0);
                        D_801D7D4C = temp_v0_4;
                    } while (temp_v0_4 == 0);
                    result_a0 = temp_v0_4;
                    if (result_a0 == -2) {
                        goto scan_minus2;
                    }
                    if (result_a0 < -1) {
                        if (result_a0 == -4) {
                            goto scan_minus4;
                        }
                        goto scan_good;
                    }
                    if (temp_v0_4 == -1) {
                        goto scan_minus1;
                    }
                    if (temp_v0_4 == 1) {
                        func_80192334(var_s0);
                    }
                    goto scan_good;
scan_minus4:
                    var_v0_3 = 0x90;
                    goto block_56;
scan_minus1:
                    AFTER_CALL(D_801D7D4C);
                    var_v0_3 = 0x90;
                    goto block_56;
scan_minus2:
                    AFTER_CALL(D_801D7D4C);
                    var_v0_3 = 0x60;
                    goto block_56;
scan_good:
                                temp_a2 = func_8001D004(0x5003);
                                if (*(u8 *)((u32)&D_801D7D60 + var_s0) == 2) {
                                    M2C_FIELD(((u8 *)((u32)var_s1 + (u32)temp_a2)), s8 *, 4) = (s8) ((*(u8 *)((u32)&D_801D7D58 + var_s3_2) & 7) * 0xB);
                                } else {
                                    M2C_FIELD(((u8 *)((u32)var_s1 + (u32)temp_a2)), s8 *, 4) = 0x42;
                                }
                                temp_s2 = *(u8 *)((u32)&D_801D7D40 + var_s3_2);
#ifndef WE3_8018F324_REFERENCE
                                __asm__ volatile ("" : : "r"(temp_s2));
#endif
                                temp_v1 = CAPTURE_SCRATCH_BYTE(scratch + 0x2E1);
                                D_801D7D50 = 1;
                                state1_resource = 0x5002;
                                if (temp_v1 == 6) goto state1_mode_good;
#ifndef WE3_8018F324_REFERENCE
                                __asm__ volatile ("" : "=r"(state1_resource) : "0"(state1_resource));
#endif
                                if (temp_v1 == *(u8 *)((u32)&D_801D7D60 + var_s0)) {
                                    state1_resource = 0x5002;
state1_mode_good:
                                    state1_good_node = (u8 *)((u32)var_s1 + (u32)temp_a2);
#ifndef WE3_8018F324_REFERENCE
                                    __asm__ volatile ("" : : "r"(temp_a2));
#endif
                                    M2C_FIELD(state1_good_node, u8 *, 0xA) = 0xC6;
                                    func_800219F4((u8 *)((u32)func_8001D004(state1_resource) + var_s1), temp_s2, 0);
                                    *(u8 *)((u32)&D_801D7DA0 + var_s0) = 1;
                                    D_801D7D58 += 1;
                                    var_s1 += 0xC;
                                    goto block_45;
                                }
                                state1_bad_node = (u8 *)((u32)var_s1 + (u32)temp_a2);
                                M2C_FIELD(state1_bad_node, u8 *, 0xA) = 0xA8;
                                func_800219F4((u8 *)((u32)func_8001D004(state1_resource) + var_s1), temp_s2, 0);
                                *(u8 *)((u32)&D_801D7DA0 + var_s0) = 0xFF;
                                goto block_44;
                } else {
block_44:
                    var_s1 += 0xC;
block_45:
                    var_s0 += 1;
                    var_s3_2 += 1;
                    if (var_s0 >= 5) {
                        if (D_801D8DFC == 0) {
                            var_s0_2 = 0;
                            if (D_801D7D58 == 0) {
                                var_v0_3 = 0x50;
                            } else {
#ifndef WE3_8018F324_REFERENCE
                                __asm__ volatile ("" : : "r"(var_s0_2));
#endif
                                goto state1_loop_first;
                                while (var_s0_2 < 5) {
state1_loop_first:
                                /*
                                 * Signed division by five uses this reciprocal.
                                 * Both operands observe the same initialized
                                 * value; the empty template changes no state.
                                 * The reference expression below is ordinary %.
                                 */
                                state1_reciprocal = 0x66666667;
#ifndef WE3_8018F324_REFERENCE
                                __asm__ volatile ("" : : "r"(state1_reciprocal), "r"(state1_reciprocal));
#endif
                                temp_a0 = (s16)D_801D7D56 % 5;
                                state1_one = 1;
#ifndef WE3_8018F324_REFERENCE
                                __asm__ ("" : "=r"(state1_one) : "0"(state1_one));
#endif
                                D_801D7D56 = (u16) temp_a0;
                                    if (*(u8 *)((u32)&D_801D7DA0 + temp_a0) == state1_one) {
                                        goto block_55;
                                    }
                                D_801D7D56 = temp_a0 + 1;
                                var_s0_2 += 1;
                                }
                                goto block_55;
                            }
                        } else {
                            if (D_801D7D50 != 0) {
                                goto block_55;
                            }
                            if (D_801D8C68 == 0xF) {
                                var_v0_3 = 0x80;
                                goto block_56;
                            }
block_55:
                            M2C_FIELD(work, s16 *, 0x5DFA) = (s16) ((s16) D_801D7D56 * 0x14);
                            func_80193990();
                            func_80192594(0);
                            var_v0_3 = 2;
                        }
                    } else {
                        goto loop_24;
                    }
                }
block_56:
                D_801D7D40 = var_v0_3;
                M2C_FIELD(work, u8 *, 0xABDA) = 0xD4U;
                goto abi_restore_regs;
            }
        } else {
            var_v0 -= 1;
            goto block_224;
        }
        break;
    }
    case 0x2:                                       /* switch 1 */
        if ((func_80193884() == 0) && (func_8006F07C(0x10) != 0)) {
            state2_initial = D_801D7D56;
            temp_s2_2 = state2_initial;
            if (((u8) D_801D7D58 >= 2U) || (D_801D8DFC != 0)) {
                if (*(u16 *)(scratch + 0x234) & 0x1000) {
                    state2_advanced = state2_initial + 4;
                    D_801D7D56 = state2_advanced;
                    var_s3 = 4;
                    func_800AB620(0x50D);
                }
                if (*(u16 *)(scratch + 0x234) & 0x4000) {
                    var_s3 = 1;
                    D_801D7D56 += 1;
                    func_800AB620(0x50D);
                }
                if (D_801D8DFC != 0) {
                    D_801D7D56 = (s16)D_801D7D56 % 5;
                } else {
                    goto block_67;
                }
            } else {
block_67:
                state2_current = (s16) D_801D7D56;
                state2_low = temp_s2_2 & 0xFF;
#ifndef WE3_8018F324_REFERENCE
                __asm__ ("" : "=r"(state2_low) : "0"(state2_low));
#endif
                if (state2_current == state2_low) {
                    goto state2_have_current;
                }
                {
                    var_s0_3 = 0;
#ifndef WE3_8018F324_REFERENCE
                    __asm__ volatile ("" : "=r"(state2_current) : "0"(state2_current) : "memory");
#endif
                    goto state2_loop_first;
                    while (var_s0_3 < 5) {
state2_loop_first:
                        temp_a0_2 = (s16)D_801D7D56 % 5;
                        state2_one = 1;
#ifndef WE3_8018F324_REFERENCE
                    __asm__ ("" : "=&r"(scan_low) : "0"(state2_low), "r"(state2_low));
#else
                    scan_low = state2_low;
#endif
#ifndef WE3_8018F324_REFERENCE
                        state2_shift = (u32)temp_a0_2 << 16;
                        state2_index = (s32)state2_shift >> 16;
#else
                        state2_index = temp_a0_2;
#endif
                        D_801D7D56 = (u16) temp_a0_2;

                        if ((*(u8 *)((u32)&D_801D7DA0 + state2_index) == state2_one) && (state2_index != scan_low)) {
                            break;
                        }
                        D_801D7D56 = (u16)((u32)temp_a0_2 + (u32)var_s3);
                        var_s0_3 += 1;
                    }
#ifndef WE3_8018F324_REFERENCE
#endif
                }
            }
            state2_current = (s16)D_801D7D56;
state2_have_current:
            M2C_FIELD(work, s16 *, 0x5DFA) = (s16) (state2_current * 0x14);
            if (state2_current != (temp_s2_2 & 0xFF)) {
                func_80193990();
            }
#ifndef WE3_8018F324_REFERENCE
            native_s2_snapshot = temp_s2_2;
            __asm__ ("" : : "r"(native_s2_snapshot));
#endif
            if (*(u8 *)((u32)&D_801D7DA0 + (s16) D_801D7D56) != 0) {
                if (*(u16 *)(scratch + 0x234) & 0x10) {
                    func_801929B4(0);
                    var_v0_4 = 0x40;
                    goto block_84;
                }
                goto block_79;
            }
            M2C_FIELD(work, s8 *, 0x656C) = 0;
block_79:
            if (func_80191E44() == 0) {
                state2_buttons = *(u16 *)(scratch + 0x234);
                if (state2_buttons & button_mask) {
                    state2_mode = D_801D8DFC;
                    if (state2_mode == 0) {
                        var_v0_4 = 0x10;
                        goto block_84;
                    }
                    state2_mode = *(u8 *)((u32)&D_801D7DA0 + (s16) D_801D7D56);
                    if (state2_mode != 0) {
                        var_v0_4 = 0x30;
                        goto block_84;
                    }
                    var_v0_4 = 0x20;
block_84:
                    M2C_FIELD(work, u8 *, 0xABDA) = var_v0_4;
                    func_800AB620(0x528);
                    goto abi_restore_regs;
                }
            } else {
block_275:
                M2C_FIELD(work, u8 *, 0xABDA) = 0xE0U;
                goto abi_restore_regs;
            }
        } else {
        default:                                    /* switch 1 */
            goto abi_restore_regs;
        }
        break;
    case 0x3:                                       /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            func_80193990();
            func_8001CEE0(2, 0x5008, 0x50000000, 0, 0, 0x17, 0, 1);
            state3_index = (s16) D_801D7D56;
            M2C_FIELD(work, s32 *, 0x5E10) = 3;
            D_801D1B1B = *(u8 *)((u32)&D_801D7D80 + state3_index);
            M2C_FIELD(&D_801D1B1C, u8 *, 0) = *(u8 *)((u32)&D_801D7D78 + state3_index);
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            state3_last = *(u8 *)((u32)&D_801D7D68 + state3_index);
            D_800AD638 = 0;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase), "m"(D_800AD638));
#endif
            M2C_FIELD(work, u8 *, 0xABDA) = loaded_phase + 1;
            M2C_FIELD(&D_801D1B1C, u8 *, 1) = state3_last;
            goto abi_restore_regs;
        }
        break;
    case 0x4:                                       /* switch 1 */
        if (func_8006F07C(0x10) != 0) {
            if (func_80193884() != 0) {
                M2C_FIELD(work, s8 *, 0x5E14) = 0;
                goto abi_restore_regs;
            }
            if (func_80191E44() != 0) {
                M2C_FIELD(work, s8 *, 0x5E14) = 0;
                M2C_FIELD(work, u8 *, 0xABDA) = 0xD9U;
            }
            temp_v1_3 = *(u16 *)(scratch + 0x234);
            state4_test = temp_v1_3 & button_mask;
            if (state4_test) {
                M2C_FIELD(work, s8 *, 0x5E14) = 0;
                M2C_FIELD(work, u8 *, 0xABDA) = 0x30U;
                func_800AB620(0x528);
                goto abi_restore_regs;
            }
            if (temp_v1_3 & 0x1000) {
                if (*(u8 *)((u32)&D_801D7D60 + (s16) D_801D7D56) == 1) {
                    var_v0_5 = D_800AD638 + 2;
                } else {
                    var_v0_5 = D_800AD638 + 1;
                }
                D_800AD638 = var_v0_5;
                func_800AB620(0x50D);
            } else {
                state4_test = temp_v1_3 & 0x4000;
                if (state4_test) {
                    func_800AB620(0x50D);
                    D_800AD638 += 1;
                }
            }
            if (*(u8 *)((u32)&D_801D7D60 + (s16) D_801D7D56) == 1) {
                D_800AD638 %= 3;
            } else {
                D_800AD638 &= 1;
            }
            temp_v1_4 = *(u16 *)(scratch + 0x234);
            if (temp_v1_4 & 0x8000) {
                func_800AB620(0x50D);
                choice = D_800AD638;
                switch (choice) {               /* switch 3; irregular */
                case 0:                             /* switch 3 */
                    M2C_FIELD(pair, u8 *, 1) = (u8) (M2C_FIELD(pair, u8 *, 1) + 2);
                    break;
                case 1:                             /* switch 3 */
                    M2C_FIELD(pair, u8 *, 0) = (u8) (M2C_FIELD(pair, u8 *, 0) + 5);
                    break;
                case 2:                             /* switch 3 */
                    temp_v1_5 = CAPTURE_SCRATCH_BYTE(scratch + 0x2E2);
                    if (temp_v1_5 == choice) {
                        goto block_137;
                    }
                    if (temp_v1_5 < 3) {
                        if (temp_v1_5 == 0) {
                            goto block_switch4_zero;
                        }
                        goto end_adjust;
                    }
                    if (temp_v1_5 != 3) {
                        goto end_adjust;
                    }
                    goto block_134;
                }
            } else if (temp_v1_4 & 0x2000) {
                func_800AB620(0x50D);
                choice = D_800AD638;
                switch (choice) {               /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    M2C_FIELD(pair, u8 *, 1) = (u8) (M2C_FIELD(pair, u8 *, 1) + 1);
                    break;
                case 1:                             /* switch 5 */
                    M2C_FIELD(pair, u8 *, 0) = (u8) (M2C_FIELD(pair, u8 *, 0) + 1);
                    break;
                case 2:                             /* switch 5 */
                    temp_v1_6 = CAPTURE_SCRATCH_BYTE(scratch + 0x2E2);
                    if (temp_v1_6 == choice) {
                        goto block_switch4_zero;
                    }
                    if (temp_v1_6 < 3) {
                        if (temp_v1_6 == 0) {
                            goto block_134;
                        }
                        goto end_adjust;
                    }
                    if (temp_v1_6 == 3) {
                        goto block_137;
                    }
                    goto end_adjust;
block_134:
                    *(u8 *)(scratch + 0x2E2) = 2;
                    goto end_adjust;
block_switch4_zero:
                    *(u8 *)(scratch + 0x2E2) = 3;
                    goto end_adjust;
block_137:
                    *(u8 *)(scratch + 0x2E2) = 0;
                    break;
                }
            }
end_adjust:
            M2C_FIELD(pair, u8 *, 1) = (u8) (M2C_FIELD(pair, u8 *, 1) % 3);
            state4_index = (s16)D_801D7D56;
            M2C_FIELD(pair, u8 *, 0) = (u8) (M2C_FIELD(pair, u8 *, 0) % 6);
            *(u8 *)((u32)&D_801D7D80 + state4_index) = M2C_FIELD(pair, u8 *, 1);
            *(u8 *)((u32)&D_801D7D78 + (s16) D_801D7D56) = M2C_FIELD(pair, u8 *, 0);
            *(u8 *)((u32)&D_801D7D68 + (s16) D_801D7D56) = *(u8 *)(scratch + 0x2E2);
            selected_mode = D_800AD638;
            var_v0_6 = selected_mode * 8;
            goto block_200;
        }
        break;
    case 0x10:                                      /* switch 1 */
        func_801942E0(0, D_8011D720, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D720);
        goto block_312;
    case 0x11:                                      /* switch 1 */
        if (func_80193884() == 0) {
            if (func_80191E44() == 0) {
                if (*(u16 *)(scratch + 0x234) & 0x800) {
                    func_800AB620(0x528);
                    loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
                    M2C_FIELD(&D_801D7D44, u8 *, 1) = 1U;
                    loaded_phase = loaded_phase + 1;
                    goto block_314;
                }
            } else {
                goto block_339;
            }
        }
        break;
    case 0x12:                                      /* switch 1 */
        D_801D1B11 = (u8) D_801D7D56 + 0x30;
        do {

        } while (func_800ACEC8(&D_801D1B00, &D_801DA2C8) == 0);
        func_801929B4(0);
        func_801942E0(0, D_8011D724, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D724);
        loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
        D_801D5A48 = 0;
        loaded_phase = loaded_phase + 1;
        goto block_314;
    case 0x13:                                      /* switch 1 */
        M2C_FIELD(&D_801D7D44, u8 *, 1) = 1U;
        D_801D5A48 += 1;
        temp_v0_5 = func_80192A30(0, 0, &D_801D1B00, D_801D1AFC, 0x1E80, 1);
        D_801D7D4C = temp_v0_5;
        switch (temp_v0_5) {
        case 1:
            if (SCRATCH_BYTE_IS(scratch + 0x29A, 0x22)) {
                func_801B8708(1);
            }
            func_80192174();
            if (SCRATCH_BYTE_IS(scratch + 0x2E1, 6)) {
                AFTER_CALL(D_801D7D4C);
                var_v0_8 = 3;
                goto block_158;
            }
            var_v0_8 = 0xF0;
            goto block_158;
        case -4:
        case -1:
            var_v0_8 = 0x90;
            goto block_158;
        case -2:
            var_v0_8 = 0x60;
            goto block_158;
        case -3:
            var_v0_8 = 0x70;
            goto block_158;
        default:
            D_801D7D40 = 2;
            var_v0_8 = 0xD0;
block_158:
            M2C_FIELD(work, u8 *, 0xABDA) = var_v0_8;
        case 0:
            if (M2C_FIELD(work, u8 *, 0xABDA) != 0x13) {
                D_801D5A48 = 0;
            }
            break;
        }
        break;
    case 0x20:                                      /* switch 1 */
        if (D_801D8C68 == 0xF) {
            M2C_FIELD(work, u8 *, 0xABDA) = 0x80U;
            AFTER_CALL(D_801D8C68);
            goto abi_restore_regs;
        }
        func_801942E0(0, D_8011D638, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D638);
        goto block_312;
    case 0x21:                                      /* switch 1 */
        if (func_80193884() == 0) {
            if (func_80191E44() == 0) {
                if (*(u16 *)(scratch + 0x234) & 0x800) {
                    func_800AB620(0x528);
                    func_80192594(0);
                    func_80192428();
                    func_80191E80();
                    func_801929B4(0);
                    if (D_801D7D54 != 0) {
                        M2C_FIELD(&D_801D7D44, u8 *, 1) = 3U;
                        M2C_FIELD(work, u8 *, 0xABDA) = 0x70U;
                        AFTER_CALL(D_801D7D54);
                        goto abi_restore_regs;
                    }
                    func_801942E0(0, D_8011D63C, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
                    AFTER_CALL(D_8011D63C);
                    D_801D5A48 = 0;
                    phase_21 = M2C_FIELD(work, u8 *, 0xABDA);
#ifndef WE3_8018F324_REFERENCE
                    __asm__ volatile ("" : "=r"(phase_21) : "0"(phase_21) : "memory");
#endif
                    state21_value = 2;
#ifndef WE3_8018F324_REFERENCE
                    __asm__ ("" : "=r"(state21_value) : "0"(state21_value));
#endif
                    M2C_FIELD(&D_801D7D44, u8 *, 1) = state21_value;
                    D_801D1B1A = 0;
#ifndef WE3_8018F324_REFERENCE
                    __asm__ volatile ("" : "=r"(phase_21) : "0"(phase_21) : "memory");
#endif
                    M2C_FIELD(work, u8 *, 0xABDA) = phase_21 + 1;
                    goto abi_restore_regs;
                }
            } else {
                goto block_339;
            }
        }
        break;
    case 0x22:                                      /* switch 1 */
        D_801D5A48 += 1;
        temp_v0_6 = func_801930F4(0, 0, 1, &D_801D1B00, D_801D1AFC, 0x1E80);
        switch (temp_v0_6) {
        case 1:
            /* fallthrough */
        default:
            if (func_80193884() != 0) {
                break;
            }
            func_801929B4(0);
            var_v0_10 = M2C_FIELD(work, u8 *, 0xABDA) + 1;
            goto block_176;
        case -4:
        case -1:
            var_v0_10 = 0x90;
            goto block_176;
        case -2:
            var_v0_10 = 0x60;
            goto block_176;
        case -3:
            var_v0_10 = 0x70;
block_176:
            M2C_FIELD(work, u8 *, 0xABDA) = var_v0_10;
        case 0:
            if ((u32) (M2C_FIELD(work, u8 *, 0xABDA) - 0x22) >= 2U) {
                D_801D5A48 = 0;
                goto abi_restore_regs;
            }
            break;
        }
        break;
    case 0x23:                                      /* switch 1 */
        D_801D5A48 += 1;
        temp_v0_7 = func_80192A30(0, 0, &D_801D1B00, D_801D1AFC, 0x1E80, 1);
        switch (temp_v0_7) {
        case 1:
            /* fallthrough */
        default:
            var_v0_11 = M2C_FIELD(work, u8 *, 0xABDA) + 1;
            goto block_185;
        case -4:
        case -1:
            var_v0_11 = 0x90;
            goto block_185;
        case -2:
            var_v0_11 = 0x60;
            goto block_185;
        case -3:
            var_v0_11 = 0x70;
block_185:
            M2C_FIELD(work, u8 *, 0xABDA) = var_v0_11;
        case 0:
            if (M2C_FIELD(work, u8 *, 0xABDA) != 0x23) {
                D_801D5A48 = 0;
            }
            break;
        }
        break;
    case 0x24:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            D_801D7D40 = 2;
            state24_mode = *(u8 *)(scratch + 0x2E1);
            *(u16 *)(scratch + 0x294) = 0U;
            M2C_FIELD(work, u8 *, 0xABDA) = 0xD0U;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(state24_mode) : "0"(state24_mode) : "memory");
#endif
            state24_six = 6;
            if ((state24_mode & 0xFF) == state24_six) {
                goto abi_restore_regs;
            }
            goto block_275;
        }
        break;
    case 0x30:                                      /* switch 1 */
        if (SCRATCH_BYTE_IS(scratch + 0x2E1, 6)) {
            state30_arg0 = 0;
            state30_arg2 = -0xA2;
            var_a1 = D_801D595C;
            state30_arg3 = 0x37;
        } else {
            state30_arg0 = 0;
            state30_arg2 = -0xA2;
            state30_arg3 = 0x37;
            var_a1 = D_8011D640;
        }
        func_801942E0(state30_arg0, var_a1, state30_arg2, state30_arg3, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
        M2C_FIELD(&D_801D7D44, u8 *, 1) = 2U;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
        M2C_FIELD(work, u8 *, 0xABDA) = (u8) (loaded_phase + 1);
        /* fallthrough */
    case 0x31:                                      /* switch 1 */
        if (func_80193884() == 0) {
            if (func_80191E44() != 0) {
                if (SCRATCH_BYTE_IS(scratch + 0x2E1, 6)) {
                    M2C_FIELD(work, u8 *, 0xABDA) = 4U;
                    func_8001CEE0(2, 0x5008, 0x50000000, 0, 0, 0x17, 0, 1);
                    selected_mode = D_800AD638;
                    M2C_FIELD(work, s32 *, 0x5E10) = 3;
                    var_v0_6 = selected_mode * 8;
block_200:
                    M2C_FIELD(work, s16 *, 0x5E22) = (var_v0_6 - selected_mode) * 2;
                    func_80193990();
                    goto abi_restore_regs;
                }
                goto block_339;
            }
            if (*(u16 *)(scratch + 0x234) & 0x800) {
                func_800AB620(0x528);
                func_80192594(0);
                D_801D1B1A = 1;
                func_801929B4(0);
                func_801942E0(0, D_8011D63C, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
                AFTER_CALL(D_8011D63C);
                func_80192428();
                func_80191E80();
                M2C_FIELD(work, u8 *, 0xABDA) = 0x22U;
                M2C_FIELD(&D_801D7D44, u8 *, 1) = 2U;
                D_801D5A48 = 0;
                goto abi_restore_regs;
            }
        }
        break;
    case 0x40:                                      /* switch 1 */
        func_801942E0(0, D_8011D644, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D644);
        goto block_312;
    case 0x41:                                      /* switch 1 */
        if (func_80193884() == 0) {
            if (func_80191E44() == 0) {
                if (*(u16 *)(scratch + 0x234) & 0x800) {
                    func_80192594(0);
                    func_801942E0(0, D_8011D648, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
                    AFTER_CALL(D_8011D648);
                    func_800AB620(0x528);
                    loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
                    *(u16 *)(scratch + 0x294) = 0xEU;
                    goto block_313_captured;
                }
            } else {
                goto block_339;
            }
        }
        break;
    case 0x42:                                      /* switch 1 */
        temp_v0_8 = *(u16 *)(scratch + 0x294);
        if (temp_v0_8 == 0) {
            M2C_FIELD(&D_801D7D44, u8 *, 1) = 6U;
            M2C_FIELD(&D_801D1B24, u8 *, 0) = 0U;
            M2C_FIELD(work, u8 *, 0xABDA) = 0x99U;
            goto abi_restore_regs;
        }
        var_v0 = temp_v0_8 - 1;
        goto block_224;
    case 0x50:                                      /* switch 1 */
        state30_arg0 = 0;
        state30_arg2 = -0xA2;
        state30_arg3 = 0x37;
        state_call_arg = D_8011D614;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "r"(state_call_arg));
#endif
        state_call_width = 0x14E;
        M2C_FIELD(work, s8 *, 0x5DEC) = 0;
        M2C_FIELD(work, s8 *, 0x5E3C) = 0;
        func_801942E0(state30_arg0, state_call_arg, state30_arg2, state30_arg3, state_call_width, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D614);
        func_801929B4(0);
        goto block_312;
    case 0x51:                                      /* switch 1 */
        if ((func_80193884() == 0) && (func_8006F07C(0x10) != 0) && (*(u16 *)(scratch + 0x234) & 0xFFF)) {
            func_800AB620(0x529);
            goto block_275;
        }
        break;
    case 0x60:                                      /* switch 1 */
        D_801D7D56 = 0;
        M2C_FIELD(work, u8 *, 0x8F1E) = 0U;
        call_a0 = 8;
        call_a1 = 0x500A;
        call_a2 = 0;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        state_block28 = 0x1C;
        state_block4096 = 0x1000;
        state_block128 = 0x80;
        state_block3 = 3;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state_block28), "=r"(state_block4096), "=r"(state_block128), "=r"(state_block3) : "0"(state_block28), "1"(state_block4096), "2"(state_block128), "3"(state_block3));
#endif
        func_80193FB4(call_a0, call_a1, call_a2, call_a3, 0, state_block28, 0, state_block4096, state_block4096, 0, 0, state_block128, state_block128, state_block128, 0, state_block3, 0);
        func_80193FB4(9, 0x500B, 0, 0, 0, state_block28, 0, state_block4096, state_block4096, 0, 0, state_block128, state_block128, state_block128, 0, state_block3, 0);
        state30_arg0 = 0;
        state30_arg2 = -0xA2;
        state30_arg3 = 0x37;
        state_call_arg = D_8011D618;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "r"(state_call_arg));
#endif
        state_call_width = 0x14E;
        M2C_FIELD(work, s8 *, 0x5DEC) = 0;
        M2C_FIELD(work, s8 *, 0x5E3C) = 0;
        func_801942E0(state30_arg0, state_call_arg, state30_arg2, state30_arg3, state_call_width, 0, 0, 2, 0, state_block3, state_block3, 1);
        AFTER_CALL(D_8011D618);
        goto block_312;
    case 0x61:                                      /* switch 1 */
        if (func_8006F07C(0x10) != 0) {
            if (func_80191E44() == 0) {
                state61_buttons = *(u16 *)(scratch + 0x234);
                if (state61_buttons & button_mask) {
                    func_800AB620(0x528);
                    loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
                    D_801D1B20 = 0;
#ifndef WE3_8018F324_REFERENCE
                    __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
                    M2C_FIELD(work, u8 *, 0xABDA) = loaded_phase + 1;
                    func_801929B4(0);
                    goto abi_restore_regs;
                }
            } else {
                goto block_275;
            }
        }
        break;
    case 0x62:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            M2C_FIELD(work, u8 *, 0xABDA) = 0U;
            goto abi_restore_regs;
        }
        break;
    case 0x63:                                      /* switch 1 */
        temp_v0_9 = *(u16 *)(scratch + 0x294);
        if (temp_v0_9 == 0) {
            D_801D7D40 = 2;
            M2C_FIELD(work, u8 *, 0xABDA) = 0xD0U;
            M2C_FIELD(&D_801D7D44, u8 *, 0) = 0U;
            goto abi_restore_regs;
        }
        var_v0 = temp_v0_9 - 1;
block_224:
        *(u16 *)(scratch + 0x294) = var_v0;
        goto abi_restore_regs;
    case 0x70:                                      /* switch 1 */
        call_a0 = 8;
        call_a1 = 0x500A;
        call_a2 = 0;
        call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(call_a0), "=r"(call_a1), "=r"(call_a2), "=r"(call_a3) : "0"(call_a0), "1"(call_a1), "2"(call_a2), "3"(call_a3));
#endif
        state_block28 = 0x1C;
        state_block4096 = 0x1000;
        state_block128 = 0x80;
        state_block3 = 3;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(state_block28), "=r"(state_block4096), "=r"(state_block128), "=r"(state_block3) : "0"(state_block28), "1"(state_block4096), "2"(state_block128), "3"(state_block3));
#endif
        func_80193FB4(call_a0, call_a1, call_a2, call_a3, 0, state_block28, 0, state_block4096, state_block4096, 0, 0, state_block128, state_block128, state_block128, 0, state_block3, 0);
        func_80193FB4(9, 0x500B, 0, 0, 0, state_block28, 0, state_block4096, state_block4096, 0, 0, state_block128, state_block128, state_block128, 0, state_block3, 0);
        M2C_FIELD(work, s8 *, 0x5E3C) = 0;
        func_80192594(0);
        do {

        } while (func_80192720(0) == 0);
        func_801942E0(0, D_8011D64C, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D64C);
        goto block_312;
    case 0x71:                                      /* switch 1 */
        if ((func_80193884() == 0) && (func_8006F07C(0x10) != 0)) {
            if (func_80191E44() == 0) {
                temp_v1_7 = *(u16 *)(scratch + 0x234);
                state71_test = temp_v1_7 & button_mask;
                if (state71_test) {
                    func_800AB620(0x528);
                    D_801D1B20 = 0;
                    func_801929B4(0);
                    M2C_FIELD(work, u8 *, 0xABDA) = 0x62U;
                    goto abi_restore_regs;
                }
                state71_test = temp_v1_7 & 0x800;
                if (state71_test) {
                    func_800AB620(0x528);
                    func_801942E0(0, D_8011D634, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
                    AFTER_CALL(D_8011D634);
                    loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
                    *(u16 *)(scratch + 0x294) = 8U;
                    goto block_313_captured;
                }
            } else {
                goto block_275;
            }
        }
        break;
    case 0x72:                                      /* switch 1 */
        temp_v0_10 = *(u16 *)(scratch + 0x294) - 1;
        *(u16 *)(scratch + 0x294) = temp_v0_10;
        if (!(temp_v0_10 & 0xFFFF)) {
            temp_v0_11 = func_800C5E4C(0);
            if (temp_v0_11 == 1) {
                state72_arg0 = 0;
                func_801942E0(state72_arg0, D_8011D63C, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, temp_v0_11);
                AFTER_CALL(D_8011D63C);
                func_80192428();
                func_80191E80();
                func_801929B4(0);
                M2C_FIELD(work, u8 *, 0xABDA) = 0x22U;
                M2C_FIELD(&D_801D7D44, u8 *, 1) = 2U;
                state72_attempt_byte = 0U;
                goto abi_restore_regs;
            }
            state72_attempt = state72_attempt_byte;
            *(u16 *)(scratch + 0x294) = 1U;
            temp_v0_12 = state72_attempt + 1;
            state72_attempt_byte = temp_v0_12;
            if ((u32) (temp_v0_12 & 0xFF) >= 3U) {
                state72_attempt_byte = 0U;
                M2C_FIELD(work, u8 *, 0xABDA) = 0x90U;
                M2C_FIELD(&D_801D7D44, u8 *, 1) = 3U;
                goto abi_restore_regs;
            }
        }
        break;
    case 0x43:                                      /* switch 1 */
    case 0x73:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            D_801D7D40 = 2;
            *(u16 *)(scratch + 0x294) = 0U;
            M2C_FIELD(work, u8 *, 0xABDA) = 0xD0U;
            goto abi_restore_regs;
        }
        break;
    case 0x80:                                      /* switch 1 */
        M2C_FIELD(work, s8 *, 0x5DEC) = 0;
        M2C_FIELD(work, s8 *, 0x5E3C) = 0;
        func_80192594(0);
        func_801942E0(0, D_8011D650, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_8011D650);
        goto block_312;
    case 0x81:                                      /* switch 1 */
        if ((func_80193884() == 0) && (func_8006F07C(0x10) != 0)) {
            if (func_80191E44() != 0) {
                var_s0_4 = 0;
                do {
                    if (*(u8 *)((u32)&D_801D7DA0 + var_s0_4) != 0) {
                        var_s0_4 = 8;
                    }
                    var_s0_4 += 1;
                } while (var_s0_4 < 5);
                if (var_s0_4 != 5) {
                    func_800AB620(0x529);
                    func_80193990();
                    M2C_FIELD(work, s8 *, 0x5DEC) = 1;
                    goto block_340;
                }
                goto block_275;
            }
        }
        break;
    case 0x90:                                      /* switch 1 */
        if ((u32) (M2C_FIELD(&D_801D7D44, u8 *, 1) - 1) >= 2U) {
            M2C_FIELD(work, s8 *, 0x5DEC) = 0;
            M2C_FIELD(work, s8 *, 0x5E3C) = 0;
        }
        func_800AB620(0x512);
        state30_arg0 = 0;
        state30_arg2 = -0xA2;
        selector_91 = M2C_FIELD(&D_801D7D44, u8 *, 1);
        state90_index = selector_91 + 0x1C;
        func_801942E0(state30_arg0, *(s32 *)((u8 *)&D_801D58C4 + (state90_index * 4)), state30_arg2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "r"(state90_index));
#endif
        goto block_312;
    case 0x91:                                      /* switch 1 */
        if (func_80193884() != 0) {
            M2C_FIELD(&D_801D7D44, u8 *, 1) = 0U;
            goto abi_restore_regs;
        }
        if (func_8006F07C(0x10) == 0) {
            if (M2C_FIELD(&D_801D7D44, u8 *, 1) == 0) {
                M2C_FIELD(work, u8 *, 0xABDA) = 0x61U;
                goto abi_restore_regs;
            }
        } else {
            if (func_80191E44() != 0) {
                func_800AB620(0x529);
                selector_91 = M2C_FIELD(&D_801D7D44, u8 *, 1);
                two_91 = 2;
                if (selector_91 == two_91) {
                    goto selector_91_case2;
                }
                if (selector_91 < 3) {
                    if (selector_91 == 1) {
                        goto selector_91_case1;
                    }
                }
                var_v0_12 = 0xE0;
                goto selector_91_end;
selector_91_case2:
                func_80192594(0);
                M2C_FIELD(&D_801D1B24, u8 *, 0) = 0x20U;
                if (D_801D1B1A != 0) {
                    func_801942E0(0, D_801D5948, -0xA2, 0x37, 0x14E, 0, 0, two_91, 0, 3, 3, 1);
                    AFTER_CALL(D_801D5948);
                }
                var_v0_12 = 0x98;
                goto selector_91_end;
selector_91_case1:
                func_801929B4(0);
                var_v0_12 = 0xD8;
                D_801D7D40 = two_91;
selector_91_end:
                M2C_FIELD(work, u8 *, 0xABDA) = var_v0_12;
                M2C_FIELD(&D_801D7D44, u8 *, 1) = 0U;
                goto abi_restore_regs;
            }
            state91_buttons = *(u16 *)(scratch + 0x234);
            if (state91_buttons & button_mask) {
                func_800AB620(0x528);
                selector_91 = M2C_FIELD(&D_801D7D44, u8 *, 1);
                two_select91 = 2;
                if (selector_91 == two_select91) {
                    goto state91_two;
                }
                if (selector_91 < 3) {
                    if (selector_91 == 1) {
                        goto state91_one;
                    }
                } else if (selector_91 == 3) {
                    goto state91_three;
                }
                M2C_FIELD(work, u8 *, 0xABDA) = 0xE0;
                goto abi_restore_regs;
state91_one:
                    func_801942E0(0, D_8011D724, -0xA2, 0x37, 0x14E, 0, 0, two_select91, 0, 3, 3, selector_91);
                    AFTER_CALL(D_8011D724);
                    M2C_FIELD(work, u8 *, 0xABDA) = 0x12U;
                    goto abi_restore_regs;
state91_two:
                    func_80192594(0);
                    var_s0_5 = 0;
                    do {
                        func_800BA518(0);
                        var_s0_5 += 1;
                    } while (var_s0_5 < 0x30);
                    marker_91 = (u32)&D_801D1B11;
                    *(u8 *)marker_91 = (u8) D_801D7D56 + 0x30;
                    if (func_800ACEE8((s8 *)(marker_91 - 0x11)) != 0) {
                        D_801D1B1A = 0;
                    }
                    func_801929B4(0);
                    func_801942E0(0, D_8011D63C, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
                    AFTER_CALL(D_8011D63C);
                    func_80192428();
                    func_80191E80();
                    M2C_FIELD(work, u8 *, 0xABDA) = 0x22U;
                    M2C_FIELD(&D_801D7D44, u8 *, 1) = 2U;
                    goto abi_restore_regs;
state91_three:
                    func_801942E0(0, D_8011D634, -0xA2, 0x37, 0x14E, 0, 0, two_select91, 0, selector_91, selector_91, 1);
                    AFTER_CALL(D_8011D634);
                    *(u16 *)(scratch + 0x294) = 8U;
                    M2C_FIELD(work, u8 *, 0xABDA) = 0x72U;
                    goto abi_restore_regs;
            }
        }
        break;
    case 0x98:                                      /* switch 1 */
        if (D_801D1B24 != 0) {
            D_801D1B24 = (u8) (D_801D1B24 - 1);
            goto abi_restore_regs;
        }
        if (D_801D1B1A == 0) {
            M2C_FIELD(work, u8 *, 0xABDA) = 0x9CU;
            goto abi_restore_regs;
        }
        func_801942E0(0, D_801D5948, -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
        AFTER_CALL(D_801D5948);
        loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
        D_801D1B24 = 0U;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
        loaded_phase = loaded_phase + 1;
        goto block_314;
    case 0x99:                                      /* switch 1 */
        input_marker = (u32)&D_801D1B11;
        state_input_arg0 = input_marker - 0x11;
        state_input_arg1 = (u32)&D_801DA2C8;
        state_input_timer = D_801D1B24;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : "=r"(state_input_timer) : "0"(state_input_timer));
#endif
        temp_a2_2 = (u8) D_801D7D56 + 0x30;
        state_input_timer += 1;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "r"(temp_a2_2), "r"(state_input_timer));
#endif
        D_801D1B24 = (u8) state_input_timer;
        *(u8 *)input_marker = temp_a2_2;
        if (func_800ACEC8((s8 *)state_input_arg0, (u8 *)state_input_arg1, temp_a2_2) != 0) {
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            D_801D1B24 = 0U;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
            M2C_FIELD(work, u8 *, 0xABDA) = (u8) (loaded_phase + 1);
        }
        if ((u8) D_801D1B24 >= 0x3CU) {
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            D_801D1B24 = 0U;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
            loaded_phase = loaded_phase + 1;
            goto block_314;
        }
        break;
    case 0x9A:                                      /* switch 1 */
        input_marker = (u32)&D_801D1B11;
        state_input_arg0 = input_marker - 0x11;
        state_input_timer = D_801D1B24;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : "=r"(state_input_timer) : "0"(state_input_timer));
#endif
        temp_a1 = (u8) D_801D7D56 + 0x30;
        state_input_timer += 1;
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : : "r"(temp_a1), "r"(state_input_timer));
#endif
        D_801D1B24 = (u8) state_input_timer;
        *(u8 *)input_marker = temp_a1;
        if (func_800ACEE8((s8 *)state_input_arg0, temp_a1) != 0) {
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            D_801D1B24 = 0U;
            D_801D1B1A = 0;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
            M2C_FIELD(work, u8 *, 0xABDA) = (u8) (loaded_phase + 2);
        }
        if ((u8) D_801D1B24 >= 8U) {
            func_800AB620(0x512);
            var_s0_6 = 0x22;
            if (M2C_FIELD(&D_801D7D44, u8 *, 1) == 6) {
                var_s0_6 = 0x23;
            }
            func_801942E0(0, *(s32 *)((u8 *)&D_801D58C4 + (var_s0_6 * 4)), -0xA2, 0x37, 0x14E, 0, 0, 2, 0, 3, 3, 1);
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : : "r"(var_s0_6));
#endif
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            D_801D1B24 = 0U;
            loaded_phase = loaded_phase + 1;
            goto block_314;
        }
        break;
    case 0x9B:                                      /* switch 1 */
        if (func_80193884() == 0) {
            state9b_result = func_8006EC80(0);
            state9b_buttons = *(u16 *)(scratch + 0x234);
            D_8010A5A4 = state9b_result;
            if (state9b_buttons & button_mask) {
                func_800AB620(0x528);
                goto block_312;
            }
        }
        break;
    case 0x9C:                                      /* switch 1 */
        M2C_FIELD(&D_801D7D44, u8 *, 1) = 0U;
        func_801929B4(0);
        D_801D7D40 = 2;
        M2C_FIELD(work, u8 *, 0xABDA) = 0xD8U;
        goto abi_restore_regs;
    case 0xD0:                                      /* switch 1 */
        d0_type = M2C_FIELD(&D_801D7D44, u8 *, 0);
#ifndef WE3_8018F324_REFERENCE
        __asm__ volatile ("" : "=r"(d0_type) : "0"(d0_type));
#endif
        d0_one = 1;
#ifndef WE3_8018F324_REFERENCE
        __asm__ ("" : "=r"(d0_one) : "0"(d0_one));
#endif
        if (d0_type != d0_one) {
            func_8018E4F0();
            call_a0 = 0xA;
            call_a1 = 0;
#ifndef WE3_8018F324_REFERENCE
            __asm__ ("" : "=r"(call_a0), "=r"(call_a1) : "0"(call_a0), "1"(call_a1));
#endif
            rect_arg = rect0;
#ifndef WE3_8018F324_REFERENCE
            __asm__ ("" : "=r"(rect_arg) : "0"(rect_arg));
#endif
            call_a3 = 0;
#ifndef WE3_8018F324_REFERENCE
            __asm__ ("" : "=r"(call_a3) : "0"(call_a3));
#endif
            M2C_FIELD(rect_arg, u16 *, 4) = 8U;
            M2C_FIELD(rect_arg, u16 *, 6) = 4U;
            M2C_FIELD(rect_arg, s8 *, 8) = 0x20;
            M2C_FIELD(rect_arg, s8 *, 9) = 0x20;
            M2C_FIELD(rect_arg, s16 *, 2) = 0;
            M2C_FIELD(rect_arg, s16 *, 0) = 0;
            M2C_FIELD(rect_arg, s8 *, 0xA) = 0x60;
            func_801941E0(call_a0, call_a1, rect_arg, call_a3, d0_one, d0_one);
            *(u8 *)(scratch + 0x330) = 0;
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            D_801D1B19 = 1;
            loaded_phase = loaded_phase + 1;
            goto block_314;
        }
        goto block_335;
    case 0xD1:                                      /* switch 1 */
        rect_width = M2C_FIELD(rect0, u16 *, 4);
        if (rect_width < 0xD0U) {
            M2C_FIELD(rect0, u16 *, 4) = (u16) (rect_width + 0x32);
        } else if ((rect_height = M2C_FIELD(rect0, u16 *, 6)) < 0x34U) {
            M2C_FIELD(rect0, u16 *, 6) = (u16) (rect_height + 0xC);
        } else {
            func_801942E0(1, D_801D590C, -0x9C, -8, 0x138, 3, 0, 0, 0, 3, 1, 1);
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            var_v1 = 0x14;
            goto block_320;
        }
        goto block_321;
    case 0xD2:                                      /* switch 1 */
        loaded_phase = D_801D7D44;
        if (loaded_phase != 0) {
            M2C_FIELD(&D_801D7D44, u8 *, 0) = 0U;
            goto abi_restore_regs;
        }
        goto block_335;
    case 0xD4:                                      /* switch 1 */
        D_801D8FB8 = 0;
        if (M2C_FIELD(&D_801D7D44, u8 *, 0) == 1) {
block_312:
block_313:
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
block_313_captured:
            loaded_phase = loaded_phase + 1;
block_314:
            M2C_FIELD(work, u8 *, 0xABDA) = loaded_phase;
            AFTER_CALL(M2C_FIELD(work, u8 *, 0xABDA));
            goto abi_restore_regs;
        }
        rect_width = M2C_FIELD(rect0, u16 *, 4);
        if (rect_width >= 9U) {
            M2C_FIELD(rect0, u16 *, 4) = (u16) (rect_width - 0x32);
        } else if ((rect_height = M2C_FIELD(rect0, u16 *, 6)) >= 5U) {
            M2C_FIELD(rect0, u16 *, 6) = (u16) (rect_height - 0xC);
        } else {
            loaded_phase = M2C_FIELD(work, u8 *, 0xABDA);
            var_v1 = 1;
block_320:
            M2C_FIELD(&D_801D7D44, u8 *, 0) = var_v1;
#ifndef WE3_8018F324_REFERENCE
            __asm__ volatile ("" : "=r"(loaded_phase) : "0"(loaded_phase) : "memory");
#endif
            M2C_FIELD(work, u8 *, 0xABDA) = (u8) (loaded_phase + 1);
        }
block_321:
        func_801941E0(0xA, 0, rect0, 0, 1, 1);
        goto abi_restore_regs;
    case 0xD5:                                      /* switch 1 */ {
    s32 d5_index;
    u32 d5_state;
    register s32 var_s0_7 __asm__("$16");
    register s32 var_s1_2 __asm__("$17");
    register u32 var_s2 __asm__("$18");
    register u8 *temp_a2_3 __asm__("$6");
    u8 * temp_v0_14;
        d5_index = D_801D8A74;
        D_801D93BB = 0;
        if (d5_index == 0xF) {
            var_s0_7 = 0;
            var_s1_2 = 0;
            do {
                temp_a2_3 = func_8001D004(0x500A);
                var_s2 = 0x7C;
                if (*(u8 *)((u32)&D_801D7DA0 + var_s0_7) == 0) {
                    var_s2 = 0xDE;
                }
                temp_v0_13 = (u8 *)((u32)var_s1_2 + (u32)temp_a2_3);
                var_s0_7 += 1;
                M2C_FIELD(temp_v0_13, s8 *, 0x16) = var_s2;
                M2C_FIELD(temp_v0_13, s8 *, 0xA) = var_s2;
                var_s1_2 += 0x18;
            } while (var_s0_7 < 5);
            func_80193FB4(8, 0x500A, 0, 0, 0, 0x1C, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 1);
        } else {
            func_80193FB4(8, 0x500A, 0, 0, 0, 0x1C, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 0);
        }
        temp_v0_14 = func_8001D004(0x500B);
        M2C_FIELD(temp_v0_14, u8 *, 3) = (u8) ((((s32)(0xFU - (u32)D_801D8A74) / 10) * 8) + 0x20);
        M2C_FIELD(temp_v0_14, s8 *, 0xF) = (s8) ((((s32)(0xFU - (u32)D_801D8A74) % 10) * 8) + 0x20);
        if (M2C_FIELD(temp_v0_14, u8 *, 3) == 0x20) {
            AFTER_CALL(M2C_FIELD(temp_v0_14, u8 *, 3));
            var_v0_13 = 0x7C;
            goto state_d5_color;
        }
        var_v0_13 = 0x77;
state_d5_color:
        M2C_FIELD(temp_v0_14, s8 *, 0xA) = var_v0_13;
        AFTER_CALL(M2C_FIELD(temp_v0_14, s8 *, 0xA));
        func_80193FB4(9, 0x500B, 0, 0, 0, 0x1C, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 3, 1);
        d5_state = D_801D7D40;
        D_801D93BB = 0;
        D_801D1B19 = 0;
        *(u8 *)(scratch + 0x330) = 1;
        M2C_FIELD(work, u8 *, 0xABDA) = d5_state;
        AFTER_CALL(D_801D7D40);
        goto abi_restore_regs;
    }
    case 0xD8:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            if (M2C_FIELD(&D_801D7D44, u8 *, 0) == 1) {
block_335:
                func_80192594(0);
                func_801929B4(0);
                *(u16 *)(scratch + 0x294) = 0x30U;
                M2C_FIELD(work, u8 *, 0xABDA) = 1U;
                goto abi_restore_regs;
            }
block_336:
            M2C_FIELD(work, u8 *, 0xABDA) = 0xD0;
            goto abi_restore_regs;
        }
        break;
    case 0xD9:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 0) != 0) {
            *(u8 *)((u32)&D_801D7D80 + (s16) D_801D7D56) = D_801D1B1B;
            *(u8 *)((u32)&D_801D7D78 + (s16) D_801D7D56) = M2C_FIELD(&D_801D1B1C, u8 *, 0);
            *(u8 *)((u32)&D_801D7D68 + (s16) D_801D7D56) = M2C_FIELD(&D_801D1B1C, u8 *, 1);
block_339:
            func_80193990();
block_340:
            M2C_FIELD(work, u8 *, 0xABDA) = 2;
            goto abi_restore_regs;
        }
        break;
    case 0xF0:                                      /* switch 1 */
        M2C_FIELD(&D_801D7D44, u8 *, 0) = 0U;
        M2C_FIELD(work, u8 *, 0x8F1E) = (u8) D_801D7D56;
        func_8018E2C0();
        goto abi_restore_regs;
    case 0xE0:                                      /* switch 1 */
        M2C_FIELD(&D_801D7D44, u8 *, 0) = 0U;
        M2C_FIELD(work, u8 *, 0x8F1E) = (u8) D_801D7D56;
        func_8018E3B4();
        break;
    }
selector_default:
    ;

abi_restore_regs:
#ifndef WE3_8018F324_REFERENCE
    __asm__ ("" : : "m"(saved_r16));
    __asm__ ("" : : "m"(saved_r17));
    __asm__ ("" : : "m"(saved_r18));
    __asm__ ("" : : "m"(saved_r19));
    __asm__ ("" : : "m"(saved_r20));
    __asm__ ("" : : "m"(saved_r21));
    __asm__ ("" : : "m"(saved_r22));
    __asm__ ("" : : "m"(saved_r23));
    __asm__ ("" : : "m"(saved_r31));

    native_r31 = saved_r31;
    native_r23 = saved_r23;
    native_r22 = saved_r22;
    native_r21 = saved_r21;
    native_r20 = saved_r20;
    native_r19 = saved_r19;
    native_r18 = saved_r18;
    native_r17 = saved_r17;
    native_r16 = saved_r16;
#endif

}
