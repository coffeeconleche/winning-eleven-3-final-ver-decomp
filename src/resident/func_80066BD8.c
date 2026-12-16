#include "common.h"

/*
 * The low byte selects one of 24 1000-byte records. The native routine can
 * use its caller's s7 on the selector-mismatch path; it is not an argument.
 *
 * GCC 2.7.2 global-register views expose actual incoming MIPS register state.
 * The ten local snapshots preserve that caller state while the routine uses
 * those registers. The local storage is live ABI state, not frame padding.
 * Empty tied constraints below retain real values and access order; they do
 * not emit instructions. See the matching evidence for their controls.
 */
extern u8 D_800FF748[], D_8010C1D8;
extern s32 func_8001E694(u32,s32), func_8001E5A4(u32,s32);
extern s32 func_8005CE14(u32);
extern void func_80067860(u32,s32,s32,u32,u32,u32);
register u32 abi_r16 __asm__("$16");
register u32 abi_r17 __asm__("$17");
register u32 abi_r18 __asm__("$18");
register u32 abi_r19 __asm__("$19");
register u32 abi_r20 __asm__("$20");
register u32 abi_r21 __asm__("$21");
register u32 abi_r22 __asm__("$22");
register u32 incoming_s7 __asm__("$23");
register u32 abi_fp __asm__("$30");
register u32 abi_ra __asm__("$31");
extern u8 actual_bit_field __asm__("0x1F8003D0");
extern u8 actual_bit_set __asm__("0x1f8003d0");
extern u8 first_selector[] __asm__("0x1F800322");
extern u8 second_selector[] __asm__("0x1f800322");
extern s16 scratch_argument_x __asm__("0x1f800040");
extern s16 scratch_argument_y __asm__("0x1f800070");
#define M2C_FIELD(base,type,off) (*(type)((u32)(base)+(s32)(off)))

