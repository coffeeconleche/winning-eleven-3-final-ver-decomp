#include "common.h"

/* On one path the native code uses the caller's saved s0 before setting it.
 * The reference form takes that word as an explicit input.  The tied empty
 * operands capture real values and preserve the observed post-call read order;
 * they emit no instructions.  The saved-register locals contain real ABI
 * values and are restored on every exit. */
#ifdef WE3_80041898_REFERENCE
#define BIND(reg)
#define SIGN_HIGH(value) ((s32)(((value) >> 16) & 0x7FFF) - (s32)(((value) >> 16) & 0x8000))
#define SIGN_WORD(value) ((value) <= 0x7FFFFFFFU ? (s32)(value) : -1 - (s32)~(value))
#else
#define BIND(reg) __asm__(reg)
#define SIGN_HIGH(value) ((s32)(value) >> 16)
#endif

#ifndef WE3_80041898_REFERENCE
#define SNAP16(p) __extension__ ({ u32 value = *(u16 *)(p); __asm__ ("" : "=r"(value) : "0"(value)); value; })
#else
#define SNAP16(p) (*(u16 *)(p))
#endif
#ifndef WE3_80041898_REFERENCE
#define ANGLE_SNAPSHOT() __extension__ ({ \
    register s32 ax __asm__("$4") = FIELD(actor, s16, 2); \
    register u32 tx __asm__("$6") = *(u16 *)(scratch + 0xF8); \
    register s32 ay __asm__("$5") = FIELD(actor, s16, 6); \
    register u32 ty __asm__("$7") = *(u16 *)(scratch + 0xFC); \
    __asm__ ("" : "=r"(tx), "=r"(ty) : "0"(tx), "1"(ty), "r"(ax), "r"(ay)); \
    func_8005B36C(ax, ay, (s16)tx, (s16)ty); })
#else
#define ANGLE_SNAPSHOT() func_8005B36C(FIELD(actor,s16,2), FIELD(actor,s16,6), (s16)*(u16 *)(scratch+0xF8), (s16)*(u16 *)(scratch+0xFC))
#endif
#ifndef WE3_80041898_REFERENCE
#define TARGET_TOO_FAR() __extension__ ({ \
    register u8 *p __asm__("$4") = *(u8 **)(scratch + 0x2F4); \
    register s32 d __asm__("$2"); \
    register s32 r __asm__("$3"); \
    register u32 x2 __asm__("$5"); \
    register u32 y2 __asm__("$3"); \
    d = FIELD(actor, s16, 2); \
    r = FIELD(p, s16, 2); \
    d -= r; \
    x2 = (u32)d * (u32)d; \
    d = FIELD(actor, s16, 6); \
    r = FIELD(p, s16, 6); \
    d -= r; \
    y2 = (u32)d * (u32)d; \
    (s32)(x2 + y2) > 0x90000; })
