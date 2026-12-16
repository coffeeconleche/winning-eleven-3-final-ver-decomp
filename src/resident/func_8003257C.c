#include "common.h"

/* Actor, scratchpad and record-bank views are based on observed accesses;
 * their gameplay types and helper APIs remain provisional. The native build
 * captures the caller's s4 value, which the zero-selector path can consume.
 * The reference path makes that hidden context an explicit second argument.
 * It requires a 32-bit guest-memory adapter and a MIPS division-trap adapter.
 * Empty constraints preserve measured register lifetimes and callback reads;
 * they do not emit instructions. See the ignored handoff for omission controls.
 */
#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern s32 func_8001E5A4(u32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern u32 func_8002EB3C(u32, u32);
extern void func_80035320(u8 *, s32, s32);
extern void func_80049A94(u8 *, u32, u32, s32, s32);
extern u32 func_80049D94(u8 *);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_8004B278(void);
extern void func_800512B8(u8 *, u32);
extern s32 func_80054BA4(u8 *, u32);
extern void func_80056000(u8 *, u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B61C(u32, u32, u32, u32);
extern s32 func_8005C7A0(u32);
extern void func_800676C4(u32, s32, s32, u32);
extern void func_80089D00(u8 *, u32, s32, s32);
extern void func_800AB620(s32);
extern u32 func_800B1128(u32);
extern u8 D_800FF748[], D_8010C32E[], D_800C6CAC[], D_800C6CAD[];

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define NATIVE_CONTEXT 1
void func_8003257C(u8 *input) {
#else
#define NATIVE_CONTEXT 0
void func_8003257C(u8 *input, u8 *context_s4) {
#endif
#if NATIVE_CONTEXT
    register u8 *arg0 __asm__("$18") = input;
    register u8 *scratch __asm__("$21") = (u8 *)0x1F800000;
    u8 *record_bank = D_800FF748;
#else
    u8 *arg0 = input;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record_bank = D_800FF748;
#endif
#if NATIVE_CONTEXT
    register s32 selected_offset __asm__("$2");
#else
    s32 selected_offset;
#endif
    u32 receiver_offset;
#if NATIVE_CONTEXT
    register u32 distance_scale __asm__("$2");
#else
    u32 distance_scale;
#endif
#if NATIVE_CONTEXT
    register s32 power_scale __asm__("$3");
#else
    s32 power_scale;
#endif
#if NATIVE_CONTEXT
    s32 case6_power;
    register s32 case6_scaled __asm__("$2");
#else
    s32 case6_power, case6_scaled;
#endif
#if NATIVE_CONTEXT
    register s32 divisor_quotient __asm__("$2");
#else
    s32 divisor_quotient;
#endif
#if NATIVE_CONTEXT
    register s32 stat_noise __asm__("$4");
#else
    s32 stat_noise;
#endif
#if NATIVE_CONTEXT
    register s32 default_divisor __asm__("$6");
#else
    s32 default_divisor;
#endif
#if NATIVE_CONTEXT
    s32 default_power;
    register s32 default_scaled __asm__("$2");
    register s32 default_in_range __asm__("$2");
#else
    s32 default_power, default_scaled, default_in_range;
#endif
    u8 *default_ball;
#if NATIVE_CONTEXT
    register s32 mode_stat_max __asm__("$16");
#else
    s32 mode_stat_max;
#endif
#if NATIVE_CONTEXT
    register u32 mode_stat_bits __asm__("$4");
    register u32 default_addend __asm__("$2");
#else
    u32 mode_stat_bits, default_addend;
#endif
#if NATIVE_CONTEXT
    register s32 case1_actor_x __asm__("$4");
    register s32 case1_ball_x __asm__("$3");
    register s32 case1_delta_x __asm__("$3");
    register u32 case1_square_x __asm__("$6");
    register u32 case1_square_z __asm__("$3");
#else
    s32 case1_actor_x, case1_ball_x, case1_delta_x;
    u32 case1_square_x, case1_square_z;
#endif
#if NATIVE_CONTEXT
    register s32 case2_raw_x __asm__("$4");
    register s32 case2_x __asm__("$4");
    register s32 case2_ball_x __asm__("$3");
    register s32 case2_delta_x __asm__("$3");
    register u32 case2_square_x __asm__("$6");
    register u32 case2_square_z __asm__("$3");
#else
    s32 case2_raw_x;
    s32 case2_x, case2_ball_x, case2_delta_x;
    u32 case2_square_x, case2_square_z;
#endif
    s32 temp_ret;
#if NATIVE_CONTEXT
    register s32 temp_s0_3 __asm__("$16");
    register u32 trig_angle __asm__("$4");
#else
    s32 temp_s0_3;
    u32 trig_angle;
#endif
#if NATIVE_CONTEXT
    register s32 temp_v0 __asm__("$2");
    register s32 initial_index __asm__("$5");
#else
    s32 temp_v0;
    s32 initial_index;
#endif
#if NATIVE_CONTEXT
    register s32 setup_actor __asm__("$2"), setup_receiver __asm__("$3");
    register u32 setup_square_x __asm__("$4"), setup_square_z __asm__("$3");
#else
    s32 setup_actor, setup_receiver;
    u32 setup_square_x, setup_square_z;
#endif
#if NATIVE_CONTEXT
    register u32 first_distance __asm__("$2"), first_stat_half __asm__("$4");
    register s32 first_stat_max __asm__("$16");
#else
    u32 first_distance, first_stat_half;
    s32 first_stat_max;
#endif
#if NATIVE_CONTEXT
    register s32 case2_last_stat __asm__("$16");
#else
    s32 case2_last_stat;
#endif
#if NATIVE_CONTEXT
    register u32 side_index __asm__("$2");
    register u8 *side_destination __asm__("$2");
#else
    u32 side_index;
    u8 *side_destination;
#endif
    s32 temp_v0_2;
    s32 temp_v1;
#if NATIVE_CONTEXT
    register s32 temp_v1_11 __asm__("$3");
#else
    s32 temp_v1_11;
#endif
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    u32 clipping_side;
#if NATIVE_CONTEXT
    register s32 var_v0_3 __asm__("$2");
#else
    s32 var_v0_3;
#endif
    s32 var_v1;
    s32 temp_a2_3;
    s32 temp_s0;
#if NATIVE_CONTEXT
    register s32 temp_s0_2 __asm__("$16");
#else
    s32 temp_s0_2;
#endif
    s32 tail_delta_x;
    s32 tail_delta_z;
    u32 current_angle;
    u32 stat_offset;
    u32 stat_player;
    s32 temp_v0_3;
    s32 temp_v0_4;
#if NATIVE_CONTEXT
    register s32 temp_v0_6 __asm__("$2");
#else
    s32 temp_v0_6;
#endif
    s32 temp_v1_10;
    s32 temp_v1_2;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_9;
    s32 var_a0;
#if NATIVE_CONTEXT
    register s32 var_s1 __asm__("$17");
#else
    s32 var_s1;
#endif
#if NATIVE_CONTEXT
    register s32 var_s3 __asm__("$19");
#else
    s32 var_s3;
#endif
    s32 var_s6;
    s32 var_v0_6;
    s32 var_v0_7;
#if NATIVE_CONTEXT
    register s32 var_v0_8 __asm__("$2");
#else
    s32 var_v0_8;
#endif
    s32 var_v0_9;
#if NATIVE_CONTEXT
    register u32 raw_clipping_x __asm__("$2");
    register s32 temp_v0_5 __asm__("$4");
    register s32 clip_cmp __asm__("$2");
#else
    u32 raw_clipping_x;
    s32 temp_v0_5, clip_cmp;
#endif
    u32 temp_v0_7;
    u32 temp_a0;
    u32 temp_a1_2;
    u32 temp_a1_3;
    u32 temp_a1_4;
    u32 temp_a1_6;
    u32 temp_a1_7;
    u32 temp_a1_8;
    u32 temp_a1_9;
#if NATIVE_CONTEXT
    register u32 var_s7 __asm__("$23");
#else
    u32 var_s7;
#endif
    u8 *temp_a1;
    u8 *temp_a1_5;
    u8 *temp_s3_3;
    u8 *tail_pointer;
    u8 *case6_ball;
    u8 *temp_v0_8;
    u8 *var_a0_2;
#if NATIVE_CONTEXT
    register u8 *var_s4 __asm__("$20");
#else
    u8 *var_s4;
#endif

#if NATIVE_CONTEXT
    /* These are the actual actor and bank addresses used throughout. */
    __asm__("" : "=r"(arg0) : "0"(arg0));
    __asm__("" : "=r"(record_bank) : "0"(record_bank));
#else
    var_s4 = context_s4;
#endif
    if (FIELD(arg0, s16, 0x3C6) >= 0x11) {
        FIELD(arg0, s16, 0x3C6) = 0x10;
    }
#if NATIVE_CONTEXT
    /* No earlier operation modifies incoming s4. */
    __asm__("" : "=r"(var_s4));
#endif
    temp_v0 = FIELD(arg0, s16, 0x3C2);
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_v0) : "0"(temp_v0));
#endif
    if (temp_v0 != 0) {
        initial_index = temp_v0;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(initial_index) : "0"(initial_index));
#endif
        temp_ret = func_80054BA4(arg0, (u32) initial_index & 0xFF);
        temp_v0_2 = temp_ret;
        FIELD(arg0, s16, 0x3C2) = temp_v0_2;
        selected_offset = (s16) ((s16) temp_ret % 24) * 0x3E8;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(selected_offset) : "0"(selected_offset));
