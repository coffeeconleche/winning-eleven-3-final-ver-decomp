#include "common.h"
#define M2C_FIELD(p,t,o) (*(t)((u8 *)(p) + (o)))
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32),func_8001E6B8(s32),func_800AD678(void),func_8005C7A0(u32),func_8005CE14(u32);
extern u32 func_800526C8(u32),func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32),func_8005BD1C(u8*),func_800B1128(u32);
extern u8 func_80081210(u8*);
extern void func_800479B8(u8*,u32),func_800498AC(u8*),func_8005B908(u8*),func_8005BA30(u8*,u32,u32),func_8005BA78(u8*,u32,u32),func_800807B0(u8*,u32),func_800807F0(u8*),func_80081374(u8*),func_800814EC(u8*),func_800818DC(u8*),func_80081A6C(u8*,s16,s16);
extern u8 D_800FF748[],D_800CA5A8[],D_800CA5C0[],D_800C6BA8[],D_800C7DF8[],D_800C7DFA[];
extern u8 D_800E6D5A;
extern u8 D_800E6D5B;
extern u8 D_800E6D5C;
extern s16 D_800F3566;

/* The empty constraints below describe initialized native values and scheduling
 * boundaries for the pinned compiler. They contain no target instructions.
 * The guarded arithmetic has ordinary C references in the alternate branches.
 * The high-first scalar union projects the pinned GCC 2 MIPS register-pair
 * representation; it does not assert that memory has high-word-first order.
 * Signed coordinate negation narrows back to s16, while absolute differences
 * retain their promoted s32 range. Squared-distance sums wrap as u32 before
 * their native signed comparison. */

void func_8007DD14(u8 *input) {
    register u8 *arg0 __asm__("$17") = input;
    register u8 *base __asm__("$19") = D_800FF748;
    register u8 *scratch __asm__("$18") = (u8 *)0x1F800000;
    s32 rng1, rng2, rng3, rng4, rng5, rng6;
    register u32 angle_small __asm__("$8");
    register s32 inactive_marker __asm__("$9");
    u32 selector;
    register s32 clock_snapshot __asm__("$2");
    register s32 clock_v1 __asm__("$3");
    s32 timer68;
    register s32 clock41_second __asm__("$2");
    register s32 difference41 __asm__("$2");
    register s32 remainder41 __asm__("$2");
    register s32 difference30 __asm__("$2");
    register s32 remainder30 __asm__("$2");
    register s32 compare30 __asm__("$2");
    register s32 difference29 __asm__("$2");
    u32 state29;
    register u32 selector48 __asm__("$6");
    register u32 remainder48 __asm__("$3");
    register s32 x48 __asm__("$4");
    register s32 y48 __asm__("$5");
    register u32 offset48 __asm__("$2");
    register u32 state48 __asm__("$4");
    register u32 coord48 __asm__("$3");
    register u32 state49 __asm__("$2");
    register u32 state4a __asm__("$2");
    register u32 state4d __asm__("$2");
    register s32 other4d_state __asm__("$3");
    register u32 state50 __asm__("$2");
    register u32 state52 __asm__("$2");
    register u32 shared_state __asm__("$3");
    register u32 statea9 __asm__("$3");
    register u32 angled9 __asm__("$4");
    register u32 dxword __asm__("$4");
    register u32 dzword __asm__("$5");
    register u32 xd9 __asm__("$2");
    register u32 zd9 __asm__("$3");
    s32 resultd9;
    register s32 xd0 __asm__("$4");
    register s32 yd0 __asm__("$5");
    register u32 counter51 __asm__("$3");
    register u32 product51 __asm__("$2");
    register u32 rate51 __asm__("$2");
    register u32 magic51 __asm__("$4");
    register u32 flag_store51 __asm__("$2");
    register u32 anim51 __asm__("$3");
    u32 timer52;
    register u32 flagc0 __asm__("$3");
    register u32 sidec0 __asm__("$2");
    register u32 rowc0 __asm__("$3");
    register s32 indexc0 __asm__("$4");
    register s32 clockc0 __asm__("$3");
    register s32 clock16c0 __asm__("$2");
    register u32 selectorc0 __asm__("$2");
    register s32 negc0 __asm__("$2");
    u32 square_product_x, square_product_z, square_lo_x, square_lo_z;
    register u32 square_result_x __asm__("$4");
    register u32 square_result_z __asm__("$3");
    register u32 flag91 __asm__("$2");
    register u32 flag89 __asm__("$2");
    register u32 compare89 __asm__("$3");
    register s32 call_x91 __asm__("$4");
    register s32 magicc0 __asm__("$2");
    register s32 signc0 __asm__("$2");
    s32 highc0;
    register s32 quotientc0 __asm__("$3");
    register u32 statec2 __asm__("$2");
    register s32 xc0 __asm__("$8");
    register s32 yc0 __asm__("$5");
    register u32 offset4d __asm__("$2");
    register u8 *other4d __asm__("$16");
    register u32 state34 __asm__("$2");
    register u32 state38 __asm__("$3");
    register u32 flag38 __asm__("$2");
    register u32 state3c __asm__("$2");
    register u32 state3d __asm__("$2");
    register u32 result3d __asm__("$2");
    register u32 side3d __asm__("$3");
    register u32 case30_counter __asm__("$2");
    register s32 difference28 __asm__("$2");
    register s32 compare28 __asm__("$2");
    u32 state28;
    register s32 compare20 __asm__("$2");
    register s32 difference20 __asm__("$2");
    register s32 difference21 __asm__("$2");
    register s32 limit_work __asm__("$2");
    register s32 difference10 __asm__("$2");
    register s32 remainder10 __asm__("$2");
    u32 state21;
    register u32 method_argument __asm__("$5");
    register u8 *method_actor __asm__("$4");
    register u8 *case25_actor __asm__("$4");
    register u32 side25 __asm__("$2");
    register u8 *arg_81374 __asm__("$4");
    u32 previous_state;
    u32 state20;
    register u32 loop_value __asm__("$3");
    register s32 temp_a1 __asm__("$5");
    register s32 case30_x __asm__("$4");
    register s32 case30_zero __asm__("$6");
    s16 temp_a1_2;
    s16 temp_a1_4;
    register s32 temp_v0_10 __asm__("$3");
    s16 temp_v0_11;
    register s32 temp_v0_12 __asm__("$3");
    s16 temp_v0_5;
    s16 temp_v0_6;
    register s32 temp_v0_7 __asm__("$3");
    register s32 temp_v0_8 __asm__("$3");
    register s32 temp_v0_9 __asm__("$3");
    s16 var_a1_6;
    s16 var_a2_4;
    register s32 var_a2_5 __asm__("$6");
    register s32 var_a2_6 __asm__("$6");
    register s32 var_a3_3 __asm__("$7");
    register s32 var_a3_4 __asm__("$7");
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_16;
    s32 var_v0_17;
    s32 var_v0_19;
    s32 var_v0_20;
    register s32 var_v0_21 __asm__("$2");
    s32 var_v0_22;
    s32 var_v0_23;
    s32 var_v0_24;
    s32 var_v0_26;
    register s32 var_v0_2 __asm__("$2");
    s32 var_v0_33;
    s32 var_v0_34;
    s32 var_v0_3;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_6;
    s32 var_v1_7;
    s32 temp_a0_3;
    s32 temp_ret;
    s32 temp_s0_5;
    s32 temp_v0;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_17;
    s32 temp_v0_23;
    s32 temp_v0_25;
    s32 temp_v0_2;
    register s32 temp_v0_34 __asm__("$3");
    s32 result80;
    register s32 quotient80 __asm__("$2");
    s32 temp_v0_37;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_13;
    s32 var_a0_2;
    s32 var_a0_3;
    register s32 var_a3 __asm__("$7");
    register s32 var_a3_2 __asm__("$7");
    register s32 var_s0 __asm__("$16");
    register s32 var_v0_27 __asm__("$2");
    s32 var_v0_35;
    s32 var_v0_5;
    s32 var_v0_6;
    register s32 var_v1_11 __asm__("$3");
    register s32 var_v1_12 __asm__("$3");
    s32 var_v1_13;
    s32 var_v1_14;
    s32 var_v1_3;
    s32 var_v1_5;
    register s32 var_v1_8 __asm__("$3");
    u16 temp_a1_3;
    u16 temp_v1_12;
    u16 temp_v1_17;
    s32 var_a0;
    s32 var_v1_4;
    u32 temp_s0_2;
    register u32 temp_s0_3 __asm__("$16");
    register u32 second_selector __asm__("$2");
    u32 temp_v0_33;
    u32 temp_v0_39;
    u32 temp_v1_10;
    u32 temp_v1_11;
    u32 temp_v1_2;
    u32 temp_v1_8;
    u32 temp_v1_9;
    register u32 var_a1_2 __asm__("$5");
    u32 var_a1_4;
    u32 var_a1_5;
    register u8 *actor4shared __asm__("$4");
    u32 var_a1_7;
    u32 var_a2_3;
    u32 var_v0_29;
    register u8 *var_a1 __asm__("$5");
    register u32 temp_a0 __asm__("$4");
    register u32 scratch_byte __asm__("$2");
    u32 temp_a0_2;
    register u32 temp_a2 __asm__("$6");
    u32 temp_v0_13;
    u8 temp_v0_14;
    register u32 temp_v0_18 __asm__("$2");
    register u32 selector49 __asm__("$4");
    register u32 global49 __asm__("$3");
    register u32 offset49 __asm__("$2");
    register u32 temp_v0_19 __asm__("$2");
    register u32 selector4a __asm__("$4");
    register u32 global4a __asm__("$3");
    register u32 offset4a __asm__("$2");
    u8 temp_v0_20;
    register u32 temp_v0_21 __asm__("$2");
    u32 temp_v0_22;
    u32 temp_v0_26;
    u8 temp_v0_27;
    u32 temp_v0_28;
    u8 temp_v0_29;
    register u32 anim63 __asm__("$2");
    u32 temp_v0_30;
    u8 temp_v0_31;
    u8 temp_v0_32;
    register u32 temp_v0_35 __asm__("$2");
    register u32 temp_v0_36 __asm__("$2");
    register u32 temp_v0_38 __asm__("$2");
    u32 temp_v1;
    u32 temp_v1_14;
    u32 temp_v1_15;
    u32 temp_v1_16;
    u32 temp_v1_3;
    u32 temp_v1_4;
    u32 temp_v1_5;
    u32 temp_v1_6;
    u32 temp_v1_7;
    u8 var_a2_2;
    register u8 var_v0 __asm__("$2");
    u32 var_v0_10;
    register u32 var_v0_13 __asm__("$2");
    register u32 var_v0_18 __asm__("$2");
    register u32 var_v0_25 __asm__("$2");
    u8 var_v0_28;
    register u32 var_v0_30 __asm__("$2");
    u8 var_v0_31;
    register u32 var_v0_32 __asm__("$2");
    register u32 timer90 __asm__("$2");
    u8 var_v0_36;
    register u32 var_v0_37 __asm__("$2");
    register u32 timerc2 __asm__("$3");
    u8 var_v0_38;
    register u32 var_v0_39 __asm__("$2");
    u8 var_v0_40;
    u8 var_v0_41;
    u8 var_v0_42;
    u8 var_v0_43;
    u8 var_v0_45;
    register s32 var_v0_46 __asm__("$2");
    register u32 var_v0_4 __asm__("$2");
    register u32 var_v1_10 __asm__("$3");
    u8 var_v1_9;
    void *temp_s0;
    register u8 *temp_s0_4 __asm__("$16");
    register u8 *temp_s0_6 __asm__("$16");
    register u8 *temp_s0_7 __asm__("$16");
    register u8 *var_a2 __asm__("$6");

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x397);
    temp_s0 = (((scratch[0x2AD] % 24) & 0xFF) * 0x3E8) + base;
    switch (temp_v1) {                              /* switch 1 */
    case 0x0:                                       /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0x3C8) = 0;
        if (M2C_FIELD(base, u8 *, 0xABDB) == 0) {
            scratch_byte = scratch[0x2AD];
            __asm__ volatile("" : "=r"(scratch_byte) : "0"(scratch_byte) : "memory");
            temp_a0 = M2C_FIELD(arg0, u8 *, 0x38D);
            __asm__("" : "=r"(temp_a0) : "0"(temp_a0));
            if (temp_a0 == scratch_byte) {
                M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), 0, 0);
                var_a0 = 0x3320;
                if (M2C_FIELD(arg0, u8 *, 0x399) == 0) {
                    var_a0 = -0x3320;
                }
                M2C_FIELD(arg0, u16 *, 0x3C4) = var_a0;
                M2C_FIELD(arg0, u16 *, 0x3C6) = 0U;
                if ((M2C_FIELD(*(u8 **)(scratch + 0x2F4), s16 *, 2) * M2C_FIELD(arg0, s16 *, 2)) <= 0) {
                    rng1 = D_800CA5C0[func_800AD678() % 3];
                    __asm__ volatile ("" : "=r" (rng1) : "0" (rng1));
                    M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng1;
                } else {
                    if (D_800E6D5B != 0) {
                        func_8005BA30(arg0, 5U, 0U);
                        M2C_FIELD(arg0, s16 *, 0x3C8) = 1;
                        __asm__ volatile ("" : : : "$2");
                        var_v0 = 0xD8;
                        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
                    } else {
                        previous_state = M2C_FIELD(arg0, u8 *, 0x397);
                        __asm__("" : "=r"(previous_state) : "0"(previous_state));
                        var_v0 = previous_state + 1;
                    }
                    goto block_523;
                }
                goto block_524;
            }
            if (M2C_FIELD(arg0, u8 *, 0x399) == M2C_FIELD(temp_s0, u8 *, 0x399)) {
                if ((temp_a0 == 1) || (temp_a0 == 0xC)) {
                    rng2 = D_800CA5C0[func_800AD678() % 3];
                    __asm__ volatile ("" : "=r" (rng2) : "0" (rng2));
                    M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng2;
                    goto block_524;
                }
                if (M2C_FIELD(temp_s0, u8 *, 0x396) != 0x33) {
                    temp_v0 = M2C_FIELD(arg0, s16 *, 2) - M2C_FIELD(temp_s0, s16 *, 2);
                    temp_v0_2 = M2C_FIELD(arg0, s16 *, 6) - M2C_FIELD(temp_s0, s16 *, 6);
                    square_product_x = (u32)temp_v0 * (u32)temp_v0;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    __asm__("" : "=l"(square_lo_x) : "0"(square_product_x));
                    square_result_x = square_lo_x;
#else
                    square_result_x = square_product_x;
#endif
                    __asm__("" : : "r"(square_result_x));
                    square_product_z = (u32)temp_v0_2 * (u32)temp_v0_2;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    __asm__("" : "=l"(square_lo_z) : "0"(square_product_z));
                    __asm__ volatile ("" : : : "$2");
                    limit_work = 0x3FFFFF;
                    __asm__("" : : "r"(limit_work));
                    square_result_z = square_lo_z;
#else
                    square_result_z = square_product_z;
                    limit_work = 0x3FFFFF;
#endif
                    __asm__("" : : "r"(square_result_z));
                    if ((s32)(square_result_x + square_result_z) <= limit_work) {
                        rng3 = D_800CA5C0[func_800AD678() % 3];
                        __asm__ volatile ("" : "=r" (rng3) : "0" (rng3));
                        M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng3;
                        goto block_524;
                    }
                }
                if ((D_800E6D5A != 0) || (M2C_FIELD(arg0, u8 *, 0x38D) == D_800E6D5C)) {
                    M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
                    temp_v0_3 = func_800AD678();
                    M2C_FIELD(arg0, u8 *, 0x397) = 0xC0U;
                    M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v0_3 % 10);
                    goto block_524;
                }
                temp_s0_2 = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), (s32) M2C_FIELD(temp_s0, s16 *, 2), (s32) M2C_FIELD(temp_s0, s16 *, 6));
                selector = (u32)func_8005CE14((u32) M2C_FIELD(arg0, u8 *, 0x38D)) & 0xFF;
                var_a3 = 0;
                inactive_marker = 1;
                loop_value = temp_s0_2 & 0xFF;
                __asm__("" : "=r" (loop_value) : "0" (loop_value));
                angle_small = loop_value < 0x60;
                __asm__("" : "=r" (inactive_marker) : "0" (inactive_marker));
                __asm__("" : "=r" (angle_small) : "0" (angle_small));
                loop_value = ((selector % 24U) & 0xFF) * 0x3E8;
                __asm__("" : "=r" (loop_value) : "0" (loop_value));
                var_a1 = base + loop_value;
                var_a2 = var_a1 + 0x3AA;
                __asm__("" : "=r"(var_a3), "=r"(var_a1), "=r"(var_a2) : "0"(var_a3), "1"(var_a1), "2"(var_a2));
