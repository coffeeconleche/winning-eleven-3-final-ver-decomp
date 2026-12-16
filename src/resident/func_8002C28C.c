#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
extern s32 func_8001E6B8(s32);
extern s32 func_8002CA7C(void *, u32);
extern void func_8002CF5C(void *);
extern s32 func_8002ECB0(void *, u32, s32);
extern void func_80049DF0(void *, u32, u32, u32);
extern s32 func_8005385C(void *, u32);
extern s32 func_8005B36C(s32, s32, s32, s32);
extern s32 func_8005B7CC(u32, u32, u32);
extern void func_8005BA30(void *, u32, u32);
extern s32 func_8005C7A0(u32);
extern u32 func_800B1128(u32);
extern u8 D_800C6B74[];
extern u8 D_800FF748[];
extern u8 D_8010C32E[];
extern u8 D_8010C330[];

/* The native ABI also consumes the caller's saved s2 on one fallback.
 * Its incoming machine-register value is captured without instructions.
 * The reference path takes that value explicitly and needs a PS1 memory adapter. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define WE3_NATIVE_ENTRY_S2 1
#define MATCHING_DISPATCH_VALUE 1
#define MATCHING_TARGET_SIDE_SEQUENCE 1
#define MATCHING_ANIMATION_ANGLE 1
#define MATCHING_SQUARE_PRODUCT 1
#define MATCHING_REMAINDER_REGISTER 1
#define MATCHING_RANDOM_COORDINATE_REGS 1
#define MATCHING_FIRST_ANIMATION_ARGS 1
#define MATCHING_PROJECTED_X_REGISTERS 1
#define MATCHING_RECORD_BANK 1
#else
#define WE3_NATIVE_ENTRY_S2 0
#endif
#if WE3_NATIVE_ENTRY_S2
void func_8002C28C(void *arg0) {
#else
void func_8002C28C(void *arg0, u32 context_s2) {
#endif
#if WE3_NATIVE_ENTRY_S2
    register u8 *scratch __asm__("$22") = (u8 *) 0x1F800000;
#else
    u8 *scratch = (u8 *) 0x1F800000;
#endif
#ifdef MATCHING_RECORD_BANK
    register u8 *record_bank __asm__("$16") = D_800FF748;
#else
    u8 *record_bank = D_800FF748;
#endif
#ifdef MATCHING_TARGET_SIDE_SEQUENCE
    register u32 target_side __asm__("$2");
#else
    u32 target_side;
#endif
    s32 temp_a0;
    u32 target_halfword;
    s32 target_index;
#ifdef MATCHING_SQUARE_PRODUCT
    register u32 square_z __asm__("$3");
#else
    u32 square_z;
#endif
#ifdef MATCHING_REMAINDER_REGISTER
    register s32 target_remainder __asm__("$3");
#else
    s32 target_remainder;
#endif
    s16 temp_s0;
#ifdef MATCHING_RANDOM_COORDINATE_REGS
    register s32 temp_v0_2 __asm__("$2");
    register u32 random_setup_side __asm__("$2");
    register s32 random_x __asm__("$5");
    register s32 random_bound __asm__("$4");
    register u32 random_side __asm__("$3");
    register s32 random_shifted_x __asm__("$3");
    register s32 random_predicate __asm__("$2");
#else
    s32 temp_v0_2, random_x, random_bound;
    u32 random_side, random_setup_side;
    s32 random_predicate;
#endif
#ifdef MATCHING_DISPATCH_VALUE
    register s32 temp_v1_4 __asm__("$3");
#else
    s32 temp_v1_4;
#endif
    s32 temp_v1_6;
    s32 temp_v1_8;
#ifdef MATCHING_PROJECTED_X_REGISTERS
    register s32 var_s4 __asm__("$20");
    register s32 projected_x __asm__("$17");
#else
    s32 var_s4;
    s32 projected_x;
#endif
    s16 var_s5;
#ifdef MATCHING_DISPATCH_VALUE
    register s16 var_v0 __asm__("$2");
#else
    s16 var_v0;
#endif
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_7;
#ifdef MATCHING_SQUARE_PRODUCT
    register s32 temp_lo __asm__("$5");
    register u32 square_x2 __asm__("$4");
#else
    s32 temp_lo;
    u32 square_x2;
#endif
    s32 temp_v1;
    s32 temp_v1_10;
#ifdef MATCHING_SQUARE_PRODUCT
    register s32 temp_v1_2 __asm__("$3");
#else
    s32 temp_v1_2;
#endif
    s32 temp_v1_3;
#ifdef MATCHING_SQUARE_PRODUCT
    register s32 temp_v1_9 __asm__("$3");
#else
    s32 temp_v1_9;
#endif
    s32 var_a2;
    u32 first_stat_player;
    u32 first_stat_team;
    u32 second_stat_player;
    u32 second_stat_team;
    u32 final_stat_player;
    u32 final_stat_team;
#ifdef MATCHING_FIRST_ANIMATION_ARGS
    register void *first_animation_actor __asm__("$4");
    register u32 first_animation_mode __asm__("$5");
#else
    void *first_animation_actor;
    u32 first_animation_mode;
#endif
    void *dispatch_actor;
    u32 dispatch_angle;
#ifdef MATCHING_ANIMATION_ANGLE
    register s32 var_s2_3 __asm__("$18");
#else
    s32 var_s2_3;
#endif
#ifdef MATCHING_FIRST_ANIMATION_ARGS
    register u32 animation_variant __asm__("$6");
#else
    u32 animation_variant;
#endif
    s32 var_v0_3;
    s8 temp_v0_4;
#ifdef MATCHING_RANDOM_COORDINATE_REGS
    register u32 temp_v0_3 __asm__("$2");
#else
    u32 temp_v0_3;
#endif
    u32 var_s1;
    u32 temp_s4;
    u32 temp_v1_11;
    s32 reverse_angle;
    u32 temp_v1_12;
    u32 temp_v1_13;
    u32 temp_v1_5;
    u32 temp_v1_7;
    u8 temp_a0_3;
    u32 temp_a0_6;
    u8 temp_a1;
    u8 temp_s0_2;
    s32 temp_s2;
    u8 temp_v0;
#ifdef MATCHING_ANIMATION_ANGLE
    register s32 temp_v0_5 __asm__("$18");
#else
    s32 temp_v0_5;
#endif
    s32 var_s0;
#if WE3_NATIVE_ENTRY_S2
    register s32 var_s2 __asm__("$18");
#else
    s32 var_s2;
#endif
    s32 var_s2_2;
#ifdef MATCHING_SQUARE_PRODUCT
    register void *temp_a0_2 __asm__("$4");
#else
    void *temp_a0_2;
#endif
    void *temp_a3;

#ifdef MATCHING_RECORD_BANK
    /* The real bank address is retained until its indexed use. */
    __asm__("" : "=r"(record_bank) : "0"(record_bank));