#endif
        var_s4 = (u8 *) ((u32) selected_offset + (u32) record_bank);
    }
    temp_v1 = FIELD(arg0, s16, 0x3C4);
    switch (temp_v1) {
    case 2:
        setup_actor = FIELD(arg0, s16, 0x2);
        setup_receiver = FIELD(var_s4, s16, 0x2);
#if NATIVE_CONTEXT
        /* Pair the actual coordinates in the DOS compiler. This also keeps
         * maspsx's generated division labels distinct in the resident build. */
        __asm__("" : "=r"(setup_actor), "=r"(setup_receiver) : "0"(setup_actor), "1"(setup_receiver));
#endif
        temp_v0_3 = setup_actor - setup_receiver;
        setup_square_x = (u32)temp_v0_3 * (u32)temp_v0_3;
        setup_actor = FIELD(arg0, s16, 0x6);
        setup_receiver = FIELD(var_s4, s16, 0x6);
        temp_v0_4 = setup_actor - setup_receiver;
        setup_square_z = (u32)temp_v0_4 * (u32)temp_v0_4;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(setup_square_z) : "0"(setup_square_z));
#endif
        distance_scale = (func_800B1128(setup_square_x + setup_square_z) * 8) / 20;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(distance_scale) : "0"(distance_scale));