loop_22:
                if ((*var_a1 != 0) && (arg0 != var_a1) && (M2C_FIELD(var_a2, s16 *, 0x1E) != inactive_marker)) {
                    temp_a0_2 = M2C_FIELD(var_a2, u8 *, 0);
                    temp_v1_2 = (temp_s0_2 - temp_a0_2) & 0xFF;
                    if (temp_v1_2 >= 0x81U) {
                        if ((s32)((temp_a0_2 - temp_s0_2) & 0xFF) >= 0x19) {
                            var_a3 += 1;
                            goto block_31;
                        }
                        goto block_29;
                    }
                    if ((s32) temp_v1_2 < 0x19) {
block_29:
                        if (angle_small) {
                            goto block_30;
                        }
                        goto block_early_exit;
                    }
                    goto block_30;
                }
block_30:
                var_a3 += 1;
block_31:
                var_a2 += 0x3E8;
                var_a1 += 0x3E8;
                if (var_a3 >= 0xB) {
                    if ((D_800E6D5B != 0) || (func_8001E6B8(3) == 0)) {
                        rng5 = D_800CA5C0[func_800AD678() % 3];
                        __asm__ volatile ("" : "=r" (rng5) : "0" (rng5));
                        M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng5;
                    } else {
                        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
                        temp_v0_4 = func_800AD678();
                            M2C_FIELD(arg0, u8 *, 0x397) = 0xC0U;
                        M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((temp_v0_4 % 10) + 8);
                    }
                    goto block_524;
                }
                goto loop_22;
            }
            var_v0 = 0x70;
            goto block_523;
        }
        temp_s0_3 = func_800526C8((u32) scratch[0x2AD]);
        second_selector = func_800526C8((u32) M2C_FIELD(arg0, u8 *, 0x38D));
        __asm__("" : "=r" (temp_s0_3), "=r" (second_selector) : "0" (temp_s0_3), "1" (second_selector));
        if ((temp_s0_3 & 0xFF) != (second_selector & 0xFF)) {
            rng6 = D_800CA5C0[func_800AD678() % 3];
            __asm__ volatile ("" : "=r" (rng6) : "0" (rng6));
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng6;
        } else {
            var_v0 = 0x70;
            goto block_523;
        }
    default:                                        /* switch 1 */
        goto block_524;
    case 0x1:                                       /* switch 1 */
        if (((s16) D_800F3566 / 128) != 0) {
            func_8005BA78(arg0, 2U, (u32) M2C_FIELD(arg0, u8 *, 0x390));
            if (M2C_FIELD(arg0, s16 *, 6) >= 0) {
                M2C_FIELD(arg0, u8 *, 0x3AC) = (u8) M2C_FIELD(arg0, u8 *, 0x399);
            } else {
                M2C_FIELD(arg0, u8 *, 0x3AC) = (u8) (M2C_FIELD(arg0, u8 *, 0x399) ^ 1);
            }
            var_v0_2 = M2C_FIELD(arg0, s16 *, 2);
            if (var_v0_2 < 0) {
                var_v0_2 = -var_v0_2;
            }
            __asm__("" : "=r"(var_v0_2) : "0"(var_v0_2));
            if (var_v0_2 < 0x32E0) {
                func_800814EC(arg0);
                var_v0 = 9;
            } else {
                var_v0 = 8;
            }
        } else {
            func_8005BA78(arg0, 2U, (u32) M2C_FIELD(arg0, u8 *, 0x390));
            var_v0 = 0x18;
        }
        goto block_523;
    case 0x8:                                       /* switch 1 */
        func_8005BD1C(arg0);
        var_v1 = D_800F3566;
        *(u16 *)(scratch + 0xF8) = (u16) M2C_FIELD(arg0, u16 *, 0x3C4);
        *(u16 *)(scratch + 0xFC) = (u16) M2C_FIELD(arg0, u16 *, 0x3C6);
        if (var_v1 < 0) {
            var_v1 += 0xF;
        }
        method_actor = arg0;
        if (!((var_v1 >> 4) & 7)) {
            __asm__ volatile ("" : : "r"(method_actor) : "$5");
            var_a1_2 = 1;
        } else {
            __asm__ volatile ("" : : "r"(method_actor) : "$5");
            var_a1_2 = 0;
        }
        func_800479B8(method_actor, var_a1_2);
        var_v0_3 = M2C_FIELD(arg0, s16 *, 2);
        if (var_v0_3 < 0) {
            var_v0_3 = -var_v0_3;
        }
        if (var_v0_3 < 0x32E0) {
            func_800814EC(arg0);
            var_v0_4 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
            goto block_92;
        }
        goto block_93;
    case 0x9:                                       /* switch 1 */
        func_8005BD1C(arg0);
        var_v1_2 = D_800F3566;
        *(u16 *)(scratch + 0xF8) = (u16) M2C_FIELD(arg0, u16 *, 0x3C4);
        *(u16 *)(scratch + 0xFC) = (u16) M2C_FIELD(arg0, u16 *, 0x3C6);
        if (var_v1_2 < 0) {
            var_v1_2 += 0xF;
        }
        method_actor = arg0;
        if (!((var_v1_2 >> 4) & 7)) {
            __asm__ volatile ("" : : "r"(method_actor) : "$5");
            var_a1_2 = 1;
        } else {
            __asm__ volatile ("" : : "r"(method_actor) : "$5");
            var_a1_2 = 0;
        }
        func_800479B8(method_actor, var_a1_2);
        clock_snapshot = D_800F3566;
        __asm__("" : "=r"(clock_snapshot) : "0"(clock_snapshot));
        var_v1_3 = clock_snapshot >> 4;
        if (clock_snapshot < 0) {
            var_v1_3 = (clock_snapshot + 0xF) >> 4;
        }
        var_v0_5 = var_v1_3;
        if (var_v1_3 < 0) {
            var_v0_5 = var_v1_3 + 7;
        }
        temp_v0_5 = var_v1_3 - ((var_v0_5 >> 3) * 8);
        switch (temp_v0_5) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if (M2C_FIELD(arg0, u32 *, 0x3A0) == M2C_FIELD(arg0, u8 *, 0x3B4)) {
                M2C_FIELD(arg0, u8 *, 0x397) = 0x10U;
            }
            break;
        default:                                    /* switch 2 */
        case 1:                                     /* switch 2 */
            if (M2C_FIELD(arg0, u32 *, 0x3A0) == 0x30) {
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
                var_v0_4 = 0x20;
                goto block_92;
            }
            break;
        case 2:                                     /* switch 2 */
            if (M2C_FIELD(arg0, u32 *, 0x3A0) == 0x30) {
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
                __asm__ volatile ("" : : "r"(arg0));
                var_v0_4 = 0x28;
                goto block_92;
            }
            break;
        }
        goto block_93;
    case 0x18:                                      /* switch 1 */
        func_8005BD1C(arg0);
        var_v1_4 = 0x3320;
        if (M2C_FIELD(arg0, u8 *, 0x399) == 0) {
            var_v1_4 = -0x3320;
        }
        *(u16 *)(scratch + 0xF8) = var_v1_4;
        *(u16 *)(scratch + 0xFC) = 0U;
        func_800479B8(arg0, 0U);
        if (M2C_FIELD(arg0, u32 *, 0x3A0) == 0x30) {
            clock_snapshot = D_800F3566;
            __asm__("" : "=r"(clock_snapshot) : "0"(clock_snapshot));
            var_v1_5 = clock_snapshot >> 4;
            if (clock_snapshot < 0) {
                var_v1_5 = (clock_snapshot + 0xF) >> 4;
            }
            var_v0_6 = var_v1_5;
            if (var_v1_5 < 0) {
                var_v0_6 = var_v1_5 + 7;
            }
            temp_v0_6 = var_v1_5 - ((var_v0_6 >> 3) * 8);
            switch (temp_v0_6) {                    /* switch 3; irregular */
            case 1:
                var_v0_4 = 0x20;
                goto block_92;
            case 2:                                 /* switch 3 */
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
                var_v0_4 = 0x28;
                goto block_92;
            case 3:                                 /* switch 3 */
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
                var_v0_4 = 0x40;
                goto block_92;
            }
        }
        goto block_93;