void func_80066BD8(u32 arg0) {
    volatile u32 saved_regs[10];
    u32 index = (u8)((u8)arg0 % 24U);
    register u8 *record_base __asm__("$5") = D_800FF748;
    saved_regs[0] = abi_r16;
    saved_regs[8] = abi_fp;
    abi_fp = (u32)&D_8010C1D8;
    saved_regs[9] = abi_ra;
    saved_regs[7] = incoming_s7;
    saved_regs[6] = abi_r22;
    saved_regs[5] = abi_r21;
    saved_regs[4] = abi_r20;
    saved_regs[3] = abi_r19;
    saved_regs[2] = abi_r18;
    saved_regs[1] = abi_r17;
    {
    register u8 *scratch __asm__("$16");
    u32 initial_group;
    u32 initial_group_index;
    register s32 temp_a0_2 __asm__("$4");
    register s32 temp_a0_3 __asm__("$4");
    register s32 temp_a3 __asm__("$7");
    register s16 temp_s4 __asm__("$20");
    register s32 temp_t2 __asm__("$10");
    register s32 temp_v0_7 __asm__("$2");
    register s32 temp_v1_9 __asm__("$3");
    register s32 var_v0_4 __asm__("$2");
    register u32 lookup_index __asm__("$2");
    register u32 lookup_player __asm__("$3");
    register s32 temp_a0_4 __asm__("$4");
    register s32 temp_v0 __asm__("$2");
    register s32 temp_v0_12 __asm__("$2");
    register s32 temp_v0_13 __asm__("$2");
    register s32 temp_v0_14 __asm__("$2");
    register s32 temp_v0_15 __asm__("$2");
    register s32 temp_v0_16 __asm__("$2");
    register s32 temp_v0_17 __asm__("$2");
    register s32 temp_v0_18 __asm__("$2");
    register s32 temp_v0_19 __asm__("$2");
    register s32 temp_v0_20 __asm__("$2");
    register s32 temp_v0_21 __asm__("$2");
    register s32 temp_v0_22 __asm__("$2");
    register s32 temp_v0_23 __asm__("$2");
    register s32 temp_v0_2 __asm__("$2");
    register s32 temp_v0_3 __asm__("$2");
    register s32 temp_v0_4 __asm__("$2");
    register u32 distance_x2 __asm__("$3");
    register u32 distance_y2 __asm__("$13");
    register u32 primary_x2 __asm__("$7");
    register u32 primary_y2 __asm__("$5");
    u32 bit_mask;
    u32 post_side;
    u32 second_side;
    u32 player_result;
    u32 set_byte;
    register u32 third_x2 __asm__("$5");
    register u32 near_x2 __asm__("$4");
    register u32 near_y2 __asm__("$3");
    register u32 third_y2 __asm__("$10");
    register s32 third_distance __asm__("$2");
    register s32 distance_limit __asm__("$3");
    register s32 distance_exceeds __asm__("$3");
    register u32 raw_distance_coord __asm__("$3");
    register u32 mode_raw_x __asm__("$2");
    register u32 mode_raw_y __asm__("$2");
    register s32 temp_v0_5 __asm__("$2");
    register s32 temp_v0_6 __asm__("$2");
    register s32 temp_v1 __asm__("$3");
    register s32 temp_v1_10 __asm__("$3");
    register s32 temp_v1_11 __asm__("$3");
    register u32 next_mode_raw __asm__("$2");
    register s32 temp_v1_14 __asm__("$3");
    register s32 temp_v1_8 __asm__("$3");
    register s32 var_a0 __asm__("$4");
    register s32 var_a0_2 __asm__("$4");
    register s32 var_a1 __asm__("$5");
    register s32 var_a1_2 __asm__("$5");
    register s32 var_a1_3 __asm__("$5");
    register u8 *state_flag __asm__("$30") = (u8 *)abi_fp;
    register s32 var_t1 __asm__("$9");
    register u32 penalty __asm__("$11");
    register s32 var_t1_2 __asm__("$9");
    register s32 var_t1_3 __asm__("$9");
    u32 var_v0;
    register u32 clear_value __asm__("$3");
    s32 var_v0_2;
    register s32 var_v1 __asm__("$3");
    register u32 temp_a2 __asm__("$6");
    register u8 *helper_context __asm__("$3");
    register s32 helper_scale __asm__("$5");
    register u32 helper_raw_y __asm__("$3");
    register u32 temp_a2_2 __asm__("$6");
    register s32 sentinel __asm__("$3");
    register u32 sentinel_raw __asm__("$2");
    register u32 compare_byte __asm__("$2");
    register s32 temp_v0_8 __asm__("$2");
    register u32 threshold_orient __asm__("$3");
    register u16 var_s4 __asm__("$20");
    register s32 selected_x __asm__("$11");
    register s32 signed_scale __asm__("$2");
    register s32 selected_y __asm__("$10");
    register u16 var_s4_2 __asm__("$20");
    register s32 third_y __asm__("$8");
    register u16 var_t2 __asm__("$10");
    register u16 var_t2_2 __asm__("$10");
    u32 temp_v1_2;
    register u32 outer_mode_raw __asm__("$2");
    register u32 first_orient __asm__("$3");
    register u8 *selection_ctx __asm__("$2");
    register u32 side_offset __asm__("$3");
    register u32 second_offset __asm__("$2");
    register u32 var_s2 __asm__("$18");
    register u32 var_s5 __asm__("$21");
    register u32 var_s6 __asm__("$22");
    register u8 *var_s1 __asm__("$17");
    u8 temp_a0;
    register u32 temp_a1 __asm__("$5");
    register u32 temp_a2_3 __asm__("$6");
    register u32 temp_s3 __asm__("$19");
    u8 temp_v0_10;
    u8 temp_v0_11;
    u8 temp_v0_9;
    register s32 temp_v1_12 __asm__("$3");
    register s32 type_lt21 __asm__("$2");
    u8 temp_v1_13;
    u8 temp_v1_3;
    u8 temp_v1_4;
    register s32 temp_v1_5 __asm__("$3");
    register s32 first_type_test __asm__("$2");
    u8 temp_v1_6;
    u8 temp_v1_7;
    register void *temp_a3_2 __asm__("$7");
    register void *temp_t0 __asm__("$8");
    register void *temp_t0_2 __asm__("$8");
    register void *var_a0_3 __asm__("$4");
    register void *var_a2 __asm__("$6");
    register void *var_a2_2 __asm__("$6");

    var_s1 = (u8 *)(index * 1000U + (u32)record_base);
    __asm__ volatile ("" : : "r"(state_flag));
    initial_group_index = M2C_FIELD(var_s1, u8 *, 0x398);
    var_s2 = 1U;
    initial_group = M2C_FIELD((initial_group_index + 0x1F800000U), u8 *, 0x2CF);
    __asm__ volatile ("" : "=r"(var_s1) : "0"(var_s1), "r"(initial_group));
    temp_s3 = M2C_FIELD(var_s1, u8 *, 0x399);
    scratch = (u8 *)0x1F800000;
    if (initial_group != var_s2) {
        goto block_4;
    }
    {
    /* This is the actual sixth argument to func_80067860. */
    u32 callback_style = 0x0A35C400U;
    func_80067860(temp_s3, scratch_argument_x, scratch_argument_y, M2C_FIELD(*(void **)0x1F8002F4, u8 *, 0x3A8), 0x10, callback_style);
    }
    post_side = M2C_FIELD(var_s1, u8 *, 0x399);
    if (first_selector[post_side * 2] == 0xFF) {
        goto block_3;
    }
    player_result = func_8005CE14(M2C_FIELD(var_s1, u8 *, 0x38D));
    second_side = M2C_FIELD(var_s1, u8 *, 0x399);
    if ((player_result & 0xFF) != second_selector[second_side * 2]) {
        var_v0 = var_s2 << (((temp_s3 | 224U) ^ 224U));
        goto block_5;
    }
block_3:
    incoming_s7 = 1U;
    set_byte = actual_bit_set;
    bit_mask = incoming_s7 << ((((u8)temp_s3) | 224U) ^ 224U);
    set_byte |= bit_mask;
    actual_bit_set = (u8)set_byte;
    __asm__ volatile ("" : : "m"(*(u8 *)(scratch + 0x3D0)));
    var_s5 = -1U;
    goto block_6;
block_4:
    incoming_s7 = 0;
    var_v0 = var_s2 << (((temp_s3 | 224U) ^ 224U));
block_5:
    clear_value = actual_bit_field;
    var_v0 = ~var_v0;
    clear_value &= var_v0;
    actual_bit_field = (u8)clear_value;
    __asm__ volatile ("" : : "m"(actual_bit_field));
    var_s5 = -1U;
block_6:
    var_s2 = -1U;
    M2C_FIELD(((u32)scratch + temp_s3), u8 *, 0x3D1) = 0xFF;
    var_s6 = -1U;
    if (*(u8 *)(scratch + 0x2A9) == 0) {
        goto block_69;
    }
    temp_v0 = func_8001E694(M2C_FIELD(*(u8 **)(scratch + 0x2F4), u8 *, 0x3A8), 0x340);
    helper_scale = 0x340;
    helper_context = *(u8 **)(scratch + 0x2F4);
    __asm__ volatile ("" : : "r"(helper_context));
    temp_a2 = *(u16 *)(scratch + 0x036);
    __asm__ ("" : "=r"(temp_a2) : "0"(temp_a2));
    temp_s4 = temp_a2 + temp_v0;
    temp_v0 = func_8001E5A4(M2C_FIELD(helper_context, u8 *, 0x3A8), helper_scale);
    var_t1 = 0;
    penalty = 0x100000U;
    side_offset = temp_s3 * 2U;
    __asm__ ("" : "=r"(side_offset) : "0"(side_offset));
    temp_t0 = (u32)scratch + side_offset;
    helper_raw_y = *(u16 *)(scratch + 0x066);
    __asm__ ("" : "=r"(helper_raw_y) : "0"(helper_raw_y));
    var_a2 = var_s1 + 0x38D;
    temp_t2 = helper_raw_y + temp_v0;
loop_8:
    if (*var_s1 == 0) {
        goto block_67;
    }
    compare_byte = *(u8 *)(scratch + 0x2A9);
    __asm__ ("" : "=r"(var_a2) : "0"(var_a2), "r"(compare_byte));
    temp_a0 = M2C_FIELD(var_a2, u8 *, 0);
    if (temp_a0 != compare_byte) {
        goto block_11;
    }
    var_a1 = 0;
    var_a0 = 0;
    goto block_60;
block_11:
    if (M2C_FIELD(var_a2, u8 *, 0xD) == 1) {
        goto block_16;
    }
    if (temp_a0 == *(u8 *)(scratch + 0x240)) {
        goto block_14;
    }
    if (temp_a0 != *(u8 *)(scratch + 0x241)) {
        goto block_16;
    }
block_14:
    raw_distance_coord = *(u16 *)(scratch + 0x036);
    temp_v0 = M2C_FIELD(var_a2, s16 *, -0x38B);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0));
    temp_v0 -= (s16)raw_distance_coord;
    near_x2 = (u32)((long long)temp_v0 * temp_v0);
    raw_distance_coord = *(u16 *)(scratch + 0x066);
    temp_v0_2 = M2C_FIELD(var_a2, s16 *, -0x387);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0_2));
    temp_v0_2 -= (s16)raw_distance_coord;
    near_y2 = (u32)((long long)temp_v0_2 * temp_v0_2);
    temp_v1 = (s32)(near_x2 + near_y2);
    var_a1 = temp_v1 >> 0x10;
    if (temp_v1 >= 0) {
        goto block_59;
    }
    var_a1 = (s32) (temp_v1 + 0xFFFF) >> 0x10;
    goto block_59;
