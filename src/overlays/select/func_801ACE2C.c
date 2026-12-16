#include "common.h"

typedef struct { u16 x, y; } RectPair;
typedef struct { s16 x, y, step; } ModePosition;
typedef struct { s16 x, y; u16 w, h; u8 bytes[12]; } Fields20;
extern u16 D_800AD638, D_8010A5A4;
extern u8 D_800FF748[], D_801D269C, D_801D269D, D_801D2784[], D_801D92DB[];

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define NATIVE_MATCH 1
extern u8 D_801D86BE;
extern u8 D_801D86BF __asm__("D_801D86BE+1");
#define BYTE_COUNTER D_801D86BE
#define BYTE_CHOICE D_801D86BF
#else
extern u8 D_801D86BE[];
#define BYTE_COUNTER D_801D86BE[0]
#define BYTE_CHOICE D_801D86BE[1]
#endif
extern RectPair D_801D273C[];
extern ModePosition D_801D276C[];
extern Fields20 D_801D8D78;
extern u8 *D_8011D5F4[], *D_8011D73C;
extern s8 D_801D8FA0, D_801D8FB8, D_801D92A3, D_801D92BF, D_801D92B0[];
extern s16 D_801D92AA;

extern void func_800171FC(u32);
extern u32 func_8006EC80(u32);
extern s32 func_8006F07C(u32);
extern s32 func_8006F0DC(u32, u32);
extern void func_8006FCFC(u32);
extern void func_800AB620(s32);

extern s32 func_8018E5EC(s32, s32, s32);
extern s32 func_8018EA08(u16 *, u16, u16, u16 *);
extern void func_8018EC60(u8, u8 *);

/*
 * The retail caller supplies full words to these callees. The native
 * declarations retain those outgoing words; the reference declarations use
 * the narrower types consumed by the callees.
 */