block_92:
        __asm__("" : "=r"(var_v0_4) : "0"(var_v0_4));
        M2C_FIELD(arg0, u8 *, 0x397) = var_v0_4;
block_93:
        func_800498AC(arg0);
        goto block_524;
    case 0x10:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_800807B0(arg0, 8U);
        clock_v1 = D_800F3566;
        __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
        var_v0_7 = clock_v1;
        if (clock_v1 < 0) {
            var_v0_7 = clock_v1 + 0xF;
        }
        difference10 = clock_v1 - ((var_v0_7 >> 4) * 0x10);
        __asm__("" : "=r"(difference10) : "0"(difference10));
        remainder10 = (s16) difference10;
        __asm__("" : "=r"(remainder10) : "0"(remainder10));
        if (remainder10 == 4) {
            var_v0_8 = M2C_FIELD(arg0, s16 *, 6);
            if (var_v0_8 < 0) {
                var_v0_8 = -var_v0_8;
            }
            if (var_v0_8 >= 0x1A81) {
                M2C_FIELD(arg0, u8 *, 0x397) = 0x50U;
            }
        } else {
            var_v0_9 = M2C_FIELD(arg0, s16 *, 6);
            if (var_v0_9 < 0) {
                var_v0_9 = -var_v0_9;
            }
            if (var_v0_9 >= 0x1C81) {
                var_a2_2 = D_800C6BA8[M2C_FIELD(arg0, u8 *, 0x390)];
                method_actor = arg0;
                method_argument = 2;
                goto block_178;
            }
        }
        goto block_180;
    case 0x20:                                      /* switch 1 */
        func_800807B0(arg0, 8U);
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0xD) {
            func_8005BA30(arg0, 0x3AU, 0U);
            clock_v1 = D_800F3566;
            __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
            var_v0_11 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_11 = clock_v1 + 0x7F;
            }
            if ((var_v0_11 >> 7) == 0) {
                var_v0_12 = clock_v1;
                if (clock_v1 < 0) {
                    var_v0_12 = clock_v1 + 0xF;
                }
                difference20 = clock_v1 - ((var_v0_12 >> 4) * 0x10);
                __asm__("" : "=r"(difference20) : "0"(difference20));
                temp_v0_7 = (s16)difference20;
                __asm__("" : "=r"(temp_v0_7) : "0"(temp_v0_7));
                if (temp_v0_7 == 1) {
                    var_v0_13 = 6;
                } else if (temp_v0_7 > 0) {
                    compare20 = temp_v0_7 < 4;
                    __asm__("" : "=r"(compare20) : "0"(compare20), "r"(temp_v0_7));
                    if (compare20) {
                        __asm__ volatile ("" : : "r"(temp_v0_7));
                        var_v0_13 = 2;
                    } else {
                        var_v0_13 = 4;
                    }
                } else {
                    var_v0_13 = 4;
                }
                __asm__ volatile ("" : "=r"(var_v0_13) : "0"(var_v0_13));
                M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_13;
            }
            state20 = M2C_FIELD(arg0, u8 *, 0x397);
            __asm__ volatile ("" : "=r"(state20) : "0"(state20));
            var_v0_10 = state20 + 1;
            goto block_179;
        }
        goto block_180;
    case 0x21:                                      /* switch 1 */
        func_800807B0(arg0, 8U);
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x15) {
            clock_v1 = D_800F3566;
            __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
            var_v0_14 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_14 = clock_v1 + 0x7F;
            }
            if ((var_v0_14 >> 7) != 0) {
                var_v0_15 = clock_v1;
                if (clock_v1 < 0) {
                    var_v0_15 = clock_v1 + 0xF;
                }
                difference21 = clock_v1 - ((var_v0_15 >> 4) * 0x10);
                __asm__("" : "=r"(difference21) : "0"(difference21));
                temp_v0_8 = (s16)difference21;
                __asm__("" : "=r"(temp_v0_8) : "0"(temp_v0_8));
                if (temp_v0_8 >= 0) {
                    if (temp_v0_8 >= 2) {
                        var_a0_2 = 0x700;
                        if (temp_v0_8 == 4) {
                            var_a0_2 = 0x980;
                        }
                    } else {
                        var_a0_2 = 0xB00;
                    }
                } else {
                    var_a0_2 = 0x700;
                }
                var_v1_6 = M2C_FIELD(arg0, s16 *, 6);
                limit_work = 0x2100 - var_a0_2;
                __asm__("" : : "r"(limit_work));
                if (var_v1_6 < 0) {
                    var_v1_6 = -var_v1_6;
                }
                if (limit_work < var_v1_6) {
                    goto block_137;
                }
                goto block_136;
            }
            temp_v1_3 = M2C_FIELD(arg0, u8 *, 0x3B0);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_3 + 0xFF);
            if (temp_v1_3 != 0) {
block_136:
                func_8005BA30(arg0, 0x3AU, 4U);
            } else {
block_137:
                state21 = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__ volatile ("" : "=r"(state21) : "0"(state21));
                var_v0_10 = state21 + 1;
                goto block_179;
            }
        }
        goto block_180;
    case 0x22:                                      /* switch 1 */
        func_800807B0(arg0, 8U);
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x19) {
            method_actor = arg0;
            method_argument = 2;
            var_a2_2 = 4;
            goto block_178;
        }
        goto block_180;
    case 0x28:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_800807B0(arg0, 8U);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 6) {
            temp_v1_4 = M2C_FIELD(arg0, u8 *, 0x3B0);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_4 + 0xFF);
            if (temp_v1_4 == 0) {
                func_8005BA30(arg0, 0x3DU, 0U);
                if (M2C_FIELD(arg0, s16 *, 6) >= 0) {
                    M2C_FIELD(arg0, u8 *, 0x3AC) = (u8) M2C_FIELD(arg0, u8 *, 0x399);
                } else {
                    M2C_FIELD(arg0, u8 *, 0x3AC) = (u8) (M2C_FIELD(arg0, u8 *, 0x399) ^ 1);
                }
                clock_v1 = D_800F3566;
                __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
                var_v0_16 = clock_v1;
                if (clock_v1 < 0) {
                    var_v0_16 = clock_v1 + 0x7F;
                }
                if ((var_v0_16 >> 7) == 0) {
                    var_v0_17 = clock_v1;
                    if (clock_v1 < 0) {
                        var_v0_17 = clock_v1 + 0xF;
                    }
                    difference28 = clock_v1 - ((var_v0_17 >> 4) * 0x10);
                    __asm__("" : "=r"(difference28) : "0"(difference28));
                    temp_v0_9 = (s16)difference28;
                    __asm__("" : "=r"(temp_v0_9) : "0"(temp_v0_9));
                    if (temp_v0_9 == 1) {
                        var_v0_18 = 5;
                    } else if (temp_v0_9 > 0) {
                        compare28 = temp_v0_9 < 4;
                        __asm__("" : "=r"(compare28) : "0"(compare28), "r"(temp_v0_9));
                        if (compare28) {
                            __asm__ volatile ("" : : "r"(temp_v0_9));
                            var_v0_18 = 1;
                        } else {
                            var_v0_18 = 3;
                        }
                    } else {
                        var_v0_18 = 3;
                    }
                    __asm__ volatile ("" : "=r"(var_v0_18) : "0"(var_v0_18));
                    M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_18;
                }
                state28 = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__ volatile ("" : "=r"(state28) : "0"(state28));
                var_v0_10 = state28 + 1;
                goto block_179;
            }
        }
        goto block_180;
    case 0x29:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_800807B0(arg0, 8U);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x23) {
            clock_v1 = D_800F3566;
            __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
            var_v0_19 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_19 = clock_v1 + 0x7F;
            }
            if ((var_v0_19 >> 7) != 0) {
                var_v0_20 = clock_v1;
                if (clock_v1 < 0) {
                    var_v0_20 = clock_v1 + 0xF;
                }
                difference29 = clock_v1 - ((var_v0_20 >> 4) * 0x10);
                __asm__("" : "=r"(difference29) : "0"(difference29));
                temp_v0_10 = (s16)difference29;
                __asm__("" : "=r"(temp_v0_10) : "0"(temp_v0_10));
                if (temp_v0_10 >= 0) {
                    var_a0_3 = 0xB00;
                    if (temp_v0_10 >= 2) {
                        var_a0_3 = 0x700;
                        if (temp_v0_10 == 4) {
                            var_a0_3 = 0x980;
                        }
                    }
                } else {
                    var_a0_3 = 0x700;
                }
                var_v1_7 = M2C_FIELD(arg0, s16 *, 6);
                limit_work = 0x2100 - var_a0_3;
                __asm__("" : : "r"(limit_work));
                if (var_v1_7 < 0) {
                    var_v1_7 = -var_v1_7;
                }
                if (limit_work < var_v1_7) {
                    goto block_175;
                }
                goto block_174;
            }
            temp_v1_5 = M2C_FIELD(arg0, u8 *, 0x3B0);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_5 + 0xFF);
            if (temp_v1_5 != 0) {
block_174:
                func_8005BA30(arg0, 0x3DU, 0x12U);
            } else {
block_175:
                state29 = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__ volatile ("" : "=r"(state29) : "0"(state29));
                var_v0_10 = state29 + 1;
                goto block_179;
            }
        }
        goto block_180;
    case 0x2A:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_800807B0(arg0, 8U);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x2E) {
            method_actor = arg0;
            method_argument = 2;
            var_a2_2 = 0;
            goto block_178;
        }
        goto block_180;
block_178:
        __asm__("" : "=r"(method_argument), "=r"(method_actor) : "0"(method_argument), "1"(method_actor));
        func_8005BA30(method_actor, method_argument, (u32) var_a2_2);
        var_v0_10 = 0x30;
block_179:
        M2C_FIELD(arg0, u8 *, 0x397) = var_v0_10;
block_180:
        func_80081374(arg0);
        goto block_524;
    case 0x30:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_800807B0(arg0, 2U);
        clock_v1 = D_800F3566;
        __asm__ volatile ("" : "=r"(clock_v1) : "0"(clock_v1) : "memory", "$2");
        case30_counter = 0x30;
        __asm__ volatile ("" : "=r"(case30_counter) : "0"(case30_counter), "r"(clock_v1) : "memory");
        M2C_FIELD(arg0, u32 *, 0x3A0) = case30_counter;
        var_v0_21 = clock_v1;
        if (clock_v1 < 0) {
            var_v0_21 = clock_v1 + 0x7F;
        }
        if ((var_v0_21 >> 7) != 0) {
            var_v0_22 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_22 = clock_v1 + 0xF;
            }
            difference30 = clock_v1 - ((var_v0_22 >> 4) * 0x10);
            __asm__("" : "=r"(difference30) : "0"(difference30));
            remainder30 = (s16) difference30;
            __asm__("" : "=r"(remainder30) : "0"(remainder30));
            if (remainder30 < 2) {
                temp_a1 = M2C_FIELD(arg0, s16 *, 6);
                __asm__("" : "=r"(temp_a1) : "0"(temp_a1) : "$6");
                case30_zero = 0;
                if (temp_a1 > 0) {
                    case30_x = M2C_FIELD(arg0, s16 *, 2);
                    __asm__ volatile ("" : "=r"(case30_x) : "0"(case30_x));
                    var_a3_2 = 0x2100;
                } else {
                    case30_x = M2C_FIELD(arg0, s16 *, 2);
                    __asm__ volatile ("" : "=r"(case30_x) : "0"(case30_x));
                    var_a3_2 = -0x2100;
                }
                M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(case30_x, temp_a1, case30_zero, var_a3_2);
            }
            __asm__ volatile ("" : : : "memory");
            clock_v1 = D_800F3566;
            __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
            var_v0_23 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_23 = clock_v1 + 0xF;
            }
            difference30 = clock_v1 - ((var_v0_23 >> 4) * 0x10);
            __asm__("" : "=r"(difference30) : "0"(difference30));
            temp_v0_11 = (s16) difference30;
            switch (temp_v0_11) {                   /* switch 4 */
            case 0:                                 /* switch 4 */
                var_v0 = 0x24;
                break;
            case 1:                                 /* switch 4 */
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
                __asm__ volatile ("" : : "r"(arg0));
                var_v0 = 0x40;
                break;
            case 5:
                var_v0 = 0xA8;
                break;
            default:
                M2C_FIELD(arg0, u8 *, 0x397) = 0xA8;
                goto block_524;
            case 3:                                 /* switch 4 */
                var_v0 = 0x34;
                break;
            case 2:                                 /* switch 4 */
                var_v0 = 0x3C;
                break;
            case 4:                                 /* switch 4 */
                var_v0 = 0x50;
                break;
            }
        } else {
            var_v0_24 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_24 = clock_v1 + 0xF;
            }
            difference30 = clock_v1 - ((var_v0_24 >> 4) * 0x10);
            __asm__("" : "=r"(difference30) : "0"(difference30));
            temp_v0_12 = (s16)difference30;
            __asm__("" : "=r"(temp_v0_12) : "0"(temp_v0_12));
            if (temp_v0_12 == 1) goto case30_state38;
            compare30 = temp_v0_12 < 2;
            __asm__("" : "=r"(compare30) : "0"(compare30), "r"(temp_v0_12));
            if (compare30) goto case30_state40;
            compare30 = temp_v0_12 < 4;
            __asm__("" : "=r"(compare30) : "0"(compare30), "r"(temp_v0_12));
            if (compare30) goto case30_state48;