block_16:
    mode_raw_x = *(u16 *)(scratch + 0x036);
    temp_a3 = M2C_FIELD(var_a2, s16 *, -0x38B);
    __asm__ ("" : "=r"(mode_raw_x) : "0"(mode_raw_x), "r"(temp_a3));
    temp_v0_3 = temp_a3 - (s16)mode_raw_x;
    distance_x2 = (u32)((long long)temp_v0_3 * temp_v0_3);
    mode_raw_y = *(u16 *)(scratch + 0x066);
    __asm__ ("" : "=r"(var_a2) : "0"(var_a2), "r"(mode_raw_y));
    temp_a0_2 = M2C_FIELD(var_a2, s16 *, -0x387);
    __asm__ ("" : "=r"(mode_raw_y) : "0"(mode_raw_y), "r"(temp_a0_2));
    temp_v0_4 = temp_a0_2 - (s16)mode_raw_y;
    distance_y2 = (u32)((long long)temp_v0_4 * temp_v0_4);
    var_a1 = (s32)(distance_x2 + distance_y2);
    if (M2C_FIELD(((u32)scratch + M2C_FIELD(var_a2, u8 *, 0xB)), u8 *, 0x2CF) != 1) {
        goto block_59;
    }
    temp_v0_5 = temp_a3 - temp_s4;
    distance_x2 = (u32)((long long)temp_v0_5 * temp_v0_5);
    temp_v0_6 = temp_a0_2 - (s16)temp_t2;
    distance_y2 = (u32)((long long)temp_v0_6 * temp_v0_6);
    var_a0 = (s32)(distance_x2 + distance_y2);
    selection_ctx = *(u8 **)(scratch + 0x2F4);
    __asm__ volatile ("" : : "r"(var_a0), "r"(selection_ctx) : "memory");
    first_orient = M2C_FIELD(var_a2, volatile u8 *, 0xC);
    __asm__ volatile ("" : : "r"(first_orient) : "memory");
    temp_v0_7 = M2C_FIELD(selection_ctx, s16 *, 2);
    __asm__ ("" : "=r"(first_orient) : "0"(first_orient));
    if (first_orient == 0) {
        var_v1 = temp_v0_7 + 0x100;
        goto block_19;
    }
    var_v1 = -temp_v0_7 + 0x100;
