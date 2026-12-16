#include "common.h"

/* A word-aligned view of the 32-byte scratchpad copy. */
typedef struct { u32 words[8]; } ScratchMatrix;

extern u8 D_800FF748[];
extern u8 D_8010A320, D_8010C2A2;
extern void func_80015F28(void), func_80015F80(void);
extern void func_80016108(void), func_8001617C(void);
extern void func_80016F44(void), func_8001E778(void), func_80016F88(void);
extern void func_80051810(void), func_80020C14(void);
/* This call site also clears a1. The callee consumes the actor address. */
extern void update_paused_actor(s32, s32) __asm__("func_80096094");
extern s32 func_80070008(void);
extern void func_800AB620(s32), func_8004FAC0(s32, s32);
extern void func_80017178(s32), func_8005ADE4(void);
extern void func_80050510(s32);
/* Native call site forwards the a0 left by func_80050510 and its callees. */
extern void func_8005A100();

extern u8 pause_flag __asm__("0x1F8002A0");
extern u8 game_state __asm__("0x1F800298");
extern u8 phase_blocked __asm__("0x1F8002CE");
extern u8 phase_state __asm__("0x1F80029A");
extern u8 presentation_flag __asm__("0x1F8001EC");
extern u8 actor_index __asm__("0x1F8002A8");

void func_80015C84(void)
{
    u8 paused = pause_flag;
    u8 *actors = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;

    if (!paused) {
        switch (game_state) {
        case 0:
            func_80015F28();
            return;
        case 1:
            func_80015F80();
            return;
        case 2:
            func_80016108();
            return;
        case 3:
            func_8001617C();
            return;
        case 4:
            func_80016F44();
            return;
        case 5:
            func_8001E778();
            return;
        case 6:
            func_80016F88();
            return;
        }
        return;
    }

    if (game_state == 5 && D_8010A320 != 3 && !phase_blocked) {
        u32 phase = phase_state;
        presentation_flag = 0;
        if (phase == 0) {
            u32 index = actor_index;
            update_paused_actor((s32)(actors + (u8)(index % 24U) * 1000U), 0);
        } else if (phase < 2) {
            func_80051810();
            *(ScratchMatrix *)(scratch + 0x210) = *(ScratchMatrix *)(scratch + 0x1F0);
        }
        func_80020C14();
    }

    switch (func_80070008()) {
    case 1:
        scratch[0x2A0] = 0;
        scratch[0x2A1] = 0;
        func_800AB620(2);
        func_8004FAC0(0x10, 0);
        func_80017178(3);
        D_8010C2A2 = 0x10;
        func_800AB620(0x11);
        func_800AB620(0xF);
        func_800AB620(0x528);
        return;
    case 2:
        scratch[0x2A0] = 0;
        actors[0x6404] = 0;
        func_800AB620(2);
        func_8005ADE4();
        func_80050510(0);
        if ((u16)*(u32 *)(scratch + 0x334))
            func_8005A100();
    }
}