case30_state40:
            M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
            var_v0 = 0x40;
            goto block_523;
case30_state38:
            __asm__ volatile ("" : : : "$3");
            var_v0 = 0x38;
            goto block_523;
case30_state48:
            var_v0 = 0x48;
        }
        goto block_523;
    case 0x24:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 5) {
            func_8005BA30(arg0, 0x3BU, 0U);
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0x30U;
            M2C_FIELD(arg0, u8 *, 0x3B0) = 3U;
            var_v0_25 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
            goto block_232;
        }
        goto block_234;
    case 0x25:                                      /* switch 1 */
        func_8005BD1C(arg0);
        temp_v1_6 = M2C_FIELD(arg0, u8 *, 0x3B0);
        M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_6 + 0xFF);
        if (temp_v1_6 != 0) {
            if (M2C_FIELD(arg0, u8 *, 0x390) == 0x1D) {
                case25_actor = arg0;
                var_a1_4 = 0x3B;
                var_a2_3 = 0xC;
                goto block_216;
            }
        } else {
            if (M2C_FIELD(arg0, u8 *, 0x390) == 0x29) {
                case25_actor = arg0;
                var_a1_4 = 2;
                var_a2_3 = 0x10;
block_216:
                func_8005BA30(case25_actor, var_a1_4, var_a2_3);
            }
        }
        side25 = M2C_FIELD(arg0, u8 *, 0x399);
        __asm__ volatile ("" : : : "memory", "$4");
        arg_81374 = arg0;
        __asm__("" : : "r"(side25), "r"(arg_81374));
        M2C_FIELD(arg0, u8 *, 0x3AB) = (u8) ((side25 ^ 1) << 7);
        goto block_234_have_arg;
    case 0x40:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 2) {
            temp_v0_13 = M2C_FIELD(arg0, u8 *, 0x3B0);
            if (temp_v0_13 != 0) {
                M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v0_13 - 1);
            } else {
                func_8005BA30(arg0, 0x41U, 0U);
                var_v0_25 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
                goto block_232;
            }
        }
        goto block_234;
    case 0x41:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x20) {
            func_8005BA30(arg0, 2U, 3U);
            clock_v1 = D_800F3566;
            __asm__("" : "=r"(clock_v1) : "0"(clock_v1));
            var_v0_26 = clock_v1;
            if (clock_v1 < 0) {
                var_v0_26 = clock_v1 + 0x7F;
            }
            if ((var_v0_26 >> 7) != 0) {
                var_v0_25 = 0x24;
                goto block_232;
            }
            clock41_second = clock_v1;
            __asm__("" : "=r"(clock41_second) : "0"(clock41_second));
            var_v1_8 = clock41_second >> 4;
            if (clock41_second < 0) {
                var_v1_8 = (clock41_second + 0xF) >> 4;
            }
            var_v0_27 = var_v1_8;
            if (var_v1_8 < 0) {
                var_v0_27 = var_v1_8 + 7;
            }
            difference41 = var_v1_8 - ((var_v0_27 >> 3) * 8);
            __asm__("" : "=r"(difference41) : "0"(difference41));
            remainder41 = (s16)difference41;
            __asm__("" : "=r"(remainder41) : "0"(remainder41));
            if (remainder41 == 3) {
                var_v0_25 = 0x30;
            } else {
                var_v0_25 = 0x24;
            }
            goto block_232;
        }
        goto block_234;
block_232:
        __asm__("" : "=r"(var_v0_25) : "0"(var_v0_25));
        M2C_FIELD(arg0, u8 *, 0x397) = var_v0_25;
block_234:
        arg_81374 = arg0;
        __asm__ volatile ("" : "=r"(arg_81374) : "0"(arg_81374));
block_234_have_arg:
        func_80081374(arg_81374);
        func_800807B0(arg0, 2U);
        goto block_524;
    case 0x34:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 2) {
            func_8005BA30(arg0, 0x3FU, 0U);
            M2C_FIELD(arg0, u8 *, 0x3B0) = 3U;
            __asm__ volatile ("" : : : "memory");
            state34 = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, s16 *, 0x3C8) = 1;
            __asm__ volatile ("" : "=r"(state34) : "0"(state34) : "memory");
            state34 += 1;
            __asm__ volatile ("" : "=r"(state34) : "0"(state34));
            M2C_FIELD(arg0, u8 *, 0x397) = (u8)state34;
        }
        goto block_420;
    case 0x35:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x2E) {
            temp_v1_7 = M2C_FIELD(arg0, u8 *, 0x3B0);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_7 + 0xFF);
            if (temp_v1_7 != 0) {
                var_v0_28 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
            } else {
                var_v0_28 = 0x37;
            }
            M2C_FIELD(arg0, u8 *, 0x397) = var_v0_28;
        }
        if (!(((s16) D_800F3566 / 16) & 7)) {
            temp_v1_8 = M2C_FIELD(arg0, u32 *, 0x3A0);
            if (temp_v1_8 >= 2U) {
                M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) (temp_v1_8 - 1);
            } else {
                goto block_246;
            }
        } else {
            temp_v1_9 = M2C_FIELD(arg0, u32 *, 0x3A0);
            if (temp_v1_9 < 3U) {
block_246:
                M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            } else {
                M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) (temp_v1_9 - 2);
            }
        }
        goto block_251;
    case 0x36:                                      /* switch 1 */
        temp_v0_14 = M2C_FIELD(arg0, u8 *, 0x390) - 1;
        M2C_FIELD(arg0, u8 *, 0x390) = temp_v0_14;
        func_8005BA30(arg0, 0x3FU, temp_v0_14 & 0xFF);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x28) {
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (M2C_FIELD(arg0, u8 *, 0x397) - 1);
        }
        goto block_251;
    case 0x37:                                      /* switch 1 */