#endif
        var_s1 = distance_scale + 0x600;
        temp_v1_2 = func_8001E6B8(0x200) + 0x1400;
        if (temp_v1_2 < var_s1) {
            var_s1 = temp_v1_2;
        }
        temp_v1_3 = FIELD(var_s4, s16, 0x2);
        if (FIELD(arg0, u8, 0x399) != 0) {
            var_v0 = temp_v1_3 - var_s1;
        } else {
            var_v0 = temp_v1_3 + var_s1;
        }
        *(s16 *)(scratch + 0x0FE) = var_v0;
        var_v0 = (s16) var_v0;
        if (FIELD(arg0, u8, 0x399) != 0) {
            if (-var_v0 < 0x27E3) {

            } else {
                goto block_15;
            }
        } else if (var_v0 >= 0x27E3) {
block_15:
            var_v1 = -0x27E2;
            if (FIELD(arg0, u8, 0x399) == 0) {
                var_v1 = 0x27E2;
            }
            *(s16 *)(scratch + 0x0FE) = var_v1;
        }
        raw_clipping_x = *(u16 *)(scratch + 0x0FE);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(raw_clipping_x) : "0"(raw_clipping_x) : "memory");
#endif
        temp_v0_5 = (s16) raw_clipping_x;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(temp_v0_5) : "0"(temp_v0_5) : "memory");
