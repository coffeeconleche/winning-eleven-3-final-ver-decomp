#include "common.h"

/* These bindings and empty constraints retain the measured constant, pointer,
 * and call-site scheduling. Every operand is initialized first; the reference
 * form drops the bindings and leaves each operand unchanged. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define KEEP_VALUE(value) __asm__ volatile ("" : "=r"(value) : "0"(value))
#define KEEP_SITE(value) __asm__ volatile ("" : : "r"(value))
#else
#define REG_BIND(name)
#define KEEP_VALUE(value) ((void)(value))
#define KEEP_SITE(value) ((void)(value))
#endif

/* The address-based arrays are views of flat guest memory. */
extern void func_800171FC(u32);
extern u32 func_8006EC80(u32);
extern s32 func_8006FA60(u32, u32);
extern s32 func_8006FA84(u32, u32);
extern void func_8006FCFC(u32);
extern void func_800AB620(s32);
extern void func_8018E4AC(u8, u8, u8);
extern s32 func_8018E5EC(s32, s32, s32);
extern s32 func_8018E720(u8, u32);
extern void func_8018EC60(u8, u8 *);
extern void func_80193FB4(u8, u16, u32, u16, u16, u8, u8, u16, u16, u16, u16, u8, u8, u8, u32, u8, u8);
extern void func_8019C43C(void);
extern s32 func_8019C61C(void);
extern s32 func_8019C73C(void);
extern void func_8019C85C(void);
extern s32 func_8019CB54(void);
extern void func_8019CD0C(void);
extern void func_8019D23C(u32);
extern void func_8019D75C(u32);
/* Native calls carry a full word; these two helpers consume its low byte. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
extern void func_8019D904(u32);
extern void func_8019DDA8(u32);
#else
extern void func_8019D904(u8);
extern void func_8019DDA8(u8);
#endif
extern void func_8019DF70(void);
extern void func_8019E25C(u32);
extern u16 D_800AD638;
extern u16 D_8010A5A4;
extern u8 D_800FF748[];
/* Pointer entries at +0x2C, +0x54 and +0x74 share this table. */
extern u8 *D_8011D668[];
extern s8 D_801D8C60;
extern s8 D_801D8C64, D_801D8C65, D_801D8C66, D_801D8C67;
extern s8 D_801D8DF4, D_801D8DF5, D_801D8DF6, D_801D8DF7, D_801D8DF8, D_801D8DF9, D_801D8DFA;
extern s8 D_801D8FB8, D_801D92BF, D_801D92DB;
extern s32 D_801DA058, D_801DA05C, D_801DA060, D_801DA064;
extern u8 D_801DA2F4[];
extern u8 D_801DAE50;