block_19:
    if (M2C_FIELD(var_a2, volatile u8 *, 0xC) == 0) {
        goto block_22;
    }
    var_v0_4 = (var_v1 < -temp_a3);
    __asm__ volatile ("" : "=r"(var_v0_4) : "0"(var_v0_4));
    if (var_v0_4 == 0) {
        goto block_29;
    }
    __asm__ volatile ("" : : "r"(temp_a3));
    goto block_23;
block_22:
    var_v0_4 = (var_v1 < temp_a3);
    __asm__ volatile ("" : "=r"(var_v0_4) : "0"(var_v0_4));
    if (var_v0_4 == 0) {
        goto block_29;
    }
block_23:
    temp_v0_8 = *(volatile u16 *)(scratch + 0x036);
    threshold_orient = M2C_FIELD(var_a2, volatile u8 *, 0xC);
    temp_v0_8 = (s16)temp_v0_8;
    if (threshold_orient == 0) {
        goto block_26;
    }
    temp_v0_8 = -temp_v0_8;
    temp_v0_8 = temp_v0_8 < -0x1109;
    __asm__ ("" : "=r"(temp_v0_8) : "0"(temp_v0_8));
    if (temp_v0_8) {
        temp_v0_8 = 0x640000;
        goto block_28;
    }
    temp_v0_8 = 0xC40000;
    goto block_28;
block_26:
    temp_v0_8 = temp_v0_8 < -0x1109;
    __asm__ ("" : "=r"(temp_v0_8) : "0"(temp_v0_8));
    if (temp_v0_8) {
        temp_v0_8 = 0x640000;
        goto block_28;
    }
    temp_v0_8 = 0xC40000;
block_28:
    var_a1 = (s32)((u32)var_a1 + (u32)temp_v0_8);
    var_a0 = (s32)((u32)var_a0 + penalty);
    goto block_31;
block_29:
    lookup_index = M2C_FIELD(var_a2, u8 *, 0xC);
    lookup_player = M2C_FIELD(var_a2, u8 *, 0);
    lookup_index *= 2;
    __asm__ ("" : "=r"(lookup_index) : "0"(lookup_index));
    if (lookup_player != M2C_FIELD(((u32)scratch + lookup_index), u8 *, 0x31E)) {
        goto block_31;
    }
    var_a1 = (s32) ((u32) var_a1 >> 1);
block_31:
    if (*state_flag != 0) {
        goto block_61;
    }
    outer_mode_raw = *(u8 *)(scratch + 0x30B);
    __asm__ ("" : "=r"(outer_mode_raw) : "0"(outer_mode_raw));
    temp_v1_2 = outer_mode_raw & 0xFFU;
    if (temp_v1_2 >= 6U) {
        goto block_50;
    }
    switch (temp_v1_2) {
    case 0: goto case_outer01;
    case 1: goto case_outer01;
    case 2: goto case_outer2;
    case 3: goto case_outer3;
    case 4: goto block_50;
    case 5: goto block_50;
    default: goto block_50;
    }
case_outer01:

    temp_v0_9 = M2C_FIELD(var_a2, u8 *, 4);
    if ((u32) (temp_v0_9 - 1) >= 0x19U) {
        goto block_60;
    }
    switch (temp_v0_9) {
    case 1: goto case_common;
    case 2: goto case_common;
    case 3: goto case_common;
    case 4: goto case_common;
    case 5: goto case_common;
    case 6: goto block_60;
    case 7: goto block_60;
    case 8: goto block_60;
    case 9: goto block_60;
    case 10: goto block_60;
    case 11: goto block_60;
    case 12: goto block_60;
    case 13: goto block_60;
    case 14: goto block_60;
    case 15: goto block_60;
    case 16: goto block_60;
    case 17: goto case_heavy01;
    case 18: goto case_heavy01;
    case 19: goto block_60;
    case 20: goto block_60;
    case 21: goto case_heavy01;
    case 22: goto case_heavy01;
    case 23: goto case_heavy01;
    case 24: goto case_heavy01;
    case 25: goto case_heavy01;
    default: goto block_60;
    }
case_heavy01:

    var_a1 = (s32)((u32)var_a1 * 2U);
    temp_v1_3 = M2C_FIELD(var_a2, u8 *, 0x54);
    var_a0 = -1;
    if (temp_v1_3 == 0) {
        goto block_60;
    }
    lookup_index = (M2C_FIELD(var_a2, u8 *, 0xC) ^ 1) * 2;
    __asm__ ("" : "=r"(lookup_index) : "0"(lookup_index));
    if (temp_v1_3 == M2C_FIELD(((u32)scratch + lookup_index), u8 *, 0x31E)) {
        goto block_61;
    }
    var_a1 = -1;
    goto block_59;