#else
#define TARGET_TOO_FAR() __extension__ ({ u8 *p = *(u8 **)(scratch + 0x2F4); s32 x = FIELD(actor,s16,2)-FIELD(p,s16,2); s32 y=FIELD(actor,s16,6)-FIELD(p,s16,6); SIGN_WORD((u32)x*(u32)x+(u32)y*(u32)y)>0x90000; })
#endif
#define FIELD(p,t,o) (*(t *)((u32)(p)+(o)))
extern s32 func_8003DB88(u8 *),func_8003F560(u8 *);
extern s32 func_80043018(u8 *,u32,u32),func_800434D4(u8 *,u32),func_80045504(u8 *,u32);
extern void func_800479B8(u8 *,u32),func_8004840C(u8 *),func_80049F90(u8 *);
extern s32 func_800552F4(u8 *);
extern u32 func_8005B36C(s16,s16,s16,s16),func_8005B7CC(u32,u32,u32);
extern void func_8005B908(u8 *),func_8005BA30(u8 *,u32,u32),func_8005BD1C(u8 *);
extern u8 D_800FF748;
extern u32 D_8010C328;
#ifndef WE3_80041898_REFERENCE
register u32 n_s0 __asm__("$16");
register u32 n_s1 __asm__("$17");
register u32 n_s2 __asm__("$18");
register u32 n_s3 __asm__("$19");
register u32 n_s4 __asm__("$20");
register u32 n_s5 __asm__("$21");
register u32 n_s6 __asm__("$22");
register u32 n_ra __asm__("$31");
void func_80041898(u8 *arg0) {
    u32 save0,save1,save2,save3,save4,save5,save6,savera;
    register u8 *actor BIND("$17");
    register u8 *scratch BIND("$18");
    register u8 *record_base BIND("$19");
#else
void func_80041898(u8 *arg0, u32 incoming_s0) {
    u8 *actor;
    u8 *scratch;
    u8 *record_base;
#endif
    register u32 var_s5 BIND("$21");
    s32 var_v0_3;
    register u32 temp_s6 BIND("$22");
    register u32 var_v0 BIND("$2");
    register u32 kind_probe BIND("$2");
    register u16 temp_s3 BIND("$19");
    register u16 temp_s4 BIND("$20");
    u16 temp_v0;
    u16 temp_v0_12;
    register u32 var_v0_2 BIND("$2");
    u32 temp_v1_4;
    register u32 var_s0 BIND("$16");
    register u32 team_index BIND("$2");
    register u32 team_mask BIND("$3");
    register u32 timer_capture BIND("$4");
    register u32 record_left BIND("$2");
    register u32 record_right BIND("$5");
    register u32 side_native BIND("$3");
    register u32 coord_native BIND("$2");
    register s32 coord_signed BIND("$2");
    register u32 ground_x BIND("$3");
    register s32 ground_dx BIND("$2");
    register u32 ground_x2 BIND("$4");
    register u32 ground_y2 BIND("$3");
    register s32 ground_actor BIND("$2");
    register u32 slot_value BIND("$2");
    register u32 peer_value BIND("$3");
    register u8 *init_ptr BIND("$3");
    register s32 actor_delta BIND("$2");
    register u32 square_x BIND("$7");
    register u32 square_y BIND("$6");
    register u32 stride_index BIND("$3");
    register u32 mask_update BIND("$2");
    register u32 last_actor BIND("$2");
    register u32 last_slot BIND("$3");
    register s32 signed_first BIND("$3");
    register s32 signed_second BIND("$3");
    register u32 other_ground BIND("$3");
    register s32 other_delta BIND("$2");
    register s32 other_signed_x BIND("$4");
    register u32 other_x2 BIND("$5");
    register u32 actor_total BIND("$3");
    register u32 other_total BIND("$2");
    register u32 post_side BIND("$2");
    register u8 *indexed_slot BIND("$2");
    u32 temp_angle;
    register u32 entry_angle BIND("$2");
    register u32 entry_flag BIND("$3");
    u8 temp_v1_2;
    u8 *temp_a0;


#ifndef WE3_80041898_REFERENCE
    save1 = n_s1;
#endif
    actor = arg0;
#ifndef WE3_80041898_REFERENCE
    savera = n_ra; save6 = n_s6; save5 = n_s5; save4 = n_s4;
    save3 = n_s3; save2 = n_s2; save0 = n_s0;
    var_s0 = n_s0;
#else
    var_s0 = incoming_s0;
#endif
    /* The actor timer is a wrapping halfword, updated before the first angle. */
    FIELD(actor, u8, 0x3A7) = 1;
    FIELD(actor, u16, 0x3AE) = (u16) (FIELD(actor, u16, 0x3AE) - 2);
    scratch = (u8 *)0x1F800000;
    entry_angle = func_8005B36C(FIELD(actor, s16, 0x2), FIELD(actor, s16, 0x6), *(s16 *)0x1F800036, *(s16 *)0x1F800066);
    record_base = &D_800FF748;
    entry_flag = FIELD(actor, u8, 0x39A);
    temp_s6 = entry_angle;
    if (entry_flag != 0) {
        if ((FIELD(actor, u16, 0x38E) != 4) && (func_80043018(actor, temp_s6 & 0xFF, 0xFFFF) == 0)) {
            var_s5 = 0;
            if (*(u8 *)0x1F800328 != 0) {
                if (*(u8 *)0x1F8002A9 != 0) {

                } else {
                    goto block_11;
                }
            }
        } else {
            goto block_11;
        }
    } else {
        team_index = FIELD(actor, u8, 0x398);
        team_mask = FIELD(actor, u16, 0x3D4);
        if ((*(u16 *)(0x1F800022 + team_index * 2) & team_mask) != 0) {
            if (*(u8 *)0x1F8002A9 != 0 || *(s16 *)0x1F80031C >= 0x10) goto block_11;
        }
        slot_value = *(u8 *)(scratch + 0x240);
        peer_value = FIELD(actor, u8, 0x38D);
        var_s5 = 0;
        if (peer_value != slot_value && peer_value != *(u8 *)(scratch + 0x241)) goto block_11;
        goto block_12;
    }
    goto block_12;
block_11:
    var_s5 = 1;
    FIELD(actor, u16, 0x3AE) = (u16)(FIELD(actor, u16, 0x3AE) - 2);
block_12:
    temp_v1_2 = FIELD(actor, u8, 0x397);
    switch (temp_v1_2) {                            /* irregular */
    case 0:
        FIELD(actor, u8, 0x3B0) = 8U;
        FIELD(actor, s16, 0x4) = 0;
        FIELD(actor, u8, 0x3B1) = (u8) *(u8 *)(scratch + 0x2A9);
        FIELD(actor, u16, 0x3CC) = (u16) FIELD(*(u8 **)(scratch + 0x2F4), u16, 2);
        init_ptr = *(u8 **)(scratch + 0x2F4);
        temp_v0_12 = FIELD(init_ptr, u16, 6);
        FIELD(actor, u8, 0x397) = (u8) (FIELD(actor, u8, 0x397) + 1);
        FIELD(actor, u16, 0x3CE) = temp_v0_12;
        /* fallthrough */
    case 1:
        kind_probe = *(u8 *)(scratch + 0x2A9);
        if (kind_probe != 0) goto kind_one;
        kind_probe = SNAP16(scratch + 0x04E);
        if ((s16)kind_probe >= -0x74) goto kind_two;
kind_one:
        var_v0 = 1;
        goto kind_store;
kind_two:
        var_v0 = 2;
kind_store:
        FIELD(actor, u8, 0x3D1) = var_v0;
#ifndef WE3_80041898_REFERENCE
        __asm__ volatile ("" : : "m"(FIELD(actor, u8, 0x3D1)));
#endif
        func_8005BD1C(actor);
        func_8004840C(actor);
        if (((*(u8 *)(scratch + 0x2A9) == 0) || (*(u8 *)(scratch + 0x332) == 0)) && (temp_v0 = SNAP16(scratch + 0x31C), (((s16) temp_v0 < 9) != 0))) {
            if ((s16) temp_v0 >= 2) {
                temp_angle = ANGLE_SNAPSHOT();
                if ((u32) ((temp_angle - FIELD(actor, u8, 0x3AA)) & 0xFF) >= 0x81U) {
                    temp_angle = ANGLE_SNAPSHOT();
                    if ((s32)((FIELD(actor, u8, 0x3AA) - temp_angle) & 0xFF) < 0x40) {

                    } else {
                        goto block_27;
                    }
                } else {
                    temp_angle = ANGLE_SNAPSHOT();
                    if ((s32)((temp_angle - FIELD(actor, u8, 0x3AA)) & 0xFF) >= 0x40) {
block_27:
                    if (FIELD(actor, u16, 0x38E) != 1) {
                        func_8005BA30(actor, 1, 0);
                    }
                    }
                }
            }
            func_80049F90(actor);
        } else {
            if (*(u8 *)(scratch + 0x2A9) != 0) {
                timer_capture = *(u16 *)(scratch + 0x31C);
#ifndef WE3_80041898_REFERENCE
                __asm__ volatile ("" : "=r"(timer_capture) : "0"(timer_capture) : "memory");
#endif
                record_left = FIELD(actor, u8, 0x392);
                record_right = FIELD(actor, u8, 0x398);
#ifndef WE3_80041898_REFERENCE
                __asm__ ("" : "=r"(record_left), "=r"(record_right) : "0"(record_left), "1"(record_right), "r"(timer_capture));
#endif
                if (((s16)timer_capture < (-4 - (s32)(*(u32 *)((u32)&D_8010C328 + record_left * 12 + record_right * 264) >> 28))) && !TARGET_TOO_FAR()) {
                    *(u16 *)(scratch + 0x0F8) = (u16) FIELD(actor, u16, 0x3CC);
                    *(u16 *)(scratch + 0x0FC) = (u16) FIELD(actor, u16, 0x3CE);
                } else {
                    if (*(u8 *)(scratch + 0x2A9) == 0) {
                        goto block_35;
                    }
                    goto block_46;
                }
            } else {
block_35:
                if (FIELD(actor, u8, 0x39A) != 0) {
                    coord_native = *(u16 *)(scratch + 0x0F8);
                    side_native = FIELD(actor, u8, 0x399);
#ifndef WE3_80041898_REFERENCE
                    __asm__ ("" : "=r"(coord_native), "=r"(side_native) : "0"(coord_native), "1"(side_native));
#endif
                    coord_signed = (s16)coord_native;
                    if (side_native != 0) {
                        if (-coord_signed < -0x1FE1) {

                        } else {
                            goto block_40;
                        }
                    } else if (coord_signed >= -0x1FE1) {
block_40:
                        if ((u32) FIELD(*(u8 **)(scratch + 0x2F4), u32, 0x3A0) >= 0x2000U) {
                            temp_s4 = *(u16 *)(scratch + 0x0FC);
                            indexed_slot = scratch + ((FIELD(actor, u8, 0x399) ^ 1) * 2);
                            /* Each selected record occupies 1000 bytes. */
                            stride_index = (indexed_slot[0x31E] % 24) & 0xFF;
                            var_s0 = stride_index << 5;
                            var_s0 -= stride_index;
                            var_s0 <<= 2;
                            var_s0 += stride_index;
                            var_s0 <<= 3;
                            var_s0 = (u32)record_base + var_s0;
                            /* Both saved coordinates precede the callback; the following reads are fresh. */
                            temp_s3 = *(u16 *)(scratch + 0x0F8);
                            func_8004840C((u8 *)var_s0);
                            actor_delta = FIELD(actor, s16, 0x2);
#ifndef WE3_80041898_REFERENCE
                            __asm__ ("" : "=r"(actor_delta) : "0"(actor_delta));
#endif
                            signed_first = (s16)temp_s3;
                            actor_delta -= signed_first;
                            square_x = (u32)actor_delta * (u32)actor_delta;
#ifndef WE3_80041898_REFERENCE
                            signed_second = (s32)((u32)temp_s4 << 16);
#else
                            signed_second = (s32)(temp_s4 & 0x7FFF) - (s32)(temp_s4 & 0x8000);
#endif
                            actor_delta = FIELD(actor, s16, 0x6);
#ifndef WE3_80041898_REFERENCE
                            signed_second >>= 16;
#endif
                            actor_delta -= signed_second;
                            square_y = (u32)actor_delta * (u32)actor_delta;
                            other_ground = *(u16 *)(scratch + 0x0F8);
                            other_ground <<= 16;
#ifndef WE3_80041898_REFERENCE
                            __asm__ ("" : "=r"(other_ground) : "0"(other_ground) : "memory");
#endif
                            other_delta = FIELD((u8 *)var_s0, s16, 0x2);
                            other_signed_x = SIGN_HIGH(other_ground);
                            other_delta -= other_signed_x;
                            other_x2 = (u32)other_delta * (u32)other_delta;
                            other_ground = *(u16 *)(scratch + 0x0FC);
                            other_ground <<= 16;
#ifndef WE3_80041898_REFERENCE
                            __asm__ ("" : "=r"(other_ground) : "0"(other_ground) : "memory");
#endif
                            other_delta = FIELD((u8 *)var_s0, s16, 0x6);
                            other_delta -= SIGN_HIGH(other_ground);
                            actor_total = square_x + square_y;
                            other_total = other_x2 + (u32)other_delta * (u32)other_delta;
                            if ((s32)other_total < (s32)actor_total) {
                                post_side = FIELD(actor, u8, 0x399);
                                if (post_side != 0) {
                                    var_v0_2 = other_signed_x + 0x200;
                                } else {
                                    var_v0_2 = other_signed_x - 0x200;
                                }
                                *(u16 *)(scratch + 0x0F8) = var_v0_2;
                            } else {
                                *(u16 *)(scratch + 0x0F8) = temp_s3;
                                *(u16 *)(scratch + 0x0FC) = temp_s4;
                            }
                        }
                    }
                }
block_46:
                FIELD(actor, u16, 0x3CC) = (u16) *(u16 *)(scratch + 0x0F8);
                FIELD(actor, u16, 0x3CE) = (u16) *(u16 *)(scratch + 0x0FC);
            }
            ground_x = *(u16 *)(scratch + 0x0F8);
            ground_actor = FIELD(actor, s16, 0x2);
#ifndef WE3_80041898_REFERENCE
            __asm__ ("" : "=r"(ground_x) : "0"(ground_x), "r"(ground_actor));
#endif
            ground_dx = ground_actor - (s16)ground_x;
            ground_x2 = (u32)ground_dx * (u32)ground_dx;
            ground_x = *(u16 *)(scratch + 0x0FC);
            ground_actor = FIELD(actor, s16, 0x6);
#ifndef WE3_80041898_REFERENCE
            __asm__ ("" : "=r"(ground_x) : "0"(ground_x), "r"(ground_actor));
#endif
            ground_dx = ground_actor - (s16)ground_x;
            ground_y2 = (u32)ground_dx * (u32)ground_dx;
            var_s0 = ground_x2 + ground_y2;
            if (var_s0 < 0x1000U) {
                if (FIELD(actor, u16, 0x38E) != 1) {
                    func_8005BA30(actor, 1, 0);
                }
                temp_angle = func_8005B7CC(temp_s6 & 0xFF, FIELD(actor, u8, 0x3AA), 0x10);
                temp_v1_4 = FIELD(actor, u32, 0x3A0);
                FIELD(actor, u8, 0x3AA) = temp_angle;
                if (temp_v1_4 < 0x13U) {
                    FIELD(actor, u32, 0x3A0) = 0U;
                } else {
                    FIELD(actor, u32, 0x3A0) = (u32) (temp_v1_4 - 0x12);
                }
            } else {
                func_800479B8(actor, var_s5);
            }
        }
        func_8005B908(actor);
        if (func_800434D4(actor, temp_s6 & 0xFF) == 0) {
            if (FIELD(actor, u8, 0x39A) == 0) {
                slot_value = *(u8 *)(scratch + 0x240);
                peer_value = FIELD(actor, u8, 0x38D);
                if (peer_value == slot_value || peer_value == *(u8 *)(scratch + 0x241)) goto skip_extra;
            }
            if ((var_s0 <= 0xFFFFU) && (*(u8 *)(scratch + 0x2A9) == 0)) {
                coord_native = *(u16 *)(scratch + 0x0F8);
                side_native = FIELD(actor, u8, 0x399);
#ifndef WE3_80041898_REFERENCE
                __asm__ ("" : "=r"(coord_native), "=r"(side_native) : "0"(coord_native), "1"(side_native));
#endif
                coord_signed = (s16)coord_native;
                if (side_native != 0) {
                    if (-coord_signed < -0x23E2) {
                        goto block_64;
                    }
                } else if (coord_signed < -0x23E2) {
block_64:
                    var_v0_3 = (s16) SNAP16(scratch + 0x0FC);
                    if (var_v0_3 < 0) {
                        var_v0_3 = -var_v0_3;
                    }
                    if (var_v0_3 < 0x8B6) {
                        mask_update = (*(u16 *)((u32)scratch + 0x012 + FIELD(actor, u8, 0x398) * 2));
                        FIELD(actor, u16, 0x3D4) = mask_update;
                        FIELD(actor, u16, 0x3D6) = mask_update;
                    }
                }
            }
skip_extra:
            if (!(func_80045504(actor, 0xB) & 0xFF) && ((func_800552F4(actor) != 0) || (!(func_8003F560(actor) & 0xFF) && (func_8003DB88(actor) == 0)))) {
            default:
                FIELD(actor, u8, 0x3B0) = (u8) (FIELD(actor, u8, 0x3B0) - 1);
#ifndef WE3_80041898_REFERENCE
                __asm__ volatile ("" : : "m"(FIELD(actor, u8, 0x3B0)) : "memory");
#endif
                last_slot = *(u8 *)(scratch + 0x2A9);
                last_actor = FIELD(actor, u8, 0x38D);
                if (last_actor == last_slot) {
                    FIELD(actor, u8, 0x3B0) = 8U;
                }
                if (FIELD(actor, u8, 0x39A) == 0) {
                    team_index = FIELD(actor, u8, 0x398);
                    team_mask = FIELD(actor, u16, 0x3D4);
                    if (!((*(u16 *)((u32)scratch + 0x026 + team_index * 2)) & team_mask)) {
                        if ((*(u8 *)(scratch + 0x2A9) != 0) && ((u8) FIELD(actor, u8, 0x3B0) >= 8U)) {
                            FIELD(actor, u8, 0x3B0) = 8U;
                            goto restore_abi;
                        }
                    } else {
                        goto block_80;
                    }
                } else {
                    indexed_slot = scratch + FIELD(actor, u8, 0x399) * 2;
                    if (FIELD(actor, u8, 0x38D) == indexed_slot[0x31E]) {
block_80:
                        FIELD(actor, u8, 0x3B0) = (u8) (FIELD(actor, u8, 0x3B0) + 1);
                    }
                }
            }
        } else {
            goto restore_abi;
        }
        break;
    }
restore_abi:
#ifndef WE3_80041898_REFERENCE
    __asm__ ("" : : "m"(save0), "m"(save1), "m"(save2), "m"(save3), "m"(save4), "m"(save5), "m"(save6), "m"(savera));
    n_ra=savera; n_s6=save6; n_s5=save5; n_s4=save4;
    n_s3=save3; n_s2=save2; n_s1=save1; n_s0=save0;
#endif

}