void func_8019AED8(void) {
    u32 exit_mode;
    s32 init_one;
    /* Field initializer and display-range values retain their call setup. */
    register s32 init_six REG_BIND("$2");
    s32 position;
    u32 scratch_index;
    register s32 first_display REG_BIND("$4");
    register s32 last_display REG_BIND("$5");
    register s32 zero_arg REG_BIND("$5");
    register u32 mode_next;
    s32 completion;
    s32 finish_completion;
    s32 mode;
    s32 input_value;
    s32 button_value;
    u8 *screen_data;
    u16 input;
    u16 confirm_input;
    u16 buttons;
    u16 buttons_more;
    u16 adjusted_mode;
    u16 next_mode;
    u8 new_selection;
    u8 new_mode_choice;
    u8 action;

    u32 state = D_800FF748[0xABDA];
    u8 *choice;
    u8 *inner_choice;
    u8 old_state;
    register s32 one = 1;
    register u8 *base = D_800FF748;
    register u8 *scratch REG_BIND("$19") = (u8 *)0x1F800000;

    switch (state) {
    case 0:
        init_six = 6;
        init_one = 1;
        KEEP_VALUE(init_one); /* Shared value for the initialized byte fields. */
        D_800AD638 = 0;
        D_801DAE50 = 0;
        D_801D8C60 = 0;
        scratch[0x2E2] = 0;
        D_801D8DF4 = init_six;
        D_801D8DF7 = 0x10;
        D_801D8DF5 = init_one;
        D_801D8DF6 = init_one;
        D_801D8DF8 = 0;
        D_801D8DF9 = init_one;
        D_801D8DFA = init_one;
        D_801D8C64 = 0;
        D_801D8C65 = init_one;
        D_801D8C66 = 2;
        old_state = base[0xABDA];
        D_801D8C67 = 3;
        D_801DA2F4[0] = 0;
        D_801DA2F4[1] = 0;
        D_801DA2F4[2] = 0;
        D_801DA2F4[3] = 0;
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        base[0xABDA] = old_state + 1;
        return;
    case 1:
        func_8019C43C();
        goto advance_state;
    case 2:
        completion = one & func_8018E720(1, 0);
        if (completion & func_8019C61C()) {
            goto advance_state;
        }
    default:
        return;
    case 3:
        if (D_800AD638 != 4) {
            func_8018E4AC(0x26, 0x31, 0);
        }
        switch (D_800AD638) {
        case 0:
            func_8019DF70();
            func_8019E25C(D_801DA2F4[D_800AD638]);
            inner_choice = D_801DA2F4;
            func_80193FB4(3, 0x301F, 0, 0x4D, (*inner_choice * 0x22) + 0xF, 0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
            func_8006FA60(*inner_choice + 0x26, 0x1F);
            screen_data = D_8011D668[scratch[0x2E2]];
            goto set_screen;
        case 1:
            func_8019D23C(0xB);
            func_8019D75C(D_800AD638 + 0xA);
            func_8019D904(D_800AD638 + 0xA);
            screen_data = (&D_8011D668[21])[D_801DA2F4[D_800AD638]];
            goto set_screen;
        case 3:
            func_8019D23C(0xD);
            func_8019D904(D_800AD638 + 0xA);
            screen_data = D_8011D668[11];
set_screen:
            func_8018EC60(0, screen_data);
            break;
        case 4:
            func_8018EC60(0, D_8011D668[29]);
            func_80193FB4(0x31, 0x3025, 0, 0xA, 0, 0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
            break;
        default:
            break;
        }
        base[0xABDA] = (u8) ((u8) D_800AD638 + 0x14);
        return;
    case 4:
        base[0xABDA] = (u8) (D_801DAE50 + 5);
        return;
    case 7:
        mode = D_800AD638 & 0xFFFF;
        if (mode == 4) {
            D_801D8FB8 = 0;
            func_8018E4AC(0x26, 0x31, 0);
            base[0xABDA] = 0x28U;
            return;
        }
        if (mode == 3) {
            D_800AD638 += 1;
            goto show_mode;
        }
        D_801D8C60 = -1;
        base[0xABDA] = 10;
        return;
    case 6:
        if (D_800AD638 == 0) {
            D_801D8FB8 = 0;
            func_8018E4AC(0x26, 0x31, 0);
            base[0x5E8C] = 0;
            base[0xABDA] = 0x32U;
            return;
        }
        if (D_800AD638 == 4) {
            base[0x656C] = 0;
            mode_next = D_800AD638;
            base[0xABDA] = 3U;
            D_800AD638 = mode_next - 1;
            return;
        }
        D_801D8C60 = 1;
        base[0xABDA] = 0xAU;
        return;
    case 10:
        func_8018E4AC(0x1E, 0x25, 0);
        func_8019CD0C();
advance_state:
        base[0xABDA] = (u8) (base[0xABDA] + 1);
        return;
    case 11:
        if (func_8019CB54() == 0) {
            func_8019CD0C();
            return;
        }
        next_mode = D_800AD638;
        if (D_801D8C60 >= 0) {
            if (D_801D8C60 != 0) {
                next_mode -= 1;
            }
        } else {
            next_mode += 1;
        }
        D_800AD638 = next_mode;
        if ((next_mode & 0xFFFF) == 2) {
            if (D_801D8C60 >= 0) {
                adjusted_mode = 2;
                if (D_801D8C60 != 0) {
                    adjusted_mode = 1;
                }
            } else {
                adjusted_mode = 3;
            }
            D_800AD638 = adjusted_mode;
        }
        first_display = 0x14;
        last_display = 0x1B;
        KEEP_SITE(last_display); /* Display interval ends at 0x1B. */
        D_801D8C60 = 0;
        func_8018E4AC(first_display, last_display, 0);
        func_8019C85C();
    case 5:
show_mode:
        base[0xABDA] = 3U;
        return;
    case 20:
        D_801DAE50 = 0;
        D_8010A5A4 = func_8006EC80(0);
        func_8006FCFC(0x36);
        buttons = D_8010A5A4;
        if ((buttons == 0x1000) || (buttons == 0x4000)) {
            choice = D_801DA2F4;
            func_8006FA60(*choice + 0x26, 0x1E);
            func_800AB620(0x50D);
            new_selection = func_8018E5EC(*choice, 0, 2);
            *choice = new_selection;
            func_8006FA60((new_selection & 0xFF) + 0x26, 0x1F);
            switch (*choice) {
            case 0:
                scratch[0x2E2] = 0;
                break;
            case 1:
                scratch[0x2E2] = 2;
                break;
            case 2:
                scratch[0x2E2] = 3;
                break;
            default:
                break;
            }
            position = D_801DA2F4[0] * 0x22;
            scratch_index = scratch[0x2E2];
            *(s16 *)(base + 0x5E4A) = position + 0xF;
            func_8018EC60(0, D_8011D668[scratch_index]);
        }
        buttons = D_8010A5A4;
        if (buttons == 0x20) {
            base[0x5E3C] = 0;
            func_800AB620(0x528);
            D_801D8DF5 = 1;
            D_801D8DF6 = 1;
            D_801DAE50 = 2;
            base[0xABDA] = 4U;
        }
        if (D_8010A5A4 == 0x40) {
            func_8006FA84(3, 0);
            func_800AB620(0x529);
            KEEP_SITE(scratch); /* Keep this input path's sound call distinct. */
            action = 1;
            goto set_action;
        }
        break;
    case 21:
    case 23:
        D_801DAE50 = 0;
        input = func_8006EC80(0);
        input_value = input & 0xFFFF;
        D_8010A5A4 = input;
        if ((input_value == 0x1000) || (input_value == 0x4000)) {
            if (D_800AD638 != 3) {
                func_800AB620(0x50D);
                zero_arg = 0;
                choice = (D_801DA2F4 + 1);
                KEEP_VALUE(choice); /* Retain the same choice-byte address. */
                new_mode_choice = func_8018E5EC(*choice, zero_arg, 1);
                *choice = new_mode_choice;
                func_8018EC60(0, (&D_8011D668[21])[new_mode_choice & 0xFF]);
                func_8019D75C(0xB);
                goto shared_buttons;
            }
        } else {
shared_buttons:
            buttons_more = D_8010A5A4;
            if ((buttons_more == 0x8000) || (buttons_more == 0x2000)) {
                func_800AB620(0x50D);
                func_8019DDA8(D_800AD638 + 0xA);
                func_8019D904(D_800AD638 + 0xA);
            }
            buttons_more = D_8010A5A4;
            if (buttons_more == 0x20) {
                func_800AB620(0x528);
                if (D_800AD638 == 1) {
                    D_801D8DF9 = 0;
                }
                D_801DAE50 = 2;
                base[0xABDA] = 4U;
            }
            if (D_8010A5A4 == 0x40) {
                func_800AB620(0x529);
                action = 1;
                goto set_action;
            }
        }
        break;
    case 24:
        func_8006FCFC(0x36);
        confirm_input = func_8006EC80(0);
        D_8010A5A4 = confirm_input;
        button_value = confirm_input & 0xFFFF;
        if (button_value == 0x20) {
            func_800AB620(0x528);
            action = 2;
            goto reset_mode_field;
        }
        if (button_value == 0x40) {
            func_800AB620(0x529);
            action = 1;
reset_mode_field:
            base[0x656C] = 0;
set_action:
            D_801DAE50 = action;
            base[0xABDA] = 4U;
            return;
        }
        break;
    case 40:
        finish_completion = one & func_8018E720(2, 0x3A);
        if (finish_completion & func_8019C73C()) {
            func_8018E4AC(0x1E, 0x31, 0);
            exit_mode = 3;
            goto exit_mode_state;
        }
        break;
    case 50:
        one = one & func_8019C73C();
        if (one) {
            func_8018E4AC(0x1E, 0x31, 0);
            exit_mode = 1;
exit_mode_state:
            D_801D92BF = 0;
            D_801D92DB = 0;
            func_800171FC(exit_mode);
            base[0xABDA] = 0U;
        }
        break;
    }
}