#endif
        temp_v0_6 = FIELD(var_s4, s16, 0x2) + 0x600;
        if (FIELD(arg0, u8, 0x399) != 0) {
            clip_cmp = -temp_v0_5 < -temp_v0_6;
#if NATIVE_CONTEXT
            __asm__("" : "=r"(clip_cmp) : "0"(clip_cmp));
#endif
            if (clip_cmp) {
                goto block_22;
            }
        } else {
            clip_cmp = temp_v0_5 < temp_v0_6;
#if NATIVE_CONTEXT
            __asm__("" : "=r"(clip_cmp) : "0"(clip_cmp));
#endif
            if (clip_cmp) {
block_22:
                clipping_side = FIELD(arg0, u8, 0x399);
#if NATIVE_CONTEXT
                __asm__("" : "=r"(clipping_side) : "0"(clipping_side) : "memory");
#endif
                temp_v1_4 = FIELD(var_s4, s16, 0x2);
                if (clipping_side == 0) {
                    var_v0_2 = temp_v1_4 + 0x600;
                } else {
                    var_v0_2 = temp_v1_4 - 0x600;
                }
                *(s16 *)(scratch + 0x0FE) = var_v0_2;
            }
        }
        temp_v0_7 = (u16) FIELD(var_s4, s16, 0x6);
        *(s16 *)(scratch + 0x100) = temp_v0_7;
        var_s7 = func_8005B61C((s16) *(s16 *)(scratch + 0x036), (s16) *(s16 *)(scratch + 0x066), (s16) (u16) *(s16 *)(scratch + 0x0FE), (s16) temp_v0_7);
#if NATIVE_CONTEXT
        case2_raw_x = (s32) ((u32) *(u16 *)(scratch + 0x0FE) << 16);
#else
        case2_raw_x = *(u16 *)(scratch + 0x0FE);
#endif
        temp_a1 = *(u8 **)(scratch + 0x2F4);
        case2_ball_x = FIELD(temp_a1, s16, 0x2);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case2_raw_x) : "0"(case2_raw_x), "r"(case2_ball_x));
        case2_x = case2_raw_x >> 16;
#else
        case2_x = case2_raw_x < 0x8000 ? case2_raw_x : case2_raw_x - 0x10000;
#endif
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case2_x), "=r"(case2_ball_x) : "0"(case2_x), "1"(case2_ball_x));
#endif
        case2_delta_x = case2_ball_x - case2_x;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case2_delta_x) : "0"(case2_delta_x));
#endif
        case2_square_x = (u32) case2_delta_x * (u32) case2_delta_x;
        temp_v1_6 = FIELD(temp_a1, s16, 0x6) - (s16) *(s16 *)(scratch + 0x100);
        case2_square_z = (u32) temp_v1_6 * (u32) temp_v1_6;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case2_square_z) : "0"(case2_square_z));
#endif
        first_distance = func_800B1128(case2_square_x + case2_square_z);
        first_stat_max = 9;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(first_stat_max) : "0"(first_stat_max));
#endif
        temp_a1_2 = FIELD(arg0, u8, 0x398);
        first_stat_half = *(u16 *)(D_8010C32E + ((temp_a1_2 * 0x108) + (FIELD(arg0, u8, 0x392) * 0xC)));
#if NATIVE_CONTEXT
        __asm__("" : "=r"(first_distance) : "0"(first_distance), "r"(first_stat_half));
#endif
        var_s1 = first_distance;
        var_s1 = ((u32) var_s1 * (u32) (func_8001E6B8((s32) (first_stat_max - (first_stat_half & 0xF)) >> 1) + 0xB)) / 10U;
        divisor_quotient = var_s1 / (s32) (func_8001E6B8(8) + 0x4D);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(divisor_quotient) : "0"(divisor_quotient));
#endif
        stat_player = FIELD(arg0, u8, 0x392);
        temp_a1_3 = FIELD(arg0, u8, 0x398);
        stat_offset = (stat_player * 0xC) + (temp_a1_3 * 0x108);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
#endif
        stat_noise = first_stat_max - (*(u16 *)(D_8010C32E + stat_offset) & 0xF);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(divisor_quotient) : "0"(divisor_quotient), "r"(stat_noise));
#endif
        var_s3 = divisor_quotient + 0x22;
        temp_v1_3 = func_8001E6B8(stat_noise);
        var_s6 = (var_s1 / var_s3) / 2 + temp_v1_3;
        temp_a1_4 = FIELD(arg0, u8, 0x398);
        case2_last_stat = (first_stat_max - (*(u16 *)(D_8010C32E + ((temp_a1_4 * 0x108) + (FIELD(arg0, u8, 0x392) * 0xC))) & 0xF)) * 2 + 8;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case2_last_stat) : "0"(case2_last_stat));
#endif
#if NATIVE_CONTEXT
        case2_last_stat = (s32)((u32)case2_last_stat << 16);
        __asm__("" : "=r"(case2_last_stat) : "0"(case2_last_stat));
        var_s3 = var_s3 + (s16)func_8005C7A0(case2_last_stat >> 16);
