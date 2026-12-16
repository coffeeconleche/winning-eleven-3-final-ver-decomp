#include "common.h"

/* Native aligned access views, not complete historical structure types.
 * State0 initializes, state1 approaches, state2 advances/releases, and states3/4
 * finish the action. Every path applies the common position correction.
 * Empty constraints retain initialized values used by ordinary C consumers;
 * no instruction, unknown register value, extra object, or opcode is supplied. */
#define M(t, p, o) (*(t *)((u8 *)(p) + (o)))
static __inline__ u32 load_half(u8 *address)
{
    u32 value = *(u16 *)address;

    return value;
}
static __inline__ u32 load_half_staged(u8 *address)
{
    register u32 value __asm__("$3") = *(u16 *)address;
    __asm__("" : "=r"(value) : "0"(value));
    return value;
}
#define P (*(u8 **)(scratch + 0x2F4))
extern u8 D_8010C330[];
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32), func_8001E6B8(s32);
extern u32 func_80033B88(u8 *), func_80034734(u8 *);
extern void func_80034ACC(u8 *), func_80038F18(u8 *, s32, s32, u32);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
/* All 12 native direct callers supply the third compatibility word.
 * Its historical purpose is unknown; the helper does not consume it. */
extern s32 func_8003D274(u8 *, u32, u32), func_800434D4(u8 *, u32);
extern void func_800498AC(u8 *), func_80049A94(u8 *, u32, u32, s32, s32);
extern void func_8004B0F0(u8 *, u32, u32, u32), func_8004B278(void);
/* The helper projects this complete incoming word to its low-byte sample. */
extern u8 func_80052A68(u8 *, u32, u32);
extern s32 func_80053EB8(u8 *);
extern void func_80056A98(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32), func_8005B7CC(u32, u32, u32);
extern void func_8005B908(u8 *), func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern s32 func_8005C7A0(u32);
extern void func_800AB620(s32);
extern u32 func_800B1128(u32);
void func_8003C46C(u8 *input)
{
    u8 *actor = input;
    u8 *scratch;
    u32 move_flag;
    u32 distance;
    u32 paired_offset;
    u32 actor_mark;
    s32 raw_phase_x;
    s32 raw_phase_z;
    s32 chosen_delay;
    u8 *phase_reference;
    register u32 phase_scale __asm__("$5");
    u32 square_z;
    s32 movement_x;
    s32 fallback_x;
    s32 advanced_x;
    s32 signed_x;
    s32 move_dx;
    s32 goal_coordinate;
    s32 goal_x, goal_z;
    s32 move_dz;
    s32 later_goal_coordinate;
    s32 absolute_point_x;
    register u32 square_x __asm__("$5");
    register s32 alignment_ok __asm__("$2");
    u8 *move_actor;
    s32 lateral_jitter;
    s32 corrected_rotation;
    s32 current_rotation;
    s32 delay_base;
    s32 recovery_rotation;
    s32 delta_x;
    s32 delta_z;
    s32 corrected_dividend;
    s32 current_dividend;
    s32 recovery_dividend;
    u8 reverse;
    s32 side_bits;
    s32 reference_angle_ok;
    s32 current_angle_ok;
    s32 absolute_vertical;
    s32 delay_penalty;
    s32 lowered_height;
    u32 initial_height;
    u32 phase_word;
    s32 target_x;
    u32 later_difference;
    u32 release_difference;
    u32 reference_difference;
    u32 current_difference;
    u32 aim_difference;
    u32 target_difference;
    u32 speed;
    register s32 heading __asm__("$20");
    register u32 sample __asm__("$22");
    s32 span;
    u8 reference_angle;
    u8 actor_angle;
    u8 current_angle;
    u8 release_angle;
    u8 actor_angle_after_random;
    u8 target_byte;
    register s32 reference_heading __asm__("$16");
    s32 projected_heading;
    s32 projected_byte;
    s32 corrected_heading;
    s32 current_heading;
    s32 recovery_heading;
    u8 state;
    u8 speed_limit;
    u8 *projected_point;
    u8 *delay_reference;
    u8 *facing_reference;
    u8 *vertical_reference;
    u8 *target_reference;

    state = M(u8, actor, 0x397);
    scratch = (u8 *)0x1F800000;
    switch (state) {
    case 0:
        func_8005BD1C(actor);
        M(u8, actor, 0x3D1) = 1;
        func_8005C2AC(actor, 0x53, 0, M(u8, actor, 0x3AA), (s32) M(u8, actor, 0x3AC));
        initial_height = M(u16, scratch, 0xF2);
        phase_word = M(u16, scratch, 0x31C);

        lowered_height = initial_height - 0x80;
        M(u16, scratch, 0x0F2) = lowered_height;
        if ((s16)phase_word == 1) {
            M(u8, actor, 0x396) = 1;
            M(u8, actor, 0x397) = 0U;
            func_8005B908(actor);
        } else if ((s16)load_half(scratch+0x58) < (s16) lowered_height) {
            raw_phase_x = func_8001E694(M(u8, P, 0x3A4), 0xC0U);
            phase_scale = 192;
            phase_reference = P;
            __asm__("" : : "r"(phase_scale));
            movement_x = (u32)raw_phase_x << 16;

            movement_x >>= 16;
            func_80038F18(actor, movement_x, (s16)func_8001E5A4(M(u8, phase_reference, 0x3A4), phase_scale), 1);
            func_8005B908(actor);
            facing_reference = P;
            if ((func_800434D4(actor, func_8005B36C(M(s16, actor, 0x2), M(s16, actor, 0x6), M(s16, facing_reference, 0x2), M(s16, facing_reference, 0x6)) & 0xFF) == 0) && (!(func_80053EB8(actor) & 0xFF) || (M(s16, P, 0x3DC) != 0))) {
                M(u8, actor, 0x396) = 1;
                goto reset_substate;
            }
        } else {
        case 1:
            heading = func_8005B36C(M(s16, actor, 0x2), M(s16, actor, 0x6), (s16)load_half(scratch+0x40), (s16)load_half(scratch+0x70));

            target_reference = P;
            reference_heading = func_8005B36C(M(s16, actor, 0x2), M(s16, actor, 0x6), M(s16, target_reference, 0x2), M(s16, target_reference, 0x6));
            __asm__("" : : "r"(reference_heading));
            target_x = (s16)load_half(scratch+0x40);
            if (M(u8, actor, 0x399) != 0) {
                if (-target_x < 0x3321) {
                    goto check_aim;
                }
                goto check_reference;
            }
            if (target_x >= 0x3321) {
check_reference:
                reference_angle = M(u8, P, 0x3A4);
                reference_difference = (reference_angle - reference_heading) & 0xFF;
                if (reference_difference >= 0x81U) {
                    reference_angle_ok = ((reference_heading - reference_angle) & 0xFF) < 0x60;
                } else {
                    reference_angle_ok = (s32) reference_difference < 0x60;
                }
                if (reference_angle_ok != 0) {
                    goto check_aim;
                }
                goto alignment_failed;
            }
check_aim:
            actor_angle = M(u8, actor, 0x3AA);
            current_difference = (heading - actor_angle) & 0xFF;
            if (current_difference >= 0x81U) {
                current_angle_ok = ((actor_angle - heading) & 0xFF) < 0x31;
            } else {
                current_angle_ok = (s32) current_difference < 0x31;
            }
            if (current_angle_ok == 0) goto alignment_failed;
            aim_difference = (reference_heading - heading) & 255;
            if (aim_difference >= 129U) {
                alignment_ok = (s32)((heading - reference_heading) & 255) < 80;

                if (!alignment_ok) goto alignment_failed;
                goto aligned;
            }
            alignment_ok = (s32)aim_difference < 80;

            if (alignment_ok) goto aligned;
alignment_failed:
            actor_mark = M(u8, actor, 0x38D);
            paired_offset = M(u8, actor, 0x399) * 2;

            if (actor_mark == *(u8 *)((u32)scratch + paired_offset + 0x31E)) {
                move_actor = actor;
                move_dz = 0;
                move_flag = 0;
                move_dx = 0;
                M(u16, scratch, 0x0F2) = -(s32)(((((u32) *(u32 *)(D_8010C330 + M(u8, actor, 0x392) * 12 + M(u8, actor, 0x398) * 264) >> 0xB) & 0x7F) + 0x64) * 256U) / 180;
                goto move;
            } else {
leave_action:
                M(u8, actor, 0x396) = 0xE;
                M(u8, actor, 0x397) = 0x50U;
            }
            goto move_velocity;
aligned:
            signed_x = M(s16, actor, 0x2);

            if (M(u8, actor, 0x399) != 0) {
                if (-signed_x < 0x1001) {
                    goto other_heading;
                }
                goto goal_heading;
            }
            if (signed_x >= 0x1001) {
goal_heading:
                goal_x = M(s16, actor, 2);
                goal_z = M(s16, actor, 6);
                goal_coordinate = -0x3320;
                if (M(u8, actor, 0x399) == 0) {
                    goal_coordinate = 0x3320;
                }
                heading = func_8005B36C(goal_x, goal_z, goal_coordinate, 0);

            } else {
other_heading:
                heading = func_80033B88(actor);

            }

            current_angle = M(u8, actor, 0x3AA);
            target_difference = (heading - current_angle) & 0xFF;
            if (target_difference >= 0x81U) {
                if (((current_angle - heading) & 0xFF) < 0x11) {
                    goto close_facing;
                }
                goto side_from_angle;
            }
            if ((s32) target_difference < 0x11) {
close_facing:
                side_bits = (u32) *(u32 *)(D_8010C330 + M(u8, actor, 0x392) * 12 + M(u8, actor, 0x398) * 264) >> 4;

                reverse = side_bits & 1;
            } else {
side_from_angle:
                side_bits = (u32) ((heading - M(u8, P, 0x3A4)) & 0xFF) < 0x81U;

                reverse = side_bits;
            }
            heading = func_8005B7CC(heading & 0xFF, M(u8, actor, 0x3AA), 0x10);
            __asm__("" : "=r"(heading) : "0"(heading));
            target_byte = heading & 0xFF;
            func_8005C2AC(actor, 0x53, 0, target_byte, reverse);
            __asm__("" : : "r"(target_byte));
            sample = 5;
            __asm__("" : "=r"(sample) : "0"(sample));
            projected_point = (u8 *)(sample * 2);

            projected_point = (u8 *)((u32)projected_point + (u32)scratch);
            projected_heading = func_8005B36C((s16)load_half(scratch+0xF0), (s16)load_half(scratch+0xF4), M(s16, projected_point, 0x36), M(s16, projected_point, 0x66));
            delta_x = (s16)load_half_staged(scratch+0xF0) - M(s16, projected_point, 0x36);
            square_x = (u32)delta_x * (u32)delta_x;
            delta_z = (s16)load_half_staged(scratch+0xF4) - M(s16, projected_point, 0x66);
            square_z = (u32)delta_z * (u32)delta_z;
            __asm__("" : : "r"(square_z));
            distance = func_800B1128((u32)square_x + square_z);

            span = sample + 1;

            speed = distance / (u32)span;

            speed_limit = M(u8, actor, 0x3B4);
            if (speed_limit < speed) {
                speed = (u32) speed_limit;
            }
            projected_byte = projected_heading & 0xFF;
            M(s16, actor, 0x3CA) = func_8001E694(projected_byte, speed);
            M(s16, actor, 0x3CE) = func_8001E5A4(projected_byte, speed);
            M(u16, scratch, 0x0F0) += M(s16, actor, 0x3CA) * span;
            M(u16, scratch, 0x0F4) += M(s16, actor, 0x3CE) * span;
            if (!(func_80052A68(actor, sample, 0x24000) & 0xFF) && (func_8003CEE4(actor, sample, 1, 0, 0x9000) & 0xFF)) {
                func_8005BA30(actor, 0x53, 0);
                M(u8, actor, 0x3D1) = 3;

                M(u8, actor, 0x3AC) = (u8) reverse;
                corrected_heading = func_8005B7CC(target_byte, M(u8, actor, 0x3AA), 0xC);
                corrected_rotation = 0x1C0 - (corrected_heading & 0xFF);
                corrected_dividend = corrected_rotation;
                M(u8, actor, 0x3AA) = corrected_heading;
                if (corrected_rotation < 0) {
                    corrected_dividend = corrected_rotation + 0xFF;
                }
                M(s16, actor, 0x26) = (s16) ((corrected_rotation - ((corrected_dividend >> 8) << 8)) * 0x10);
                M(u8, actor, 0x397) = 2U;
                M(u8, actor, 0x3AB) = heading;
                M(s16, actor, 0x2) = (s16) ((u16) M(s16, actor, 0x2) + (u16) M(s16, actor, 0x3CA));
                M(s16, actor, 0x6) = (s16) ((u16) M(s16, actor, 0x6) + (u16) M(s16, actor, 0x3CE));
            } else {
                vertical_reference = P;
                absolute_vertical = M(s32, vertical_reference, 0xC);
                if (absolute_vertical < 0) {
                    absolute_vertical = (s32)(0U - (u32)absolute_vertical);
                }
                if (absolute_vertical >= 0xD) {
                    absolute_point_x = (s16)load_half(scratch+0x46);
                    if (absolute_point_x < 0) {
                        absolute_point_x = -absolute_point_x;
                    }
                    if (absolute_point_x < 0x3301) {
                        raw_phase_x = func_8001E694(M(u8, vertical_reference, 0x3A4), 0xC0U);
                        phase_scale = 192;
                        phase_reference = P;
                        __asm__("" : : "r"(phase_scale), "r"(phase_reference));
                        fallback_x = (u32)raw_phase_x << 16;

                        fallback_x >>= 16;
                        raw_phase_z = func_8001E5A4(M(u8, phase_reference, 0x3A4), phase_scale);
                        move_actor = actor;
                        {
                            s32 staged_x = fallback_x;

                            move_dx = staged_x;
                        }
                        move_dz = (s16)raw_phase_z;
                        move_flag = 1;
                        goto move;
                    }
                    goto leave_action;
                }
                goto leave_action;
            }

            goto approach_done;
move:
            {
                s32 move_x = move_dx;
                s32 move_z = move_dz;
                u32 move_mode = move_flag;

                func_80038F18(move_actor, move_x, move_z, move_mode);
            }
move_velocity:
            func_8005B908(actor);
            approach_done:;
        }
        break;
    case 2:
        func_8005BD1C(actor);
        current_heading = func_8005B7CC(M(u8, actor, 0x3AB), M(u8, actor, 0x3AA), 0xC);
        current_rotation = 0x1C0 - (current_heading & 0xFF);
        current_dividend = current_rotation;
        M(u8, actor, 0x3AA) = current_heading;
        if (current_rotation < 0) {
            current_dividend = current_rotation + 0xFF;
        }
        M(s16, actor, 0x26) = (s16) ((current_rotation - ((current_dividend >> 8) << 8)) * 0x10);
        M(s16, actor, 0x2) = (s16) ((u16) M(s16, actor, 0x2) + (u16) M(s16, actor, 0x3CA));
        M(s16, actor, 0x6) = (s16) ((u16) M(s16, actor, 0x6) + (u16) M(s16, actor, 0x3CE));
        if ((u8) M(u8, actor, 0x390) >= 5U) {
            M(u8, actor, 0x397) = (u8) (M(u8, actor, 0x397) + 1);
            if (func_8003D274(actor, 1, 1) & 0xFF) {
                goal_x = M(s16, actor, 2);
                goal_z = M(s16, actor, 6);
                later_goal_coordinate = -0x3320;
                if (M(u8, actor, 0x399) == 0) {
                    later_goal_coordinate = 0x3320;
                }
                heading = func_8005B36C(goal_x, goal_z, later_goal_coordinate, 0);

                advanced_x = M(s16, actor, 0x2);

                if (M(u8, actor, 0x399) != 0) {
                    if (-advanced_x < 0x1001) {
                        goto lob_release;
                    }
                    goto can_release;
                }
                if (advanced_x >= 0x1001) {
can_release:
                    release_angle = M(u8, actor, 0x3AA);
                    release_difference = (heading - release_angle) & 0xFF;
                    if (release_difference >= 0x81U) {
                        if (((release_angle - heading) & 0xFF) < 0x41) {
                            goto apply_release;
                        }
                        goto lob_release;
                    }
                    if ((s32) release_difference < 0x41) {
apply_release:
                        M(s16, actor, 0x3C2) = (s16) (func_80034734(actor) & 0xFF);
                        if (func_8001E6B8(4) != 0) {
                            M(s16, actor, 0x3C4) = 0;
                        } else {
                            M(s16, actor, 0x3C4) = 1;
                        }
                        M(s16, actor, 0x3C6) = 0;
                        M(u8, actor, 0x3B1) = 0;
                        func_80034ACC(actor);
                    } else {
                        goto lob_release;
                    }
                } else {
lob_release:
                    heading = func_8005B7CC(func_80033B88(actor) & 0xFF, M(u8, actor, 0x3AA), 0x34);

                    lateral_jitter = (s16)func_8005C7A0(8) + 0x70;
                    func_8004B0F0(actor, heading & 0xFF, lateral_jitter, (s16)func_8005C7A0(4) + 0x1C);
                }
                M(s16, P, 0x3CA) = (s16) ((u32) ((heading - M(u8, actor, 0x3AA)) & 0xFF) < 0x81U);
                delay_reference = P;
                delay_base = 9 - func_8001E6B8(3);
                actor_angle_after_random = M(u8, actor, 0x3AA);
                later_difference = (actor_angle_after_random - heading) & 0xFF;
                if (later_difference >= 0x81U) {
                    delay_penalty = (s32) ((heading - actor_angle_after_random) & 0xFF) >> 6;
                } else {
                    delay_penalty = (s32) later_difference >> 6;
                }
                chosen_delay = delay_base - delay_penalty;
                __asm__("" : : "r"(chosen_delay));
                M(s16, delay_reference, 0x3C8) = (s16)chosen_delay;
                M(u8, actor, 0x3AB) = heading;
                M(u8, P, 0x396) = 4;
                M(s16, P, 0x3BC) = 1;
                M(u8, P, 0x3B2) = 8;
                func_800AB620(0x507);
                func_8004B278();
                {
                    register u32 first_coord __asm__("$7");
                    u32 current_side;
                    register u32 second_coord __asm__("$3");
                    first_coord = M(u16, scratch, 0x2B4);
                    __asm__("" : : "r"(first_coord));
                    current_side = M(u8, actor, 0x399);
                    second_coord = M(u16, scratch, 0x2B6);
                    __asm__("" : "=r"(current_side) : "0"(current_side), "r"(second_coord));
                    M(u16, scratch, 0x31C) = (current_side ^ 1) & 255;
                    func_80049A94(actor, 1, 1, (s16)first_coord, (s16)second_coord);
                }
                func_80056A98(actor);
            }
        }
        break;
    case 3:
        func_8005BD1C(actor);
        recovery_heading = func_8005B7CC(M(u8, actor, 0x3AB), M(u8, actor, 0x3AA), 4);
        recovery_rotation = 0x1C0 - (recovery_heading & 0xFF);
        recovery_dividend = recovery_rotation;
        M(u8, actor, 0x3AA) = recovery_heading;
        if (recovery_rotation < 0) {
            recovery_dividend = recovery_rotation + 0xFF;
        }
        M(s16, actor, 0x26) = (s16) ((recovery_rotation - ((recovery_dividend >> 8) << 8)) * 0x10);
        if (M(u8, actor, 0x390) == 0) {
            func_8005BA30(actor, 0xF, 0x27);
            M(u8, actor, 0x397) = (u8) (M(u8, actor, 0x397) + 1);
        }
        break;
    case 4:
        func_8005BD1C(actor);
        if (M(u8, actor, 0x390) == 0x2B) {
            M(u8, actor, 0x396) = 0;
            goto reset_substate;
        }
        break;
    }
    goto finish;
reset_substate:
    M(u8, actor, 0x397) = 0;
finish:
    func_800498AC(actor);
}