block_251:
        M2C_FIELD(arg0, s8 *, 0x39C) = 1;
        goto block_524;
    case 0x38:                                      /* switch 1 */
        func_8005BD1C(arg0);
        temp_v1_10 = M2C_FIELD(arg0, u32 *, 0x3A0);
        if (temp_v1_10 < 3U) {
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        } else {
            M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) (temp_v1_10 - 2);
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x3A0) < 0xDU) {
            if (M2C_FIELD(arg0, u16 *, 0x38E) != 0x35) {
                func_8005BA30(arg0, 0x35U, 0U);
            }
            state38 = M2C_FIELD(arg0, u8 *, 0x397);
            flag38 = 1;
            M2C_FIELD(arg0, s16 *, 0x3C8) = flag38;
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            __asm__ volatile ("" : "=r"(state38) : "0"(state38) : "memory");
            state38 += 1;
            __asm__ volatile ("" : "=r"(state38) : "0"(state38) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = state38;
        }
        goto block_419;
    case 0x39:                                      /* switch 1 */
        func_8005BA30(arg0, 0x42U, 0U);
        var_v0 = 0x5A;
        goto block_523;
    case 0x3C:                                      /* switch 1 */
        func_8005BD1C(arg0);
        temp_v1_11 = M2C_FIELD(arg0, u32 *, 0x3A0);
        if (temp_v1_11 < 3U) {
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        } else {
            M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) (temp_v1_11 - 2);
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x3A0) < 0xDU) {
            if (M2C_FIELD(arg0, u16 *, 0x38E) != 0x35) {
                func_8005BA30(arg0, 0x35U, 0U);
            }
            state3c = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            __asm__ volatile ("" : "=r"(state3c) : "0"(state3c) : "memory");
            state3c += 1;
            __asm__ volatile ("" : "=r"(state3c) : "0"(state3c));
            M2C_FIELD(arg0, u8 *, 0x397) = state3c;
        }
        goto block_419;
    case 0x3D:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_8005BA30(arg0, 0x3EU, 0U);
        temp_a1_2 = M2C_FIELD(arg0, s16 *, 6);
        if (temp_a1_2 >= 0) {
            result3d = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) temp_a1_2, 0, (s32) temp_a1_2);
            side3d = M2C_FIELD(arg0, u8 *, 0x399);
            __asm__ volatile ("" : "=r"(result3d), "=r"(side3d) : "0"(result3d), "1"(side3d) : "memory");
            M2C_FIELD(arg0, u8 *, 0x3AB) = result3d;
            var_v1_9 = side3d;
        } else {
            result3d = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) temp_a1_2, 0, (s32) temp_a1_2);
            side3d = M2C_FIELD(arg0, u8 *, 0x399);
            __asm__ volatile ("" : "=r"(result3d), "=r"(side3d) : "0"(result3d), "1"(side3d) : "memory");
            M2C_FIELD(arg0, u8 *, 0x3AB) = result3d;
            __asm__ volatile ("" : "=r"(side3d) : "0"(side3d) : "memory");
            var_v1_9 = side3d ^ 1;
        }
        M2C_FIELD(arg0, u8 *, 0x3AC) = var_v1_9;
        __asm__ volatile ("" : : : "memory");
        var_v1_10 = 0xC0;
        if (M2C_FIELD(arg0, s16 *, 6) > 0) {
            var_v1_10 = 0x40;
        }
        __asm__ volatile ("" : "=r"(var_v1_10) : "0"(var_v1_10));
        state3d = M2C_FIELD(arg0, u8 *, 0x397);
        M2C_FIELD(arg0, u8 *, 0x3AA) = var_v1_10;
        M2C_FIELD(arg0, s16 *, 0x3C8) = 4;
        __asm__ volatile ("" : "=r"(state3d) : "0"(state3d) : "memory");
        var_v0 = state3d + 1;
        goto block_523;
    case 0x3E:                                      /* switch 1 */
        func_8005BD1C(arg0);
        M2C_FIELD(arg0, u8 *, 0x3A4) = func_8005B7CC((u32) M2C_FIELD(arg0, u8 *, 0x3AB), (u32) M2C_FIELD(arg0, u8 *, 0x3A4), 8U);
        M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) ((D_800CA5A8[M2C_FIELD(arg0, u8 *, 0x390)] * 0x70) / 100);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x16) {
            func_8005BA30(arg0, 0x3EU, 6U);
        }
        goto block_524;
    case 0x48:                                      /* switch 1 */
        func_8005BD1C(arg0);
        selector48 = D_800E6D5C;
        if (selector48 != 0) {
            remainder48 = selector48 % 24;
            x48 = M2C_FIELD(arg0, s16 *, 2);
            y48 = M2C_FIELD(arg0, s16 *, 6);
            __asm__ volatile ("" : "=r"(remainder48), "=r"(x48), "=r"(y48) : "0"(remainder48), "1"(x48), "2"(y48));
            offset48 = (remainder48 & 0xFF) * 0x3E8;
            __asm__ volatile ("" : "=r"(offset48) : "0"(offset48));
            temp_s0_4 = base + offset48;
            M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(x48, y48, (s32) M2C_FIELD(temp_s0_4, s16 *, 2), (s32) M2C_FIELD(temp_s0_4, s16 *, 6));
            temp_v0_15 = M2C_FIELD(arg0, s16 *, 2) - M2C_FIELD(temp_s0_4, s16 *, 2);
            temp_v0_16 = M2C_FIELD(arg0, s16 *, 6) - M2C_FIELD(temp_s0_4, s16 *, 6);
            square_product_x = (u32)temp_v0_15 * (u32)temp_v0_15;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=l"(square_lo_x) : "0"(square_product_x));
            square_result_x = square_lo_x;
#else
            square_result_x = square_product_x;
#endif
            __asm__("" : : "r"(square_result_x));
            square_product_z = (u32)temp_v0_16 * (u32)temp_v0_16;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=l"(square_lo_z) : "0"(square_product_z));
            __asm__ volatile ("" : : : "$2");
            limit_work = 0xF618F;
            __asm__("" : : "r"(limit_work));
            square_result_z = square_lo_z;
#else
            square_result_z = square_product_z;
            limit_work = 0xF618F;
#endif
            __asm__("" : : "r"(square_result_z));
            temp_a0_3 = (s32)(square_result_x + square_result_z);
            if (temp_a0_3 <= limit_work) {
                temp_s0_5 = ((func_800B1128((u32) temp_a0_3) >> 1) - 0x168) & 0xFFFF;
                temp_v0_17 = func_8001E694((u32) M2C_FIELD(arg0, u8 *, 0x3AB), temp_s0_5);
                M2C_FIELD(arg0, u16 *, 0x3C4) = (u16) ((u32) (u16) M2C_FIELD(arg0, s16 *, 2) + (u32) temp_v0_17);
                temp_v0_17 = func_8001E5A4((u32) M2C_FIELD(arg0, u8 *, 0x3AB), temp_s0_5);
                state48 = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__ volatile ("" : "=r"(state48) : "0"(state48) : "memory");
                M2C_FIELD(arg0, s16 *, 0x3C8) = 2;
                M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
                __asm__ volatile ("" : : : "memory");
                coord48 = M2C_FIELD(arg0, u16 *, 6);
                __asm__ volatile ("" : "=r"(coord48), "=r"(state48) : "0"(coord48), "1"(state48));
                state48 += 1;
                M2C_FIELD(arg0, u16 *, 0x3C6) = (u16) (coord48 + (u32) temp_v0_17);
                __asm__ volatile ("" : "=r"(state48) : "0"(state48) : "memory");
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) state48;
            }
        }
        goto block_420;
    case 0x49:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_80081A6C(arg0, (s16) M2C_FIELD(arg0, u16 *, 0x3C4), (s16) M2C_FIELD(arg0, u16 *, 0x3C6));
        temp_v1_12 = M2C_FIELD(arg0, u16 *, 0x38E);
        if ((temp_v1_12 == 1) || (temp_v1_12 == 0xE)) {
            if (temp_v1_12 != 0x25) {
                func_8005BA30(arg0, 0x25U, 0U);
            }
            state49 = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, u8 *, 0x3AC) = 0U;
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0x10U;
            __asm__ volatile ("" : "=r"(state49) : "0"(state49) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (state49 + 1);
        }
        M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
        temp_v0_18 = scratch[0x2AD];
        __asm__ volatile ("" : "=r"(temp_v0_18) : "0"(temp_v0_18));
        selector49 = temp_v0_18 & 0xFF;
        if (M2C_FIELD(arg0, u8 *, 0x38D) == selector49) {
            global49 = D_800E6D5C;
            __asm__ volatile ("" : "=r"(global49) : "0"(global49));
            var_v1_11 = global49 % 24;
        } else {
            var_v1_11 = selector49 % 24;
        }
        offset49 = (var_v1_11 & 0xFF) * 0x3E8;
        __asm__ volatile ("" : "=r"(offset49) : "0"(offset49));
        temp_s0_6 = base + offset49;
        var_v0_29 = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), (s32) M2C_FIELD(temp_s0_6, s16 *, 2), (s32) M2C_FIELD(temp_s0_6, s16 *, 6));
        actor4shared = arg0;
        __asm__ volatile ("" : "=r"(actor4shared) : "0"(actor4shared));
        var_a1_5 = 0xC;
        goto block_295;
    case 0x4A:                                      /* switch 1 */
        func_8005BD1C(arg0);
        M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x15) {
            if (M2C_FIELD(arg0, u8 *, 0x38D) == D_800E6D5C) {
                M2C_FIELD(arg0, s16 *, 0x3C8) = 2;
            }
            state4a = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            __asm__ volatile ("" : "=r"(state4a) : "0"(state4a) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (state4a + 1);
        }
        temp_v0_19 = scratch[0x2AD];
        __asm__ volatile ("" : "=r"(temp_v0_19) : "0"(temp_v0_19));
        selector4a = temp_v0_19 & 0xFF;
        if (M2C_FIELD(arg0, u8 *, 0x38D) == selector4a) {
            global4a = D_800E6D5C;
            __asm__ volatile ("" : "=r"(global4a) : "0"(global4a));
            var_v1_12 = global4a % 24;
        } else {
            var_v1_12 = selector4a % 24;
        }
        offset4a = (var_v1_12 & 0xFF) * 0x3E8;
        __asm__ volatile ("" : "=r"(offset4a) : "0"(offset4a));
        temp_s0_7 = base + offset4a;
        var_v0_29 = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), (s32) M2C_FIELD(temp_s0_7, s16 *, 2), (s32) M2C_FIELD(temp_s0_7, s16 *, 6));
        actor4shared = arg0;
        __asm__ volatile ("" : "=r"(actor4shared) : "0"(actor4shared));
        var_a1_5 = 8;
block_295:
        M2C_FIELD(arg0, u8 *, 0x3AB) = (u8) var_v0_29;
        func_800807B0(actor4shared, var_a1_5);
        goto block_524;
    case 0x4B:                                      /* switch 1 */
        M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
        goto block_524;
    case 0x4D:                                      /* switch 1 */
        func_8005BD1C(arg0);
        func_80081A6C(arg0, (s16) M2C_FIELD(arg0, u16 *, 0x3C4), (s16) M2C_FIELD(arg0, u16 *, 0x3C6));
        temp_a1_3 = M2C_FIELD(arg0, u16 *, 0x38E);
        if ((temp_a1_3 == 1) || (temp_a1_3 == 0xE)) {
            offset4d = ((D_800E6D5C % 24) & 0xFF) * 0x3E8;
            __asm__ volatile ("" : "=r"(offset4d) : "0"(offset4d));
            other4d = base + offset4d;
            __asm__ volatile ("" : "=r"(other4d) : "0"(other4d));
            other4d_state = M2C_FIELD(other4d, s16 *, 0x3C8);
            __asm__ volatile ("" : "=r"(other4d_state) : "0"(other4d_state));
            if (other4d_state != 2) goto block_4d_skip;
            if (temp_a1_3 != 0x25) {
                func_8005BA30(arg0, 0x25U, 0U);
            }
            state4d = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, u8 *, 0x3AC) = 0U;
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0x10U;
            __asm__ volatile ("" : "=r"(state4d) : "0"(state4d) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (state4d + 1);
        }
block_4d_skip:
        M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
        func_800807B0(arg0, 0xCU);
        goto block_524;
    case 0x4E:                                      /* switch 1 */
        func_8005BD1C(arg0);
        M2C_FIELD(arg0, u8 *, 0x3D2) = 1U;
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x10) {
            M2C_FIELD(arg0, s16 *, 0x3C8) = 2;
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            M2C_FIELD(arg0, u8 *, 0x397) = 0x4BU;
        }
        func_800807B0(arg0, 0x10U);
        goto block_524;
    case 0x50:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 2) {
            func_8005BA30(arg0, 0x52U, 0U);
            M2C_FIELD(arg0, s8 *, 0x39C) = 1;
            __asm__ volatile ("" : : : "memory");
            state50 = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, s16 *, 0x3C8) = 3;
            __asm__ volatile ("" : "=r"(state50) : "0"(state50) : "memory");
            var_v0 = state50 + 1;
            goto block_523;
        }
        goto block_524;
    case 0x51:                                      /* switch 1 */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            unsigned long long actual_rate_product;
            u32 actual_rate_high;
            counter51 = M2C_FIELD(arg0, u32 *, 0x3A0);
            magic51 = 0x51EB851FU;
            __asm__("" : : "r"(counter51), "r"(magic51));
            product51 = counter51 * 0x62U;
            actual_rate_product = (unsigned long long)product51 * magic51;
            anim51 = M2C_FIELD(arg0, u8 *, 0x390);
            __asm__ volatile ("" : : "r"(anim51) : "memory");
            flag_store51 = 1;
            __asm__("" : : "r"(flag_store51));
            M2C_FIELD(arg0, s8 *, 0x39C) = flag_store51;
            __asm__ volatile ("" : "=h"(actual_rate_high) : "x"(actual_rate_product) : "memory");
            rate51 = actual_rate_high >> 5;
            M2C_FIELD(arg0, u32 *, 0x3A0) = rate51;
        }
#else
        counter51 = M2C_FIELD(arg0, u32 *, 0x3A0);
        anim51 = M2C_FIELD(arg0, u8 *, 0x390);
        M2C_FIELD(arg0, s8 *, 0x39C) = 1;
        M2C_FIELD(arg0, u32 *, 0x3A0) = (counter51 * 0x62U) / 100U;
