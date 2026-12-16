#include "common.h"

/*
 * Empty GCC 2.7 dataflow controls preserve the observed native register and
 * access ordering. WE3_801AE294_REFERENCE expands them to C identities.
 * Every input is initialized; no control emits instructions.
 *
 * The matched ABI declarations expose the full return register and the
 * zero-valued transport argument; the reference declarations use the helpers'
 * actual u8 return and no-argument forms. Every consumed byte is masked or
 * stored as a byte. The volatile register setting holds real state values
 * used by cases 1 and 3; it adds neither static storage nor frame padding.
 */
#ifdef WE3_801AE294_REFERENCE
#define AE_BIND(r)
#define AE_ID(v) ((void)0)
#define AE_ID_MEM(v) ((void)0)
#define AE_ID2_MEM(a, b) ((void)0)
#define AE_KEEP(v) ((void)0)
#define AE_CLOBBER_V0() ((void)0)
#define AE_MEMORY() ((void)0)
extern void func_8018E538(void);
extern u8 func_801B4FA8(u8);
#define AE_INIT_DISPLAY() func_8018E538()
#else
#define AE_BIND(r) __asm__(r)
#define AE_ID(v) __asm__ volatile ("" : "=r"(v) : "0"(v))
#define AE_ID_MEM(v) __asm__ volatile ("" : "=r"(v) : "0"(v) : "memory")
#define AE_ID2_MEM(a, b) __asm__ volatile ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b) : "memory")
#define AE_KEEP(v) __asm__ volatile ("" : : "r"(v))
#define AE_CLOBBER_V0() __asm__ volatile ("" : : : "$2", "memory")
#define AE_MEMORY() __asm__ volatile ("" : : : "memory")
extern void func_8018E538(u32);
extern s32 func_801B4FA8(u8);
#define AE_INIT_DISPLAY() func_8018E538(0)
#endif
extern u8 D_800FF748[], D_801D86F2, D_801D86F3, D_801D86E1;
extern u8 D_801D8A51, D_801D8A8E, D_801DA2F0, D_801DAD84, D_801DAE50;
extern s8 D_801D86E0, D_801D8A8A, D_801D8A8C, D_801D8A8D, D_801D8A8F;
extern u8 D_801D8A8B;
extern s16 D_801D86E8, D_801D86EA, D_801D86EC, D_801D86EE, D_8010A5A4, D_801D8A86, D_801D8A88;
extern u16 D_801D86F0, D_801D8A82, D_801D8A84;
extern s32 D_801DA058;
extern u8 D_801D8B20[];
extern u8 *func_8001D004(u32);
extern s32 func_8006F0DC(u32,u32);
extern void func_8006FCFC(u32), func_800AB620(s32);
extern void func_801A8CD0(void);
extern void func_801AB910(s32,u32), func_801AC0B4(s32,u32,u32);
extern void func_801AEBF8(void), func_801AECB4(void), func_801AF198(void);
extern void func_801AF480(u32), func_801AF938(u16), func_801AFECC(void);
extern s32 func_801AFF1C(void), func_801B015C(void);
extern u16 func_801B04B4(u8);

