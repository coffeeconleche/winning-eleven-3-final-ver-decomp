#include "common.h"
/* Partial aligned PS1 memory views; complete record and table layouts remain
* unknown. Products and position updates use defined unsigned word wrapping.
* Matching bindings and empty identities constrain initialized values which
* the native code actually consumes. Page values below are the real temporary
* addresses 0x80110000 + record_offset, followed immediately by the ordinary
* word load at -0x3CD0. Their $1 lifetime ends before any other address macro.
* Ordinary divisions are retained; no scalar-union arithmetic is used. */
#define M(t, p, o) (*(t *)((u32)(p) + (o)))
#define P M(u8 *, scratch, 0x2F4)
#define SQUARE(v) ((u32)(v) * (u32)(v))
extern s32 func_8001E6B8(s32);
extern void func_80045504(u8 *, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern void func_800676C4(u32, s16, s16, u8);
extern u32 func_80067860(u32, s32, s32, u32, u32, u32);
extern u8 D_800C6AE4[], D_800C6BF0[], D_800FF748[];
extern u8 D_8010C328[], D_8010C32B[];

void func_80023078(u8 *actor) {
    register u32 table_id __asm__("$3");
    u32 angle_result;
    s32 parameter_input;
    s32 other_x;
    s32 other_z;
    s32 actor_x;
    s32 actor_z;
    u32 square_x;
    u32 square_z;
    s32 dx;
    s32 dz;
    s32 saved_dx;
    s32 saved_dz;
    s32 heading_delta;
    s32 motion_state;
    s32 heading_delta2;
    s32 next_action;
    register u8 *call_actor __asm__("$4");
    register u32 call_mode __asm__("$5");
    u32 distance;
    u32 facing_delta;
    u32 actor_role;
    u32 heading;
    u32 side_index;
    u32 other_heading;
    s32 parameter_base;
    u32 animation_frame;
    u32 control;
    u32 role_byte;
    u32 next_heading;
    u32 next_heading2;
    u32 stage;
    u32 role;
    u32 selected_id;
    u32 parameter;
    u8 *reference;
    u8 *other;
    u8 *candidate;
    u8 *reference0;
    u8 *reference1;
    u8 *reference2;

    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;

    stage = M(u8, actor, 0x397);
    M(u8, actor, 0x3A7) = 1;
    switch (stage) {
    case 0:
        M(s16, actor, 0x4) = 0;
        M(u8, actor, 0x3AC) = 0;
        if (M(u16, actor, 0x38E) != 1) {
            func_8005BA30(actor, 1, 0);
        }
        M(u32, actor, 0x3A0) = 0;
        M(u32, actor, 0x8) = 0;
        M(u32, actor, 0x10) = 0;
        M(u8, actor, 0x3D0) = 4U;
        parameter_input = M(s16, actor, 0x3AE);
        parameter_base = M(u8, D_800C6AE4, (((u32) M(u32, D_8010C328, ((M(u8, actor, 0x398) * 0x108) + (M(u8, actor, 0x392) * 0xC))) >> 0x14) & 0xF)) + 0x35;
        M(u8, actor, 0x3B4) = parameter_base;
        if (parameter_input <= 0) {
            M(s16, actor, 0x3AE) = 0;
            M(u8, actor, 0x3B5) = 0x1CU;
            M(u8, actor, 0x3B4) = (u8) (M(u8, actor, 0x3B4) - 4);
        } else {
            if (parameter_input < 0xFA0) {
                M(u8, actor, 0x3B4) = (u8) (parameter_base - ((0xFA0 - parameter_input) / 1000));
                parameter = ((0xFA0 - M(s16, actor, 0x3AE)) / 400) + 0x12;
            } else {
                parameter = 0x12;
            }
            M(u8, actor, 0x3B5) = parameter;
        }
        {
            u32 first = actor[0x392];
            u32 side = actor[0x398];
            u32 offset;
            u32 second;
            register u32 page __asm__("$1");
            u32 skill;
            u32 stamina;
            offset = first * 12U;
            second = side * 264U;
            offset += second;
            __asm__("");
            page = 0x80110000U;
            __asm__("" : "=r"(page) : "0"(page));
            page += offset;

            skill = *(u32 *)(page - 0x3CD0U);
            stamina = actor[0x3B5];
            actor[0x3B5] = stamina - D_800C6BF0[(skill & 15U)*2U];
        }
        {
            u32 role = scratch[0x2A8];

            angle_result = role;
        }
        role = M(u8, actor, 0x38D);
        if (role == angle_result) {
            u32 parameter;
            call_actor = actor;
            call_mode = 0;
            {
                u32 first = call_actor[0x392];
                u32 side = call_actor[0x398];
                u32 offset;
                u32 second;
                register u32 page __asm__("$1");
                offset = first * 12U;
                second = side * 264U;
                offset += second;
                __asm__("");
                page = 0x80110000U;
                __asm__("" : "=r"(page) : "0"(page));
                page += offset;

                parameter = *(u32 *)(page - 0x3CD0U);
            }
            call_actor[0x3B0] = 0x5A;
            call_actor[0x397] = 2;
            call_actor[0x3AC] = (parameter >> 4) & 1;
            goto helper_ready;
        }
        if (role != scratch[0x2A9]) {
            M(u8, actor, 0x3D1) = 1;
        }
        M(u8, actor, 0x3B8) = (s8) ((M(u8, D_8010C32B, ((M(u8, actor, 0x398) * 0x108) + (M(u8, actor, 0x392) * 0xC))) & 0xF) * 0xA);
        reference0 = P;
        M(u8, actor, 0x3AB) = func_8005B36C(M(s16, actor, 0x2), M(s16, actor, 0x6), M(s16, reference0, 0x2), M(s16, reference0, 0x6));
        M(u8, actor, 0x397) = 1U;
    case 1:
        if ((M(u8, actor, 0x38D) != scratch[0x2A8]) && (((scratch[0x29A] & 0xFF) != 1) || (scratch[0x2FC] != 0))) {
            M(u8, actor, 0x396) = 1;
            M(u8, actor, 0x397) = 5U;
            func_8005B908(actor);
            return;
        }
        reference1 = P;
        angle_result = func_8005B36C(M(s16, actor, 0x2), M(s16, actor, 0x6), M(s16, reference1, 0x2), M(s16, reference1, 0x6));
        next_heading = func_8005B7CC(angle_result & 255, M(u8, actor, 0x3AA), 0x10);
        M(u8, actor, 0x3AA) = next_heading;
        M(u8, actor, 0x3A4) = next_heading;
        heading_delta = 0x1C0 - M(u8, actor, 0x3AA);
        M(u16, actor, 0x26) = (heading_delta % 256) * 16;
        if ((M(u8, actor, 0x39A) != 0) || (motion_state = M(u32, scratch, 0x2B0), (motion_state != 1)) || (side_index = M(u8, actor, 0x398), (((u8 *)((u32)scratch + side_index))[0x2CF] != motion_state)) || (M(s16, scratch, 0x31C) >= (0xA - (s32)(M(u32, D_8010C328, ((side_index * 0x108) + (M(u8, actor, 0x392) * 0xC))) >> 0x1C)))) {
            {
                u32 role = scratch[0x2A9];

                actor_role = M(u8, actor, 0x38D);
                angle_result = role;
            }
            if (actor_role != angle_result) {
                if (M(u8, actor, 0x39A) != 2) {
                    if ((actor_role != scratch[0x240]) && (actor_role != scratch[0x241])) {
                        M(u8, actor, 0x396) = 7;
                        goto reset_stage;
                    }
                    goto move_actor;
                }
                next_action = 7;
                goto set_action;
            }
            goto move_actor;
        } else {
        default:
            return;
        }
        break;
    case 2:
        func_8005BD1C(actor);
        control = M(u8, actor, 0x39A);
        if ((control != 0) || (scratch[0x28C] == 0)) {
            actor_x = M(s16, actor, 0x2);
            {
                u32 index = actor[0x399] ^ 1U;
                u8 *address;

                index *= 2U;
                address = (u8 *)((u32)scratch + index);

                table_id = address[0x31E];
            }
            other = base + (((table_id % 24U) & 255U) * 1000U);
            other_x = M(s16, other, 0x2);
            dx = actor_x - other_x;
            actor_z = M(s16, actor, 0x6);
            other_z = M(s16, other, 0x6);
            dz = actor_z - other_z;
            if (((s32)(SQUARE(dx) + SQUARE(dz))) <= 0xC3FF) {
                if (control == 0) {
                    if ((u32) ((M(u8, actor, 0x3AA) - func_8005B36C(other_x, other_z, actor_x, actor_z)) & 0xFF) >= 0x81U) {
                        if ((s32)((func_8005B36C(M(s16, other, 0x2), M(s16, other, 0x6), M(s16, actor, 0x2), M(s16, actor, 0x6)) - M(u8, actor, 0x3AA)) & 0xFF) < 0x30) {
                            goto angle_match;
                        }
                        goto reset_motion;
                    }
                    if ((s32)((M(u8, actor, 0x3AA) - func_8005B36C(M(s16, other, 0x2), M(s16, other, 0x6), M(s16, actor, 0x2), M(s16, actor, 0x6))) & 0xFF) < 0x30) {
angle_match:
                        if (M(u8, actor, 0x39A) != 0) {
                            goto try_selection;
                        }
                        goto start_animation;
                    }
                    goto reset_motion;
                }
try_selection:
                if (func_8001E6B8(2) != 0) {
                    func_80067860(M(u8, actor, 0x399), M(s16, actor, 0x2), M(s16, actor, 0x6), M(u8, actor, 0x3AA), 0x38, 0x01000000);
                    {
                        u32 index = actor[0x399];
                        register u8 *address __asm__("$2");
                        register u32 sentinel __asm__("$2");
                        __asm__("" : "=r"(index) : "0"(index));
                        index *= 2U;
                        address = (u8 *)((u32)scratch + index);

                        selected_id = address[0x322];
                        sentinel = 255;
                        __asm__("" : "=r"(selected_id) : "0"(selected_id));
                        if ((selected_id & 255) != sentinel) {
                            next_action = 5;
                            goto selected;
                        }
                    }
                }
                {
start_animation:
                    func_8005BA30(actor, 0x58, 0);
                    M(u8, actor, 0x3D0) = 4U;
                    M(u8, actor, 0x397) = 4U;
                    M(u16, actor, 0x3C6) = (u16) M(s16, actor, 0x2);
                    M(u16, actor, 0x3C8) = (u16) M(s16, actor, 0x6);
                    goto finish_setup;
                }
            }
finish_setup:
            goto reset_motion;
        }
reset_motion:
        call_actor = actor;
        angle_result = call_actor[0x3AA];
        call_mode = 0;
        M(u32, call_actor, 0x3A0) = 0;
        call_actor[0x3A4] = angle_result;
        goto helper_ready;
    case 3:
        if (M(u16, actor, 0x38E) == 0x58) {
            animation_frame = M(u8, actor, 0x390);
            if (animation_frame == 0) {
                func_8005BA30(actor, 1, 0);
                M(u8, actor, 0x397) = 2U;
            } else {
                func_8005BA30(actor, 0x58, (animation_frame - 1) & 0xFF);
            }
        } else {
            func_8005BD1C(actor);
        }
        goto move_actor;
    case 4:
        reference2 = P;
        func_800676C4(M(u8, actor, 0x399) ^ 1, M(s16, reference2, 0x2), M(s16, reference2, 0x6), 0);
        reference = P;
        {
            u32 index = actor[0x399] ^ 1U;
            u8 *address;

            index *= 2U;
            address = (u8 *)((u32)scratch + index);

            table_id = address[0x322];
        }
        candidate = base + (((table_id % 24U) & 255U) * 1000U);
        angle_result = func_8005B36C(M(s16, reference, 0x2), M(s16, reference, 0x6), (s16) (M(u16, candidate, 0x2) + M(u32, candidate, 0x8)), (s16) (M(u16, candidate, 0x6) + M(u32, candidate, 0x10)));
        next_heading2 = func_8005B7CC((angle_result + 128) & 255, M(u8, actor, 0x3AA), 8);
        heading_delta2 = 0x1C0 - (next_heading2 & 0xFF);
        M(u8, actor, 0x3AA) = next_heading2;
        M(u16, actor, 0x26) = (heading_delta2 % 256) * 16;
        saved_dx = M(s16, actor, 0x2) - (s16) M(s16, candidate, 0x2);
        square_x = SQUARE(saved_dx);
        saved_dz = M(s16, actor, 0x6) - (s16) M(s16, candidate, 0x6);
        square_z = SQUARE(saved_dz);
        {
            u32 old_z = M(u16, actor, 0x3C8);
            register u32 old_x __asm__("$2");

            old_x = M(u16, actor, 0x3C6);
            M(u16, actor, 6) = old_z;
            M(u16, actor, 2) = old_x;
        }
        distance = (u32)square_x + (u32)square_z;
        if ((distance < 0x6910U) && (M(u32, candidate, 0x3A0) != 0)) {
            other_heading = M(u8, candidate, 0x3A4);
            heading = M(u8, actor, 0x3AA);
            facing_delta = (other_heading - heading) & 0xFF;
            if (facing_delta >= 0x81U) {
                if ((s32)((heading - other_heading) & 0xFF) < 0x10) {
                    goto adjust_candidate;
                }
            } else if ((s32) facing_delta < 0x10) {
adjust_candidate:
                M(s16, candidate, 0x2) = (u16) (M(u16, candidate, 0x2) - M(u32, candidate, 0x8));
                M(s16, candidate, 0x6) = (u16) (M(u16, candidate, 0x6) - M(u32, candidate, 0x10));
                M(u32, candidate, 0x3A0) = (u32) ((u32) M(u32, candidate, 0x3A0) >> 1);
            }
        }
        M(u16, actor, 0x3C6) = (u16) M(s16, actor, 0x2);
        M(u16, actor, 0x3C8) = (u16) M(s16, actor, 0x6);
        if (M(s16, scratch, 0x4E) >= -0x3F) {
            M(s16, P, 4) = -0x20;
            role_byte = M(u8, actor, 0x38D);
            scratch[0x2A9] = role_byte;
            scratch[0x2A8] = role_byte;
            M(u8, P, 0x396) = 3;
            if (M(u16, actor, 0x38E) == 0x58) {
                func_8005BD1C(actor);
                if (M(u8, actor, 0x390) == 0) {
                    func_8005BA30(actor, 0x55, 0);
                    M(u8, actor, 0x3D0) = 1U;
                }
                goto animation_gate;
            }
            if ((M(u8, actor, 0x390) != 8) || (distance > 0x10000U) || (M(u8, actor, 0x39A) != 0)) {
                func_8005BD1C(actor);
                if (M(u8, actor, 0x39A) != 0) {
                    func_80067860(M(u8, actor, 0x399), M(s16, actor, 0x2), M(s16, actor, 0x6), M(u8, actor, 0x3AA), 0x30, 0x01000000);
                    {
                        u32 index = actor[0x399];
                        register u8 *address __asm__("$2");
                        register u32 sentinel __asm__("$2");
                        __asm__("" : "=r"(index) : "0"(index));
                        index *= 2U;
                        address = (u8 *)((u32)scratch + index);

                        selected_id = address[0x322];
                        sentinel = 255;
                        __asm__("" : "=r"(selected_id) : "0"(selected_id));
                        if ((selected_id & 0xFF) != sentinel) {
                            next_action = 5;
                            goto selected;
                        }
                    }
                }
            }
            goto animation_gate;
        }
        goto move_actor;
    }
    return;
selected:
    M(u16, actor, 0x3C2) = selected_id;
    M(u16, actor, 0x3C4) = 0;
set_action:
    M(u8, actor, 0x396) = next_action;
reset_stage:
    M(u8, actor, 0x397) = 0;
    return;
animation_gate:
    if (M(u16, actor, 0x38E) == 0x55) {
        if ((M(u8, actor, 0x390) == 0) && (M(u8, actor, 0x3D0) == 0)) {
            func_8005BA30(actor, 0x58, 5);
            M(u8, actor, 0x397) = 3U;
            M(u8, actor, 0x3AA) = (u8) ((M(u8, actor, 0x3AA) + 0x10) & 0x1E0);
        }
    }
move_actor:
    call_actor = actor;
    call_mode = 0;
helper_ready:
    func_80045504(call_actor, call_mode);
}