#endif
        if (anim51 == 0x26) {
            __asm__ volatile ("" : : : "memory");
            if (M2C_FIELD(arg0, u32 *, 0x3A0) == 0) {
                resultd9 = func_8001E6B8(0x20);
                shared_state = M2C_FIELD(arg0, u8 *, 0x397);
                var_v0_30 = (u32) resultd9 + 0x10U;
                goto block_454;
            }
        } else {
            goto block_517;
        }
        goto block_524;
    case 0x52:                                      /* switch 1 */
        timer52 = M2C_FIELD(arg0, u8 *, 0x3B0);
        M2C_FIELD(arg0, s8 *, 0x39C) = 1;
        __asm__ volatile ("" : "=r"(timer52) : "0"(timer52) : "memory");
        temp_v0_20 = timer52 - 1;
        M2C_FIELD(arg0, u8 *, 0x3B0) = temp_v0_20;
        if (!(temp_v0_20 & 0xFF)) {
            func_8005BA30(arg0, 0x21U, 0U);
            state52 = M2C_FIELD(arg0, u8 *, 0x397);
            __asm__ volatile ("" : "=r"(state52) : "0"(state52));
            var_v0 = state52 + 1;
            goto block_523;
        }
        goto block_524;
    case 0x53:                                      /* switch 1 */
        M2C_FIELD(arg0, s8 *, 0x39C) = 1;
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x12) {
            if (M2C_FIELD(arg0, u8 *, 0x38D) != scratch[0x2AD]) {
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) D_800CA5C0[func_800AD678() % 3];
            } else {
                var_v0 = 0x38;
                goto block_523;
            }
        }
        goto block_524;
    case 0xA8:                                      /* switch 1 */
        func_8005BD1C(arg0);
        var_a1_6 = -0x3270;
        if (M2C_FIELD(arg0, s16 *, 2) > 0) {
            var_a1_6 = 0x3270;
        }
        var_a2_4 = -0x2100;
        if (M2C_FIELD(arg0, s16 *, 6) > 0) {
            var_a2_4 = 0x2100;
        }
        func_80081A6C(arg0, var_a1_6, var_a2_4);
        if (M2C_FIELD(arg0, u16 *, 0x38E) == 1) {
            func_8005BA30(arg0, 0x4EU, 0U);
            if (M2C_FIELD(arg0, s16 *, 2) > 0) {
                var_v0_31 = M2C_FIELD(arg0, s16 *, 6) > 0;
            } else {
                var_v0_31 = M2C_FIELD(arg0, s16 *, 6) < 1;
            }
            M2C_FIELD(arg0, u8 *, 0x3AC) = var_v0_31;
            __asm__ volatile ("" : : : "memory");
            shared_state = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, s16 *, 0x3C8) = 1;
            __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            goto block_455_have_state;
        }
        goto block_524;
    case 0xA9:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0xE) {
            resultd9 = func_8001E6B8(0x20);
            statea9 = M2C_FIELD(arg0, u8 *, 0x397);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((u32) resultd9 + 0x40U);
            __asm__ volatile ("" : "=r"(statea9) : "0"(statea9) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (statea9 + 1);
        }
        var_s0 = 0xC0;
        if (M2C_FIELD(arg0, s16 *, 6) > 0) {
            var_s0 = 0x40;
        }
        __asm__("" : "=r"(var_s0) : "0"(var_s0));
        M2C_FIELD(arg0, u8 *, 0x3AA) = func_8005B7CC(var_s0 & 0xFF, (u32) M2C_FIELD(arg0, u8 *, 0x3AA), 4U);
        goto block_524;
    case 0xAA:                                      /* switch 1 */
        timer90 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (timer90 == 0) {
            temp_a2 = M2C_FIELD(arg0, u8 *, 0x390);
            if (temp_a2 == 0) {
                __asm__ volatile ("" : : : "$2");
                var_v0 = 0x38;
                goto block_523;
            }
            temp_a2 -= 1;
            M2C_FIELD(arg0, u8 *, 0x390) = temp_a2;
            func_8005BA30(arg0, 0x4EU, temp_a2 & 0xFF);
        } else {
            goto block_498;
        }
        goto block_524;
    case 0xD8:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x3AA) == M2C_FIELD(arg0, u8 *, 0x3AB)) {
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (M2C_FIELD(arg0, u8 *, 0x397) + 1);
        }
        goto block_420;
    case 0xD9:                                      /* switch 1 */
        func_8005BD1C(arg0);
        resultd9 = func_8001E694((u32) M2C_FIELD(arg0, u8 *, 0x3A4), 0xC);
        angled9 = M2C_FIELD(arg0, u8 *, 0x3A4);
        __asm__ volatile ("" : "=r"(angled9) : "0"(angled9) : "memory");
        M2C_FIELD(arg0, s32 *, 8) = resultd9;
        resultd9 = func_8001E5A4(angled9, 0xC);
        dxword = M2C_FIELD(arg0, u32 *, 8);
        __asm__ volatile ("" : "=r"(dxword) : "0"(dxword) : "memory");
        M2C_FIELD(arg0, s32 *, 0x10) = resultd9;
        __asm__ volatile ("" : : : "memory");
        xd9 = M2C_FIELD(arg0, u16 *, 2);
        dzword = M2C_FIELD(arg0, u32 *, 0x10);
        zd9 = M2C_FIELD(arg0, u16 *, 6);
        __asm__ volatile ("" : "=r"(xd9), "=r"(dzword), "=r"(zd9) : "0"(xd9), "1"(dzword), "2"(zd9) : "memory");
        M2C_FIELD(arg0, u16 *, 2) = (u16) (xd9 + dxword);
        M2C_FIELD(arg0, u16 *, 6) = (u16) (zd9 + dzword);
        goto block_524;
    case 0xC0:                                      /* switch 1 */
        func_8005BD1C(arg0);
        temp_v0_21 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_21 == 0) {
            __asm__ volatile ("" : : : "$2");
            if (M2C_FIELD(arg0, u16 *, 0x38E) != 2) {
                func_8005BA30(arg0, 2U, 0U);
            }
            flagc0 = D_800E6D5A;
            __asm__ volatile ("" : "=r"(flagc0) : "0"(flagc0) : "memory");
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0x2CU;
            if (flagc0 != 0) {
                indexc0 = M2C_FIELD(arg0, volatile u8 *, 0x38D) - 1;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                {
                union { long long full; struct { s32 high, low; } part; } productc0;
                magicc0 = 0x2E8BA2E9;
                __asm__("" : : "r"(magicc0), "r"(indexc0));
                productc0.full = (long long)indexc0 * magicc0;
                xc0 = M2C_FIELD(arg0, s16 *, 2);
                yc0 = M2C_FIELD(arg0, s16 *, 6);
                signc0 = indexc0 >> 31;
                __asm__("" : : "x"(productc0.full), "r"(xc0), "r"(yc0), "r"(signc0));
                highc0 = productc0.part.high;
                quotientc0 = (highc0 >> 1) - signc0;
                __asm__("" : : "r"(quotientc0));
                indexc0 -= quotientc0 * 11;
                __asm__("" : : "r"(indexc0));
                }
#else
                indexc0 %= 11;
                xc0 = M2C_FIELD(arg0, s16 *, 2);
                yc0 = M2C_FIELD(arg0, s16 *, 6);
#endif
                selectorc0 = M2C_FIELD(arg0, u8 *, 0x398);
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0) : "memory");
                indexc0 -= 1;
                __asm__ volatile ("" : "=r"(selectorc0) : "0"(selectorc0), "r"(indexc0) : "memory");
                rowc0 = M2C_FIELD((scratch + selectorc0), u8 *, 0x2FD);
                __asm__ volatile ("" : "=r"(rowc0) : "0"(rowc0) : "memory");
                indexc0 = indexc0 * 4 + rowc0 * 40;
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0));
                sidec0 = M2C_FIELD(arg0, volatile u8 *, 0x399);
                var_a2_5 = M2C_FIELD(D_800C7DF8, s16 *, indexc0);
                __asm__ volatile ("" : "=r"(var_a2_5) : "0"(var_a2_5) : "memory");
                if (sidec0 != 0) {
                    negc0 = -var_a2_5;
                    __asm__("" : "=r"(negc0) : "0"(negc0));
                    var_a2_5 = (s16) negc0;
                }
                indexc0 = M2C_FIELD(arg0, volatile u8 *, 0x38D) - 1;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                {
                union { long long full; struct { s32 high, low; } part; } productc0;
                magicc0 = 0x2E8BA2E9;
                __asm__("" : : "r"(magicc0), "r"(indexc0));
                productc0.full = (long long)indexc0 * magicc0;
                signc0 = indexc0 >> 31;
                __asm__("" : : "x"(productc0.full), "r"(signc0));
                highc0 = productc0.part.high;
                quotientc0 = (highc0 >> 1) - signc0;
                __asm__("" : : "r"(quotientc0));
                indexc0 -= quotientc0 * 11;
                __asm__("" : : "r"(indexc0));
                }
#else
                indexc0 %= 11;
#endif
                selectorc0 = M2C_FIELD(arg0, u8 *, 0x398);
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0) : "memory");
                indexc0 -= 1;
                __asm__ volatile ("" : "=r"(selectorc0) : "0"(selectorc0), "r"(indexc0) : "memory");
                rowc0 = M2C_FIELD((scratch + selectorc0), u8 *, 0x2FD);
                __asm__ volatile ("" : "=r"(rowc0) : "0"(rowc0) : "memory");
                indexc0 = indexc0 * 4 + rowc0 * 40;
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0));
                sidec0 = M2C_FIELD(arg0, volatile u8 *, 0x399);
                var_a3_3 = M2C_FIELD(D_800C7DFA, s16 *, indexc0);
                __asm__ volatile ("" : "=r"(var_a3_3) : "0"(var_a3_3) : "memory");
                if (sidec0 != 0) {
                    negc0 = -var_a3_3;
                    __asm__("" : "=r"(negc0) : "0"(negc0));
                    var_a3_3 = (s16) negc0;
                }
                M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(xc0, yc0, (s32) var_a2_5, (s32) var_a3_3);
                M2C_FIELD(arg0, u8 *, 0x3B0) = 0xFFU;
            } else {
                clockc0 = D_800F3566;
                __asm__ volatile ("" : "=r"(clockc0) : "0"(clockc0));
                var_v0_33 = clockc0;
                if (clockc0 < 0) {
                    var_v0_33 = clockc0 + 0x7F;
                }
                if ((var_v0_33 >> 7) != 0) {
                    clock16c0 = clockc0;
                    __asm__("" : "=r"(clock16c0) : "0"(clock16c0));
                    if (clock16c0 < 0) clock16c0 += 15;
                    clock16c0 >>= 4;
                    __asm__("" : : "r"(clock16c0));
                    if (clock16c0 >= 3) goto block_355;
                }
                __asm__ volatile ("" : : : "memory");
                clockc0 = D_800F3566;
                __asm__ volatile ("" : "=r"(clockc0) : "0"(clockc0));
                var_v0_34 = clockc0;
                if (clockc0 < 0) {
                    var_v0_34 = clockc0 + 0x7F;
                }
                if ((var_v0_34 >> 7) == 0) {
                    clock16c0 = clockc0;
                    __asm__("" : "=r"(clock16c0) : "0"(clock16c0));
                    if (clock16c0 < 0) clock16c0 += 15;
                    clock16c0 >>= 4;
                    __asm__("" : : "r"(clock16c0));
                    if (clock16c0 != 0) goto block_355;
                }
                goto block_355_rng;
block_355:
                {
                    var_v0_36 = 0xFF;
                    goto block_355_store;
                }
block_355_rng:
                var_v0_35 = func_800AD678();
                temp_v1_13 = var_v0_35;
                if (temp_v1_13 < 0) {
                    var_v0_35 = temp_v1_13 + 0xF;
                }
                var_v0_36 = (temp_v1_13 - ((var_v0_35 >> 4) * 0x10)) + 3;
block_355_store:
                M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_36;
                func_800807F0(arg0);
            }
            statec2 = M2C_FIELD(arg0, u8 *, 0x397);
            __asm__("" : : "r"(statec2));
            var_v0 = statec2 + 1;
            goto block_523;
        }
        var_v0_32 = temp_v0_21 - 1;
        goto block_499;
        goto block_524;
    case 0xC1:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 5) {
            temp_v0_22 = M2C_FIELD(arg0, u8 *, 0x3B0);
            if (temp_v0_22 != 0) {
                __asm__ volatile ("" : : "r"(temp_v0_22), "r"(arg0));
                var_v0_37 = temp_v0_22 - 1;
            } else {
                func_8005BA30(arg0, 0x3BU, 0U);
                temp_ret = func_800AD678();
                temp_v0_23 = temp_ret;
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) (M2C_FIELD(arg0, u8 *, 0x397) + 1);
                var_v0_37 = (temp_v0_23 % 6) + 3;
            }
            goto block_370;
        }
        goto block_374;
    case 0xC2:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x1D) {
            func_8005BA30(arg0, 0x3BU, 0xCU);
            timerc2 = 0xFF;
            if (M2C_FIELD(temp_s0, s16 *, 0x3C8) != 0) {
                statec2 = M2C_FIELD(arg0, u8 *, 0x397);
                M2C_FIELD(arg0, u8 *, 0x3B0) = timerc2;
                __asm__ volatile ("" : "=r"(statec2) : "0"(statec2) : "memory");
                var_v0_38 = statec2 + 1;
                goto block_373;
            } else {
                var_v0_37 = M2C_FIELD(arg0, u8 *, 0x3B0);
                if (var_v0_37 != 0) {
                    var_v0_37 -= 1;
                    goto block_370;
                }
                temp_v0_25 = func_800AD678();
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) (M2C_FIELD(arg0, u8 *, 0x397) + 1);
                var_v0_37 = (temp_v0_25 % 5) + 6;
                goto block_370;
            }
        }
        goto block_374;
block_370:
        M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_37;
        goto block_374;
    case 0xC3:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x29) {
            func_8005BA30(arg0, 2U, 0x10U);
            var_v0_38 = 0xC1;
block_373:
            M2C_FIELD(arg0, u8 *, 0x397) = var_v0_38;
        }