#endif
#if !WE3_NATIVE_ENTRY_S2
    var_s2 = (s32) context_s2;
#endif
    if ((M2C_FIELD(arg0, u8 *, 0x397) != 2) && (*(u8 *)0x1F80029A == 1)) {
        if (M2C_FIELD(arg0, s16 *, 0x3C4) != 4) {
            temp_v0 = *(u8 *)0x1F80028C;
            if (temp_v0 != 0) {
                var_s2 = D_800C6B74[temp_v0];
            } else {
                var_s2 = M2C_FIELD(arg0, u8 *, 0x3AA);
            }
            M2C_FIELD(arg0, u16 *, 0x3C2) = (u16) (func_8002CA7C(arg0, var_s2 & 0xFF) & 0xFF);
        }
        func_8002CF5C(arg0);
    }
#if WE3_NATIVE_ENTRY_S2
    /* Capture the actual callee-saved architectural value after the prefix. */
    __asm__("" : "=r"(var_s2));
#endif
    target_halfword = M2C_FIELD(arg0, u16 *, 0x3C2);
    target_index = (s16) target_halfword;
    if (target_index != 0) {
        target_remainder = target_index % 24;
#ifdef MATCHING_REMAINDER_REGISTER
        /* Signed remainder is within -23..23 before narrowing. */
        __asm__("" : "=r"(target_remainder) : "0"(target_remainder));
#endif
        temp_a3 = (u8 *) ((u32) record_bank + (u32) ((s16) target_remainder * 0x3E8));
#ifdef MATCHING_RECORD_BANK
        /* Preserve the real initialized bank through its address sum. */
        __asm__("" : "=r"(temp_a3) : "0"(temp_a3), "r"(record_bank));
#endif
        temp_v1 = (s32) ((u32) M2C_FIELD(temp_a3, s16 *, 2) + ((u32) M2C_FIELD(temp_a3, s32 *, 8) << 2));
#ifdef MATCHING_TARGET_SIDE_SEQUENCE
        /* Preserve the computed target before reading its side and offset. */
        __asm__("" : "=r"(temp_v1) : "0"(temp_v1) : "memory");
#endif
        target_side = M2C_FIELD(arg0, u8 *, 0x399);
#ifdef MATCHING_TARGET_SIDE_SEQUENCE
        __asm__("" : "=r"(target_side) : "0"(target_side) : "memory");
#endif
        temp_a0 = M2C_FIELD(arg0, s16 *, 0x3C6);
        var_s4 = (s32) ((u32) temp_v1 - (u32) temp_a0);
        if (target_side == 0) {
            var_s4 = (s32) ((u32) temp_v1 + (u32) temp_a0);
        }
        projected_x = (s16) var_s4;
        temp_s0 = (s16) ((u32) M2C_FIELD(temp_a3, u16 *, 6) + ((u32) M2C_FIELD(temp_a3, s32 *, 0x10) << 2));
        var_s2 = func_8005B36C(M2C_FIELD(arg0, s16 *, 2), M2C_FIELD(arg0, s16 *, 6), projected_x, temp_s0);
        temp_a0_2 = *(void **)(scratch + 0x02F4);
        temp_v1_2 = M2C_FIELD(temp_a0_2, s16 *, 2) - projected_x;
#ifdef MATCHING_SQUARE_PRODUCT
        __asm__("" : "=r"(temp_v1_2) : "0"(temp_v1_2));
#endif
        temp_lo = (s32) ((u32) temp_v1_2 * (u32) temp_v1_2);
        temp_v1_3 = M2C_FIELD(temp_a0_2, s16 *, 6) - temp_s0;
        square_z = (u32) temp_v1_3 * (u32) temp_v1_3;
#ifdef MATCHING_SQUARE_PRODUCT
        __asm__("" : "=r"(square_z) : "0"(square_z));
#endif
        var_s1 = func_800B1128((u32) temp_lo + square_z);
        temp_v1_4 = M2C_FIELD(arg0, s16 *, 0x3C4);
        if (temp_v1_4 != 1 && temp_v1_4 != 4) {
            var_v0 = var_s2 & 0xFF;
            goto block_47;
        }
        {
            temp_a0_3 = M2C_FIELD(arg0, u8 *, 0x3AA);
            temp_v1_5 = ((u32) var_s2 - (u32) temp_a0_3) & 0xFFU;
            if (temp_v1_5 >= 0x81U) {
                if ((s32) (((u32) temp_a0_3 - (u32) var_s2) & 0xFFU) >= 0x60) goto block_17;
            } else if ((s32) temp_v1_5 >= 0x60) {
block_17:
                if (var_s1 >= 0xC01U) {
                    M2C_FIELD(arg0, s16 *, 0x3C4) = 0;
                    M2C_FIELD(arg0, s16 *, 0x3C6) = 0;
                }
            }
            goto block_46;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x39A) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x38D) == *(u8 *)(scratch + 0x02A8)) {
            func_8005BA30(arg0, 1, 0);
            M2C_FIELD(arg0, u8 *, 0x396) = 0U;
            M2C_FIELD(arg0, u8 *, 0x397) = 0U;
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x396) = 0x1BU;
        M2C_FIELD(arg0, u8 *, 0x397) = 0U;
        M2C_FIELD(arg0, u16 *, 0x3C2) = 0xFFU;
        return;
    }
    temp_v1_6 = M2C_FIELD(arg0, s16 *, 2);
    if (M2C_FIELD(arg0, u8 *, 0x399) != 0) {
        if (-temp_v1_6 >= 0x21E3) goto block_27;
        goto block_45;
    }
    if (temp_v1_6 >= 0x21E3) {
block_27:
        temp_a1 = M2C_FIELD(arg0, u8 *, 0x3AA);
        temp_a0_4 = M2C_FIELD(arg0, u8 *, 0x399) << 7;
        temp_v1_7 = (temp_a0_4 - temp_a1) & 0xFF;
        if (temp_v1_7 >= 0x81U) {
            var_s5 = 0x8B6;
            if (((temp_a1 - temp_a0_4) & 0xFF) < 0x31) goto block_31;
            goto block_45;
        }
        var_s5 = 0x8B6;
        if ((s32) temp_v1_7 < 0x31) {
block_31:
            M2C_FIELD(arg0, s16 *, 0x3C4) = 5;
            if (M2C_FIELD(arg0, s16 *, 6) > 0) {
                var_s5 = -0x8B6;
            }
            temp_a0_5 = (s32) ((u32) func_8001E6B8(0x100) + 0x80U);
            random_setup_side = M2C_FIELD(arg0, u8 *, 0x399);
#ifdef MATCHING_RANDOM_COORDINATE_REGS
            /* Side is a real load, sequenced before the coordinate load. */
            __asm__("" : "=r"(random_setup_side) : "0"(random_setup_side) : "memory");
#endif
            temp_v1_8 = M2C_FIELD(arg0, s16 *, 2);
            var_s4 = (s32) ((u32) temp_v1_8 + (u32) temp_a0_5);
            if (random_setup_side == 0) {
                var_s4 = (s32) ((u32) temp_v1_8 - (u32) temp_a0_5);
            }
            temp_v0_2 = (s32) ((u32) func_8001E6B8(0x400) + 0x28F0U);
#ifdef MATCHING_RANDOM_COORDINATE_REGS
            /* On this compiler, signed right shift is arithmetic. */
            random_shifted_x = (s32) ((u32) var_s4 << 16);
            __asm__("" : "=r"(random_shifted_x) : "0"(random_shifted_x));
            random_x = random_shifted_x >> 16;
#else
            random_x = (s16) var_s4;
#endif
#ifdef MATCHING_RANDOM_COORDINATE_REGS
            /* The full limit and narrowed x are real initialized values. */
            __asm__("" : "=r"(temp_v0_2), "=r"(random_x) : "0"(temp_v0_2), "1"(random_x));
#endif
            *(s16 *)(scratch + 0x00FE) = (s16) temp_v0_2;
            random_side = M2C_FIELD(arg0, u8 *, 0x399);
            random_bound = (s16) temp_v0_2;
            if (random_side != 0) {
                random_predicate = -random_x;
#ifdef MATCHING_RANDOM_COORDINATE_REGS
                __asm__("" : "=r"(random_predicate) : "0"(random_predicate));
#endif
                random_predicate = random_predicate < random_bound;
#ifdef MATCHING_RANDOM_COORDINATE_REGS
                __asm__("" : "=r"(random_predicate) : "0"(random_predicate));
#endif
                if (random_predicate) goto block_39;
            } else {
                random_predicate = random_x < random_bound;
#ifdef MATCHING_RANDOM_COORDINATE_REGS
                __asm__("" : "=r"(random_predicate) : "0"(random_predicate));
#endif
                if (random_predicate) {
block_39:
                temp_v0_3 = *(u16 *)(scratch + 0x00FE);
                random_side = M2C_FIELD(arg0, u8 *, 0x399);
                random_predicate = (s16) temp_v0_3;
                if (random_side != 0) {
#ifdef MATCHING_RANDOM_COORDINATE_REGS
                    __asm__("" : : "r"(random_side));
#endif
                    var_s4 = -random_predicate;
                } else {
                    var_s4 = random_predicate;
                }
#ifdef MATCHING_RANDOM_COORDINATE_REGS
                __asm__("" : "=r"(var_s4) : "0"(var_s4));
#endif
                }
            }
            projected_x = (s16) var_s4;
            temp_s2 = func_8005B36C(M2C_FIELD(arg0, s16 *, 2), M2C_FIELD(arg0, s16 *, 6), (s16) projected_x, var_s5);
            var_s2 = (s32) ((u32) temp_s2 + (u32) func_8005C7A0(2));
            temp_v1_9 = M2C_FIELD(arg0, s16 *, 2) - projected_x;
#ifdef MATCHING_SQUARE_PRODUCT
            __asm__("" : "=r"(temp_v1_9) : "0"(temp_v1_9));
#endif
            square_x2 = (u32) temp_v1_9 * (u32) temp_v1_9;
#ifdef MATCHING_SQUARE_PRODUCT
            __asm__("" : "=r"(square_x2) : "0"(square_x2));
#endif
            temp_v1_10 = M2C_FIELD(arg0, s16 *, 6) - var_s5;
            square_z = (u32) temp_v1_10 * (u32) temp_v1_10;
#ifdef MATCHING_SQUARE_PRODUCT
            __asm__("" : "=r"(square_z) : "0"(square_z));
#endif
            var_s1 = func_800B1128(square_x2 + square_z);
            *(s16 *)(scratch + 0x00FE) = var_s4;
            *(s16 *)(scratch + 0x0100) = var_s5;
        } else {
            goto block_45;
        }
    } else {
block_45:
        M2C_FIELD(arg0, s16 *, 0x3C4) = 6;
        var_s1 = 0x1000;
    }