#else
        var_s3 = var_s3 + (s16)func_8005C7A0((s16)case2_last_stat);
#endif
        if (var_s3 >= 0xC0) {
            var_s3 = 0xC0;
        }
        func_80056000(arg0, var_s4);
        func_800676C4(FIELD(arg0, u8, 0x399), (s16) (u16) *(s16 *)(scratch + 0x0FE), (s16) *(s16 *)(scratch + 0x100), 0);
        temp_v0_8 = (u8 *) ((u32) record_bank + (u32) ((((func_80049D94(arg0) & 0xFF) % 24) & 0xFF) * 0x3E8));
        if (var_s4 != temp_v0_8) {
            var_s4 = temp_v0_8;
            FIELD(var_s4, u8, 0x396) = 0x1B;
            var_v0_3 = 0x10;
        } else {
            current_angle = func_8005B36C(FIELD(arg0, s16, 0x2), FIELD(arg0, s16, 0x6), (s16) (u16) *(s16 *)(scratch + 0x0FE), (s16) *(s16 *)(scratch + 0x100));
            temp_v1_7 = FIELD(arg0, u8, 0x399) << 7;
            if (((current_angle - (u32) temp_v1_7) & 0xFFU) >= 0x81U) {
                FIELD(var_s4, u8, 0x3AB) = temp_v1_7 - 0x70;
            } else {
                FIELD(var_s4, u8, 0x3AB) = temp_v1_7 + 0x70;
            }
            FIELD(var_s4, u8, 0x396) = 0x1B;
            var_v0_3 = 0x20;
        }
        FIELD(var_s4, u8, 0x397) = 0;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(var_v0_3) : "0"(var_v0_3));
#endif
        FIELD(var_s4, s16, 0x3C2) = var_v0_3;
        break;
    case 0:
        FIELD(arg0, s16, 0x3C8) = (u16) FIELD(var_s4, s16, 0x2);
        /* fallthrough */
    case 1:
        var_s7 = func_8005B61C((s16) *(s16 *)(scratch + 0x036), (s16) *(s16 *)(scratch + 0x066), (s16) FIELD(arg0, s16, 0x3C8), FIELD(var_s4, s16, 0x6));
        temp_a1_5 = *(u8 **)(scratch + 0x2F4);
        case1_actor_x = FIELD(arg0, s16, 0x3C8);
        case1_ball_x = FIELD(temp_a1_5, s16, 0x2);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case1_actor_x), "=r"(case1_ball_x) : "0"(case1_actor_x), "1"(case1_ball_x));
#endif
        case1_delta_x = case1_ball_x - case1_actor_x;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case1_delta_x) : "0"(case1_delta_x));
#endif
        case1_square_x = (u32) case1_delta_x * (u32) case1_delta_x;
        temp_v1_9 = FIELD(temp_a1_5, s16, 0x6) - FIELD(var_s4, s16, 0x6);
        case1_square_z = (u32) temp_v1_9 * (u32) temp_v1_9;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case1_square_z) : "0"(case1_square_z));
#endif
        var_s1 = (func_800B1128(case1_square_x + case1_square_z) * 0xC) / 10;
        if (var_s1 >= 0x3201) {
            var_s1 = 0x3200;
        }
        divisor_quotient = var_s1 / (s32) (func_8001E6B8(8) + 0x4C);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(divisor_quotient) : "0"(divisor_quotient));
#endif
        stat_player = FIELD(arg0, u8, 0x392);
        temp_a1_6 = FIELD(arg0, u8, 0x398);
        stat_offset = (stat_player * 0xC) + (temp_a1_6 * 0x108);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
#endif
        stat_noise = 9 - (*(u16 *)(D_8010C32E + stat_offset) & 0xF);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(divisor_quotient) : "0"(divisor_quotient), "r"(stat_noise));
#endif
        var_s3 = divisor_quotient + 0x20;
        temp_v1_3 = func_8001E6B8(stat_noise);
        var_s6 = (var_s1 / var_s3) / 2 + temp_v1_3;
        stat_player = FIELD(arg0, u8, 0x392);
        temp_a1_7 = FIELD(arg0, u8, 0x398);
        stat_offset = (stat_player * 0xC) + (temp_a1_7 * 0x108);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
