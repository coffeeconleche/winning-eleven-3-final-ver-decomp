/*
 * The machine-code ABI takes the actor in a0 and also reads the incoming s6
 * on modes 1 and 4. The reference form exposes that second input explicitly.
 * BIND and the empty asms preserve register snapshots, narrowing and memory
 * read boundaries for GCC 2.7.2; each tied output is its initialized input.
 * WE3_8002CF5C_REFERENCE removes those aids and models a zero divisor trap.
 */
#include "common.h"
#ifdef WE3_8002CF5C_REFERENCE
#define BIND(reg)
extern void abort(void);
#else
#define BIND(reg) __asm__(reg)
#endif
#define FIELD(p,t,o) (*(t *)((u32)(p)+(o)))
extern s32 func_8001E6B8(u32);
extern s32 func_8004968C(u8 *,s32,s32);
extern s32 func_800533F4(u8 *,u32,u32,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_800B1128(u32);
extern u8 D_800FF748;
#ifndef WE3_8002CF5C_REFERENCE
register u32 n_s0 BIND("$16");
register u32 n_s1 BIND("$17");
register u32 n_s2 BIND("$18");
register u32 n_s3 BIND("$19");
register u32 n_s4 BIND("$20");
register u32 n_s5 BIND("$21");
register u32 n_s6 BIND("$22");
register u32 n_s7 BIND("$23");
register u32 n_fp BIND("$30");
register u32 n_ra BIND("$31");
void func_8002CF5C(u8 *arg0) {
    u32 save0,save1,save2,save3,save4,save5,save6,save7,savefp,savera;
    register u8 *actor BIND("$16");
    register u8 *scratch BIND("$30");
#else
void func_8002CF5C(u8 *arg0, u32 incoming_s6) {
    u8 *actor;
    u8 *scratch;
#endif
    register s32 temp_a0 BIND("$4");
    s16 temp_a0_8;
    s16 temp_a1_4;
    s16 temp_a2_3;
    s16 temp_v1;
    s16 temp_v1_10;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_9;
    register s32 var_a1 BIND("$5");
    register s32 var_a1_2 BIND("$5");
    s16 var_a1_3;
    register s32 var_s1 BIND("$17");
    register u32 var_s5 BIND("$21");
    s32 var_v0;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_16;
    s32 var_v0_17;
    s32 var_v0_18;
    u32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_7;
    s32 temp_a3;
    register u32 temp_v0 BIND("$22");
    register u32 side_first BIND("$2");
    register u32 narrow_word BIND("$2");
    u32 narrow2;
    u32 scratch_mode;
    register s32 divisor BIND("$6");
    u32 mode_expected;
    u32 late_difference;
    u32 select_byte;
    u32 measured_distance;
    s32 late_test;
    register u32 clip_velocity BIND("$4");
    s32 clip_coordinate;
    s32 late_x;
    s32 late_z;
    register u32 loop_velocity BIND("$2");
    u32 loop_product;
    s32 loop_coordinate;
    s32 negative_limit;
    u32 record_z;
    u32 random_delta;
    s32 xa;
    s32 xb;
    u32 x_squared;
    u32 y_squared;
    u32 sum_x;
    u32 sum_y;
    register s32 input_y BIND("$2");
    s32 record_y;
    u8 *selector;
    u8 *records = &D_800FF748;
    u32 angle_result;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u32 temp_v1_7;
    register s32 var_s1_2 BIND("$17");
    register u32 var_s4 BIND("$20");
    register s32 var_v0_10 BIND("$2");
    s32 var_v0_13;
    s32 var_v0_2;
    u32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    register s32 var_v0_7 BIND("$2");
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    register u32 temp_a1 BIND("$5");
    u32 temp_a1_3;
    register u32 temp_ret BIND("$5");
    register u32 temp_s2 BIND("$18");
    u32 temp_v0_7;
    u32 temp_v1_11;
    u32 temp_v1_12;
    u32 temp_v1_13;
    u32 temp_v1_6;
    u32 temp_v1_8;
    register u32 var_s1_3 BIND("$17");
    register u32 var_s7 BIND("$23");
    register u32 var_s7_2 BIND("$23");
    u8 temp_a0_2;
    u8 temp_a0_6;
    u8 temp_a1_2;
    u8 temp_a2;
    u8 temp_a2_2;
    register u32 temp_t0 BIND("$8");
    register u8 *temp_s2_2 BIND("$18");
    register u8 *temp_s3 BIND("$19");

#ifndef WE3_8002CF5C_REFERENCE
    save0=n_s0;
#endif
    actor=arg0;
#ifndef WE3_8002CF5C_REFERENCE
    savera=n_ra; savefp=n_fp; save7=n_s7; save6=n_s6; save5=n_s5;
    save4=n_s4; save3=n_s3; save2=n_s2; save1=n_s1;
    temp_v0=n_s6;
#else
    temp_v0=incoming_s6;
#endif
    scratch=(u8 *)0x1F800000;
    if (FIELD(actor, s16, 0x3C2) != 0) {
        FIELD(actor, s16, 0x3C6) = 0;
        temp_s3 = (u8 *)((u32)records + (u32)((s16)(FIELD(actor, s16, 0x3C2) % 24) * 1000));
        temp_v1 = FIELD(actor, s16, 0x3C4);
        {
            if (temp_v1 == 1) goto mode14;
            if (temp_v1 < 2) {
                if (temp_v1 == 0) goto mode0;
                goto restore_abi;
            }
            if (temp_v1 == 4) goto mode14;
            FIELD(actor, s16, 0x3C6) = 0;
            goto restore_abi;
mode0:
            temp_v0 = func_8005B36C(FIELD(actor, s16, 0x2), FIELD(actor, s16, 0x6), (s16) (FIELD(temp_s3, s16, 0x2) + ((u32)FIELD(temp_s3, s32, 0x8) * 4U)), (s16) (FIELD(temp_s3, s16, 0x6) + ((u32)FIELD(temp_s3, s32, 0x10) * 4U)));
            xa = FIELD(actor, s16, 0x2);
            xb = FIELD(temp_s3, s16, 0x2);
            xa = xa - xb;
            x_squared = (u32)xa * (u32)xa;
            xa = FIELD(actor, s16, 0x6);
            xb = FIELD(temp_s3, s16, 0x6);
            xa = xa - xb;
            y_squared = (u32)xa * (u32)xa;
            temp_s2 = x_squared + y_squared;
            if (!(func_800533F4(actor, temp_v0 & 0xFF, 0x10, temp_s2) & 0xFF)) {
                var_s1 = 0x200;
                var_s7 = 0;
loop_9:
                side_first = FIELD(actor, u8, 0x399);
                temp_v1_4 = FIELD(temp_s3, s16, 0x2);
#ifndef WE3_8002CF5C_REFERENCE
                __asm__ ("" : "=r"(temp_v1_4) : "0"(temp_v1_4), "r"(side_first));
#endif
                var_a1 = temp_v1_4 - var_s1;
                if (side_first == 0) {
                    var_a1 = temp_v1_4 + var_s1;
                }
                narrow_word = (u32)var_a1 << 16;
                var_a1 = (s32)narrow_word >> 16;
                var_v0 = var_a1;
                if (var_a1 < 0) {
                    var_v0 = -var_v0;
                }
                if (var_v0 < 0x2B21) {
                    temp_ret = func_800B1128(func_8004968C(actor, var_a1, (s16) FIELD(temp_s3, s16, 0x6)));
                    if ((u32) ((var_s1 / 48) + 8) < (u32) (temp_ret / 66)) {
                        FIELD(actor, s16, 0x3C6) = var_s1;
                        var_s1 += 0x200;
                        var_s7 = temp_ret;
                        if (var_s1 < 0x401) {
                            goto loop_9;
                        }
                    }
                }
                temp_a0 = FIELD(actor, s16, 0x3C6);
                side_first = FIELD(actor, u8, 0x399);
                temp_v1_5 = FIELD(temp_s3, s16, 0x2);
#ifndef WE3_8002CF5C_REFERENCE
                __asm__ ("" : "=r"(temp_v1_5) : "0"(temp_v1_5), "r"(side_first));
#endif
                var_a1_2 = temp_v1_5 - temp_a0;
                if (side_first == 0) {
                    var_a1_2 = temp_v1_5 + temp_a0;
                }
                /* Preserve the full coordinate while snapshotting its low half. */
                narrow2 = (u32)var_a1_2 << 16;
#ifndef WE3_8002CF5C_REFERENCE
                __asm__ ("" : "=r"(narrow2) : "0"(narrow2), "r"(var_a1_2));
#endif
                temp_v0_2 = FIELD(actor, s16, 0x2) - ((s32)narrow2 >> 16);
                sum_x = (u32)temp_v0_2 * (u32)temp_v0_2;
                input_y = FIELD(actor, s16, 0x6);
                temp_v0_3 = input_y - FIELD(temp_s3, s16, 0x6);
                sum_y = (u32)temp_v0_3 * (u32)temp_v0_3;
                temp_a1 = func_800B1128(sum_x + sum_y);
                temp_a0_2 = FIELD(actor, u8, 0x3AA);
                temp_v1_6 = (temp_v0 - temp_a0_2) & 0xFF;
                if (temp_v1_6 >= 0x81U) {
                    var_v0_2 = (s32)((temp_a0_2 - temp_v0) & 0xFF) < 0x50;
                } else {
                    var_v0_2 = (s32) temp_v1_6 < 0x50;
                }
                if ((var_v0_2 != 0) && (FIELD(actor, u8, 0x3B0) != 0)) {
                    temp_a0_3 = FIELD(actor, u8, 0x399) << 7;
                    temp_v1_7 = temp_v0 - temp_a0_3;
                    if ((u32) (temp_v1_7 & 0xFF) >= 0x81U) {
                        var_v0_3 = (temp_a0_3 - temp_v0) + 4;
                    } else {
                        var_v0_3 = temp_v1_7 + 4;
                    }
                    temp_v0_4 = var_v0_3 & 0xFF;
                    var_v1 = temp_v0_4 >> 3;
                    if (temp_v0_4 < 0) {
                        var_v1 = (s32) (temp_v0_4 + 7) >> 3;
                    }
                    /* The default shares the 4..6 path of the 17-entry table. */
                    switch (var_v1) {               /* switch 2 */
                    case 0: goto clear_3c6;
                    case 12:                        /* switch 2 */
                    case 13:                        /* switch 2 */
                        temp_a1_2 = FIELD(actor, u8, 0x3AA);
                        temp_a0_4 = FIELD(actor, u8, 0x399) << 7;
                        temp_v1_8 = (temp_a0_4 - temp_a1_2) & 0xFF;
                        if (temp_v1_8 >= 0x81U) {
                            var_v0_4 = (s32)((temp_a1_2 - temp_a0_4) & 0xFF) < 0x31;
                        } else {
                            var_v0_4 = (s32) temp_v1_8 < 0x31;
                        }
                        if (var_v0_4 == 0) {
                        case 14:                    /* switch 2 */
                        case 15:                    /* switch 2 */
                        case 16:                    /* switch 2 */
                            temp_v1_9 = FIELD(actor, s16, 0x2);
                            if (FIELD(actor, u8, 0x399) != 0) {
                                var_v0_5 = -temp_v1_9 < 0x1990;
                            } else {
                                var_v0_5 = temp_v1_9 < 0x1990;
                            }
                            if ((var_v0_5 == 0) && (temp_s2 > 0x3FFFFFU)) {
                                temp_v1_10 = FIELD(actor, s16, 0x3C6);
                                if (temp_v1_10 >= 0x801) {
                                    FIELD(actor, s16, 0x3C6) = (s16) ((s32) (temp_v1_10 - 0x800) >> 1);
                                    goto restore_abi;
                                }
                            } else {
                                goto block_61;
                            }
                        }
                        break;
                    case 7:                         /* switch 2 */
                    case 8:                         /* switch 2 */
                    case 9:                         /* switch 2 */
                        temp_a2 = FIELD(actor, u8, 0x3AA);
                        temp_a0_5 = FIELD(actor, u8, 0x399) << 7;
                        temp_v1_11 = (temp_a0_5 - temp_a2) & 0xFF;
                        if (temp_v1_11 >= 0x81U) {
                            var_v0_6 = (s32)((temp_a2 - temp_a0_5) & 0xFF) < 0x31;
                        } else {
                            var_v0_6 = (s32) temp_v1_11 < 0x31;
                        }
                        if (var_v0_6 == 0) {
                            temp_a0_6 = FIELD(actor, u8, 0x3AA);
                            temp_v1_12 = (temp_v0 - temp_a0_6) & 0xFF;
                            if (temp_v1_12 >= 0x81U) {
                                if ((s32)((temp_a0_6 - temp_v0) & 0xFF) >= 0x31) {
#ifndef WE3_8002CF5C_REFERENCE
                                    __asm__ volatile ("" : : : "memory");
#endif
                                    goto block_51;
                                }
                                var_v0_7 = temp_a1 < 0x600U;
                                goto block_49;
                            }
                            if ((s32) temp_v1_12 < 0x31) {
                                var_v0_7 = temp_a1 < 0x600U;
block_49:
                                if (var_v0_7 != 0) {
                                    goto block_61;
                                }
                            } else {
                            case 10:                /* switch 2 */
                            case 11:                /* switch 2 */
block_51:
                                temp_a2_2 = FIELD(actor, u8, 0x3AA);
                                temp_a0_7 = FIELD(actor, u8, 0x399) << 7;
                                temp_v1_13 = (temp_a0_7 - temp_a2_2) & 0xFF;
                                if (temp_v1_13 >= 0x81U) {
                                    var_v0_8 = (s32)((temp_a2_2 - temp_a0_7) & 0xFF) < 0x31;
                                } else {
                                    var_v0_8 = (s32) temp_v1_13 < 0x31;
                                }
                                if (var_v0_8 == 0) {
                                    temp_v1_14 = (s16) FIELD(temp_s3, s16, 0x2);
                                    if (FIELD(actor, u8, 0x399) != 0) {
                                        var_v0_9 = -temp_v1_14 < 0x1FE2;
                                    } else {
                                        var_v0_9 = temp_v1_14 < 0x1FE2;
                                    }
                                    if ((var_v0_9 != 0) || (var_s7 < 0x400U) || (temp_s2 <= 0x23FFFFU)) {
                                        goto block_61;
                                    }
                                    goto special_clip;
block_61:
                                    if (FIELD(actor, s16, 0x3C6) >= 0x101) {
                                        FIELD(actor, s16, 0x3C6) = 0x100;
                                    }
                                    goto restore_abi;
special_clip:
                                    if (FIELD(actor, s16, 0x3C6) >= 0x401) {
                                        FIELD(actor, s16, 0x3C6) = 0x400;
                                    }
                                    temp_a1_3 = temp_a1 >> 1;
                                    if (temp_a1_3 < (u32) FIELD(actor, s16, 0x3C6)) {
                                        FIELD(actor, s16, 0x3C6) = (s16) temp_a1_3;
                                        goto restore_abi;
                                    }
                                }
                            }
                        }
                        break;
                    case 1:                         /* switch 2 */
                    case 2:                         /* switch 2 */
                    case 3:                         /* switch 2 */
                        if (FIELD(temp_s3, u8, 0x3D2) != 0) {
                            if (temp_s2 < 0xC01U) {
                                var_v0_10 = temp_a1 < 0x400U;
                                goto block_71;
                            }
                            FIELD(actor, s16, 0x3C6) = 0;
                            goto block_70;
                        } else {
                        case 4:
                        case 5:
                        case 6:
                        default:                    /* switch 2 */
block_70:
                            var_v0_10 = temp_a1 < 0x400U;
                        }
block_71:
                        if ((var_v0_10 != 0) && (FIELD(actor, s16, 0x3C6) >= 0x201)) {
                            FIELD(actor, s16, 0x3C6) = 0x200;
                            goto restore_abi;
                        }
                        break;
                    }
                } else {
                    goto clear_3c6;
                }
            }
            goto restore_abi;
mode14:
            angle_result = func_8005B36C(FIELD(actor, s16, 0x2), FIELD(actor, s16, 0x6), (s16) FIELD(temp_s3, s16, 0x2), (s16) FIELD(temp_s3, s16, 0x6));
            if (((angle_result - ((FIELD(actor, u8, 0x399) ^ 1) << 7)) & 0xFF) >= 0x81U) {
                angle_result = func_8005B36C(FIELD(actor, s16, 0x2), FIELD(actor, s16, 0x6), (s16) FIELD(temp_s3, s16, 0x2), (s16) FIELD(temp_s3, s16, 0x6));
                var_s1_2 = (s32)(((FIELD(actor, u8, 0x399) ^ 1) << 7) - angle_result);
            } else {
                angle_result = func_8005B36C(FIELD(actor, s16, 0x2), FIELD(actor, s16, 0x6), (s16) FIELD(temp_s3, s16, 0x2), (s16) FIELD(temp_s3, s16, 0x6));
                var_s1_2 = (s32)(angle_result - ((FIELD(actor, u8, 0x399) ^ 1) << 7));
            }
            input_y = FIELD(actor, s16, 0x2);
            record_y = FIELD(temp_s3, s16, 0x2);
            temp_v0_5 = input_y - record_y;
            sum_x = (u32)temp_v0_5 * (u32)temp_v0_5;
            input_y = FIELD(actor, s16, 0x6);
            record_y = FIELD(temp_s3, s16, 0x6);
            temp_v0_6 = input_y - record_y;
            sum_y = (u32)temp_v0_6 * (u32)temp_v0_6;
            temp_s2 = func_800B1128(sum_x + sum_y);
            if (FIELD(actor, s16, 0x3C4) != 4) {
                goto calculate_base;
            }
            var_s7_2 = 0x600;
            goto block_84;
far_clip:
            clip_velocity = FIELD(temp_s3, u32, 0x8);
                        clip_coordinate = FIELD(temp_s3, s16, 0x2);
                        var_v1_2 = (s32)((u32)clip_coordinate + clip_velocity * 3U);
            if (var_v1_2 < 0) {
                var_v1_2 = (s32)(0U - (u32)var_v1_2);
            }
#ifndef WE3_8002CF5C_REFERENCE
            __asm__ ("" : "=r"(var_v1_2) : "0"(var_v1_2));
#endif
            var_v0_13 = 0x2B20;
            goto block_99;
calculate_base:
            temp_v0_7 = temp_s2 >> 2;
            var_s7_2 = temp_v0_7 + ((var_s1_2 & 0xFF) * 8) + 0x100;
            var_s1_3 = var_s7_2;
            if (var_s7_2 < 0x601U) {
                var_s7_2 = 0x600;
block_84:
                var_s1_3 = var_s7_2;
            }
            var_s4 = 0;
            FIELD(actor, s16, 0x3C6) = (s16) var_s7_2;
            FIELD(actor, s16, 0x3C8) = 0;
            if ((s32) var_s7_2 < 0x1801) {
                var_s5 = var_s7_2 + 0x200;
loop_87:
                loop_velocity = FIELD(temp_s3, u32, 0x8);
                loop_product = loop_velocity * 3U;
                loop_coordinate = FIELD(temp_s3, s16, 0x2);
                temp_v0_8 = (s32)((u32)loop_coordinate + loop_product);
                if (FIELD(actor, u8, 0x399) != 0) {
                    var_a1_3 = temp_v0_8 - var_s1_3;
                } else {
                    var_a1_3 = (u32)temp_v0_8 - (0U - var_s1_3);
                }
                var_v0_11 = (s16) FIELD(temp_s3, s16, 0x6);
                if (var_v0_11 < 0) {
                    var_v0_11 = -var_v0_11;
                }
                if (var_v0_11 < 0xBB6) {
                    var_v0_12 = var_a1_3;
                    if (var_v0_12 < 0) {
                        var_v0_12 = -var_v0_12;
                    }
                    if (var_v0_12 >= 0x24E3) {
                        clip_velocity = FIELD(temp_s3, u32, 0x8);
                        clip_coordinate = FIELD(temp_s3, s16, 0x2);
                        var_v1_2 = (s32)((u32)clip_coordinate + clip_velocity * 3U);
                        if (var_v1_2 < 0) {
                            var_v1_2 = (s32)(0U - (u32)var_v1_2);
                        }
#ifndef WE3_8002CF5C_REFERENCE
            __asm__ ("" : "=r"(var_v1_2) : "0"(var_v1_2));
#endif
                        var_v0_13 = 0x24E2;
block_99:
                        FIELD(actor, s16, 0x3C6) = (s16)((u32)var_v0_13 - (u32)var_v1_2);
                        goto loop_done;
                    }
                    goto block_103;
                }
                var_v0_14 = var_a1_3;
                if (var_v0_14 < 0) {
                    var_v0_14 = -var_v0_14;
                }
                if (var_v0_14 < 0x2B21) {
block_103:
                    scratch_mode = *(u8 *)(scratch + 0x2E1);
                    mode_expected = 5;
#ifndef WE3_8002CF5C_REFERENCE
                    __asm__ ("" : "=r"(scratch_mode), "=r"(mode_expected) : "0"(scratch_mode), "1"(mode_expected));
#endif
                    if ((scratch_mode & 0xFF) != mode_expected) {
                        measured_distance = func_800B1128(func_8004968C(actor, var_a1_3, (s16) FIELD(temp_s3, s16, 0x6)));

                        divisor = FIELD(temp_s3, u8, 0x3B4);
#ifdef WE3_8002CF5C_REFERENCE
                        if (divisor == 0) abort();
#endif
                        temp_a3 = (s32)((measured_distance >> 6) - (u32)(((s32)var_s1_3 / divisor) + var_s4));
                        temp_t0 = FIELD(actor, u8, 0x399);
                        selector = scratch + ((temp_t0 ^ 1) * 2);
                        select_byte = selector[0x322];
                        temp_s2_2 = (u8 *)((u32)records + (((select_byte % 24) & 0xFF) * 1000));
                        if (temp_a3 >= 0) {
                            FIELD(actor, s16, 0x3C6) = (s16) var_s1_3;
                            goto block_143;
                        }
                        if (((s32)var_s4 < 2) && (temp_a1_4 = (s16) FIELD(temp_s3, s16, 0x2), temp_v0_9 = FIELD(actor, s16, 0x2) - temp_a1_4, temp_a2_3 = FIELD(actor, s16, 0x6), temp_a0_8 = (s16) FIELD(temp_s3, s16, 0x6), temp_v0_10 = temp_a2_3 - temp_a0_8, (((s32)(((u32)temp_v0_9 * (u32)temp_v0_9) + ((u32)temp_v0_10 * (u32)temp_v0_10)) > 0x190000) != 0))) {
                            var_v0_15 = temp_a0_8;
                            if (temp_a0_8 < 0) {
#ifndef WE3_8002CF5C_REFERENCE
                                __asm__ ("" : "=r"(var_v0_15) : "0"(var_v0_15));
#endif
                                var_v0_15 = -var_v0_15;
                            }
                            if (var_v0_15 < 0x1B00) {
                                if (temp_a2_3 < temp_a0_8) {
                                    if (temp_a0_8 >= 0x12F5) {
                                        if (temp_t0 != 0) {
                                            if (-temp_a1_4 >= 0x23E3) {
                                                goto block_118;
                                            }
                                            goto block_119;
                                        }
                                        if (temp_a1_4 >= 0x23E3) {
block_118:
                                            FIELD(actor, s16, 0x3C8) = 0x180;
                                        } else {
block_119:
                                            FIELD(actor, s16, 0x3C6) = var_s5;
                                            FIELD(actor, s16, 0x3C8) = (s16)((u32)func_8001E6B8(0x100) - (u32)(FIELD(temp_s3, s16, 0x6) - 0x1B00));
                                        }
                                    }
                                } else if (temp_a0_8 < -0x12F4) {
                                    if (temp_t0 != 0) {
                                        if (-temp_a1_4 >= 0x23E3) {
                                            goto block_126;
                                        }
                                        goto block_127;
                                    }
                                    if (temp_a1_4 >= 0x23E3) {
block_126:
                                        FIELD(actor, s16, 0x3C8) = -0x180;
                                    } else {
block_127:
                                        FIELD(actor, s16, 0x3C6) = var_s5;
                                        random_delta = (u32)func_8001E6B8(0x100);
                                        record_z = FIELD(temp_s3, u16, 0x6);
                                        negative_limit = -0x1B00;
                                        FIELD(actor, s16, 0x3C8) = (s16)((u32)negative_limit - record_z - random_delta);
                                    }
                                }
                            } else {
                                goto block_128;
                            }
                        } else {
block_128:
                            if ((var_s4 == 0) && (FIELD(actor, s16, 0x3C4) == 1) && (temp_a3 < -2)) {
                                late_x = FIELD(temp_s2_2, s16, 0x2);
                                    late_z = FIELD(temp_s2_2, s16, 0x6);
                                    side_first = FIELD(actor, u8, 0x399);
                                    temp_v1_15 = FIELD(temp_s3, s16, 0x2);
                                if (side_first != 0) {
                                        var_v0_16 = temp_v1_15 - 0x800;
                                    } else {
                                        var_v0_16 = temp_v1_15 + 0x800;
                                    }
                                narrow_word = (u32)var_v0_16 << 16;
                                if ((u32) (((u32)func_8005B36C(late_x, late_z, (s32)narrow_word >> 16, (s16) FIELD(temp_s3, s16, 0x6)) - temp_v0) & 0xFF) >= 0x81U) {
                                    late_x = FIELD(temp_s2_2, s16, 0x2);
                                    late_z = FIELD(temp_s2_2, s16, 0x6);
                                    side_first = FIELD(actor, u8, 0x399);
                                    temp_v1_16 = FIELD(temp_s3, s16, 0x2);
                                    if (side_first != 0) {
                                        var_v0_17 = temp_v1_16 - 0x800;
                                    } else {
                                        var_v0_17 = temp_v1_16 + 0x800;
                                    }
                                    narrow_word = (u32)var_v0_17 << 16;
                                    late_difference = (temp_v0 - func_8005B36C(late_x, late_z, (s32)narrow_word >> 16, (s16) FIELD(temp_s3, s16, 0x6))) & 0xFF;
                                    late_test = (s32)late_difference < 0x41;
                                    if (late_test) {
#ifndef WE3_8002CF5C_REFERENCE
                                        __asm__ volatile ("" : : "m"(FIELD(actor, s16, 0x3C6)));
#endif
                                        FIELD(actor, s16, 0x3C6) = var_s5;
                                        goto block_142;
                                    }
                                } else {
                                    late_x = FIELD(temp_s2_2, s16, 0x2);
                                    late_z = FIELD(temp_s2_2, s16, 0x6);
                                    side_first = FIELD(actor, u8, 0x399);
                                    temp_v1_17 = FIELD(temp_s3, s16, 0x2);
                                    if (side_first != 0) {
                                        var_v0_18 = temp_v1_17 - 0x800;
                                    } else {
                                        var_v0_18 = temp_v1_17 + 0x800;
                                    }
                                    narrow_word = (u32)var_v0_18 << 16;
                                    late_difference = ((u32)func_8005B36C(late_x, late_z, (s32)narrow_word >> 16, (s16) FIELD(temp_s3, s16, 0x6)) - temp_v0) & 0xFF;
                                    late_test = (s32)late_difference < 0x41;
                                    if (late_test) {
                                        FIELD(actor, s16, 0x3C6) = var_s5;
block_142:
                                        var_s4 = ~0U;
block_143:
                                        var_s5 += 0x200;
                                        var_s1_3 += 0x200;
                                        var_s4 += 1;
                                        if ((s32) var_s1_3 < 0x1801) {
                                            goto loop_87;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    goto far_clip;
                }
            }
loop_done:
            temp_v1_18 = FIELD(actor, s16, 0x3C6);
            if (((u32) temp_v1_18 < var_s7_2) || (temp_v1_18 < 0)) {
                FIELD(actor, s16, 0x3C6) = (s16) var_s7_2;
                goto restore_abi;
            }
            goto restore_abi;
        }
    }
    goto restore_abi;
clear_3c6:
    FIELD(actor, s16, 0x3C6) = 0;
restore_abi:
#ifndef WE3_8002CF5C_REFERENCE
    __asm__ ("" : : "m"(save0), "m"(save1), "m"(save2), "m"(save3), "m"(save4), "m"(save5), "m"(save6), "m"(save7), "m"(savefp), "m"(savera));
    n_ra=savera; n_fp=savefp; n_s7=save7; n_s6=save6; n_s5=save5;
    n_s4=save4; n_s3=save3; n_s2=save2; n_s1=save1; n_s0=save0;
#endif

}
