#include "common.h"
/* Existing aligned guest actor/scratch access views; no data is allocated. */
#define FIELD(T,P,O) (*(T *)((u8 *)(P)+(O)))
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32);
extern s32 func_800434D4(u8 *,u32);
extern void func_800479B8(u8 *,u32),func_80048D94(u8 *,u32,u32,u32),func_80049F90(u8 *);
extern s32 func_800551C8(u8 *),func_8005CE14(u32);
extern u32 func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32),func_800B1128(u32),func_8005BD1C(u8 *);
extern void func_8005B908(u8 *),func_8005BA30(u8 *,u32,u32),func_8005BA78(u8 *,u32,u32);
extern u8 D_800FF748[];

/* GNU expression macro for the four actual scratch geometry calls below.
* Inputs are initialized full words before their signed low-half projection.
* Call sites pass stable pointer locals and literal offsets. */
#define SCRATCH_HEADING(record, page, x_offset, z_offset) \
({ \
    s32 actor_x = FIELD(s16, record, 2); \
    u32 raw_x = FIELD(u16, page, x_offset); \
    s32 actor_z = FIELD(s16, record, 6); \
    u32 raw_z = FIELD(u16, page, z_offset); \
    __asm__("" : : "r"(actor_x), "r"(raw_x), "r"(actor_z), "r"(raw_z)); \
    (s32)func_8005B36C(actor_x, actor_z, (s16)raw_x, (s16)raw_z); \
})