case_outer2:
    temp_v0_10 = M2C_FIELD(var_a2, u8 *, 4);
    if ((u32) (temp_v0_10 - 1) >= 0x19U) {
        goto block_60;
    }
    switch (temp_v0_10) {
    case 1: goto case_common;
    case 2: goto case_common;
    case 3: goto case_common;
    case 4: goto case_common;
    case 5: goto case_common;
    case 6: goto block_60;
    case 7: goto block_60;
    case 8: goto block_60;
    case 9: goto block_60;
    case 10: goto block_60;
    case 11: goto block_60;
    case 12: goto block_60;
    case 13: goto block_60;
    case 14: goto block_60;
    case 15: goto block_60;
    case 16: goto block_60;
    case 17: goto case_heavy2;
    case 18: goto case_heavy2;
    case 19: goto case_heavy2;
    case 20: goto case_heavy2;
    case 21: goto case_heavy2;
    case 22: goto case_heavy2;
    case 23: goto case_heavy2;
    case 24: goto case_heavy2;
    case 25: goto case_heavy2;
    default: goto block_60;
    }
case_heavy2:

    var_a0 = -1;
    if (incoming_s7 != 0) {
        goto block_60;
    }
    var_a1 = (s32)((u32)var_a1 + (u32)0x240000);
    goto block_60;
case_outer3:
    temp_v0_11 = M2C_FIELD(var_a2, u8 *, 4);
    if ((u32) (temp_v0_11 - 1) >= 0x19U) {
        goto block_60;
    }
    switch (temp_v0_11) {
    case 1: goto case_common;
    case 2: goto case_common;
    case 3: goto case_common;
    case 4: goto case_common;
    case 5: goto case_common;
    case 6: goto case_common;
    case 7: goto case_common;
    case 8: goto case_common;
    case 9: goto block_60;
    case 10: goto block_60;
    case 11: goto block_60;
    case 12: goto block_60;
    case 13: goto block_60;
    case 14: goto block_60;
    case 15: goto block_60;
    case 16: goto block_60;
    case 17: goto case_heavy3;
    case 18: goto case_heavy3;
    case 19: goto case_heavy3;
    case 20: goto case_heavy3;
    case 21: goto case_heavy3;
    case 22: goto case_heavy3;
    case 23: goto case_heavy3;
    case 24: goto case_heavy3;
    case 25: goto case_heavy3;
    default: goto block_60;
    }
case_common:

    var_a0 = -1;
    goto block_60;
case_heavy3:

    if (incoming_s7 != 0) {
        goto block_61;
    }
    temp_v1_4 = M2C_FIELD(var_a2, u8 *, 0x54);
    var_a0 = (s32)((u32)var_a0 + penalty);
    if (temp_v1_4 == 0) {
        goto block_61;
    }
    lookup_index = (M2C_FIELD(var_a2, u8 *, 0xC) ^ 1) * 2;
    __asm__ ("" : "=r"(lookup_index) : "0"(lookup_index));
    if (temp_v1_4 == M2C_FIELD(((u32)scratch + lookup_index), u8 *, 0x31E)) {
        goto block_61;
    }
    var_a0 = (s32)((u32)var_a0 + penalty);
    goto block_61;

block_50:
    temp_v1_5 = M2C_FIELD(var_a2, u8 *, 4);
    __asm__ ("" : "=r"(temp_v1_5) : "0"(temp_v1_5));
    first_type_test = temp_v1_5 < 0x1A;
    __asm__ ("" : "=r"(first_type_test) : "0"(first_type_test));
    if (!first_type_test) {
        goto block_60;
    }
    first_type_test = temp_v1_5 < 0x11;
    __asm__ ("" : "=r"(first_type_test) : "0"(first_type_test));
    if (first_type_test) {
        goto block_60;
    }
    if (incoming_s7 != 0) {
        goto block_61;
    }
    var_v0_4 = M2C_FIELD(*(u8 **)(scratch + 0x2F4), s16 *, 2);
    if (var_v0_4 >= 0) {
        goto block_55;
    }
    var_v0_4 = -var_v0_4;
block_55:
    if (var_v0_4 >= 0x1FE2) {
        goto block_60;
    }
    temp_v1_6 = M2C_FIELD(var_a2, u8 *, 0x54);
    if (temp_v1_6 == 0) {
        goto block_61;
    }
    lookup_index = (M2C_FIELD(var_a2, u8 *, 0xC) ^ 1) * 2;
    __asm__ ("" : "=r"(lookup_index) : "0"(lookup_index));
    if (temp_v1_6 == M2C_FIELD(((u32)scratch + lookup_index), u8 *, 0x31E)) {
        goto block_60;
    }
    var_a0 = (s32)((u32)var_a0 + (u32)0x90000);
    goto block_60;
block_59:
    var_a0 = var_a1;

block_60:
block_61:
    if ((u32)var_a1 >= var_s6) {
        goto block_65;
    }
    var_s6 = (u32) var_a1;
    if (var_s5 >= var_s2) {
        goto block_64;
    }
    var_s2 = var_s5;
    M2C_FIELD(temp_t0, u8 *, 0x31F) = (u8) M2C_FIELD(temp_t0, u8 *, 0x31E);
block_64:
    var_s5 = (u32) var_a0;
    M2C_FIELD(temp_t0, u8 *, 0x31E) = (u8) M2C_FIELD(var_a2, u8 *, 0);
    goto block_67;
