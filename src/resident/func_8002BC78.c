#include "common.h"

/* Native record/scratch access views; complete layouts and gameplay names
 * remain unproven. This function adds no storage. */
extern u8 D_8010C32B[];
extern void func_8002C204(u8 *);
/* One real actor argument. The opaque original helper may use incoming s2
 * on a native fallback. This caller leaves s2 untouched; matching bytes
 * preserve that boundary without an invented argument or portable API. */
extern void func_8002C28C(u8 *);
extern void func_8002D9F4(u8 *);
extern void func_800479B8(u8 *, u32);
extern void func_80047F6C(u8 *, u32);
extern void func_800498AC(u8 *);
extern s32 func_8005385C(u8 *, u32);
extern s32 func_80053B44(u8 *);
extern void func_80054A1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_8001E6B8(s32);

void func_8002BC78(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 state = actor[0x397];
    u32 counter;
    s32 x;
    s32 valid;
    u32 offset;

    actor[0x3A7] = 1;
    switch (state) {
    case 0:
        actor[0x3D1] = 4;
        func_8002C204(actor);
        func_80054A1C(actor);
        actor[0x3B0] = scratch[0x332];
        if (actor[0x38D] == scratch[0x2A8]) func_8002C28C(actor);
        else actor[0x397] = 1;
        func_8005BD1C(actor);
        break;
    case 1:
    case 2:
        func_8005BD1C(actor);
        func_80047F6C(actor, 1);
        if (func_8005385C(actor, 3) != 0) func_8002C28C(actor);
        break;
    case 3:
        func_8005BD1C(actor);
        switch (actor[0x390]) {
        case 9:
            if (func_80053B44(actor) != 0) {
                func_8002D9F4(actor);
                actor[0x3AB] = (*(u8 **)(scratch + 0x2F4))[0x3A4];
            }
            break;
        case 22:
            if ((u32)(*(u16 *)(actor + 0x3C4) - 2) < 2U) {
                actor[0x397] = 16;
            } else {
                actor[0x396] = 24;
                actor[0x397] = 0;
            }
            break;
        }
        if (actor[0x390] < 14U) {
            actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 5);
        }
        if (actor[0x390] < 9U && actor[0x38D] != scratch[0x2A8]) break;
        counter = *(u32 *)(actor + 0x3A0);
check12:
        /* Preserve the common counter test, then join the actual store tails. */
        if (counter < 13U) goto clearCounter;
        goto storeCounter;
    case 5:
        func_8005BD1C(actor);
        switch (actor[0x390]) {
        case 4:
            if (func_80053B44(actor) != 0) {
                u32 input;
                u8 adjusted;
                func_8002D9F4(actor);
                input = (*(u8 **)(scratch + 0x2F4))[0x3A4];
                if (actor[0x3AC] == 0) adjusted = input + 40;
                else adjusted = input - 40;
                actor[0x3AB] = adjusted;
            }
            break;
        case 5:
            if ((u32)(*(u16 *)(actor + 0x3C4) - 2) < 2U) actor[0x397] = 16;
            break;
        case 16:
            actor[0x396] = 24;
            actor[0x397] = 0;
            break;
        }
        if (actor[0x390] >= 5U) {
            counter = *(u32 *)(actor + 0x3A0);
            if (counter < 17U) *(u32 *)(actor + 0x3A0) = 0;
            else *(u32 *)(actor + 0x3A0) = counter - 16;
        }
        if (actor[0x390] < 9U) actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 5);
        break;
    case 6:
        func_8005BD1C(actor);
        if (actor[0x390] >= 3U) {
            func_8005BA30(actor, 19, 2);
            if (func_80053B44(actor) != 0) {
                func_8002D9F4(actor);
                actor[0x3AB] = (*(u8 **)(scratch + 0x2F4))[0x3A4];
            }
            actor[0x397] = 7;
        }
        actor[0x3AA] = func_8005B7CC((actor[0x3AB] + 128) & 255, actor[0x3AA], 12);
        counter = *(u32 *)(actor + 0x3A0);
        goto check12;
    case 7:
        func_8005BD1C(actor);
        if (actor[0x390] == 11) {
            if ((u32)(*(u16 *)(actor + 0x3C4) - 2) < 2U) actor[0x397] = 16;
            else {
                func_8005BA30(actor, 38, 0);
                *(u32 *)(actor + 0x3A0) = 48;
                actor[0x396] = 24;
                actor[0x397] = 0;
            }
        }
        if (actor[0x390] < 7U) {
            u32 input = actor[0x3AA];
            u8 adjusted;
            if (actor[0x3AC] == 0) adjusted = input + 3;
            else adjusted = input - 3;
            actor[0x3AA] = adjusted;
        }
        counter = *(u32 *)(actor + 0x3A0);
        if (counter < 13U) {
clearCounter:
            *(u32 *)(actor + 0x3A0) = 0;
        } else {
storeCounter:
            *(u32 *)(actor + 0x3A0) = counter - 12;
        }
        break;
    case 16:
        if (*(u16 *)(actor + 0x38E) != 38) func_8005BA30(actor, 38, 1);
        offset = actor[0x392] * 12;
        offset += actor[0x398] * 264;
        /* The divisor is even in [-12,18]; multiplication also covers
         * negative values without a signed-left-shift assumption. */
        actor[0x3D0] = func_8001E6B8((9 - (D_8010C32B[offset] & 15)) * 2) + 3;
        actor[0x397]++;
    case 17:
        func_8005BD1C(actor);
        {
            s32 input = *(s16 *)(actor + 2);
            s32 adjusted;
            if (actor[0x399] == 0) adjusted = input + 4096;
            else adjusted = input - 4096;
            *(u16 *)(scratch + 0xF8) = adjusted;
        }
        *(u16 *)(scratch + 0xFC) = *(u16 *)(actor + 6);
        func_800479B8(actor, 0);
        if (actor[0x3D0] == 0) {
            actor[0x3D0] = 90;
            actor[0x397]++;
        }
        break;
    case 18:
        func_8005BD1C(actor);
        {
            s32 input = *(s16 *)(actor + 2);
            s32 adjusted;
            if (actor[0x399] == 0) adjusted = input + 4096;
            else adjusted = input - 4096;
            *(u16 *)(scratch + 0xF8) = adjusted;
        }
        *(u16 *)(scratch + 0xFC) = *(u16 *)(actor + 6);
        func_800479B8(actor, 1);
        x = *(s16 *)(actor + 2);
        if (actor[0x399] != 0) valid = -x < 0x32A1;
        else valid = x < 0x32A1;
        if (!valid || (scratch + actor[0x398])[0x2CF] == 1) {
            actor[0x396] = 0;
            actor[0x397] = 0;
        } else if (actor[0x3D0] == 0) {
            actor[0x396] = 24;
            actor[0x397] = 0;
        }
        break;
    }
    func_8005B908(actor);
    func_800498AC(actor);
}
