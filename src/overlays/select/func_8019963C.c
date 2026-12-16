#include "common.h"

/* Initialized matching-build identities preserve the measured call and capture order.
 * The reference forms keep the initialized values unchanged. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define SELECT_REG(name) __asm__(name)
#define SELECT_KEEP(value) __asm__ volatile("" : "=r"(value) : "0"(value))
#define SELECT_ARG3(a0, a2) ({ register s32 value = 3; \
    __asm__("" : "=r"(value) : "0"(value), "r"(a0), "r"(a2) : "memory"); value; })
#define BIT2_WORD(x) (((s32)(x) >> 2) & 1)
#else
#define SELECT_REG(name)
#define SELECT_KEEP(value) ((void)(value))
#define SELECT_ARG3(a0, a2) ((void)(a0), (void)(a2), 3)
#define BIT2_WORD(x) (((u32)(x) >> 2) & 1)
#endif

extern u8 D_800FF748[];
extern u16 D_8010A5A4;
extern u8 *D_8011D668[];
extern u32 D_801DA058, D_801DA05C, D_801DA060, D_801DA064;
extern void func_800171C4(u32);
extern void func_800171DC(void);
extern void func_800171FC(u32);
extern u8 *func_8001D004(u16);
extern s32 func_8001E6B8(s32);
extern void func_8002247C(void);
extern void func_800501DC(u32);
extern void func_8005C49C(void);
extern s32 func_8006EC80(u32);
extern s32 func_8006F07C(u32);
extern s32 func_8006F0DC(s32, s32);
extern s32 func_8006FA60(u32, u32);
extern s32 func_8006FA84(u32, u32);
extern s32 func_8006FB90(u32, u32, u32);
extern s32 func_8006FBCC(u32, u32, u32);
extern void func_8006FCFC(u32);
extern void func_800730F8(void);
extern void func_800AB620(s32);
extern void func_8018E4AC(u8, u8, u8);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
/* Incoming word is native register context; this helper ignores it. */
extern void func_8018E538(s32);
#define E538_CONTEXT(x) func_8018E538(x)
#else
extern void func_8018E538(void);
#define E538_CONTEXT(x) ((void)(x), func_8018E538())
#endif
extern s32 func_8018E5EC(s32, s32, s32);
extern s32 func_8018E720(u8, u32);
extern s32 func_8018E994(s16 *, s32, s32);
extern void func_8018EC60(u8, u8 *);
extern void func_80193FB4(u8, u16, u32, u16, u16, u8, u8, u16, u16, u16, u16, u8, u8, u8, u32, u8, u8);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
/* Caller word view: the callee stores only the documented byte/halfword parts. */
extern void func_801942E0(s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#else
extern void func_801942E0(u8, u8 *, u16, u16, u16, u8, u8, u8, u8, u8, u16, u8);
#endif
extern void func_80198688(void);
extern void func_80199E8C(void);
extern void func_8019A168(void);
extern s32 func_8019A2A0(void);
extern s32 func_8019A340(void);
extern s32 func_8019E620(void);
extern u32 func_801A6400(void);
extern void func_801C4DE8(void);

void func_8019963C(void) {
    s32 state;
    s32 next_state;
    register s32 ready = 1;
    register u8 *base = D_800FF748;
    register u8 *scratch = (u8 *)0x1F800000;
    s32 ready_one_first;
    s32 ready_one_second;
    s32 ready_one_third;
    s32 ready_a_first;
    s32 ready_a_second;
    s32 ready_f;
    u32 tick;
    s32 menu_result;
    u32 screen_result;
    s32 buttons_word;
    s32 game_mode;
    register s32 endArg;
    u8 selection;
    u16 buttons;
    u8 next_choice;
    u8 selector;

    selector = *(scratch + 0x29B);
    switch (selector) {
    case 0x0:
        state = 0x14;
        if ((*(scratch + 0x2E1) & 0xFF) != 5) {
            func_8019A168();
            func_800171DC();

            return;
        }
        goto transition_and_clear;
    default:
        return;
    case 0x1:
        ready_one_first = ready & func_8018E994((s16 *)(base + 0x5E08), 0x1000, 0x100);
        SELECT_KEEP(ready_one_first);
        ready_one_second = ready_one_first & func_8018E994((s16 *)(base + 0x5E30), 0x1000, 0x100);
        ready_one_third = ready_one_second & func_8019A2A0();
        SELECT_KEEP(ready_one_third);
        if (ready_one_third & func_8018E720(1, *(scratch + 0x2E2) + 0x1D)) {
            func_800171DC();

            return;
        }
        break;
    case 0x2: {
        {
            register s32 a0 SELECT_REG("$4") = 0;
            register s32 a2 SELECT_REG("$6") = -0xA2;
            func_801942E0(a0, D_8011D668[*(const volatile u8 *)(scratch + 0x2E2)],
                          a2, 0x45, 0x147, 0, 1, 0, 0, SELECT_ARG3(a0, a2), 2, 1);
        }
        func_80193FB4(3, 0x301F, 0, 0, *(volatile u8 *)(scratch + 0x2E2) * 0x18, 0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        func_80193FB4(4, 0x301E, 0, 0, *(scratch + 0x2E2) * 0x18, 0x18, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        func_8006FA60(*(scratch + 0x2E2) + 0x13, 0x1F);
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        func_800171DC();

        return;
    }
    case 0x3:
        tick = D_801DA05C + 1;
        D_801DA05C = tick;
        if (tick == 3) {
            D_801DA05C = 0;
            D_801DA058 = (D_801DA058 + 1) & 7;
        }
        func_8006FB90(4, 0, (BIT2_WORD(D_801DA058) * 0x18) | 0x80);
        func_8006FB90(4, 1, (BIT2_WORD(7U - D_801DA058) * 0x18) | 0x80);
        func_8006FBCC(4, 0, (D_801DA058 & 3) * 0x18);
        func_8006FBCC(4, 1, ((7U - D_801DA058) & 3) * 0x18);
        func_8006FCFC(0x36);
        buttons = func_8006EC80(0);
        buttons_word = buttons & 0xFFFF;
        D_8010A5A4 = buttons;
        if ((buttons_word == 0x1000) || (buttons_word == 0x4000)) {
            func_8006FA60(*(scratch + 0x2E2) + 0x13, 0x1E);
            func_800AB620(0x50D);
            next_choice = func_8018E5EC(*(scratch + 0x2E2), 0, 4);
            *(scratch + 0x2E2) = next_choice;
            func_8006FA60((next_choice & 0xFF) + 0x13, 0x1F);
            {
                register s32 scaled;
                register s32 next;
                scaled = *(volatile u8 *)(scratch + 0x2E2) * 0x18;
                next = *(volatile u8 *)(scratch + 0x2E2);

                (*(s16 *)(base + 0x5E4A)) = (s16) scaled;
                scaled = next * 0x18;
                next = *(volatile u8 *)(scratch + 0x2E2);

                (*(s16 *)(base + 0x5E72)) = (s16) scaled;

                func_8018EC60(0, D_8011D668[next]);
            }
            return;
        }
        if ((buttons_word == 0x40) || (buttons_word == 0x20)) {
            func_8006FA84(3, 0);
            func_8006FA84(4, 0);
            if (D_8010A5A4 == 0x20) {
                func_800AB620(0x528);
                next_state = 0xF;
            } else {
                func_800AB620(0x529);
                next_state = 0xA;
            }
            func_800171FC(next_state);
            D_801DA058 = 0;
            return;
        }
        break;
    case 0xA:
        ready_a_first = ready & func_8018E994((s16 *)(base + 0x5E08), 0, 0x100);
        SELECT_KEEP(ready_a_first);
        ready_a_second = ready_a_first & func_8018E994((s16 *)(base + 0x5E30), 0, 0x100);
        if (ready_a_second & func_8019A340()) {
            (*(u8 **)(base + 0x5DF4)) = func_8001D004(0x3004);
            func_80199E8C();
            func_8018E4AC(0x13, 0x1D, 0);
            func_800171C4(1);
            func_800171FC(3);
            return;
        }
        break;
    case 0xF:
        ready_f = ready & func_8019A340();
        SELECT_KEEP(ready_f);
        if (ready_f & func_8018E720(2, *(scratch + 0x2E2) + 0x1D)) {
            func_8018E4AC(3, 0x35, 0);
            func_8018E4AC(0x13, 0x1D, 0);
            state = 0x14;
            goto transition_and_clear;
        }
        break;
    case 0x14:
        menu_result = func_8019E620();
        switch (menu_result) {
        case 1:
            if ((*(scratch + 0x2E1) & 0xFF) == 5) {
                func_800171C4(1);
                func_800171FC(1);
                *(scratch + 0x330) = 0;
                (*(s16 *)(base + 0xABD6)) = 0;
                return;
            }
            func_800171FC(0);
            return;
        case 2:
            game_mode = *(scratch + 0x2E1) & 0xFF;
            if (game_mode == 5) {
                endArg = 0x32;

                selection = 6;
                *(scratch + 0x2E4) = 0;
                *(scratch + 0x2E5) = 0;
                goto store_selection;
            }
            state = 0x1E;
            if (game_mode == 4) {
                *(scratch + 0x2E4) = func_8001E6B8(0xA) < 2;
                *(scratch + 0x2E5) = func_8001E6B8(0xA) < 2;
                selection = func_8001E6B8(6);
                endArg = 0x32;

store_selection:
                *(scratch + 0x2E3) = selection;
                *(scratch + 0x330) = 0;
                (*(s16 *)(base + 0xABD6)) = 0;
                func_800171FC(endArg);
                return;
            }
            goto transition_and_clear;
        }
        break;
    case 0x1E:
        screen_result = func_801A6400();
        switch (screen_result) {
        case 1:
            func_800171FC(0x14);
            return;
        case 2:
            func_800171FC(0x28);
            return;
        }
        break;
    case 0x28:
        (*(s16 *)(base + 0xABD6)) = 0;
        func_800171FC(0x32);
        return;
    case 0x32:
        if (func_8006F0DC(0x10, 0) != 0) {
            register u32 kind;
            s32 first;
            register u32 bits;
            register s32 two;
            E538_CONTEXT(0);
            kind = 0x2B;
            first = *(volatile u8 *)(scratch + 0x2DD);
            *(scratch + 0x330) = 0;
            (*(s16 *)(base + 0xABD6)) = 0;
            (*(u8 *)(base + 0x8F21)) = 0U;
            SELECT_KEEP(first);
            two = 2;
            if (first == kind) {
                bits = (*(volatile u8 *)(base + 0x8F21));
                *(scratch + 0x2DD) = two;
                (*(u8 *)(base + 0x8F21)) = (u8) (bits | 2);
            }

            {
                register s32 second = *(volatile u8 *)(scratch + 0x2DE);

                ready = 1;
                if (second == kind) {
                    SELECT_KEEP(two);
                    two = 2;
                    bits = (*(volatile u8 *)(base + 0x8F21));
                    *(scratch + 0x2DE) = two;
                    (*(u8 *)(base + 0x8F21)) = (u8) (bits | 4);
                }
            }
            (*(u8 *)(base + 0xABDA)) = 0;
            (*(u8 *)(base + 0xABD8)) = 0;
            *(scratch + 0x1EC) = ready;
            (*(u8 *)(base + 0xAC21)) = 0;
            (*(u8 *)(base + 0xAC20)) = 0;

            func_8005C49C();
            func_800501DC(0);
            func_800501DC(1);
            func_80198688();
            func_8002247C();
            if ((u32) (*(scratch + 0x2E1) - 1) < 2U) {
                func_800730F8();
            }
            *(scratch + 0x299) = ready;
            return;
        }
        break;
    case 0x3C:
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        E538_CONTEXT(0);
        func_800171DC();

        return;
    case 0x3D:
        func_801C4DE8();
        (*(u8 **)(base + 0x5DF4)) = func_8001D004(*(scratch + 0x2E1) + 0x3005);
        (*(s16 *)(base + 0x5E30)) = 0x1000;
        (*(s16 *)(base + 0x5E08)) = 0x1000;
        func_800171DC();

        return;
    case 0x3E:
        if (func_8006F07C(0x40) != 0) {
            func_800171DC();

            return;
        }
        break;
    case 0x3F:
        state = 0x14;
transition_and_clear:
        func_800171FC(state);
        (*(u8 *)(base + 0xABDA)) = 0;
        return;
    }
}