block_374:
        func_800807F0(arg0);
        goto block_524;
    case 0x58:                                      /* switch 1 */
        func_8005BA30(arg0, 0x35U, 0U);
        resultd9 = func_8001E6B8(0x10);
        shared_state = M2C_FIELD(arg0, u8 *, 0x397);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((u32) resultd9 + 4U);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        goto block_455_have_state;
    case 0x59:                                      /* switch 1 */
        temp_v0_26 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_26 != 0) {
            var_v0_39 = temp_v0_26 - 1;
block_378:
            M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_39;
        } else {
            func_8005BA30(arg0, 0x42U, 0U);
            resultd9 = func_8001E6B8(6);
            shared_state = M2C_FIELD(arg0, u8 *, 0x397);
            var_v0_40 = (u32) resultd9 + 6U;
            goto block_410;
        }
        goto block_416;
    case 0x5A:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x11) {
            temp_v1_14 = M2C_FIELD(arg0, u8 *, 0x3B0);
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_14 + 0xFF);
            if (temp_v1_14 == 0) {
                var_v0_41 = 0x5C;
                goto block_415;
            }
            goto block_414;
        }
        goto block_416;
    case 0x5B:                                      /* switch 1 */
        temp_v0_27 = M2C_FIELD(arg0, u8 *, 0x390) - 1;
        M2C_FIELD(arg0, u8 *, 0x390) = temp_v0_27;
        func_8005BA30(arg0, 0x42U, temp_v0_27 & 0xFF);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0xB) {
            var_v0_41 = M2C_FIELD(arg0, u8 *, 0x397) - 1;
            goto block_415;
        }
        goto block_416;
    case 0x5C:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x20) {
            if ((scratch[0x29A] & 0xFF) != 0xA) {
                M2C_FIELD(arg0, u8 *, 0x397) = 0x58U;
            } else {
                goto block_422;
            }
        }
        goto block_426;

    case 0x60:                                      /* switch 1 */
        func_8005BA30(arg0, 0x35U, 0U);
        resultd9 = func_8001E6B8(0x10);
        shared_state = M2C_FIELD(arg0, u8 *, 0x397);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((u32) resultd9 + 2U);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        goto block_455_have_state;
    case 0x61:                                      /* switch 1 */
        temp_v0_28 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_28 != 0) {
            M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v0_28 - 1);
        } else {
            func_8005BA30(arg0, 0x44U, 0U);
            if (func_8001E6B8(2) != 0) {
                var_v0_42 = 0x63;
            } else {
                var_v0_42 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
            }
            goto block_425;
        }
        goto block_426;
    case 0x62:                                      /* switch 1 */
        var_v1_13 = 8;
        if (M2C_FIELD(arg0, u8 *, 0x3B0) == 0) {
            var_v1_14 = 0x14;
            var_v0_43 = M2C_FIELD(arg0, u8 *, 0x390) + 1;
block_396:
            M2C_FIELD(arg0, u8 *, 0x390) = var_v0_43;
            if ((var_v0_43 & 0xFF) == var_v1_14) {
                M2C_FIELD(arg0, u8 *, 0x3B0) = 1U;
            }
        } else {
block_399:
            anim63 = M2C_FIELD(arg0, u8 *, 0x390);
block_399_have_anim:
            temp_v0_29 = anim63 - 1;
            M2C_FIELD(arg0, u8 *, 0x390) = temp_v0_29;
            if ((temp_v0_29 & 0xFF) == var_v1_13) {
                M2C_FIELD(arg0, u8 *, 0x3B0) = 0U;
            }
        }
block_401:
        func_8005BA30(arg0, 0x44U, (u32) M2C_FIELD(arg0, u8 *, 0x390));
        if (M2C_FIELD(arg0, u8 *, 0x38D) != M2C_FIELD(temp_s0, u8 *, 0x38D)) {
            M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), (s32) M2C_FIELD(temp_s0, s16 *, 2), (s32) M2C_FIELD(temp_s0, s16 *, 6));
        }
        func_800807B0(arg0, 8U);
        goto block_426;
    case 0x63:                                      /* switch 1 */
        var_v1_14 = 0x24;
        if (M2C_FIELD(arg0, u8 *, 0x3B0) == 0) {
            var_v0_43 = M2C_FIELD(arg0, u8 *, 0x390) + 1;
            goto block_396;
        }
        anim63 = M2C_FIELD(arg0, u8 *, 0x390);
        var_v1_13 = 0x18;
        goto block_399_have_anim;
        goto block_401;
    case 0x68:                                      /* switch 1 */
        func_8005BA30(arg0, 0x35U, 0U);
        timer68 = func_8001E6B8(0x10);
        __asm__ volatile ("" : "=r" (timer68) : "0" (timer68));
        shared_state = M2C_FIELD(arg0, u8 *, 0x397);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((u32) timer68 + 4U);
        __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        goto block_455_have_state;
    case 0x69:                                      /* switch 1 */
        temp_v0_30 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_30 == 0) {
            func_8005BA30(arg0, 0x51U, 0U);
            resultd9 = func_8001E6B8(4);
            shared_state = M2C_FIELD(arg0, u8 *, 0x397);
            var_v0_40 = (u32) resultd9 + 8U;
block_410:
            __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
            M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_40;
            __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = (u8) (shared_state + 1);
            goto block_416;
        }
        var_v0_39 = temp_v0_30 - 1;
        goto block_378;
        goto block_416;
    case 0x6A:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x18) {
            func_8005BA30(arg0, 0x51U, 0xEU);
            if ((scratch[0x29A] & 0xFF) == 0xA) {
                temp_v1_15 = M2C_FIELD(arg0, u8 *, 0x3B0);
                M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) (temp_v1_15 + 0xFF);
                if (temp_v1_15 == 0) {
block_414:
                    var_v0_41 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
block_415:
                    M2C_FIELD(arg0, u8 *, 0x397) = var_v0_41;
                }
            }
        }
        goto block_416;
block_416:
        if (M2C_FIELD(arg0, u8 *, 0x38D) != M2C_FIELD(temp_s0, u8 *, 0x38D)) {
            M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) M2C_FIELD(arg0, s16 *, 6), (s32) M2C_FIELD(temp_s0, s16 *, 2), (s32) M2C_FIELD(temp_s0, s16 *, 6));
        }
        func_800818DC(arg0);
block_419:
block_420:
        func_800807B0(arg0, 8U);
        goto block_524;
    case 0x6B:                                      /* switch 1 */
        temp_v0_31 = M2C_FIELD(arg0, u8 *, 0x390) - 1;
        M2C_FIELD(arg0, u8 *, 0x390) = temp_v0_31;
        func_8005BA30(arg0, 0x51U, temp_v0_31 & 0xFF);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0) {
block_422:
            if (M2C_FIELD(arg0, u16 *, 0x38E) != 0x35) {
                func_8005BA30(arg0, 0x35U, 0U);
            }
            var_v0_42 = 0xD0;
block_425:
            M2C_FIELD(arg0, u8 *, 0x397) = var_v0_42;
        }