block_65:
    if ((u32) var_a0 >= var_s2) {
        goto block_67;
    }
    var_s2 = (u32) var_a0;
    M2C_FIELD(temp_t0, u8 *, 0x31F) = (u8) M2C_FIELD(var_a2, u8 *, 0);
block_67:
    var_t1 += 1;
    var_a2 += 0x3E8;
    var_s1 += 0x3E8;
    if (var_t1 < 0xA) {
        goto loop_8;
    }
    goto restore_s7;
block_69:
    if (*(u32 *)(scratch + 0x2B0) != 1) {
        goto block_102;
    }
    var_t1_2 = 0;
    if (M2C_FIELD(*(u8 **)(scratch + 0x2F4), s16 *, 0x3CC) < 2) {
        goto block_72;
    }
    var_s4 = *(u16 *)(scratch + 0x0FE);
    var_t2 = *(u16 *)(scratch + 0x100);
    goto block_73;
block_72:
    var_s4 = *(u16 *)(scratch + 0x036);
    var_t2 = *(u16 *)(scratch + 0x066);
block_73:
    __asm__ ("" : "=r"(var_s4) : "0"(var_s4));
    /* Portable reference for each signed halfword: (value ^ 0x8000) - 0x8000. */
    signed_scale = (s32)((u32)var_s4 << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    selected_x = signed_scale >> 16;
    signed_scale = (s32)((u32)var_t2 << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    selected_y = signed_scale >> 16;
    __asm__ ("" : "=r"(selected_x), "=r"(selected_y) : "0"(selected_x), "1"(selected_y));

    second_offset = temp_s3 * 2U;
    __asm__ ("" : "=r"(second_offset) : "0"(second_offset));
    temp_t0_2 = (void *)((u32)scratch + second_offset);
    var_a2_2 = var_s1 + 0x38D;
loop_74:
    if (*var_s1 == 0) {
        goto block_100;
    }
    if (M2C_FIELD(var_a2_2, u8 *, 0xD) == 1) {
        goto block_81;
    }
    compare_byte = *(u8 *)(scratch + 0x240);
    __asm__ ("" : "=r"(var_a2_2) : "0"(var_a2_2), "r"(compare_byte));
    temp_v1_7 = M2C_FIELD(var_a2_2, u8 *, 0);
    if (temp_v1_7 == compare_byte) {
        goto block_78;
    }
    if (temp_v1_7 != *(u8 *)(scratch + 0x241)) {
        goto block_81;
    }
block_78:
    temp_v0_12 = M2C_FIELD(var_a2_2, s16 *, -0x38B) - selected_x;
    distance_x2 = (u32)((long long)temp_v0_12 * temp_v0_12);
    temp_v0_13 = M2C_FIELD(var_a2_2, s16 *, -0x387) - selected_y;
    distance_y2 = (u32)((long long)temp_v0_13 * temp_v0_13);
    temp_v1_8 = (s32)(distance_x2 + distance_y2);
    var_a1_2 = temp_v1_8 >> 0x10;
    if (temp_v1_8 >= 0) {
        goto block_80;
    }
    var_a1_2 = (s32) (temp_v1_8 + 0xFFFF) >> 0x10;
block_80:
    var_a0_2 = var_a1_2;
    goto block_93;
block_81:
    temp_a1 = M2C_FIELD(var_a2_2, u8 *, 0);
    if (temp_a1 == *(u8 *)(scratch + 0x2AA)) {
        goto block_85;
    }
    if (M2C_FIELD(*(u8 **)(scratch + 0x2F4), s16 *, 4) < -0x1FF) {
        goto block_85;
    }
    raw_distance_coord = *(u16 *)(scratch + 0x036);
    temp_v0_14 = M2C_FIELD(var_a2_2, s16 *, -0x38B);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0_14));
    temp_v0_14 -= (s16)raw_distance_coord;
    near_x2 = (u32)((long long)temp_v0_14 * temp_v0_14);
    raw_distance_coord = *(u16 *)(scratch + 0x066);
    temp_v0_15 = M2C_FIELD(var_a2_2, s16 *, -0x387);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0_15));
    temp_v0_15 -= (s16)raw_distance_coord;
    distance_y2 = (u32)((long long)temp_v0_15 * temp_v0_15);
    distance_limit = 0x23FFF;
    __asm__ ("" : "=r"(distance_limit) : "0"(distance_limit));
    third_distance = (s32)(near_x2 + distance_y2);
    distance_exceeds = distance_limit < third_distance;
    __asm__ ("" : "=r"(distance_exceeds) : "0"(distance_exceeds));
    if (distance_exceeds) {
        goto block_85;
    }
    M2C_FIELD(((u32)scratch + temp_s3), u8 *, 0x3D1) = temp_a1;