#endif
        var_s3 = var_s3 + (s16) func_8005C7A0((s16) (((9 - (*(u16 *)(D_8010C32E + stat_offset) & 0xF)) * 2) + 2));
        func_800676C4(FIELD(arg0, u8, 0x399), (s16) FIELD(arg0, s16, 0x3C8), FIELD(var_s4, s16, 0x6), 0);
        receiver_offset = (((func_80049D94(arg0) & 0xFF) % 24) & 0xFF) * 0x3E8;
        var_s4 = (u8 *) ((u32) record_bank + receiver_offset);
        FIELD(var_s4, u8, 0x396) = 0x1B;
        FIELD(var_s4, u8, 0x397) = 0;
        FIELD(var_s4, s16, 0x3C2) = 0xFF;
        func_80056000(arg0, var_s4);
        break;
    case 3:
        if ((*(u8 *)(scratch + 0x29A) & 0xFF) == 1) {
            var_s7 = FIELD(arg0, u8, 0x3AA);
        } else {
            var_s7 = FIELD(*(u8 **)(scratch + 0x2F4), u8, 0x3A4);
        }
        power_scale = FIELD(arg0, s16, 0x3C6) * 0x280;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(power_scale) : "0"(power_scale));
#endif
        var_s1 = power_scale + 0x800;
        if (var_s1 >= 0x3201) {
            var_s1 = 0x3200;
        }
        divisor_quotient = var_s1 / 88;
        mode_stat_max = 9;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(mode_stat_max) : "0"(mode_stat_max));
#endif
        mode_stat_bits = *(u16 *)(D_8010C32E + ((FIELD(arg0, u8, 0x398) * 0x108) + (FIELD(arg0, u8, 0x392) * 0xC)));
        var_a0 = mode_stat_max - (mode_stat_bits & 0xF);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(divisor_quotient) : "0"(divisor_quotient), "r"(var_a0));
#endif
        var_s3 = divisor_quotient + 0x20;
        goto block_46;
    default:
        default_power = FIELD(arg0, s16, 0x3C6);
        default_scaled = default_power * 0x280;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(default_scaled) : "0"(default_scaled));
#endif
        var_s1 = default_scaled + 0x800;
        default_ball = *(u8 **)(scratch + 0x2F4);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(var_s1) : "0"(var_s1) : "memory");
#endif
        default_in_range = var_s1 < 0x3201;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(default_in_range) : "0"(default_in_range));
#endif
        var_s7 = FIELD(default_ball, u8, 0x3A4);
        if (!default_in_range) {
            var_s1 = 0x3200;
        }
        var_a1 = (FIELD(arg0, s16, 0x3C4) - 4) * 2;
        default_divisor = *(u8 *) ((u32) D_800C6CAC + (u32) var_a1);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(default_divisor) : "0"(default_divisor));
#endif
        temp_a2_3 = var_s1 / default_divisor;
        mode_stat_max = 9;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(mode_stat_max) : "0"(mode_stat_max));
#endif
        mode_stat_bits = *(u16 *)(D_8010C32E + ((FIELD(arg0, u8, 0x398) * 0x108) + (FIELD(arg0, u8, 0x392) * 0xC)));
#if NATIVE_CONTEXT
        __asm__("" : "=r"(mode_stat_bits) : "0"(mode_stat_bits) : "memory");
#endif
        default_addend = *(u8 *) ((u32) D_800C6CAD + (u32) var_a1);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(default_addend) : "0"(default_addend));
#endif
        var_a0 = mode_stat_max - (mode_stat_bits & 0xF);
        var_s3 = temp_a2_3 + default_addend;
block_46:
        temp_v1_3 = func_8001E6B8(var_a0);
        var_s6 = (var_s1 / var_s3) / 2 + temp_v1_3;
        stat_player = FIELD(arg0, u8, 0x392);
        temp_a1_8 = FIELD(arg0, u8, 0x398);
        stat_offset = (stat_player * 0xC) + (temp_a1_8 * 0x108);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
#endif
        mode_stat_max = ((mode_stat_max - (*(u16 *)(D_8010C32E + stat_offset) & 0xF)) * 2) + 2;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(mode_stat_max) : "0"(mode_stat_max));
#endif
#if NATIVE_CONTEXT
        mode_stat_max = (s32) ((u32) mode_stat_max << 16);
        __asm__("" : "=r"(mode_stat_max) : "0"(mode_stat_max));
        var_s3 = var_s3 + (s16) func_8005C7A0(mode_stat_max >> 16);