#ifdef NATIVE_MATCH
extern void func_8018E538(u32);
extern s32 func_8018E5B8(u16, s32);
extern void func_80193FB4(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_801940EC(s32,s32,Fields20 *,s32,s32,s32);
extern void func_801941E0(s32,s32,Fields20 *,s32,s32,s32);
extern void func_801942E0(s32,u8 *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
#define RESET_LIST() func_8018E538(0)
#define REG(r) __asm__(r)
#define KEEP3(a,b,c) __asm__ volatile ("" : : "r"(a), "r"(b), "r"(c))
#define SAME(v) __asm__ volatile ("" : "=r"(v) : "0"(v))
#define ORDER_MEMORY() __asm__ volatile ("" : : : "memory")
#define RELEASE_V0() __asm__ volatile ("" : : : "$2")
#define RELEASE_S1() __asm__ volatile ("" : : : "$17")
#define ORDER_S1() __asm__ volatile ("" : : : "$17", "memory")
#define ORDER_V0() __asm__ volatile ("" : : : "$2", "memory")

/*
 * The empty final argument has no ABI slots. Its expression sequences the
 * halfword update after argument evaluation and before the call; the reference
 * form performs the same update as an ordinary expression.
 */
typedef struct {} Empty;
extern void draw_empty(s32,s32,Fields20 *,s32,s32,s32,Empty) __asm__("func_801941E0");
#define DRAW_SHARED(a,b,c,d,e,f,value) draw_empty(a,b,c,d,e,f,({ Empty unit = {}; D_801D8D78.h = (value); unit; }))
#else
extern void func_8018E538(void);
extern u16 func_8018E5B8(u16, s32);
extern void func_80193FB4(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8);
extern void func_801940EC(u8,u32,Fields20 *,u8,u16,u8);
extern void func_801941E0(u8,u32,Fields20 *,u8,u16,u8);
extern void func_801942E0(u8,u8 *,u16,u16,u16,u8,u8,u8,u8,u8,u16,u8);
#define RESET_LIST() func_8018E538()
#define REG(r)
#define KEEP3(a,b,c) ((void)(a), (void)(b), (void)(c))
#define SAME(v) ((void)(v))
#define ORDER_MEMORY() ((void)0)
#define RELEASE_V0() ((void)0)
#define RELEASE_S1() ((void)0)
#define ORDER_S1() ((void)0)
#define ORDER_V0() ((void)0)
#define DRAW_SHARED(a,b,c,d,e,f,value) (D_801D8D78.h = (value), func_801941E0(a,b,c,d,e,f))
#endif

s32 func_801ACE2C(u32 arg0) {
    register s32 render_index;
    register s32 render_color;
    register Fields20 *rect REG("$6");
    register s32 render_zero;
    register s32 call_one;
    register u32 counter REG("$2");
    register s32 chosen;
    register u8 **texture REG("$18");
    register s32 height;
    register s32 var_v1_2;
    register s32 compare_one;
    register s32 draw_one;
    register s32 color_blue REG("$2");
    register Fields20 *box REG("$16");
    register s32 box_a0 REG("$4");
    register s32 box_a1 REG("$5");
    register s32 box_a3 REG("$7");
    register s32 tex_a0 REG("$4");
    register u8 *tex_arg;
    register s32 tex_a2 REG("$6");
    register s32 tex_a3 REG("$7");
    register s32 loop_four;
    u32 rect_index;
    register s32 loop_peak;
    register u32 add_two REG("$2");
    register u32 state_two REG("$2");
    s32 temp_a1;
    s16 temp_v0;
    s16 temp_v0_3;
    s32 temp_a0;
    s32 temp_v1_2;
    s32 var_s1;
    s8 *var_s0;
    s8 *var_s2;
    u16 temp_v0_2;
    register u16 var_v1;
    u8 temp_v0_4;
    u32 var_v0;

    u32 selector = D_800FF748[0xABD8];
    register u32 mode REG("$18") = arg0;
    register s32 one = 1;
    register u8 *base = D_800FF748;
    switch (selector) {
    default:
        return 0;
    case 0x0:
        if (func_8006F07C(0x10) != 0) {
            var_v0 = base[0xABD8];
            BYTE_COUNTER = 0U;
            D_800AD638 = 0;
            var_v0 += 1;
            goto advance_state;
        }
        return 0;
    case 0x1:
        rect_index = BYTE_COUNTER;
        if (rect_index < 0xCU) {
            render_index = 2;
            render_color = 0x70000000;
            rect = &D_801D8D78;
            rect->x = 0;
            D_801D8D78.y = 0;
            D_801D8D78.w = D_801D273C[rect_index].x;
            var_v1 = D_801D273C[rect_index].y;
            D_801D8D78.bytes[0] = 0x20;
            D_801D8D78.bytes[1] = 0x20;
            D_801D8D78.bytes[2] = 0x60;
            render_zero = 0;
            goto render_transition;
        }
        var_v0 = base[0xABD8];
        var_v0 += 1;
        goto advance_state;
    case 0x2:
        func_80193FB4(3, 0x3021, 0, 0,
                     D_801D276C[mode].y + (D_800AD638 * D_801D276C[mode].step),
                     0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 1, 1);
        func_801942E0(0, D_8011D5F4[D_801D2784[mode]], -0x64,
                     D_801D276C[mode].x, 0xC8, 3, 1, 0, 0, 3, 1, 1);
        var_v0 = base[0xABD8];
        var_v0 += 1;
        goto advance_state;
    case 0x3:
        func_8006FCFC(0x36);
        temp_v0 = func_8006EC80(0);
        D_8010A5A4 = temp_v0;
        temp_v1_2 = temp_v0 & 0xFFFF;
        if ((temp_v1_2 == 0x1000) || (temp_v1_2 == 0x4000)) {
            temp_v0_2 = func_8018E5EC(D_800AD638, 0, D_801D2784[mode + 4] - 1);
            temp_a1 = D_801D276C[mode].step;
            D_800AD638 = temp_v0_2;
            *(s16 *)(base + 0x5E4A) = (s16) (D_801D276C[mode].y + ((temp_v0_2 & 0xFFFF) * temp_a1));
            func_800AB620(0x50D);
            return 0;
        }
        if (temp_v1_2 == 0x20) {
            func_800AB620(0x528);
            if (mode < 2U) {
                s32 submode;
                compare_one = 1;
                submode = D_800AD638;
                if (submode == compare_one) goto select_state_30;
                if (submode < 2) {
                    if (submode == 0) goto select_state_20;
                    return 0;
                }
                if (submode != 2) return 0;
                RELEASE_V0();
                goto select_state_40;
            } else {
                if (mode == 3) {
                    chosen = D_800AD638;
                    if (chosen == 0) {
select_state_20:
                        base[0xABD8] = 0x14;
                        return 0;
                    }
                    goto check_other_selection;
                }
                chosen = D_800AD638;
                if (chosen != 0) {
check_other_selection:
                    if (chosen != 1) return 0;
                    goto select_state_40;
                }
select_state_30:
                base[0xABD8] = 0x1E;
                return 0;
select_state_40:
                base[0xABD8] = 0x28;
                return 0;
            }
        }
        if (temp_v1_2 == 0x40) {
            func_800AB620(0x529);
            base[0xABD8] = 0x32U;
            return 0;
        }
        break;
    case 0x14:
        func_8006FCFC(0x36);
        if (func_8006F0DC(0x40, 0) != 0) {
            var_v0 = base[0xABD8];
            var_v0 += 1;
            goto advance_state;
        }
        return 0;
    case 0x15:
        RESET_LIST();
        base[0x5E3C] = 0;
        D_801D8FA0 = 0;
        D_801D92DB[0] = 0;
        func_800171FC(0x81);
        state_two = 2;
        base[0xABDA] = 0;
        ORDER_MEMORY();
        base[0xABD8] = state_two;
        return 0;
    case 0x1E:
        var_v0 = base[0xABD8];
        base[0x5E3C] = 0;
        D_801D8FA0 = 0;
        var_v0 += 1;
        goto advance_state;
    case 0x1F:
        one &= func_8018EA08((u16 *)(D_801D92DB + 9), 0, 0x10, (u16 *)(D_801D92DB + 5));
        one &= func_8018EA08((u16 *)(D_801D92DB + 11), 0, 8, (u16 *)(D_801D92DB + 7));
        if (!one) return 0;
        RELEASE_S1();
        goto reset_and_advance;
    case 0x20:
        if (func_8006F0DC(0x40, 0) != 0) {
            return 2;
        }
no_action:
        return 0;
    case 0x28:
        box_a0 = 1;
        box_a1 = 0;
        box = &D_801D8D78;
        rect = box;
        box_a3 = 0;
        BYTE_CHOICE = 1U;
        box->x = 0;
        D_801D8D78.w = 0xC8;
        D_801D8D78.h = 0x50;
        ORDER_S1();
        color_blue = 0x30;
        draw_one = 1;
        SAME(draw_one);
        D_801D8D78.y = 0;
        D_801D8D78.bytes[0] = 0;
        D_801D8D78.bytes[1] = 0;
        D_801D8D78.bytes[2] = color_blue;
        func_801941E0(box_a0, box_a1, rect, box_a3, draw_one, draw_one);
        D_801D8D78.x = -0x32;
        D_801D8D78.w = 0x64;
        D_801D8D78.h = 0x10;
        D_801D8D78.bytes[0] = 0;
        D_801D8D78.bytes[1] = 0;
        D_801D8D78.bytes[2] = 0;
        D_801D8D78.bytes[3] = 0;
        D_801D8D78.bytes[4] = 0;
        D_801D8D78.bytes[5] = 0;
        D_801D8D78.bytes[6] = 0;
        D_801D8D78.bytes[7] = 0;
        D_801D8D78.bytes[8] = 0;
        D_801D8D78.bytes[9] = 0;
        D_801D8D78.bytes[10] = 0;
        D_801D8D78.bytes[11] = 0;
        D_801D8D78.y = (BYTE_CHOICE * 0x16) - 8;
        func_801940EC(0, 0, &D_801D8D78, 2, draw_one, draw_one);
        tex_a0 = 0;
        tex_a2 = -0x64;
        tex_a3 = -0x1E;
        KEEP3(tex_a0, tex_a2, tex_a3);
        texture = &D_8011D73C;
        height = 0xC8;
        tex_arg = *texture;
        func_801942E0(tex_a0, tex_arg, tex_a2, tex_a3, height, 3, draw_one, 0, 0, 3, 0, draw_one);
        tex_a0 = 1;
        tex_a2 = -0x64;
        tex_a3 = -8;
        tex_arg = *texture;
        func_801942E0(tex_a0, tex_arg, tex_a2, tex_a3, height, 3, draw_one, 6, 0, 0xC, 0, draw_one);
        var_v0 = base[0xABD8];
        var_v0 += 1;
        goto advance_state;
    case 0x29:
        base[0x5E3C] = 0;
        var_s2 = D_801D92B0;
        var_s1 = 0;
        loop_peak = 0x62;
        var_s0 = D_801D92B0 + 2;
        do {
            var_v1_2 = (var_s1 * 8) + func_8018E5B8(0x40, 1);
            if (var_v1_2 >= 0x40) {
                var_v1_2 = loop_peak - var_v1_2;
            }
            var_v1_2 >>= 1;
            var_s1 += 1;
            *var_s2 = var_v1_2 * 3;
            ORDER_V0();
            loop_four = var_v1_2 * 4;
            var_s0[-1] = (s8) var_v1_2;
            var_s0[0] = loop_four;
            var_s0 += 3;
            var_s2 += 3;
        } while (var_s1 < 4);
        temp_v0_3 = func_8006EC80(0);
        D_8010A5A4 = temp_v0_3;
        temp_a0 = temp_v0_3 & 0xFFFF;
        if ((temp_a0 == 0x1000) || (temp_a0 == 0x4000)) {
            temp_v0_4 = func_8018E5EC((u16) BYTE_CHOICE, 0, 1);
            BYTE_CHOICE = temp_v0_4;
            D_801D92AA = ((temp_v0_4 & 0xFF) * 0x16) - 8;
            func_800AB620(0x50D);
            return 0;
        }
        D_801D269D = 1;
        D_801D269C = BYTE_CHOICE;
        if (temp_a0 == 0x20) {
            func_800AB620(0x528);
            D_801D269D = 0;
            D_801D8FB8 = 0;
            if (BYTE_CHOICE == 1) {
                var_v0 = base[0xABD8];
                var_v0 += 1;
                goto advance_state;
            }
            add_two = base[0xABD8];
            add_two += 2;
            base[0xABD8] = add_two;
            return 0;
        }
        if (temp_a0 == 0x40) {
            func_800AB620(0x529);
            var_v0 = base[0xABD8];
            D_801D269D = 0;
            D_801D8FB8 = 0;
            var_v0 += 1;
            goto advance_state;
        }
        return 0;
    case 0x2A:
        D_801D92A3 = 0;
        D_801D92BF = 0;
        D_801D8FA0 = 0;
        func_8018EC60(0, D_8011D5F4[D_801D2784[mode]]);
        state_two = 2;
        base[0xABD8] = state_two;
        return 0;
    case 0x2B:
        if (func_8006F0DC(0x10, 0) != 0) {
            return 3;
        }
        goto no_action;
    case 0x32:
        var_v0 = base[0xABD8];
        base[0x5E3C] = 0;
        D_801D8FA0 = 0;
        BYTE_COUNTER = 0U;
        var_v0 += 1;
        goto advance_state;
    case 0x33:
        rect_index = BYTE_COUNTER;
        if (rect_index < 0xCU) {
            render_index = 2;
            render_color = 0x70000000;
            rect = &D_801D8D78;
            rect->x = 0;
            D_801D8D78.y = 0;
            D_801D8D78.w = D_801D273C[rect_index].x;
            var_v1 = D_801D273C[rect_index].y;
            render_zero = 0;
render_transition:
            call_one = 1;
            DRAW_SHARED(render_index, render_color, rect, render_zero, call_one, call_one, var_v1);
            counter = BYTE_COUNTER;
            counter += 1;
            BYTE_COUNTER = counter;
            return 0;
        }
reset_and_advance:
        var_v0 = base[0xABD8];
        D_801D92DB[0] = 0;
        var_v0 += 1;
advance_state:
        base[0xABD8] = var_v0;
        return 0;
    case 0x34:
        return 1;
    }
    return 0;
}