/* Word arithmetic preserves native wrapping products and sums. Signed-half
* projections occur only at the observed coordinate consumers. Initialized
* empty handoffs and scheduling boundaries retain measured old-GCC behavior. */
void func_800442C4(u8 *actor) {
    s32 projection_strength;
    u32 geometry_x_or_square;
    u32 geometry_word;

    s32 actor_x3;
    s32 actor_x4;

    u32 target_z_word;
    s32 z_magnitude;
    s32 side_phase;
    u32 goal_or_z_square;

    s32 target_phase;
    s32 reference_phase;

    register s32 projection_z_or_offset __asm__("$5");
    u32 special_target;

    s32 reference_near;
    s32 facing_near;
    u32 positive_limit_raw;
    u32 negative_limit_raw;
    u32 target_x_word;
    u32 distance;
    u32 reference_delta3;
    u32 facing_delta3;
    u32 reference_delta;
    u32 countdown;
    u32 side_delta;
    u8 entry_identifier;
    u8 reference_facing;
    u8 current_facing;
    u8 actor_facing;
    register u32 projection_phase __asm__("$16");
    u8 action_count;
    u32 state;
    register u32 work_word __asm__("$2");
    u8 *companion;

    u8 *player_base;
    register u8 *scratch_base __asm__("$21");
    u8 *end_record;
    u8 *scratch = (u8 *)0x1F800000;

    func_8005BD1C(actor);
    player_base = D_800FF748;
    __asm__("" : : "r"(player_base));
    scratch_base = (u8 *)0x1F800000;
    entry_identifier = FIELD(u8, actor, 0x38D);
    if (entry_identifier == FIELD(u8, scratch, 0x2A9)) {
        end_record = actor;
        FIELD(u8, end_record, 0x396) = 27;
        FIELD(u8, end_record, 0x397) = 1;
        goto finish;
    }

    if (!(FIELD(u16, actor, 0x3D4) & FIELD(u16, scratch, 0x26 + FIELD(u8, actor, 0x398) * 2))) goto reject;
    {
        u32 expected_mode = 1;
        __asm__("" : "=r"(expected_mode) : "0"(expected_mode));
        if (FIELD(u8, scratch, 0x29A) != expected_mode) goto reject;
    }
    if (FIELD(u8, scratch, 0x2FC) == 0) goto accepted;
reject:
    if (FIELD(u16, actor, 0x38E) == 1) FIELD(u8, actor, 0x396) = 0;
    else FIELD(u8, actor, 0x396) = 1;
    FIELD(u8, actor, 0x397) = 0;
    goto prepare_finish;
accepted:
    if (entry_identifier != FIELD(u8, scratch, 0x31F + FIELD(u8, actor, 0x399) * 2)) {
        end_record = actor;
        FIELD(u8, end_record, 0x396) = 1;
        __asm__("");
        FIELD(u8, end_record, 0x397) = 0;
        goto finish;
    }
    {
        FIELD(u8, actor, 0x3A7) = 1;
        FIELD(u8, actor, 0x3D1) = 2;
        FIELD(u16, actor, 0x3AE) = (u16) (FIELD(u16, actor, 0x3AE) - 1);
        {
            u32 active = FIELD(u8, scratch, 0x2A9);
            u8 *projection_other = FIELD(u8 *, scratch, 0x2F4);
            if (active != 0) {
                projection_phase = FIELD(u8, projection_other, 0x3A8);
                {
                    s32 projected = func_8001E694(projection_phase, 0x800);
                    target_x_word = FIELD(u16, scratch, 0x3C) + projected;
                }
                special_target = 0;
                {
                    s32 projected = func_8001E5A4(projection_phase, 0x800);
                    target_z_word = FIELD(u16, scratch, 0x6C) + projected;
                }
            } else {
                special_target = 0;

                if (FIELD(s16, scratch, 0x31C) < 8) {
                    special_target = 1;
                    __asm__("" : : "r"(special_target));
                }
                __asm__("" : "=r"(scratch_base) : "0"(scratch_base));
                if ((FIELD(s32, scratch_base, 0x2B0) == 1) && (goal_or_z_square = 0x3320, ((FIELD(s16, FIELD(u8 *, scratch_base, 0x2F4), 0x3CC) < 2) == 0))) {
                    target_x_word = FIELD(u16, scratch_base, 0xFE);
                    target_z_word = FIELD(u16, scratch_base, 0x100);
                } else {
                    target_x_word = FIELD(u16, scratch_base, 0x46);
                    target_z_word = FIELD(u16, scratch_base, 0x76);
                    __asm__("");
                    goal_or_z_square = 0x3320;
                }
                __asm__("");
                work_word = (u32)target_x_word << 16;
                projection_strength = (s32)work_word >> 16;
                work_word = (u32)target_z_word << 16;
                projection_z_or_offset = (s32)work_word >> 16;
                if (FIELD(u8, actor, 0x399) == 0) {
                    goal_or_z_square = -0x3320;
                }
                projection_phase = (s32)func_8005B36C(projection_strength, projection_z_or_offset, (s32)goal_or_z_square, 0);
                if (FIELD(u8, actor, 0x399) != 0) {
                    work_word = 0U - (u32)projection_strength;
                    work_word = (s32)work_word < -0x23E2;
                    if (work_word) { projection_strength = 0x300; goto projection_strength_ready; }
                    __asm__("" : : "r"(target_x_word));
                    projection_strength = 0x800;
                    goto projection_strength_ready;
                }
                work_word = projection_strength < -0x23E2;
                projection_strength = 0x300;
                if (!work_word) projection_strength = 0x800;
            projection_strength_ready:

                projection_phase = projection_phase & 0xFF;
                target_x_word = target_x_word + func_8001E694(projection_phase, projection_strength);
                target_z_word = target_z_word + func_8001E5A4(projection_phase, projection_strength);
            }
        }
        if (!(special_target & 0xFF) && (func_800551C8(actor) != 0)) {
            end_record = actor;
            FIELD(u8, end_record, 0x396) = 0xF;
            FIELD(u8, end_record, 0x397) = 0U;
            goto finish;
        } else {
            companion = player_base + (((((u32)func_8005CE14(FIELD(u8, actor, 0x38D)) & 0xFF) % 24U) & 0xFF) * 0x3E8);
            if (FIELD(u8, scratch_base, 0x2A9) != 0) {
                z_magnitude = (s16)target_z_word;
                if (z_magnitude < 0) {
                    z_magnitude = -z_magnitude;
                }
                if (z_magnitude < 0xCB6) {
                    work_word = FIELD(u8, actor, 0x399);
                    __asm__("");
                    geometry_x_or_square = (u32)FIELD(s16, companion, 2);
                    projection_z_or_offset = (s32)geometry_x_or_square - 0x3320;
                    if (work_word == 0) projection_z_or_offset = (s32)geometry_x_or_square + 0x3320;
                    __asm__("" : "=r"(geometry_x_or_square) : "0"(geometry_x_or_square) : "memory");
                    work_word = (u32)FIELD(s16, companion, 6);
                    goal_or_z_square = work_word * work_word;
                    geometry_word = FIELD(u8, actor, 0x399);
                    work_word = geometry_x_or_square - 0x3320U;
                    if (geometry_word == 0) {
                        work_word = geometry_x_or_square + 0x3320U;
                        geometry_word = (u32)projection_z_or_offset * work_word + goal_or_z_square;

                        if ((s32)geometry_word <= 0x18FFFF) goto clamp_target;
                        goto geometry_ready;
                    }
                    geometry_word = (u32)projection_z_or_offset * work_word + goal_or_z_square;
                    if ((s32)geometry_word > 0x18FFFF) goto geometry_ready;
                clamp_target:
                    work_word = (u32)target_x_word << 16;
                    if (((s32)work_word >> 16) >= 0x25E3) {
                        positive_limit_raw = FIELD(u16, scratch_base, 0x36);
                        __asm__("" : : "r"(positive_limit_raw));
                        target_x_word = 0x25E2;
                        if ((s16)positive_limit_raw >= 0x25E2) target_x_word = positive_limit_raw;
                    }
                    work_word = (u32)target_x_word << 16;
                    if (((s32)work_word >> 16) < -0x25E2) {
                        negative_limit_raw = FIELD(u16, scratch_base, 0x36);
                        __asm__("" : : "r"(negative_limit_raw));
                        target_x_word = (u32)-0x25E2;
                        if ((s16)negative_limit_raw < -0x25E2) target_x_word = negative_limit_raw;
                    }
                }
            }
        geometry_ready:
            reference_phase = SCRATCH_HEADING(actor, scratch_base, 0x3E, 0x6E);
            target_phase = (s32)func_8005B36C(FIELD(s16, actor, 0x2), FIELD(s16, actor, 0x6), (s16)target_x_word, (s16)target_z_word);
            geometry_word = (u32)FIELD(s16, actor, 0x2);
            geometry_word -= (s16)target_x_word;
            {
                geometry_x_or_square = geometry_word * geometry_word;
                geometry_word = (u32)FIELD(s16, actor, 0x6);
                geometry_word -= (s16)target_z_word;
                geometry_word = geometry_word * geometry_word;
                distance = func_800B1128(geometry_x_or_square + geometry_word) & 0xFFC0;
            }
            state = FIELD(u8, actor, 0x397);
            switch (state) {
            case 0:
                FIELD(u8, actor, 0x397) = (u8) (FIELD(u8, actor, 0x397) + 1);
                /* fallthrough */
            case 1:
                if (special_target & 255) {
                    u32 raw_count = FIELD(u16, scratch_base, 0x31C);
                    __asm__("" : : "r"(raw_count));
                    if ((s16)raw_count >= 2) {
                        s32 angle = SCRATCH_HEADING(actor, scratch_base, 0xF8, 0xFC);
                        if ((u32)((angle - FIELD(u8,actor,0x3AA)) & 255) >= 129U) {
                            angle = SCRATCH_HEADING(actor, scratch_base, 0xF8, 0xFC);
                            if (((FIELD(u8,actor,0x3AA) - angle) & 255) < 64) goto special_done;
                            goto change_animation;
                        }
                        angle = SCRATCH_HEADING(actor, scratch_base, 0xF8, 0xFC);
                        if (((angle - FIELD(u8,actor,0x3AA)) & 255) < 64) goto special_done;
                    change_animation:
                        if (FIELD(u16,actor,0x38E) != 1) func_8005BA30(actor,1,0);
                    }
                special_done:
                    func_80049F90(actor);
                    end_record = actor;
                    goto update_heading;
                }
                if (distance < 128U) {
                    if (FIELD(u16, actor, 0x38E) != 1) func_8005BA30(actor, 1, 0);
                    FIELD(u8, actor, 0x3B0) = 4;
                    work_word = 2;
                    goto publish_state;
                }
                func_80048D94(actor, target_phase & 255, reference_phase & 255, distance);
                if (FIELD(u8, actor, 0x39A) && FIELD(u8, scratch_base, 0x328) == 0) goto state_exit;
                if (distance > 0x400000U) { work_word = 3; goto publish_state; }
                reference_facing = FIELD(u8, FIELD(u8 *, scratch_base, 0x2F4), 0x3A8);
                reference_delta = (reference_phase - reference_facing) & 255;
                if (reference_delta >= 129U) {
                    if (((reference_facing - reference_phase) & 255) < 81) { work_word = 3; goto publish_state; }
                    __asm__("");
                    end_record = actor;
                    goto update_heading;
                }
                if ((s32)reference_delta < 81) FIELD(u8, actor, 0x397) = 3;
                goto state_exit;
            case 2:
                FIELD(u8, actor, 0x3AA) = func_8005B7CC(reference_phase & 255, FIELD(u8, actor, 0x3AA), 16);
                countdown = FIELD(u32, actor, 0x3A0);
                if (countdown < 19U) FIELD(u32, actor, 0x3A0) = 0;
                else FIELD(u32, actor, 0x3A0) = countdown - 18U;
                action_count = FIELD(u8, actor, 0x3B0);
                if (action_count != 0) { FIELD(u8, actor, 0x3B0) = action_count - 1; goto state_exit; }
                end_record = actor;
                if (distance < 257U) goto update_heading;
                if (special_target & 255) goto update_heading;
                work_word = 1;
                __asm__("");
                goto publish_state;
            case 3:
                FIELD(u16, actor, 0x3AE) = (u16) (FIELD(u16, actor, 0x3AE) - 2);
                FIELD(u16, scratch_base, 0xF8) = target_x_word;
                if (FIELD(u8, scratch_base, 0x2A9) != 0) {
                    side_phase = FIELD(u8, actor, 0x399) << 7;
                    side_delta = (target_phase - side_phase) & 0xFF;
                    if (side_delta >= 0x81U) {
                        if (((side_phase - target_phase) & 0xFF) < 0x70) {
                            FIELD(u16, scratch_base, 0xFC) = (u16) target_z_word;
                        } else {
                            goto adjust_target_z;
                        }
                    } else {
                        if ((s32) side_delta >= 0x70) {
                        adjust_target_z:
                            work_word = (u32)target_z_word << 16;
                            if ((s32)work_word > 0) {
                                target_z_word -= 0x200;
                            } else {
                                target_z_word += 0x200;
                            }
                        }
                        goto store_target_z;
                    }
                } else {
                store_target_z:
                    FIELD(u16, scratch_base, 0xFC) = (u16) target_z_word;
                }
                func_800479B8(actor, 1);
                if (distance < 0x200U) {
                    current_facing = FIELD(u8, FIELD(u8 *, scratch_base, 0x2F4), 0x3A8);
                    reference_delta3 = (reference_phase - current_facing) & 0xFF;
                    if (reference_delta3 >= 0x81U) {
                        reference_near = ((current_facing - reference_phase) & 0xFF) < 0x68;
                    } else {
                        reference_near = (s32) reference_delta3 < 0x68;
                    }
                    if (reference_near != 0) {
                        actor_facing = FIELD(u8, actor, 0x3AA);
                        facing_delta3 = (reference_phase - actor_facing) & 0xFF;
                        if (facing_delta3 >= 0x81U) {
                            facing_near = ((actor_facing - reference_phase) & 0xFF) < 0x58;
                        } else {
                            facing_near = (s32) facing_delta3 < 0x58;
                        }
                        if (facing_near != 0) {
                            actor_x3 = FIELD(s16, actor, 0x2);
                            if (FIELD(u8, actor, 0x399) != 0) {
                                if (-actor_x3 < 0x3220) {

                                } else {
                                    goto start_animation;
                                }
                            } else if (actor_x3 >= 0x3220) {
                                goto start_animation;
                            }
                        } else {
                            goto start_animation;
                        }
                    } else {
                    start_animation:
                        func_8005BA78(actor, 0x26, FIELD(u8, actor, 0x390));
                        FIELD(u8, actor, 0x397) = 4U;
                        FIELD(u8, actor, 0x3D0) = 0xAU;
                        FIELD(u32, actor, 0x3A0) = 0x30U;
                    }
                }
                break;
            case 4:
                func_80048D94(actor, FIELD(u8, actor, 0x3A4), reference_phase & 255, 255);
                if (FIELD(u8, actor, 0x3D0) == 0) { work_word = 1; goto publish_state; }
                actor_x4 = FIELD(s16, actor, 0x2);
                if (FIELD(u8, actor, 0x399) != 0) {
                    if (-actor_x4 >= 0x3220) { work_word = 1; goto publish_state; }
                    end_record = actor;
                    goto update_heading;
                }
                end_record = actor;
                if (actor_x4 < 0x3220) goto update_heading;
                work_word = 1;
            publish_state:
                __asm__("");
                FIELD(u8, actor, 0x397) = work_word;
                break;
            default:
                break;
            }
        state_exit:
            end_record = actor;
        update_heading:
            func_800434D4(end_record, reference_phase & 0xFF);
        }
    }
prepare_finish:
    end_record = actor;
finish:
    func_8005B908(end_record);
}