block_85:
    temp_v1_9 = M2C_FIELD(var_a2_2, s16 *, -0x38B);
    temp_v0_16 = temp_v1_9 - selected_x;
    primary_x2 = (u32)((long long)temp_v0_16 * temp_v0_16);
    temp_a0_3 = M2C_FIELD(var_a2_2, s16 *, -0x387);
    temp_v0_17 = temp_a0_3 - selected_y;
    primary_y2 = (u32)((long long)temp_v0_17 * temp_v0_17);
    signed_scale = (s32)((u32)*(u16 *)(scratch + 0x040) << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    __asm__ volatile ("" : "=r"(primary_x2), "=r"(primary_y2) : "0"(primary_x2), "1"(primary_y2));
    temp_v1_10 = temp_v1_9 - (signed_scale >> 16);
    distance_x2 = (u32)((long long)temp_v1_10 * temp_v1_10);
    signed_scale = (s32)((u32)*(u16 *)(scratch + 0x070) << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    temp_a0_4 = temp_a0_3 - (signed_scale >> 16);
    distance_y2 = (u32)((long long)temp_a0_4 * temp_a0_4);
    next_mode_raw = *(u8 *)(scratch + 0x30B);
    __asm__ ("" : "=r"(next_mode_raw) : "0"(next_mode_raw));
    var_a0_2 = (s32)(distance_x2 + distance_y2);
    temp_v1_11 = next_mode_raw & 0xFF;
    __asm__ ("" : "=r"(primary_x2) : "0"(primary_x2), "r"(temp_v1_11));
    var_a1_2 = (s32)(primary_x2 + primary_y2);
    if (temp_v1_11 >= 2) {
        goto block_93;
    }
    if (temp_v1_11 < 0) {
        goto block_94;
    }
    temp_v1_12 = M2C_FIELD(var_a2_2, u8 *, 4);
    __asm__ ("" : "=r"(temp_v1_12) : "0"(temp_v1_12));
    if ((s32) temp_v1_12 < 0x11) {
        goto block_94;
    }
    if ((s32) temp_v1_12 < 0x13) {
        goto block_92;
    }
    if ((s32) temp_v1_12 >= 0x1A) {
        goto block_93;
    }
    type_lt21 = temp_v1_12 < 0x15;
    __asm__ ("" : "=r"(type_lt21) : "0"(type_lt21));
    if (type_lt21) {
        goto block_94;
    }
block_92:
    var_a1_2 = (s32)((u32)var_a1_2 + (u32)0x240000);
block_93:
block_94:
    if (var_s6 < (u32)var_a1_2) {
        goto block_98;
    }
    var_s6 = (u32) var_a1_2;
    if (var_s5 >= var_s2) {
        goto block_97;
    }
    var_s2 = var_s5;
    M2C_FIELD(temp_t0_2, u8 *, 0x31F) = (u8) M2C_FIELD(temp_t0_2, u8 *, 0x31E);
block_97:
    var_s5 = (u32) var_a0_2;
    M2C_FIELD(temp_t0_2, u8 *, 0x31E) = (u8) M2C_FIELD(var_a2_2, u8 *, 0);
    goto block_100;
block_98:
    if (var_s2 < (u32) var_a0_2) {
        goto block_100;
    }
    var_s2 = (u32) var_a0_2;
    M2C_FIELD(temp_t0_2, u8 *, 0x31F) = (u8) M2C_FIELD(var_a2_2, u8 *, 0);
block_100:
    var_t1_2 += 1;
    var_a2_2 += 0x3E8;
    var_s1 += 0x3E8;
    if (var_t1_2 < 0xA) {
        goto loop_74;
    }
    goto restore_s7;
block_102:
    temp_a2_2 = *(u16 *)(scratch + 0x2B4);
    __asm__ volatile ("" : "=r"(temp_a2_2) : "0"(temp_a2_2));
    sentinel = 0x7FFF;
    __asm__ ("" : "=r"(sentinel) : "0"(sentinel), "r"(temp_a2_2));
    signed_scale = (s32)((u32)temp_a2_2 << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    signed_scale >>= 16;
    if (signed_scale == sentinel) {
        goto block_104;
    }
    var_s4_2 = temp_a2_2;
    var_t2_2 = *(u16 *)(scratch + 0x2B6);
    var_t1_3 = 0;
    goto block_105;
block_104:
    var_s4_2 = *(u16 *)(scratch + 0x036);
    var_t2_2 = *(u16 *)(scratch + 0x066);
    __asm__ volatile ("" : : "r"(var_s4_2), "r"(var_t2_2));
    var_t1_3 = 0;
block_105:
    __asm__ ("" : "=r"(var_s4_2) : "0"(var_s4_2));
    /* Signed-halfword reference: (value ^ 0x8000) - 0x8000. */
    signed_scale = (s32)((u32)var_s4_2 << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    selected_x = signed_scale >> 16;
    signed_scale = (s32)((u32)var_t2_2 << 16);
    __asm__ ("" : "=r"(signed_scale) : "0"(signed_scale));
    third_y = signed_scale >> 16;
    __asm__ ("" : "=r"(selected_x), "=r"(third_y) : "0"(selected_x), "1"(third_y));

    second_offset = temp_s3 * 2U;
    __asm__ ("" : "=r"(second_offset) : "0"(second_offset));
    temp_a3_2 = (void *)((u32)scratch + second_offset);
    var_a0_3 = var_s1 + 0x38D;
loop_106:
    if (*var_s1 == 0) {
        goto block_123;
    }
    temp_a2_3 = M2C_FIELD(var_a0_3, u8 *, 0);
    if (temp_a2_3 == *(u8 *)(scratch + 0x2AA)) {
        goto block_111;
    }
    if (M2C_FIELD(*(u8 **)(scratch + 0x2F4), s16 *, 4) < -0x1FF) {
        goto block_111;
    }
    raw_distance_coord = *(u16 *)(scratch + 0x036);
    temp_v0_18 = M2C_FIELD(var_a0_3, s16 *, -0x38B);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0_18));
    temp_v0_18 -= (s16)raw_distance_coord;
    third_x2 = (u32)((long long)temp_v0_18 * temp_v0_18);
    raw_distance_coord = *(u16 *)(scratch + 0x066);
    temp_v0_19 = M2C_FIELD(var_a0_3, s16 *, -0x387);
    __asm__ ("" : "=r"(raw_distance_coord) : "0"(raw_distance_coord), "r"(temp_v0_19));
    temp_v0_19 -= (s16)raw_distance_coord;
    third_y2 = (u32)((long long)temp_v0_19 * temp_v0_19);
    distance_limit = 0x23FFF;
    __asm__ ("" : "=r"(distance_limit) : "0"(distance_limit));
    third_distance = (s32)(third_x2 + third_y2);
    distance_exceeds = distance_limit < third_distance;
    __asm__ ("" : "=r"(distance_exceeds) : "0"(distance_exceeds));
    if (distance_exceeds) {
        goto block_111;
    }
    M2C_FIELD(((u32)scratch + temp_s3), u8 *, 0x3D1) = temp_a2_3;
block_111:
    sentinel_raw = *(u16 *)(scratch + 0x2B4);
    sentinel = 0x7FFF;
    __asm__ ("" : "=r"(sentinel_raw) : "0"(sentinel_raw), "r"(sentinel));
    if ((s16)sentinel_raw != sentinel) {
        goto block_123;
    }
    if (M2C_FIELD(var_a0_3, u8 *, 0xD) == 1) {
        goto block_117;
    }
    compare_byte = *(u8 *)(scratch + 0x240);
    __asm__ ("" : "=r"(var_a0_3) : "0"(var_a0_3), "r"(compare_byte));
    temp_v1_13 = M2C_FIELD(var_a0_3, u8 *, 0);
    if (temp_v1_13 == compare_byte) {
        goto block_115;
    }
    if (temp_v1_13 != *(u8 *)(scratch + 0x241)) {
        goto block_117;
    }
block_115:
    temp_v0_20 = M2C_FIELD(var_a0_3, s16 *, -0x38B) - selected_x;
    distance_x2 = (u32)((long long)temp_v0_20 * temp_v0_20);
    temp_v0_21 = M2C_FIELD(var_a0_3, s16 *, -0x387) - third_y;
    third_y2 = (u32)((long long)temp_v0_21 * temp_v0_21);
    temp_v1_14 = (s32)(distance_x2 + third_y2);
    var_a1_3 = temp_v1_14 >> 0x10;
    if (temp_v1_14 >= 0) {
        goto block_119;
    }
    var_a1_3 = (s32) (temp_v1_14 + 0xFFFF) >> 0x10;
    goto block_119;
block_117:
    temp_v0_22 = M2C_FIELD(var_a0_3, s16 *, -0x38B) - selected_x;
    third_x2 = (u32)((long long)temp_v0_22 * temp_v0_22);
    temp_v0_23 = M2C_FIELD(var_a0_3, s16 *, -0x387) - third_y;
    third_y2 = (u32)((long long)temp_v0_23 * temp_v0_23);
    var_a1_3 = (s32)(third_x2 + third_y2);
    if (M2C_FIELD(var_a0_3, u8 *, 0) == M2C_FIELD(temp_a3_2, u8 *, 0x31E)) {
        goto block_119;
    }
    var_a1_3 = (s32)((u32)var_a1_3 + (u32)0x100000);
block_119:
    if (var_s6 < (u32) var_a1_3) {
        goto block_121;
    }
    var_s2 = var_s6;
    M2C_FIELD(temp_a3_2, u8 *, 0x31F) = (u8) M2C_FIELD(temp_a3_2, u8 *, 0x31E);
    var_s6 = (u32) var_a1_3;
    M2C_FIELD(temp_a3_2, u8 *, 0x31E) = (u8) M2C_FIELD(var_a0_3, u8 *, 0);
    goto block_123;
block_121:
    if (var_s2 < (u32) var_a1_3) {
        goto block_123;
    }
    var_s2 = (u32) var_a1_3;
    M2C_FIELD(temp_a3_2, u8 *, 0x31F) = (u8) M2C_FIELD(var_a0_3, u8 *, 0);
block_123:
    var_t1_3 += 1;
    var_a0_3 += 0x3E8;
    var_s1 += 0x3E8;
    if (var_t1_3 < 0xA) {
        goto loop_106;
    }
restore_s7:
    }
    abi_ra = saved_regs[9];
    abi_fp = saved_regs[8];
    incoming_s7 = saved_regs[7];
    abi_r22 = saved_regs[6];
    abi_r21 = saved_regs[5];
    abi_r20 = saved_regs[4];
    abi_r19 = saved_regs[3];
    abi_r18 = saved_regs[2];
    abi_r17 = saved_regs[1];
    abi_r16 = saved_regs[0];
    return;
}