block_46:
    temp_v1_4 = M2C_FIELD(arg0, s16 *, 0x3C4);
    var_v0 = var_s2 & 0xFF;
block_47:
    M2C_FIELD(arg0, s16 *, 0x3CC) = var_v0;
    M2C_FIELD(arg0, u16 *, 0x3CA) = var_s1;
    switch ((u32) temp_v1_4) {  /* switch 1 */
    case 0:                                         /* switch 1 */
    case 2:                                         /* switch 1 */
    case 3:                                         /* switch 1 */
#ifdef MATCHING_DISPATCH_VALUE
        /* The checked dispatch value is live at the selected case. */
        __asm__("" : : "r"(temp_v1_4));
#endif
        dispatch_actor = arg0;
        dispatch_angle = M2C_FIELD(arg0, u8 *, 0x3CC);
        var_a2 = var_s1 + 0x200;
        goto block_51;
    case 1:                                         /* switch 1 */
    case 4:                                         /* switch 1 */
#ifdef MATCHING_DISPATCH_VALUE
        /* The checked dispatch value is live at the selected case. */
        __asm__("" : : "r"(temp_v1_4));
#endif
        dispatch_actor = arg0;
        dispatch_angle = M2C_FIELD(arg0, u8 *, 0x3CC);
        var_a2 = var_s1 + 0x600;
block_51:
        var_s2_2 = func_8002ECB0(dispatch_actor, dispatch_angle, var_a2);
        break;
    default:                                        /* switch 1 */
#ifdef MATCHING_DISPATCH_VALUE
        /* The checked dispatch value is live at the selected case. */
        __asm__("" : : "r"(temp_v1_4));
#endif
        var_s2_2 = (u8) M2C_FIELD(arg0, s16 *, 0x3CC);
        break;
    }
    var_s0 = func_8005B36C(M2C_FIELD(arg0, s16 *, 2), M2C_FIELD(arg0, s16 *, 6), *(s16 *)(scratch + 0x003C), *(s16 *)(scratch + 0x006C));
    temp_a0_6 = M2C_FIELD(arg0, u8 *, 0x3AA);
    temp_v1_11 = (var_s0 - temp_a0_6) & 0xFF;
    if (temp_v1_11 >= 0x81U) {
        reverse_angle = (s32) ((temp_a0_6 - var_s0) & 0xFF);
        if (reverse_angle >= 0x40) goto block_57;
        var_v0_3 = (s32) ((u32) var_s2_2 - (u32) var_s0);
    } else if ((s32) temp_v1_11 < 0x40) {
        var_v0_3 = (s32) ((u32) var_s2_2 - (u32) var_s0);
    } else {
block_57:
        var_s0 = M2C_FIELD(arg0, u8 *, 0x3AA);
        var_v0_3 = (s32) ((u32) var_s2_2 - (u32) var_s0);
    }
    temp_s4 = (u32) ((var_v0_3 + 8) & 0xFF) >> 4;
    temp_v1_12 = temp_s4 & 0xFF;
    M2C_FIELD(arg0, s16 *, 0x3CE) = (s16) temp_s4;
    switch (temp_v1_12) {                           /* switch 2 */
    case 0:                                         /* switch 2 */
        first_animation_actor = arg0;
        first_animation_mode = 0x10;
#ifdef MATCHING_FIRST_ANIMATION_ARGS
        /* These are the actual initialized arguments of the following call. */
        __asm__("" : "=r"(first_animation_actor), "=r"(first_animation_mode) : "0"(first_animation_actor), "1"(first_animation_mode) : "memory");
#endif
        first_stat_player = M2C_FIELD(arg0, u8 *, 0x392);
        first_stat_team = M2C_FIELD(arg0, u8 *, 0x398);
        M2C_FIELD(arg0, s8 *, 0x3AC) = (s8) ((*(u32 *)(D_8010C330 + first_stat_player * 0xC + first_stat_team * 0x108) >> 4) & 1);
        func_8005BA30(first_animation_actor, first_animation_mode, 6);
        goto block_62;
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 14:                                        /* switch 2 */
    case 15:                                        /* switch 2 */
        first_animation_actor = arg0;
        first_animation_mode = 0x10;
        animation_variant = 6;
#ifdef MATCHING_FIRST_ANIMATION_ARGS
        /* Stage the three real initialized arguments before the byte store. */
        __asm__("" : "=r"(first_animation_actor), "=r"(first_animation_mode), "=r"(animation_variant) : "0"(first_animation_actor), "1"(first_animation_mode), "2"(animation_variant) : "memory");
#endif
        M2C_FIELD(arg0, s8 *, 0x3AC) = (s8) (temp_s4 >> 3);
        func_8005BA30(first_animation_actor, first_animation_mode, animation_variant);
        var_s2_2 = func_8005B7CC(var_s2_2 & 0xFF, var_s0 & 0xFF, 0xC);
block_62:
        func_80049DF0(arg0, var_s2_2 & 0xFF, 9, 3);
        M2C_FIELD(arg0, u8 *, 0x397) = 3U;
        goto block_81;
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 5:                                         /* switch 2 */
    case 6:                                         /* switch 2 */
    case 10:                                        /* switch 2 */
    case 11:                                        /* switch 2 */
    case 12:                                        /* switch 2 */
    case 13:                                        /* switch 2 */
        if (var_s1 < 0xE00U) {
            second_stat_player = M2C_FIELD(arg0, u8 *, 0x392);
            second_stat_team = M2C_FIELD(arg0, u8 *, 0x398);
            if ((9 - (*(u16 *)(D_8010C32E + second_stat_player * 0xC + second_stat_team * 0x108) & 0xF)) < 3) {
            if (func_8005385C(arg0, 1) != 0) {
                func_8005BA30(arg0, 0x12, 1);
                temp_v0_4 = (temp_s4 >> 3) ^ 1;
                M2C_FIELD(arg0, s8 *, 0x3AC) = temp_v0_4;
                temp_a0_7 = var_s2_2 & 0xFF;
                if (temp_v0_4 == 0) {
                    var_s2_3 = temp_a0_7 + 0x28;
                } else {
                    var_s2_3 = temp_a0_7 - 0x28;
                }
#ifdef MATCHING_ANIMATION_ANGLE
                __asm__("" : "=r"(var_s2_3) : "0"(var_s2_3));
#endif
                temp_s0_2 = var_s0 & 0xFF;
                var_s2_2 = func_8005B7CC(var_s2_3 & 0xFF, temp_s0_2, 0xC);
                func_80049DF0(arg0, temp_s0_2, 4, 3);
                M2C_FIELD(arg0, u8 *, 0x397) = 5U;
                goto block_81;
            }
            goto block_76;
            }
        }
        if (func_8005385C(arg0, 1) != 0) {
            *(u8 *)(scratch + 0x02A8) = (u8) M2C_FIELD(arg0, u8 *, 0x38D);
            M2C_FIELD(*(void **)(scratch + 0x02F4), s8 *, 0x396) = 3;
            M2C_FIELD(arg0, s8 *, 0x3AC) = (s8) (temp_s4 >> 3);
            func_8005BA30(arg0, 0x10, 4);
            temp_v0_5 = func_8005B7CC(var_s0 & 0xFF, var_s2_2 & 0xFF, 0x10);
#ifdef MATCHING_ANIMATION_ANGLE
            /* Preserve the full initialized helper result until its byte uses. */
            __asm__("" : "=r"(temp_v0_5) : "0"(temp_v0_5));
#endif
            M2C_FIELD(arg0, u8 *, 0x3AB) = temp_v0_5;
            M2C_FIELD(arg0, u8 *, 0x3AA) = func_8005B7CC(temp_v0_5 & 0xFF, M2C_FIELD(arg0, u8 *, 0x3AA), 0x18);
            temp_v1_13 = M2C_FIELD(arg0, u32 *, 0x3A0);
            if (temp_v1_13 < 0x13U) {
                M2C_FIELD(arg0, u32 *, 0x3A0) = 0U;
            } else {
                M2C_FIELD(arg0, u32 *, 0x3A0) = (u32) (temp_v1_13 - 0x12);
            }
            M2C_FIELD(arg0, u8 *, 0x397) = 3U;
            return;
        }
        goto block_76;
    default:                                        /* switch 2 */
        if (func_8005385C(arg0, 1) == 0) {
block_76:
            if (M2C_FIELD(arg0, u8 *, 0x396) != 0x18) {
                M2C_FIELD(arg0, s8 *, 0x3D1) = 2;
                M2C_FIELD(arg0, u8 *, 0x397) = 2U;
            }
            return;
        }
        final_stat_player = M2C_FIELD(arg0, u8 *, 0x392);
        final_stat_team = M2C_FIELD(arg0, u8 *, 0x398);
        M2C_FIELD(arg0, s8 *, 0x3AC) = (s8) ((*(u32 *)(D_8010C330 + final_stat_player * 0xC + final_stat_team * 0x108) >> 4) & 1);
        if (M2C_FIELD(arg0, u16 *, 0x38E) != 0xC) {
            func_8005BA30(arg0, 0xC, 0);
        }
        M2C_FIELD(arg0, u8 *, 0x3AB) = var_s2_2;
        M2C_FIELD(arg0, u8 *, 0x3AA) = func_8005B7CC(((u32) var_s2_2 + 0x80U) & 0xFFU, M2C_FIELD(arg0, u8 *, 0x3AA), 0xC);
        M2C_FIELD(arg0, u8 *, 0x397) = 6U;
        return;
    }
    return;
block_81:
    M2C_FIELD(arg0, u8 *, 0x3AA) = func_8005B7CC(var_s2_2 & 0xFF, M2C_FIELD(arg0, u8 *, 0x3AA), 0xC);
    M2C_FIELD(arg0, u8 *, 0x3AB) = var_s2_2;
}