s32 func_801AE294(u32 arg0) {
    s16 previous_position;
    s16 next_position;
    s16 buttons_half;
    s16 updated_position;
    s32 buttons;
    s8 selected_value;
    register u32 callback_arg AE_BIND("$4");
    register u8 *work AE_BIND("$16") = D_800FF748;
    register u8 *scratchpad = (u8 *)0x1F800000;
    register u32 next_state AE_BIND("$2");
    register s16 *position;
    u16 *pair;
    register u32 pair_other;
    register u32 pair_value AE_BIND("$3");
    register u32 old_byte;
    register u32 mode_value;
    register volatile u32 setting AE_BIND("$2");
    register s16 *position_v1;
    register s16 *position_a2;
    register s32 pos_old AE_BIND("$5");
    register s32 readpos;
    register s32 range_end AE_BIND("$3");
    register s32 range_count;
    register s32 record_base;
    register s32 record_row;
    register u32 record_second;
    register u32 state_copy AE_BIND("$2");
    register u32 raw_count AE_BIND("$4");
    register u32 count_copy AE_BIND("$3");
    register s32 record_stride AE_BIND("$3");
    register u32 helper_result AE_BIND("$2");
    D_801D86F2 = arg0;
    if ((D_801DAD84 == 4) && (D_801DA2F0 == 1)) {
        func_8001D004(0x30AC)[10] = 0x36;
        func_8006FCFC(0x36);
    } else {
        func_8001D004(0x30AC)[10] = 0x5B;
    }
    switch (work[0xABD8]) {
    case 0:
        D_801D8A8A = 0x5F;
        D_801D8A8B = 0xFF;
        D_801D8A8D = 0x60;
        D_801DAD84 = 4;
        D_801DA2F0 = 0;
        D_801D8A82 = 0;
        D_801D8A84 = 0;
        D_801D8A86 = 0;
        D_801D8A88 = 0;
        D_801D8A8F = 0;
        D_801D8A8C = 0;
        D_801D8A51 = 1;
        D_801D86F0 = 0;
        D_801DA058 = 0;
        D_801D86F3 = 0;
        D_801D8A8E = (D_801D8A8E & 0x61) | 0x21;
        AE_INIT_DISPLAY();
        scratchpad[0x2A2] = 0x41;
        func_801A8CD0();
        next_state = work[0xABD8];
        next_state += 1;
        goto advance_phase;
    case 1:
        D_801D86EC = 1;
        D_801D86E8 = 0;
        D_801D86EA = 0;
        D_801D86EE = 9;
        func_801AECB4();
        func_801AF198();
        func_801AF480((u8) D_801D86EA);
        func_801AFECC();
        if (D_801D86F3 == 0) {
            setting = 4;
            D_801DAD84 = setting;
            D_801D8A51 = setting;
        }
        next_state = work[0xABD8];
        next_state += 1;
        goto advance_phase;
    case 2:
        next_state = work[0xABD8];
        scratchpad[0x330] = 0;
        *(u16 *)(work + 0xABD6) = 0;
        AE_ID_MEM(next_state);
        next_state += 1;
advance_phase:
        work[0xABD8] = next_state;
        return 0;
    case 3:
        if (func_801AFF1C() != 0) {
            mode_value = 1;
            setting = 10;
            D_801D8A8F = mode_value;
            work[0xABD8] = setting;
            D_801DA2F0 = mode_value;
            return 0U;
        }
    default:
return_zero:
        return 0U;
    case 10:
        D_801DAE50 = 0;
        func_801AEBF8();
        buttons_half = func_801B04B4(0);
        buttons = buttons_half & 0xFFFF;
        D_8010A5A4 = buttons_half;
        if (buttons == 0x1000) {
            func_800AB620(0x50D);
            switch (D_801DAD84) {
            case 4:
            case 5:
                func_800AB620(0x50D);
                pair = &D_801D8A82;
                pair_value = D_801D8A84 - 0x10;
                pair_other = *pair;
                goto write_second_halfword;
            case 2:
                D_801DAD84 = 4;
                return 0;
            case 0:
            case 1:
                if (D_801D86F0 != 0) {
                    D_801D86F0 -= 1;
                    return 0;
                }
                position_v1 = &D_801D86EA;
                previous_position = *position_v1;
                if (previous_position > 0) {
                    previous_position -= 1;
                    *position_v1 = previous_position;
                    callback_arg = previous_position & 0xFF;
                    goto refresh_cursor;
                }
                goto set_menu_4;
            case 3:
                goto set_menu_2;
            default:
                return 0;
            }
        } else if (buttons == 0x4000) {
            func_800AB620(0x50D);
            if (D_801D86F3 != 0) {
                switch (D_801DAD84) {
                case 3:
                case 5:
                    func_800AB620(0x50D);
                    goto increment_second_halfword;
                case 4:
                    state_copy = D_801D8A51;
                    D_801DAD84 = state_copy;
                    return 0;
                case 0:
                case 1:
                    raw_count = D_801D86F0;
                    AE_ID(raw_count);
                    count_copy = raw_count & 0xFFFF;
                    if (count_copy < 8U) {
                        if ((s32)count_copy < (D_801D86F3 - 1)) {
                            next_state = raw_count + 1;
                            D_801D86F0 = next_state;
                            AE_KEEP(count_copy);
                            return 0;
                        }
                        goto increment_second_halfword;
                    }
                    position_a2 = &D_801D86EA;
                    next_position = *position_a2;
                    readpos = next_position;
                    range_end = D_801D86EE;
                    range_count = D_801D86F3;
                    pos_old = next_position;
                    AE_ID(readpos);
                    if ((readpos + range_end) < range_count) {
                        next_position = pos_old + 1;
                        *position_a2 = next_position;
                        callback_arg = next_position & 0xFF;
                        goto refresh_cursor;
                    }
                    goto increment_second_halfword;
                case 2:
                    goto set_menu_3;
                default:
                    return 0;
                }
            } else {
increment_second_halfword:
                pair = &D_801D8A82;
                pair_value = D_801D8A84 + 0x10;
                pair_other = *pair;
write_second_halfword:
                *pair = pair_other;
                D_801D8A84 = pair_value;
                AE_CLOBBER_V0();
                return 0;
            }
        } else if (buttons == 0x8000) {
            func_800AB620(0x50D);
            if (D_801D86F3 != 0) {
                switch (D_801DAD84) {
                case 0:
                case 1:
                case 5:
                    pair = &D_801D8A82;
                    pair_value = *pair - 0x10;
                    pair_other = D_801D8A84;
                    goto write_first_halfword;
                case 2:
                case 3:
                    goto set_menu_1;
                case 4:
                    state_copy = D_801D8A51;
                    AE_ID(state_copy);
                    mode_value = 2;
                    D_801DAD84 = state_copy;
                    if ((state_copy & 0xff) != mode_value) return 0;
                    AE_MEMORY();
                    goto set_menu_1;
                default:
                    return 0;
                }
            }
            return 0;
        } else if (buttons == 0x2000) {
            func_800AB620(0x50D);
            switch (D_801DAD84) {
            case 4:
                if (D_801D86F3 != 0) goto set_menu_2;
            case 2:
            case 3:
            case 5:
                pair = &D_801D8A82;
                pair_value = *pair + 0x10;
                pair_other = D_801D8A84;
write_first_halfword:
                *pair = pair_value;
                D_801D8A84 = pair_other;
                AE_CLOBBER_V0();
                return 0;
            case 0:
set_menu_1:
                D_801DAD84 = 1;
                return 0;
            case 1:
                if (D_801D86F0 < 5U) {
set_menu_2:
                    D_801DAD84 = 2;
                    return 0;
                }
set_menu_3:
                D_801DAD84 = 3;
                return 0;
            default:
                return 0;
            }
        } else if (buttons == 0x20) {
            switch (D_801DAD84) {
            case 5:
                func_800AB620(0x528);
                goto restore_previous_menu;
            case 0:
                func_800AB620(0x528);
                position = &D_801D86EA;
                helper_result = func_801B4FA8(*(u8 *)((u32)D_801D8B20 + (u32)((*position + D_801D86F0) * 10)));
                /* The callback can change both halves of the record index. */
                record_base = *position;
                record_row = D_801D86F0;
                callback_arg = 0;
                D_801D86E0 = helper_result;
                AE_ID2_MEM(record_base, record_row);
                record_base += record_row;
                record_stride = record_base * 10;
                /* Integer address arithmetic retains the full signed offset. */
                record_second = *(u8 *)((u32)D_801D8B20 + (u32)record_stride + 1U);
                D_801D86E1 = record_second;
                func_801AC0B4(callback_arg, helper_result & 0xFF, record_second);
                old_byte = D_801DAD84;
                next_state = 5;
                goto save_menu_transition;
            case 1:
                func_800AB620(0x528);
                selected_value = func_801B4FA8(*(u8 *)((u32)D_801D8B20 + (u32)((D_801D86EA + D_801D86F0) * 10)));
                D_801D86E0 = selected_value;
                func_801AB910(0, selected_value & 0xFF);
                old_byte = D_801DAD84;
                AE_ID(old_byte);
                next_state = 5;
                goto save_menu_transition;
            case 2:
                position = &D_801D86EA;
                if (*position != 0) {
                    func_800AB620(0x50D);
                    /* The sound callback may have changed the halfword. */
                    updated_position = (u16)*position - 1;
                    goto write_cursor;
                }
                goto return_zero;
            case 3:
                position = &D_801D86EA;
                if ((*position + D_801D86EE) < (s32)D_801D86F3) {
                    func_800AB620(0x50D);
                    /* The sound callback may have changed the halfword. */
                    updated_position = (u16)*position + 1;
write_cursor:
                    callback_arg = updated_position & 0xFF;
                    *position = updated_position;
refresh_cursor:
                    func_801AF480(callback_arg);
                    func_801AF938(0);
                    return 0U;
                }
                return 0U;
            case 4:
                func_800AB620(0x528);
                next_state = 2;
                D_801DAE50 = next_state;
                D_801DA2F0 = 0;
                next_state = 0x14;
                work[0xABD8] = next_state;
                return 0U;
            default:
                break; /* The outer return below is the nested default. */
            }
        } else {
            if (buttons == 0x40) {
                func_800AB620(0x529);
                old_byte = D_801DAD84;
                if (old_byte != 4) {
                    if (old_byte == 5) {
restore_previous_menu:
                        D_801DAD84 = D_801D8A51;
                        func_801AB910(-1, 0);
                        return 0U;
                    }
                    goto set_menu_4;
                }
                D_801DAE50 = 1;
                D_801DA2F0 = 0;
                work[0xABD8] = 0x14U;
set_menu_4:
                AE_CLOBBER_V0();
                old_byte = D_801DAD84;
                next_state = 4;
save_menu_transition:
                D_801DAD84 = next_state;
                D_801D8A51 = old_byte;
                AE_CLOBBER_V0();
                return 0U;
            }
            return 0U;
        }
        break;
    case 20:
        D_801D8A8F = 0;
        work[0x5F04] = 0;
        if (D_801DAE50 == 2) {
            work[0xABD8] = 0x1EU;
            return 0U;
        }
        if (D_801D86F2 == 0) {
            work[0xABD8] = 0x28U;
            return 0U;
        }
        work[0xABD8] = 0x29U;
        return 0U;
    case 30:
    case 41:
        if (func_801B015C() != 0) {
            return D_801DAE50;
        }
        return 0U;
    case 40:
        func_801B015C();
        if (func_8006F0DC(0x10, 0) != 0) {
            return 1U;
        }
        goto return_zero;
    case 42:
        return 4U;
    }
    return 0;
}
