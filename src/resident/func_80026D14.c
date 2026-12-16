#include "common.h"

/* Native record/scratch access views; helpers perform their own narrowing. */
extern void func_800512B8(u8 *, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern void func_8005BD1C(u8 *);
extern s32 func_8001E6B8(s32);
extern void func_8005B864(u8 *, u32);
extern void func_800498AC(u8 *);
extern s32 func_8005C7A0(s32);
extern void func_8004B0F0(u8 *, u32, s32, s32);
extern u32 func_8009462C(u8 *, s32, u32, s32, s32);
extern u32 func_8005CE30(u32);

#define U16(p,o) (*(u16 *)((p)+(o)))
#define S16(p,o) (*(s16 *)((p)+(o)))
#define U32(p,o) (*(u32 *)((p)+(o)))

void func_80026D14(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 identity = record[0x38D];
    register u8 timer __asm__("$2"); /* aid_timer */
    u8 turn;
    register u32 phase __asm__("$2"); /* aid_phase */
    u32 nextState;
    s32 angle;

    if (identity == scratch[0x240] || identity == scratch[0x241])
        func_800512B8(record, 2);
    record[0x39C] = 1;
    record[0x3D1] = 0;
    U16(record,0x3AE) -= 4;
    switch (record[0x397]) {
    case 0:
        func_8005BA30(record,0x29,0);
        if (U32(record,0x3A0) < 40U) U32(record,0x3A0) = 40;
        goto advance;
    case 1:
        func_8005BD1C(record);
        if (record[0x390] >= 10)
            /* The native multiply wraps to its low word before division. */
            U32(record,0x3A0) = (U32(record,0x3A0) * 9U) / 10U;
        if (record[0x390] == 28) {
            if ((scratch[0x29A] & 255) == 1)
                timer = (u32)func_8001E6B8(8) + 16U;
            else timer = (u32)func_8001E6B8(24) + 32U;
            record[0x3B0] = timer;
            phase = record[0x397];
            U32(record,0x3A0) = 0;
            goto increment;
        }
        break;
    case 2:
        timer = record[0x3B0] - 1;
        record[0x3B0] = timer;
        if (timer == 0 || (scratch[0x29A] & 255) == 7) {
            nextState = 17;
            goto reset;
        }
        break;
    case 16:
        func_8005BA30(record,0x27,0);
        if (U32(record,0x3A0) < 40U) U32(record,0x3A0) = 40;
        record[0x397]++;
        /* fall through */
    case 17:
        func_8005BD1C(record);
        switch (record[0x390]) {
        case 15:
            U32(record,0x3A0) >>= 1;
            break;
        case 30: case 31: case 32: case 33: case 34:
        case 35: case 36: case 37: case 38: case 39:
            U32(record,0x3A0) = (U32(record,0x3A0) * 244U) >> 8;
            break;
        case 40:
            U32(record,0x3A0) = 0;
            break;
        case 53:
            if ((scratch[0x29A] & 255) == 1)
                timer = (u32)func_8001E6B8(8) + 16U;
            else timer = (u32)func_8001E6B8(16) + 64U;
            record[0x3B0] = timer;
advance:
            phase = record[0x397];
increment:
            record[0x397] = phase + 1;
            break;
        }
        break;
    case 18:
        timer = record[0x3B0] - 1;
        record[0x3B0] = timer;
        if (timer == 0 || (scratch[0x29A] & 255) == 7) {
            turn = record[0x3AA];
            if (record[0x3AC] == 0) turn += 64;
            else turn -= 64;
            record[0x3AA] = turn;
            angle = 448 - turn;
            S16(record,0x26) = (angle % 256) * 16;
            func_8005BA30(record,0x21,0);
            nextState = 17;
            record[0x3AD] = 0;
reset:
            record[0x396] = nextState;
            record[0x397] = 0;
        }
        break;
    }
    func_8005B864(record,U16(record,0x3A0));
    func_800498AC(record);
    timer = scratch[0x2A8];
    identity = record[0x38D];
    if (identity == timer) {
        u8 *team;
        func_8004B0F0(record,(record[0x3AA] + (u32)func_8005C7A0(32)) & 255,72,2);
        team = scratch;
        team += record[0x398];
        team[0x2CF] = 1;
        __asm__("" : : "r"(team)); /* aid_team_capture */
        goto update;
    }
    if (identity == scratch[0x2A9]) {
        u8 *team = scratch;
        scratch[0x2A9] = 0;
        team += record[0x398];
        team[0x2CF] = 1;
        goto update;
    }
    if ((scratch[0x2AB] != identity || S16(scratch,0x31C) >= 17) &&
        (func_8009462C(record,12,record[0x3AA],-24,2) & 255)) {
        U32(scratch,0x2B0) = 14;
update:
        scratch[0x2AA] = func_8005CE30(record[0x38D]);
        scratch[0x2AB] = record[0x38D];
    }
}