block_426:
        func_800818DC(arg0);
        goto block_524;

    case 0x70:                                      /* switch 1 */
        M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        if (M2C_FIELD(arg0, u16 *, 0x38E) != 1) {
            func_8005BA30(arg0, 1U, 0U);
        }
        resultd9 = func_8005C7A0(0xAU);
        shared_state = M2C_FIELD(arg0, u8 *, 0x397);
        var_v0_30 = (u32) resultd9 + 0x1EU;
        goto block_454;
    case 0x71:                                      /* switch 1 */
        func_8005BD1C(arg0);
        temp_v0_32 = M2C_FIELD(arg0, u8 *, 0x3B0) - 1;
        M2C_FIELD(arg0, u8 *, 0x3B0) = temp_v0_32;
        if (!(temp_v0_32 & 0xFF)) {
            if ((scratch[0x2DF] != 0) && (M2C_FIELD(arg0, u8 *, 0x3D2) == 1) && (func_8001E6B8(3) == 0)) {
                resultd9 = func_8001E6B8(2);
                method_actor = arg0;
                if (resultd9 != 0) {
                    __asm__ volatile ("" : : "r"(method_actor) : "$5");
                    var_a1_7 = 0x46;
                } else {
                    __asm__ volatile ("" : : "r"(method_actor) : "$5");
                    var_a1_7 = 0x47;
                }
                func_8005BA30(method_actor, var_a1_7, 0U);
                var_v0 = 0xFF;
                goto block_523;
            }
            if (((scratch[0x29A] & 0xFF) != 0xA) && ((temp_v1_16 = M2C_FIELD(arg0, u8 *, 0x38D), (temp_v1_16 == 1)) || (temp_v1_16 == 0xC))) {
                func_8005BA30(arg0, 0x3CU, 0U);
                var_v0 = 0xA0;
                goto block_523;
            }
            temp_v0_33 = func_8001E6B8(8);
            switch (temp_v0_33) {                   /* switch 5 */
            case 0:                                 /* switch 5 */
            case 1:                                 /* switch 5 */
            case 2:                                 /* switch 5 */
                func_8005BA30(arg0, 0x37U, 0U);
                var_v0 = 0x88;
                goto block_523;
            case 3:                                 /* switch 5 */
            case 4:                                 /* switch 5 */
            case 5:                                 /* switch 5 */
                func_8005BA30(arg0, 0x38U, 0U);
                var_v0 = 0x98;
                goto block_523;
            case 6:                                 /* switch 5 */
            case 7:                                 /* switch 5 */
                func_8005BA30(arg0, 0x33U, 0U);
                var_v0 = 0x80;
                goto block_523;
            }
        }
        goto block_524;
    case 0x80:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0xF) {
            if ((scratch[0x29A] & 0xFF) == 0xA) goto case80_rng;
            if ((func_80081210(arg0) & 0xFF) != 0) {
                var_v0 = 0xFF;
                goto block_523;
            }
            if (M2C_FIELD(base, u8 *, 0xABDB) != 0) {
                var_v0 = 0xFF;
                goto state_byte_identity;
            }
            /* The native base-flag branch produces FF in its delay slot on
             * both outcomes. The scratch fast path above skips this producer. */
            var_v0 = 0xFF;
            __asm__ volatile ("" : : "r"(var_v0));
case80_rng:
                result80 = func_800AD678();
                temp_v0_34 = result80;
                __asm__("" : "=r"(temp_v0_34) : "0"(temp_v0_34));
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                quotient80 = result80 >> 5;
                if (temp_v0_34 < 0) quotient80 = (temp_v0_34 + 31) >> 5;
                var_v0_30 = temp_v0_34 - quotient80 * 32;
#else
                var_v0_30 = temp_v0_34 % 32;
#endif
                shared_state = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
                var_v0_30 += 0x78;
block_454:
                __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
                M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_30;
                __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
                goto block_455_have_state;
block_455:
                shared_state = M2C_FIELD(arg0, u8 *, 0x397);
block_455_have_state:
                __asm__ volatile ("" : "=r"(shared_state) : "0"(shared_state) : "memory");
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) (shared_state + 1);
                goto block_524;
        }
        goto block_524;
    case 0x81:                                      /* switch 1 */
        temp_v0_35 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_35 == 0) {
            func_8005BD1C(arg0);
            if (M2C_FIELD(arg0, u8 *, 0x390) == 0x1C) {
                if ((scratch[0x29A] & 0xFF) == 0xA) {
                    if (M2C_FIELD(arg0, u16 *, 0x38E) != 0x35) {
                        func_8005BA30(arg0, 0x35U, 0U);
                    }
                    __asm__ volatile ("" : : : "$2");
                    var_v0 = 0xD0;
                } else {
                    if (M2C_FIELD(arg0, u16 *, 0x38E) != 1) {
                        func_8005BA30(arg0, 1U, func_8001E6B8(0x15) & 0xFF);
                    }
                    resultd9 = func_8001E6B8(8);
                    __asm__ volatile ("" : "=r"(resultd9) : "0"(resultd9) : "memory");
                    M2C_FIELD(arg0, u8 *, 0x3B0) = resultd9;
                    __asm__ volatile ("" : : : "$2");
                    var_v0 = 0x90;
                }
                goto block_523;
            }
        } else {
            var_v0_32 = temp_v0_35 - 1;
            goto block_499;
        }
        goto block_524;
    case 0x88:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x390) < 8U) {
            var_v0_45 = M2C_FIELD(arg0, u8 *, 0x3AA) - 0x40;
        } else {
            var_v0_45 = M2C_FIELD(arg0, u8 *, 0x3AA) + 0x40;
        }
        M2C_FIELD(arg0, u8 *, 0x3A4) = var_v0_45;
        __asm__ volatile ("" : : : "memory");
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x1B) {
            if (((scratch[0x29A] & 0xFF) == 0xA) || ((func_80081210(arg0) & 0xFF) == 0)) {
                if (M2C_FIELD(base, u8 *, 0xABDB) != 0) {
                    var_v0_46 = (func_800AD678() % 48) - 0x10;
                } else {
                    var_v0_46 = (func_800AD678() % 80) + 0x78;
                }
                __asm__("" : "=r"(var_v0_46) : "0"(var_v0_46));
                M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_46;
                __asm__ volatile ("" : : : "memory");
                state50 = M2C_FIELD(arg0, u8 *, 0x397);
                __asm__("" : : "r"(state50));
                var_v0 = state50 + 1;
            } else {
                var_v0 = 0xFF;
            }
            goto block_523;
        }
        goto block_524;
    case 0x89:                                      /* switch 1 */
        temp_v0_36 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_36 == 0) {
            func_8005BA30(arg0, 0x40U, 0x25U);
            flag89 = scratch[0x29A];
            compare89 = 0xA;
            __asm__("" : "=r"(flag89) : "0"(flag89), "r"(compare89));
            flag89 &= 0xFFU;
            if (flag89 == compare89) {
                var_v0 = 0xD1;
            } else {
                var_v0 = 0x91;
            }
            goto block_523;
        }
        var_v0_32 = temp_v0_36 - 1;
        goto block_499;
        goto block_524;
    case 0x98:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0xD) {
            if (((scratch[0x29A] & 0xFF) == 0xA) || (((func_80081210(arg0) & 0xFF) == 0) && (M2C_FIELD(base, u8 *, 0xABDB) == 0))) {
                temp_v0_37 = func_800AD678();
                M2C_FIELD(arg0, u8 *, 0x397) = (u8) (M2C_FIELD(arg0, u8 *, 0x397) + 1);
                M2C_FIELD(arg0, u8 *, 0x3B0) = (u8) ((temp_v0_37 % 80) + 0x78);
            } else {
                var_v0 = 0xFF;
                goto block_523;
            }
        }
        goto block_524;
    case 0x99:                                      /* switch 1 */
        temp_v0_38 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (temp_v0_38 == 0) {
            func_8005BD1C(arg0);
            if (M2C_FIELD(arg0, u8 *, 0x390) == 0x21) {
                if ((scratch[0x29A] & 0xFF) == 0xA) {
                    if (M2C_FIELD(arg0, u16 *, 0x38E) != 0x35) {
                        func_8005BA30(arg0, 0x35U, 0U);
                    }
                    __asm__ volatile ("" : : "r"(arg0) : "$2");
                    var_v0 = 0xD0;
                } else {
                    if (M2C_FIELD(arg0, u16 *, 0x38E) != 1) {
                        func_8005BA30(arg0, 1U, func_8001E6B8(0x15) & 0xFF);
                    }
                    M2C_FIELD(arg0, u8 *, 0x3B0) = func_8001E6B8(8);
                    var_v0 = 0x90;
                }
                goto block_523;
            }
        } else {
            var_v0_32 = temp_v0_38 - 1;
            goto block_499;
        }
        goto block_524;
    case 0xA0:                                      /* switch 1 */
        if ((u8) M2C_FIELD(arg0, u8 *, 0x390) < 3U) {
            M2C_FIELD(arg0, u32 *, 0x3A0) = 4U;
        } else {
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        }
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x2D) {
            var_v0 = 0xFFU;
            __asm__ volatile ("" : "=r"(var_v0) : "0"(var_v0) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = var_v0;
        }
        goto block_524;
    case 0x90:                                      /* switch 1 */
        func_8005BD1C(arg0);
        timer90 = M2C_FIELD(arg0, u8 *, 0x3B0);
        if (timer90 != 0) {
block_498:
            var_v0_32 = timer90 - 1;
block_499:
            __asm__ volatile ("" : "=r"(var_v0_32) : "0"(var_v0_32) : "memory");
            M2C_FIELD(arg0, u8 *, 0x3B0) = var_v0_32;
            goto block_524;
        }
        func_8005BA30(arg0, 5U, func_8001E6B8(0x23) & 0xFF);
        state50 = M2C_FIELD(arg0, u8 *, 0x397);
        M2C_FIELD(arg0, u32 *, 0x3A0) = 0xCU;
        __asm__ volatile ("" : "=r"(state50) : "0"(state50) : "memory");
        var_v0 = state50 + 1;
        goto block_523;
        goto block_524;
    case 0x91:                                      /* switch 1 */
        flag91 = M2C_FIELD(base, u8 *, 0xABDB);
        __asm__ volatile ("" : "=r"(flag91) : "0"(flag91) : "memory");
        if (flag91 != 0) {
            var_a2_6 = 0;
            call_x91 = M2C_FIELD(arg0, s16 *, 2);
            yc0 = M2C_FIELD(arg0, s16 *, 6);
            var_a3_4 = 0;
        } else {
                indexc0 = M2C_FIELD(arg0, volatile u8 *, 0x38D) - 1;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                {
                union { long long full; struct { s32 high, low; } part; } productc0;
                magicc0 = 0x2E8BA2E9;
                __asm__("" : : "r"(magicc0), "r"(indexc0));
                productc0.full = (long long)indexc0 * magicc0;
                xc0 = M2C_FIELD(arg0, s16 *, 2);
                yc0 = M2C_FIELD(arg0, s16 *, 6);
                signc0 = indexc0 >> 31;
                __asm__("" : : "x"(productc0.full), "r"(xc0), "r"(yc0), "r"(signc0));
                highc0 = productc0.part.high;
                quotientc0 = (highc0 >> 1) - signc0;
                __asm__("" : : "r"(quotientc0));
                indexc0 -= quotientc0 * 11;
                __asm__("" : : "r"(indexc0));
                }
#else
                indexc0 %= 11;
                xc0 = M2C_FIELD(arg0, s16 *, 2);
                yc0 = M2C_FIELD(arg0, s16 *, 6);
#endif
                selectorc0 = M2C_FIELD(arg0, u8 *, 0x398);
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0) : "memory");
                indexc0 -= 1;
                __asm__ volatile ("" : "=r"(selectorc0) : "0"(selectorc0), "r"(indexc0) : "memory");
                rowc0 = M2C_FIELD((scratch + selectorc0), u8 *, 0x2FD);
                __asm__ volatile ("" : "=r"(rowc0) : "0"(rowc0) : "memory");
                indexc0 = indexc0 * 4 + rowc0 * 40;
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0));
                sidec0 = M2C_FIELD(arg0, volatile u8 *, 0x399);
                var_a2_6 = M2C_FIELD(D_800C7DF8, s16 *, indexc0);
                __asm__ volatile ("" : "=r"(var_a2_6) : "0"(var_a2_6) : "memory");
                if (sidec0 != 0) {
                    negc0 = -var_a2_6;
                    __asm__("" : "=r"(negc0) : "0"(negc0));
                    var_a2_6 = (s16) negc0;
                }
                indexc0 = M2C_FIELD(arg0, volatile u8 *, 0x38D) - 1;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                {
                union { long long full; struct { s32 high, low; } part; } productc0;
                magicc0 = 0x2E8BA2E9;
                __asm__("" : : "r"(magicc0), "r"(indexc0));
                productc0.full = (long long)indexc0 * magicc0;
                signc0 = indexc0 >> 31;
                __asm__("" : : "x"(productc0.full), "r"(signc0));
                highc0 = productc0.part.high;
                quotientc0 = (highc0 >> 1) - signc0;
                __asm__("" : : "r"(quotientc0));
                indexc0 -= quotientc0 * 11;
                __asm__("" : : "r"(indexc0));
                }
#else
                indexc0 %= 11;
#endif
                selectorc0 = M2C_FIELD(arg0, u8 *, 0x398);
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0) : "memory");
                indexc0 -= 1;
                __asm__ volatile ("" : "=r"(selectorc0) : "0"(selectorc0), "r"(indexc0) : "memory");
                rowc0 = M2C_FIELD((scratch + selectorc0), u8 *, 0x2FD);
                __asm__ volatile ("" : "=r"(rowc0) : "0"(rowc0) : "memory");
                indexc0 = indexc0 * 4 + rowc0 * 40;
                __asm__ volatile ("" : "=r"(indexc0) : "0"(indexc0));
                sidec0 = M2C_FIELD(arg0, volatile u8 *, 0x399);
                var_a3_4 = M2C_FIELD(D_800C7DFA, s16 *, indexc0);
                __asm__ volatile ("" : "=r"(var_a3_4) : "0"(var_a3_4) : "memory");
                call_x91 = xc0;
                if (sidec0 != 0) {
                    __asm__("" : : "r"(call_x91));
                    negc0 = -var_a3_4;
                    __asm__("" : "=r"(negc0) : "0"(negc0));
                    var_a3_4 = (s16) negc0;
                }
        }
        M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(call_x91, yc0, (s32) var_a2_6, (s32) var_a3_4);
        __asm__ volatile ("" : : : "memory");
        var_v0 = M2C_FIELD(arg0, u8 *, 0x397) + 1;
        goto block_523;
    case 0x92:                                      /* switch 1 */
        if (func_80081210(arg0) & 0xFF) {
            temp_v1_17 = M2C_FIELD(arg0, u16 *, 0x38E);
            if (temp_v1_17 == 0x40) {
                temp_a1_4 = M2C_FIELD(arg0, s16 *, 6);
                M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C((s32) M2C_FIELD(arg0, s16 *, 2), (s32) temp_a1_4, 0, (s32) temp_a1_4);
                __asm__ volatile ("" : : : "memory");
                state50 = M2C_FIELD(arg0, u8 *, 0x397);
                M2C_FIELD(arg0, u32 *, 0x3A0) = 8U;
                __asm__ volatile ("" : "=r"(state50) : "0"(state50) : "memory");
                var_v0 = state50 + 1;
                goto block_523;
            }
            if (temp_v1_17 != 0x37) {
                func_8005BA30(arg0, 0x37U, 0U);
            }
            M2C_FIELD(arg0, u8 *, 0x397) = 0x94U;
            M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
        } else {
            func_8005BD1C(arg0);
            func_800807B0(arg0, 4U);
            temp_v0_39 = M2C_FIELD(arg0, u32 *, 0x3A0) + 6;
            M2C_FIELD(arg0, u32 *, 0x3A0) = temp_v0_39;
            if (temp_v0_39 >= 0xDU) {
                M2C_FIELD(arg0, u32 *, 0x3A0) = 0xCU;
            }
        }
        goto block_524;
    case 0x93:                                      /* switch 1 */
        func_800807B0(arg0, 2U);
block_517:
        func_8005BD1C(arg0);
        goto block_524;
    case 0x94:                                      /* switch 1 */
        func_8005BD1C(arg0);
        if (M2C_FIELD(arg0, u8 *, 0x390) == 0x1B) {
            statec2 = 0xFFU;
            __asm__ volatile ("" : "=r"(statec2) : "0"(statec2) : "memory");
            M2C_FIELD(arg0, u8 *, 0x397) = statec2;
        }
        goto block_524;
    case 0xD0:                                      /* switch 1 */
        resultd9 = func_8001E6B8(4);
        case30_zero = 0;
        xd0 = M2C_FIELD(arg0, s16 *, 2);
        yd0 = M2C_FIELD(arg0, s16 *, 6);
        __asm__ volatile ("" : "=r"(xd0), "=r"(yd0) : "0"(xd0), "1"(yd0), "r"(case30_zero) : "memory");
        M2C_FIELD(arg0, u8 *, 0x3B0) = resultd9;
        M2C_FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(xd0, yd0, case30_zero, -0x3B66);
        M2C_FIELD(arg0, s8 *, 0x396) = 0x2E;
        __asm__ volatile ("" : : : "$2");
        var_v0 = 0x10;
        goto block_523;
block_early_exit:
        M2C_FIELD(arg0, s16 *, 0x3C8) = 1;
        rng4 = D_800CA5C0[func_800AD678() % 3];
        __asm__ volatile ("" : "=r" (rng4) : "0" (rng4));
        M2C_FIELD(arg0, u8 *, 0x397) = (u8) rng4;
        return;
    case 0xD1:                                      /* switch 1 */
        M2C_FIELD(arg0, u32 *, 0x3A0) = 8U;
        M2C_FIELD(arg0, s8 *, 0x396) = 0x2E;
        __asm__ volatile ("" : : : "$2");
        var_v0 = 0x11;
        goto state_byte_identity;
    }
/* Only the actual FF candidate and D1 state 17 enter this identity. */
state_byte_identity:
    __asm__("" : "=r"(var_v0) : "0"(var_v0));
block_523:
    M2C_FIELD(arg0, u8 *, 0x397) = var_v0;
block_524:
    func_8005B908(arg0);
}
