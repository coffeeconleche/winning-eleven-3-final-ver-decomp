#include "common.h"

/* These constraints preserve observed allocation and ordering; they emit no instructions. */
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define NATIVE_MATCH 1
#define REG(r) __asm__(r)
#define KEEP(v) __asm__ volatile ("" : : "r"(v))
#define ORDER_MEMORY() __asm__ volatile ("" : : : "memory")
#else
#define REG(r)
#define KEEP(v) ((void)(v))
#define ORDER_MEMORY() ((void)0)
#endif
extern u8 D_800FF748[], D_801DA2F4[];
#ifdef NATIVE_MATCH
extern u8 D_8010A322;
#define SELECTOR_BYTE D_8010A322
#else
#define SELECTOR_BYTE D_800FF748[0xABDA]
#endif
extern u16 D_800AD638, D_8010A5A4;
/* The native labels name overlapping positions in one pointer table. */
#ifdef NATIVE_MATCH
extern u8 *D_8011D698, *D_8011D69C[], *D_8011D6BC[], *D_8011D6C8[];
extern u8 *D_8011D6D0, *D_8011D6D8, *D_8011D6DC;
#define PTR_698 D_8011D698
#define PTR_69C D_8011D69C
#define PTR_6BC D_8011D6BC
#define PTR_6C8 D_8011D6C8
#define PTR_6D0 D_8011D6D0
#define PTR_6D8 D_8011D6D8
#define PTR_6DC D_8011D6DC
#else
extern u8 *D_8011D698[];
#define PTR_698 D_8011D698[0]
#define PTR_69C (D_8011D698 + 1)
#define PTR_6BC (D_8011D698 + 9)
#define PTR_6C8 (D_8011D698 + 12)
#define PTR_6D0 D_8011D698[14]
#define PTR_6D8 D_8011D698[16]
#define PTR_6DC D_8011D698[17]
#endif
extern s8 D_801D8C60, D_801D8C64, D_801D8C65, D_801D8C66, D_801D8C67;
extern u8 D_801D8DF4, D_801D8DF5, D_801D8DF6, D_801D8DF7, D_801D8DF8, D_801D8DF9, D_801D8DFA;
extern s8 D_801D8FB8, D_801D92BF, D_801D92DB;
extern s32 D_801DA058, D_801DA05C, D_801DA060, D_801DA064;
extern u8 D_801DAE50;
/* These symbols name the same byte in the native memory image. */
#ifdef NATIVE_MATCH
extern u8 D_801DA2F6;
#else
#define D_801DA2F6 D_801DA2F4[2]
#endif
extern void func_800171FC(u32);
extern u32 func_8006EC80(u32);
extern void func_8006FCFC(u32);
extern void func_800AB620(s32);
/* The native transport types retain full outgoing words; reference types match the callees. */
#ifdef NATIVE_MATCH
extern void func_8018E4AC(s32,s32,s32);
extern s32 func_8018E5EC(s32,s32,s32);
extern s32 func_8018E720(s32,s32);
extern void func_8018EC60(s32,u8 *);
extern void func_80193FB4(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_8019C43C(void);
extern s32 func_8019C61C(void), func_8019C73C(void), func_8019CB54(void);
extern void func_8019C85C(void), func_8019CD0C(void);
extern void func_8019D23C(u16), func_8019D75C(u16), func_8019D904(u16), func_8019DDA8(u16);
extern void func_8019DB3C(void), func_8019E09C(void);
extern void func_8019E1D0(u8), func_8019E25C(u8);
#else
extern void func_8018E4AC(u8,u8,u8);
extern s32 func_8018E5EC(s32,s32,s32);
extern s32 func_8018E720(u8,u32);
extern void func_8018EC60(u8,u8 *);
extern void func_80193FB4(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8);
extern void func_8019C43C(void);
extern s32 func_8019C61C(void), func_8019C73C(void), func_8019CB54(void);
extern void func_8019C85C(void), func_8019CD0C(void);
extern void func_8019D23C(u32), func_8019D75C(u32), func_8019D904(u8), func_8019DDA8(u8);
extern void func_8019DB3C(void), func_8019E09C(void);
extern void func_8019E1D0(s32), func_8019E25C(u32);
#endif

void func_8019B898(void) {
    u32 var_a0;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_7;
    u8 *var_a1;
    u8 *var_a1_2;
    register s8 var_v0;
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 temp_v0_6;
    u16 temp_v1;
    u16 temp_v1_5;
    u16 var_v0_2;
    u16 var_v1;
    u32 var_v1_2;
    u8 temp_v0_2;
    u8 temp_v0_4;
    u8 var_a2;
    u8 var_v0_3;
    u8 var_v0_4;

    u32 selector = SELECTOR_BYTE;
    register s32 ready = 1;
    register u8 *base REG("$17") = D_800FF748;
    register u8 *choice;
    register s32 initial_one;
    register s32 initial_two;
    register u32 state_value;
    register u8 *cursor;
    register u32 half_raw;
    register u32 half_comp;
    register u32 selected;
    register s32 arg_zero REG("$5");
    register u32 reloaded;
    register u32 const_four;
    register u32 filter;
    register u32 incremented;
    register s32 a0_20;
    register s32 a1_1b;
    register u32 choice_value;

    switch (selector) {
    case 0:
        initial_one = 1;
        initial_two = 2;
        D_800AD638 = 0;
        D_801DAE50 = 0;
        D_801D8C60 = 0;
        *(s8 *)0x1F8002E2 = 0;
        D_801D8DF4 = 0;
        D_801D8DF5 = initial_one;
        D_801D8DF6 = initial_one;
        D_801D8DF7 = initial_two;
        D_801D8DF8 = initial_one;
        D_801D8DF9 = 0;
        D_801D8DFA = initial_one;
        D_801D8C64 = 0;
        D_801D8C65 = initial_one;
        D_801D8C66 = initial_two;
        state_value = base[0xABDA];
        D_801D8C67 = 3;
        D_801DA2F4[0] = 0;
        D_801DA2F4[1] = 0;
        D_801DA2F4[2] = 0;
        D_801DA2F4[3] = 0;
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        base[0xABDA] = (u8)(state_value + 1);
        return;
    case 1:
        func_8019C43C();
        goto advance_state;
    case 2:
        ready &= func_8018E720(1, 0);
        ready &= func_8019C61C();
        if (ready) {
            goto advance_state;
        }
    default:
        return;
    case 3:
        temp_v1 = D_800AD638;
        if (temp_v1 != 4) {
            func_8018E4AC(0x26, 0x31, 0);
        }
        switch (D_800AD638) {
        case 0:
            func_8019E09C();
            func_8019E1D0(D_801DA2F4[D_800AD638]);
            func_8019E25C(D_801DA2F4[D_800AD638]);
            var_a1 = PTR_698;
            goto submit_descriptor;
        case 1:
            func_8019D23C(D_800AD638);
            func_8019D75C(D_800AD638);
            func_8019D904(D_800AD638);
            var_a1 = PTR_6BC[D_801DA2F4[D_800AD638]];
            goto submit_descriptor;
        case 2:
            choice = &D_801D8DF4;
            if (*choice != 1) {
                D_801DA2F4[D_800AD638] = 2;
            }
            func_8019D23C(D_800AD638);
            func_8019D75C(D_800AD638);
            func_8019D904(D_800AD638);
            if (*choice == 1) {
                func_8019DDA8(D_800AD638);
                var_a1 = PTR_6C8[D_801DA2F4[D_800AD638]];
            } else {
                var_a1 = PTR_6D0;
            }
            goto submit_descriptor;
        case 3:
            func_8019E25C(D_801DA2F4[D_800AD638]);
            func_8019DB3C();
            var_a1 = PTR_6D8;
submit_descriptor:
            func_8018EC60(0, var_a1);
            break;
        case 4:
            func_8019DB3C();
            func_8018EC60(0, PTR_6DC);
            func_80193FB4(0x31, 0x3025, 0, 0xA, 0, 0x18, 0, 0x1000,
                         0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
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
        half_raw = D_800AD638;
        const_four = 4;
        half_comp = (u16)half_raw;
        if (half_comp == const_four) {
            D_801D8FB8 = 0;
            func_8018E4AC(0x26, 0x31, 0);
            base[0xABDA] = 0x28U;
            return;
        }
        if (half_comp == 3) {
            incremented = half_raw + 1;
            D_800AD638 = incremented;
            goto select_state_three;
        }
        var_v0 = -1;
        goto store_direction;
    case 6:
        half_comp = D_800AD638;
        if (half_comp == 0) {
            D_801D8FB8 = 0;
            func_8018E4AC(0x26, 0x31, 0);
            base[0x5E8C] = 0;
            base[0xABDA] = 0x32U;
            return;
        }
        if (half_comp == 4) {
            base[0x656C] = 0;
            reloaded = D_800AD638;
            base[0xABDA] = 3U;
            D_800AD638 = reloaded - 1;
            return;
        }
        var_v0 = 1;
store_direction:
        D_801D8C60 = var_v0;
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
        var_v1 = D_800AD638;
        if (D_801D8C60 >= 0) {
            if (D_801D8C60 != 0) {
                var_v1 -= 1;
            }
        } else {
            var_v1 += 1;
        }
        filter = base[0x8F1F];
        D_800AD638 = var_v1;
        a0_20 = 0x14;
        if (!(filter & 0xF)) {
            if ((var_v1 & 0xFFFF) != 2) {
                a1_1b = 0x1B;
                goto draw_after_selection;
            }
            {
                D_801D8DF7 = 0x20;
                D_801D8DF8 = 0;
                D_801D8DF9 = 1;
                if (D_801D8C60 >= 0) {
                    var_v0_2 = 2;
                    if (D_801D8C60 != 0) {
                        var_v0_2 = 1;
                    }
                } else {
                    var_v0_2 = 3;
                }
                D_800AD638 = var_v0_2;
            }
            a0_20 = 0x14;
        }
        a1_1b = 0x1B;
draw_after_selection:
        D_801D8C60 = 0;
        func_8018E4AC(a0_20, a1_1b, 0);
        func_8019C85C();
    case 5:
select_state_three:
        base[0xABDA] = 3U;
        return;
    case 20:
        D_801DAE50 = 0;
        temp_v0 = func_8006EC80(0);
        temp_v1_3 = temp_v0 & 0xFFFF;
        D_8010A5A4 = temp_v0;
        if ((temp_v1_3 == 0x1000) || (temp_v1_3 == 0x4000)) {
            func_800AB620(0x50D);
            arg_zero = 0;
            /* Preserve the initialized zero argument through pointer setup. */
            KEEP(arg_zero);
            cursor = &D_801DA2F4[0];
            temp_v0_2 = func_8018E5EC(*cursor, arg_zero, 5U);
            *cursor = temp_v0_2;
            func_8018EC60(0, PTR_69C[temp_v0_2 & 0xFF]);
            func_8019E1D0(*cursor);
            func_8019E25C(*cursor);
        }
        var_v1_2 = D_8010A5A4;
        if (var_v1_2 == 0x20) {
            func_800AB620(0x528);
            selected = D_801DA2F4[0];
            D_801D8DF5 = 1;
            D_801D8DF6 = 1;
            D_801DAE50 = 2;
            base[0xABDA] = 4U;
            D_801D8DF4 = selected;
            base[0x8F1F] = selected;
reload_button:
            var_v1_2 = D_8010A5A4;
        }
        goto check_cancel;
    case 21:
    case 22:
        D_801DAE50 = 0;
        temp_v0_3 = func_8006EC80(0);
        temp_v1_4 = temp_v0_3 & 0xFFFF;
        D_8010A5A4 = temp_v0_3;
        if ((temp_v1_4 == 0x1000) || (temp_v1_4 == 0x4000)) {
            if ((D_800AD638 == 2) && (D_801D8DF4 != 1)) {
                func_800AB620(0x512);
                return;
            }
            func_800AB620(0x50D);
            switch (D_800AD638) {
            case 1:
                arg_zero = 0;
                /* Preserve the initialized zero argument through pointer setup. */
                KEEP(arg_zero);
                cursor = &D_801DA2F4[1];
                temp_v0_4 = func_8018E5EC(*cursor, arg_zero, 1U);
                *cursor = temp_v0_4;
                var_a1_2 = PTR_6BC[temp_v0_4 & 0xFF];
                goto submit_choice;
            case 2:
                if (D_801D8DF8 == 0) {
                    arg_zero = 0;
                    cursor = &D_801DA2F4[2];
                    choice_value = *cursor;
                    var_a2 = 1;
                } else {
                    arg_zero = 0;
                    cursor = &D_801DA2F4[2];
                    choice_value = *cursor;
                    var_a2 = 2;
                }
                *cursor = func_8018E5EC(choice_value, arg_zero, var_a2);
                var_a1_2 = PTR_6C8[D_801DA2F6];
submit_choice:
                func_8018EC60(0, var_a1_2);
                break;
            default:
                break;
            }
            func_8019D75C(D_800AD638);
            goto check_vertical;
        }
check_vertical:
        temp_v1_5 = D_8010A5A4;
        if ((temp_v1_5 == 0x8000) || (temp_v1_5 == 0x2000)) {
            func_800AB620(0x50D);
            func_8019DDA8(D_800AD638);
            func_8019D904(D_800AD638);
        }
        if (D_8010A5A4 == 0x20) {
            func_800AB620(0x528);
            if (D_800AD638 == 1) {
                switch (D_801D8DF4) {
                case 1:
                    D_801D8DF7 = 0x10;
                    D_801D8DF8 = 1;
                    D_801D8DF9 = 0;
                    break;
                case 2:
                    var_v0_4 = 0x10;
                    goto store_settings;
                case 4:
                    var_v0_4 = 8;
                    goto store_settings;
                case 3:
                case 5:
                    var_v0_4 = 5;
store_settings:
                    D_801D8DF7 = var_v0_4;
                    D_801D8DF8 = 1;
                    D_801D8DF9 = 1;
                    break;
                default:
                    break;
                }
            } else {
                D_801D8DFA = 1;
            }
            D_801DAE50 = 2;
            base[0xABDA] = 4U;
        }
        goto reload_button;
    case 23:
        D_801DAE50 = 0;
        temp_v0_5 = func_8006EC80(0);
        temp_v1_6 = temp_v0_5 & 0xFFFF;
        D_8010A5A4 = temp_v0_5;
        if (temp_v1_6 != 0x1000) {
            if (temp_v1_6 < 0x1001) {
                switch (temp_v1_6) {
                case 0x20:
                    goto accept_23;
                case 0x40:
                    goto cancel_sound;
                default:
                    break;
                }
            } else if (temp_v1_6 == 0x4000) {
                goto move_option;
            }
        } else {
move_option:
            func_800AB620(0x50D);
            temp_v1_7 = D_8010A5A4 & 0xFFFF;
            if ((temp_v1_7 == 0x1000) || (temp_v1_7 == 0x4000)) {
                D_8010A5A4 ^= 0x5000;
            }
            cursor = &D_801D8DFA;
            *cursor = func_8018E5EC(*cursor, 1, D_801D8DF7);
            func_8019DB3C();
            return;
        }
        break;
accept_23:
        func_800AB620(0x528);
        /* Complete the sound callback before the state update. */
        ORDER_MEMORY();
        var_v0_3 = 2;
        goto finish_choice;
    case 24:
        func_8006FCFC(0x36);
        temp_v0_6 = func_8006EC80(0);
        D_8010A5A4 = temp_v0_6;
        var_v1_2 = temp_v0_6 & 0xFFFF;
        if (var_v1_2 == 0x20) {
            func_800AB620(0x528);
            var_v0_3 = 2;
            goto finish_choice;
        }
check_cancel:
        if (var_v1_2 != 0x40) return;
cancel_sound:
        func_800AB620(0x529);
        var_v0_3 = 1;
finish_choice:
        D_801DAE50 = var_v0_3;
        base[0xABDA] = 4U;
        return;
    case 40:
        ready &= func_8018E720(2, 0x3A);
        ready &= func_8019C73C();
        if (ready) {
            func_8018E4AC(0x1E, 0x31, 0);
            var_a0 = 3;
            goto finish_exit;
        }
        break;
    case 50:
        ready &= func_8019C73C();
        if (ready) {
            func_8018E4AC(0x1E, 0x31, 0);
            var_a0 = 1;
finish_exit:
            D_801D92BF = 0;
            D_801D92DB = 0;
            func_800171FC(var_a0);
            base[0xABDA] = 0U;
        }
        break;
    }
}
