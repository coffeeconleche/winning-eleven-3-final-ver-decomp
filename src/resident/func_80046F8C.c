#include "common.h"

/* The reference form takes the incoming saved register as an explicit input.
 * The retail entry can use that register before assigning it.  Empty tied
 * operands below preserve real captured values and measured access order;
 * they have no instruction or memory effect. */
#ifdef WE3_80046F8C_REFERENCE
#define REGISTER_BINDING(reg)
extern void abort(void);
#else
#define REGISTER_BINDING(reg) __asm__(reg)
#endif

extern u8 pad332 __asm__("0x1F800332");
extern u8 pad28c __asm__("0x1F80028C");
#define RECORD_OFFSET() __extension__ ({ u32 left = M2C_FIELD(actor, u8 *, 0x392); u32 right = M2C_FIELD(actor, u8 *, 0x398); left * 0xC + right * 0x108; })
#define M2C_FIELD(base,type,off) (*(type)((u32)(base)+(u32)(off)))
extern s32 func_8001E6B8(u32);
extern u32 func_80049398(u8 *,u32,u32);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern s32 func_80054F1C(u8 *);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_8005BA30(u8 *,u32,u32);
extern u8 D_800C6B74[],D_800C6D8C[];
extern u16 D_8010C32A;
extern u32 D_8010C330;
#ifndef WE3_80046F8C_REFERENCE
register s32 native_s0 __asm__("$16");
register s32 native_s1 __asm__("$17");
register s32 native_s2 __asm__("$18");
register s32 native_s3 __asm__("$19");
register s32 native_ra __asm__("$31");
void func_80046F8C(u8 *arg0) {
    s32 saved_s0, saved_s1, saved_s2, saved_s3, saved_ra;
#else
void func_80046F8C(u8 *arg0, s32 incoming_s1) {
#endif
    register u8 *actor REGISTER_BINDING("$16");
    register u8 *scratch REGISTER_BINDING("$19");
    s32 temp_a0_3;
    register s32 temp_a0_4 REGISTER_BINDING("$4");
    s32 temp_lo;
    register u8 *move_actor REGISTER_BINDING("$4");
    register u32 move_kind REGISTER_BINDING("$5");
    register u32 move_mode REGISTER_BINDING("$6");
    register s32 move_byte REGISTER_BINDING("$3");
    register s32 move_plus REGISTER_BINDING("$2");
    register u32 table_class REGISTER_BINDING("$2");
    register u32 state_flag REGISTER_BINDING("$3");
    u32 heading_result;
    register u8 *anim_actor REGISTER_BINDING("$4");
    register u32 anim_kind REGISTER_BINDING("$5");
    register u32 is_small REGISTER_BINDING("$2");
    register s32 turn_distance REGISTER_BINDING("$2");
    register u32 turn_below REGISTER_BINDING("$2");
    register u32 dir_current REGISTER_BINDING("$2");
    register u32 dir_flag REGISTER_BINDING("$2");
    register s32 marker_ff REGISTER_BINDING("$3");
    s32 temp_v0_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_a2_3;
    register u32 var_s1 REGISTER_BINDING("$17");
    register s32 var_v0_2 REGISTER_BINDING("$2");
    u16 temp_v1_9;
    u32 temp_a1;
    u32 temp_v0_4;
    u32 temp_v0_5;
    u32 temp_v0_7;
    u32 temp_v1;
    u32 temp_v1_2;
    register u32 var_a0_2 REGISTER_BINDING("$4");
    u8 temp_a0;
    register u8 temp_a0_2 REGISTER_BINDING("$4");
    u32 temp_a0_5;
    register u32 speed_first REGISTER_BINDING("$4");
    u32 speed_delta;
    u32 second_heading;
    register u32 temp_a1_2 REGISTER_BINDING("$5");
    register u32 temp_a1_3 REGISTER_BINDING("$5");
    u8 temp_a1_4;
    u8 temp_a1_5;
    register u32 temp_s2 REGISTER_BINDING("$18");
    u8 temp_v0;
    register u32 temp_v0_2 REGISTER_BINDING("$2");
    u32 temp_v0_3;
    u8 temp_v1_10;
    u32 temp_v1_3;
    register u32 temp_v1_4 REGISTER_BINDING("$3");
    u8 temp_v1_5;
    u8 temp_v1_6;
    register u32 var_a0 REGISTER_BINDING("$4");
    u8 var_a2;
    u8 var_a2_2;
    register u32 var_s1_2 REGISTER_BINDING("$17");
    u8 var_v0;

    /* Explicitly save the ABI registers modified by the native entry. */
    temp_v0 = pad332;
#ifndef WE3_80046F8C_REFERENCE
    saved_s0 = native_s0;
#endif
    actor = arg0;
#ifndef WE3_80046F8C_REFERENCE
    saved_s3 = native_s3;
#endif
    scratch = (u8 *)0x1F800000;
#ifndef WE3_80046F8C_REFERENCE
    saved_ra = native_ra;
    saved_s2 = native_s2;
    saved_s1 = native_s1;
    var_s1 = (u32)native_s1;
#else
    var_s1 = (u32)incoming_s1;
#endif

    if (temp_v0 == 0) {
        pad332 = (u8) (temp_v0 + 1);
    }
    M2C_FIELD(actor, u8 *, 0x3AB) = (u8) D_800C6B74[pad28c];
    if ((M2C_FIELD(actor, u8 *, 0x39A) != 0) && (func_80054F1C(actor) != 0)) {
        var_s1 = func_80049398(actor, M2C_FIELD(actor, u8 *, 0x3AB), 0x90000);
        temp_a0 = M2C_FIELD(actor, u8 *, 0x3AB);
        temp_v1 = (temp_a0 - var_s1) & 0xFF;
        if (temp_v1 >= 0x81U) {
            if ((s32)((var_s1 - temp_a0) & 0xFF) < 0x40) {
                goto block_18;
            }
            goto block_8;
        }
        if ((s32) temp_v1 >= 0x40) {
block_8:
            temp_a0_2 = M2C_FIELD(actor, u8 *, 0x3AA);
            temp_v1_2 = (temp_a0_2 - var_s1) & 0xFF;
            if (temp_v1_2 >= 0x81U) {
                turn_distance = (s32)((var_s1 - temp_a0_2) & 0xFF);
                var_a0 = var_s1 & 0xFF;
                if (turn_distance < 0x31) {
                    goto block_12;
                }
                goto block_13;
            }
            var_a0 = var_s1 & 0xFF;
            if ((s32) temp_v1_2 < 0x31) {
block_12:
                var_a0 = var_s1 & 0xFF;
                if (M2C_FIELD(actor, u8 *, 0x396) == 0) {
                    goto block_13;
                }
                goto block_42;
            }
block_13:
            temp_v1_3 = (func_8005B7CC(var_a0, M2C_FIELD(actor, u8 *, 0x3AB), 0x40) + 0x10) & ~0x1F;
            temp_a0_3 = M2C_FIELD(actor, u8 *, 0x399) << 7;
            temp_a1 = (temp_v1_3 - temp_a0_3) & 0xFF;
            M2C_FIELD(actor, u8 *, 0x3AB) = temp_v1_3;
            if (temp_a1 >= 0x81U) {
                if ((s32)((temp_a0_3 - temp_v1_3) & 0xFF) < 0x60) {

                } else {
                    goto block_17;
                }
            } else if ((s32) temp_a1 >= 0x60) {
block_17:
                M2C_FIELD(actor, u32 *, 0x3A0) = 0U;
            }
            goto block_18;
        }
        goto block_18;
    }
block_18:
    if (M2C_FIELD(actor, u8 *, 0x396) != 2) {
        /* Keep both byte snapshots before the rounded byte is stored. */
        temp_v0_2 = M2C_FIELD(actor, u8 *, 0x3AA);
        temp_v1_4 = M2C_FIELD(actor, u8 *, 0x3AB);
        temp_v0_2 = (temp_v0_2 + 0x10) & 0x1E0;
        M2C_FIELD(actor, u8 *, 0x3AA) = temp_v0_2;
        temp_a1_2 = M2C_FIELD(actor, u8 *, 0x3AA);
        M2C_FIELD(actor, u8 *, 0x3A4) = temp_v0_2;
        temp_a0_4 = temp_a1_2 - temp_v1_4;
        if ((u32) (temp_a0_4 & 0xFF) >= 0x81U) {
            var_s1 = temp_v1_4 - temp_a1_2;
        } else {
            var_s1 = temp_a0_4;
        }
        if ((u32) (var_s1 & 0xFF) < 0x10U) {
            if (M2C_FIELD(actor, u8 *, 0x39A) == 0) {
                temp_v1_5 = M2C_FIELD(actor, u8 *, 0x3AB);
                M2C_FIELD(actor, u8 *, 0x396) = 1U;
                M2C_FIELD(actor, s8 *, 0x397) = 0;
                M2C_FIELD(actor, u8 *, 0x3A4) = temp_v1_5;
                M2C_FIELD(actor, u8 *, 0x3AA) = temp_v1_5;
                goto abi_restore;
            }
            if (M2C_FIELD(actor, u8 *, 0x396) != 0) {
                M2C_FIELD(actor, u8 *, 0x396) = 0U;
                goto block_43;
            }
        } else {
            goto block_26;
        }
    } else {
block_26:
        temp_a1_3 = M2C_FIELD(actor, u8 *, 0x3AB);
        M2C_FIELD(actor, u8 *, 0x396) = 2U;
#ifndef WE3_80046F8C_REFERENCE
        __asm__ volatile ("" : : "m"(M2C_FIELD(actor, u8 *, 0x396)));
#endif
        /* Capture the direction and the two independent turn tests. */
        dir_current = M2C_FIELD(actor, u8 *, 0x3AA);
        marker_ff = 0xFF;
        M2C_FIELD(actor, s16 *, 0x3CA) = 0;
        dir_flag = (u32) ((temp_a1_3 - dir_current) & 0xFF) < 0x81U;
#ifndef WE3_80046F8C_REFERENCE
        __asm__ ("" : "=r"(dir_flag) : "0"(dir_flag));
#endif
        temp_s2 = dir_flag;
        turn_below = (u32) (var_s1 & 0xFF) < 0x21U;
#ifndef WE3_80046F8C_REFERENCE
        __asm__ ("" : "=r"(marker_ff) : "0"(marker_ff), "r"(turn_below));
#endif
        M2C_FIELD(actor, s16 *, 0x3C6) = marker_ff;
        if (!turn_below) {
            var_a0_2 = var_s1 & 0xFF;
            if (M2C_FIELD(actor, u32 *, 0x3A0) == 0) {
                heading_result = func_80049398(actor, temp_a1_3, 0x10000);
                temp_a1_4 = M2C_FIELD(actor, u8 *, 0x3AB);
                if ((u32) ((heading_result - temp_a1_4) & 0xFF) >= 0x81U) {
                    heading_result = func_80049398(actor, temp_a1_4, 0x10000);
                    if ((s32)((M2C_FIELD(actor, u8 *, 0x3AB) - heading_result) & 0xFF) >= 0x50) {
                        goto block_42;
                    }
                    goto block_32;
                }
                heading_result = func_80049398(actor, temp_a1_4, 0x10000);
                if ((s32)((heading_result - M2C_FIELD(actor, u8 *, 0x3AB)) & 0xFF) < 0x50) {
block_32:
                    if ((temp_s2 & 0xFF) == (((u32) (*(u32 *)((u32)&D_8010C330 + RECORD_OFFSET())) >> 4) & 1)) {
                        func_8005BA30(actor, 8, 0U);
                        M2C_FIELD(actor, s8 *, 0x397) = 0x70;
                        M2C_FIELD(actor, u8 *, 0x3AC) = temp_s2;
                    } else {
                        func_8005BA30(actor, 6, 0U);
                        M2C_FIELD(actor, u8 *, 0x3AC) = (u8) (temp_s2 ^ 1);
                        M2C_FIELD(actor, s8 *, 0x397) = 0x60;
                    }
                    M2C_FIELD(actor, u32 *, 0x3A0) = 0U;
                    M2C_FIELD(actor, s16 *, 0x3C8) = (s16) ((((var_s1 & 0xFF) / 9) & 0xFF) + 1);
                    goto abi_restore;
                }
                goto block_42;
            }
            goto block_37;
        }
        var_a0_2 = var_s1 & 0xFF;
block_37:
        if (var_a0_2 >= 0x71U) {
            heading_result = func_80049398(actor, M2C_FIELD(actor, u8 *, 0x3AB), 0x10000);
            temp_a1_5 = M2C_FIELD(actor, u8 *, 0x3AB);
            if ((u32) ((heading_result - temp_a1_5) & 0xFF) >= 0x81U) {
                heading_result = func_80049398(actor, temp_a1_5, 0x10000);
                if ((s32)((M2C_FIELD(actor, u8 *, 0x3AB) - heading_result) & 0xFF) >= 0x50) {
                    goto block_42;
                }
                goto block_44;
            }
            heading_result = func_80049398(actor, temp_a1_5, 0x10000);
            if ((s32)((heading_result - M2C_FIELD(actor, u8 *, 0x3AB)) & 0xFF) >= 0x50) {
block_42:
                M2C_FIELD(actor, u8 *, 0x396) = 0U;
block_43:
                M2C_FIELD(actor, s8 *, 0x397) = 0;
                goto abi_restore;
            }
block_44:
            M2C_FIELD(actor, u8 *, 0x3AA) = (u8) ((M2C_FIELD(actor, u8 *, 0x3AA) + 0x10) & 0x1E0);
            if ((u32) M2C_FIELD(actor, u32 *, 0x3A0) >= (u32) (M2C_FIELD(actor, u8 *, 0x3B4) - 4)) {
                if (*(u8 *)(scratch + 0x332) >= 2U) {
                    func_8005BA30(actor, 7, 0U);
                    func_8004B0F0(actor, M2C_FIELD(actor, u8 *, 0x3AA), 8, 0);
                    *(u8 *)(scratch + 0x2A9) = M2C_FIELD(actor, u8 *, 0x38D);
                    M2C_FIELD(actor, s8 *, 0x3D1) = 0;
                    *(u16 *)(scratch + 0x31C) = (s16) ((M2C_FIELD(actor, u8 *, 0x399) ^ 1) - 4);
                    M2C_FIELD(actor, u8 *, 0x396) = 3U;
                    M2C_FIELD(actor, s8 *, 0x397) = 5;
                    goto abi_restore;
                }
                goto block_48;
            }
block_48:
            func_8005BA30(actor, 0xC, 0U);
            temp_v1_6 = M2C_FIELD(actor, u8 *, 0x3AA);
            temp_v0_3 = ((u32) (*(u32 *)((u32)&D_8010C330 + RECORD_OFFSET())) >> 4) & 1;
            M2C_FIELD(actor, u8 *, 0x3AC) = temp_v0_3;
            if (temp_v0_3 == 0) {
                var_v0 = temp_v1_6 + 1;
            } else {
                var_v0 = temp_v1_6 - 1;
            }
            M2C_FIELD(actor, u8 *, 0x3AA) = var_v0;
            M2C_FIELD(actor, s8 *, 0x397) = 0x50;
            goto abi_restore;
        }
        if (var_a0_2 >= 0x41U) {
            M2C_FIELD(actor, u8 *, 0x3AC) = temp_s2;
            func_8005BA30(actor, 0xA, 0U);
            temp_v1_7 = (*(u16 *)((u32)&D_8010C32A + RECORD_OFFSET())) & 0xF;
            if (temp_v1_7 != 8) {
                if (temp_v1_7 != 9) {
                    goto level_zero;
                }
                M2C_FIELD(actor, s16 *, 0x3CC) = 0xA;
                goto level_done;
            }
            M2C_FIELD(actor, s16 *, 0x3CC) = 0xB;
            goto level_done;
level_zero:
            M2C_FIELD(actor, s16 *, 0x3CC) = 0;
level_done:
            temp_v0_4 = M2C_FIELD(actor, u32 *, 0x3A0) + 5;
            M2C_FIELD(actor, u32 *, 0x3A0) = temp_v0_4;
            if (temp_v0_4 >= 0x23U) {
                M2C_FIELD(actor, u32 *, 0x3A0) = 0x22U;
            }
            M2C_FIELD(actor, s8 *, 0x397) = 0x30;
            goto abi_restore;
        }
        is_small = var_a0_2 < 0x40U;
        if (!is_small) {
            temp_v1_8 = (*(u16 *)((u32)&D_8010C32A + RECORD_OFFSET())) & 0xF;
            if (temp_v1_8 == 8) goto anim_eight;
            anim_actor = actor;
            if (temp_v1_8 != 9) goto anim_other;
            anim_kind = 0xA;
            var_a2 = 1;
            goto anim_common;
anim_eight:
            anim_actor = actor;
            anim_kind = 0xA;
            var_a2 = 0;
anim_common:
            func_8005BA30(anim_actor, anim_kind, var_a2);
            M2C_FIELD(actor, s16 *, 0x3CC) = 0xB;
            goto anim_done;
anim_other:
            func_8005BA30(anim_actor, 0xA, 0);
            M2C_FIELD(actor, s16 *, 0x3CC) = 0;
anim_done:
            temp_v0_5 = M2C_FIELD(actor, u32 *, 0x3A0) + 5;
            M2C_FIELD(actor, u32 *, 0x3A0) = temp_v0_5;
            if (temp_v0_5 >= 0x23U) {
                M2C_FIELD(actor, u32 *, 0x3A0) = 0x22U;
            }
            M2C_FIELD(actor, s8 *, 0x397) = 0x10;
        } else {
            temp_v1_9 = M2C_FIELD(actor, u16 *, 0x38E);
            if ((temp_v1_9 == 0x26) || (temp_v1_9 == 0x1B) || (temp_v1_9 == 0x34)) {
                move_actor = actor;
                if (M2C_FIELD(actor, u8 *, 0x3AC) != temp_s2) goto move_opposite;
                move_mode = M2C_FIELD(actor, u8 *, 0x390);
                move_kind = 9;
                goto move_call;
move_opposite:
                move_byte = M2C_FIELD(actor, u8 *, 0x390);
                move_plus = move_byte + 8;
                move_mode = move_plus;
                if (move_plus < 0) move_mode = move_byte + 23;
                move_actor = actor;
                move_kind = 9;
                /* Retain the wrapped byte mode before the shared call. */
                move_mode = move_plus - (move_mode & 0x1F0);
                move_mode &= 0xFF;
                goto move_call;
            }
            move_actor = actor;
            if (temp_v1_9 == 9) goto move_done;
            move_kind = 9;
            move_mode = 0;
move_call:
            func_8005BA30(move_actor, move_kind, move_mode);
move_done:
            /* Capture the halfword and flag before the indexed byte lookup. */
            table_class = *(u16 *)((u32)&D_8010C32A + RECORD_OFFSET());
#ifndef WE3_80046F8C_REFERENCE
            __asm__ volatile ("" : "=r"(table_class) : "0"(table_class) : "memory");
#endif
            state_flag = M2C_FIELD(actor, u8 *, 0x39B);
#ifndef WE3_80046F8C_REFERENCE
            __asm__ ("" : "=r"(table_class) : "0"(table_class), "r"(state_flag));
#endif
            var_s1_2 = D_800C6D8C[table_class & 0xF];
#ifndef WE3_80046F8C_REFERENCE
            __asm__ ("" : "=r"(var_s1_2) : "0"(var_s1_2));
#endif
            var_v0_2 = var_s1_2 & 0xFF;
            if (state_flag != 0) {
                var_s1_2 += func_8001E6B8(6);
                var_v0_2 = var_s1_2 & 0xFF;
            }
#ifdef WE3_80046F8C_REFERENCE
            /* The retail signed divide traps when the byte divisor is zero. */
            if (var_v0_2 == 0) abort();
#endif
            temp_lo = 0x20 / var_v0_2;
            M2C_FIELD(actor, s16 *, 0x3C8) = (s16) temp_lo;
            M2C_FIELD(actor, u8 *, 0x3AA) = func_8005B7CC(M2C_FIELD(actor, u8 *, 0x3AB), M2C_FIELD(actor, u8 *, 0x3AA), temp_lo);
            /* Preserve both speed-byte reads around the heading store. */
            second_heading = func_8005B7CC(M2C_FIELD(actor, u8 *, 0x3AB), M2C_FIELD(actor, u8 *, 0x3A4), (M2C_FIELD(actor, s16 *, 0x3C8) * 2) & 0xFE);
            speed_first = M2C_FIELD(actor, u8 *, 0x3B3);
            speed_delta = (speed_first / 6) & 0xFF;
            M2C_FIELD(actor, u8 *, 0x3A4) = second_heading;
            temp_v0_7 = M2C_FIELD(actor, u32 *, 0x3A0) + speed_delta;
            temp_a0_5 = M2C_FIELD(actor, u8 *, 0x3B3);
            M2C_FIELD(actor, u32 *, 0x3A0) = temp_v0_7;
            if (temp_a0_5 < temp_v0_7) {
                M2C_FIELD(actor, u32 *, 0x3A0) = (u32) temp_a0_5;
            }
            M2C_FIELD(actor, u8 *, 0x3B0) = var_s1_2;
            M2C_FIELD(actor, s8 *, 0x397) = 0;
        }
        M2C_FIELD(actor, u8 *, 0x3AC) = temp_s2;
    }
abi_restore:
#ifndef WE3_80046F8C_REFERENCE
    __asm__ ("" : : "m"(saved_s0), "m"(saved_s1), "m"(saved_s2), "m"(saved_s3), "m"(saved_ra));
    native_ra = saved_ra;
    native_s3 = saved_s3;
    native_s2 = saved_s2;
    native_s1 = saved_s1;
    native_s0 = saved_s0;
#endif

}