#else
        var_s3 = var_s3 + (s16) func_8005C7A0((s16) mode_stat_max);
#endif
        break;
    case 6:
        case6_power = FIELD(arg0, s16, 0x3C6);
        case6_scaled = case6_power * 0x280;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(case6_scaled) : "0"(case6_scaled));
#endif
        var_s1 = case6_scaled + 0x800;
        case6_ball = *(u8 **)(scratch + 0x2F4);
        var_s7 = FIELD(case6_ball, u8, 0x3A4);
        if (var_s1 < 0x1000) {
            var_s1 = 0x1000;
        }
        if (var_s1 >= 0x3201) {
            var_s1 = 0x3200;
        }
        var_s3 = func_8002EB3C(var_s1, func_8001E6B8(0x800) + 0x2800) & 0xFF;
        var_v0_6 = var_s1;
        if (var_s1 < 0) {
            var_v0_6 = var_s1 + 0x1FF;
        }
        var_s6 = var_v0_6 >> 9;
        var_s1 = 0x2100;
        if (var_s6 >= 0xB) {
            var_s6 = 0xA;
        }
        break;
    }
    temp_s0 = var_s7 + func_8005C7A0((s16) (9 - (*(u16 *)(D_8010C32E + ((FIELD(arg0, u8, 0x398) * 0x108) + (FIELD(arg0, u8, 0x392) * 0xC))) & 0xF)));
    var_s7 = (u32) temp_s0;
    func_8004B0F0(arg0, var_s7 & 0xFF, var_s3, var_s6);
    FIELD(*(u8 **)(scratch + 0x2F4), s16, 0x2) = (s16) *(s16 *)(scratch + 0x036);
    FIELD(*(u8 **)(scratch + 0x2F4), u16, 0x4) = (u16) *(s16 *)(scratch + 0x04E);
    FIELD(*(u8 **)(scratch + 0x2F4), s16, 0x6) = (s16) *(s16 *)(scratch + 0x066);
    FIELD(*(u8 **)(scratch + 0x2F4), s16, 0x3CA) = (s16) ((u32) ((temp_s0 - FIELD(arg0, u8, 0x3AA)) & 0xFF) < 0x81U);
    temp_s3_3 = *(u8 **)(scratch + 0x2F4);
    temp_v1_10 = 0xC - func_8001E6B8(2);
    temp_a1_9 = FIELD(arg0, u8, 0x3AA);
    temp_a0 = (temp_a1_9 - temp_s0) & 0xFF;
    if (temp_a0 >= 0x81U) {
        var_v0_7 = (s32) ((temp_s0 - temp_a1_9) & 0xFF) >> 6;
    } else {
        var_v0_7 = (s32) temp_a0 >> 6;
    }
    FIELD(temp_s3_3, s16, 0x3C8) = (s16) (temp_v1_10 - var_v0_7);
    FIELD(*(u8 **)(scratch + 0x2F4), u8, 0x396) = 4;
    FIELD(arg0, u8, 0x3B1) = 1;
    if (FIELD(arg0, s16, 0x3C4) != 6) {
        FIELD(*(u8 **)(scratch + 0x2F4), u16, 0x3BC) = 1;
        func_8004B278();
    }
    *(s16 *)(scratch + 0x31C) = (FIELD(arg0, u8, 0x399) ^ 1) & 0xFF;
    func_800AB620(0x507);
    FIELD(*(u8 **)(scratch + 0x2F4), u8, 0x3B0) = 8;
    FIELD(*(u8 **)(scratch + 0x2F4), u8, 0x3B2) = 2;
    FIELD(arg0, u8, 0x3D1) = 3;
    *(u32 *)(scratch + 0x2B0) = 2;
    if (FIELD(arg0, s16, 0x3C4) < 4) {
        func_800676C4(FIELD(arg0, u8, 0x399), (s16) *(s16 *)(scratch + 0x2B4), (s16) *(s16 *)(scratch + 0x2B6), 0);
        var_a0_2 = var_s4;
        if (FIELD(arg0, s16, 0x3C2) == 0) {
            receiver_offset = (((func_80049D94(arg0) & 0xFF) % 24) & 0xFF) * 0x3E8;
            var_s4 = (u8 *) ((u32) record_bank + receiver_offset);
            FIELD(var_s4, u8, 0x396) = 0x1B;
            FIELD(var_s4, u8, 0x397) = 0;
            FIELD(var_s4, s16, 0x3C2) = 0xFF;
#if NATIVE_CONTEXT
            __asm__("" : "=r"(var_s4) : "0"(var_s4) : "memory");
#endif
            var_a0_2 = var_s4;
        }
        func_800512B8(var_a0_2, 1);
        side_index = (u32)FIELD(arg0, u8, 0x399) * 2;
#if NATIVE_CONTEXT
        __asm__("" : "=r"(side_index) : "0"(side_index));
#endif
        side_destination = (u8 *)((u32)scratch + side_index);
#if NATIVE_CONTEXT
        __asm__("" : "=r"(side_destination) : "0"(side_destination));
#endif
        FIELD(side_destination, u8, 0x31E) = FIELD(var_s4, u8, 0x38D);
        func_80089D00(arg0, FIELD(var_s4, u8, 0x38D), (s16) *(s16 *)(scratch + 0x2B4), (s16) *(s16 *)(scratch + 0x2B6));
        func_80049A94(arg0, 2, 1, (s16) *(s16 *)(scratch + 0x2B4), (s32) (s16) *(s16 *)(scratch + 0x2B6));
        return;
    }
    temp_s0_2 = var_s7 & 0xFF;
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_s0_2) : "0"(temp_s0_2));
#endif
    tail_delta_x = func_8001E694(temp_s0_2, var_s1);
    tail_pointer = *(u8 **)(scratch + 0x2F4);
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_s0_2) : "0"(temp_s0_2) : "memory");
#endif
    trig_angle = temp_s0_2;
#if NATIVE_CONTEXT
    __asm__("" : "=r"(trig_angle) : "0"(trig_angle));
#endif
    temp_s0_3 = (s32) ((u32) (u16) FIELD(tail_pointer, s16, 0x2) + (u32) tail_delta_x);
    tail_delta_z = func_8001E5A4(trig_angle, var_s1);
    tail_pointer = *(u8 **)(scratch + 0x2F4);
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_s0_3) : "0"(temp_s0_3) : "memory");
#endif
    var_s1 = temp_s0_3;
    temp_v1_11 = (u16) FIELD(tail_pointer, s16, 0x6);
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_s0_3) : "0"(temp_s0_3), "r"(temp_v1_11));
#endif
    temp_s0_3 = (s16) temp_s0_3;
    temp_v1_11 = (s32) ((u32) temp_v1_11 + (u32) tail_delta_z);
#if NATIVE_CONTEXT
    __asm__("" : "=r"(temp_v1_11) : "0"(temp_v1_11) : "memory");
#endif
    if (FIELD(arg0, u8, 0x399) != 0) {
        if (-temp_s0_3 < 0x23E3) {
#if NATIVE_CONTEXT
            /* Preserve the native split before the shared clipping tail. */
            __asm__ __volatile__("");
#endif
        } else {
#if NATIVE_CONTEXT
            var_v0_8 = (s32) ((u32) (u16) temp_v1_11 << 0x10);
#else
            var_v0_8 = (u16) temp_v1_11;
#endif
            goto block_69;
        }
    } else if (temp_s0_3 >= 0x23E3) {
#if NATIVE_CONTEXT
        var_v0_8 = (s32) ((u32) (u16) temp_v1_11 << 0x10);
#else
        var_v0_8 = (u16) temp_v1_11;
#endif
block_69:
#if NATIVE_CONTEXT
        var_v0_9 = var_v0_8 >> 0x10;
#else
        var_v0_9 = var_v0_8 < 0x8000 ? var_v0_8 : var_v0_8 - 0x10000;
#endif
        if (var_v0_9 < 0) {
            var_v0_9 = -var_v0_9;
        }
        if (var_v0_9 < 0x12F4) {
            *(u32 *)(scratch + 0x2B0) = 3;
        }
    }
#if NATIVE_CONTEXT
    {
        register u8 *final_actor __asm__("$4") = arg0;
        register s32 final_z_shift __asm__("$6");
        register s32 final_x __asm__("$5");
        __asm__ __volatile__("" : : "r"(temp_s0_3));
        final_x = (s16)var_s1;
        final_z_shift = (s32)((u32)temp_v1_11 << 16);
        func_80035320(final_actor, final_x, final_z_shift >> 16);
    }
#else
    func_80035320(arg0, (s16) var_s1, (s16) temp_v1_11);
#endif
}
