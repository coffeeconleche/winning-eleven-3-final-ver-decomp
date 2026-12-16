#include "common.h"
extern void func_8005BA78(u8 *, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern void func_80047F6C(u8 *, u32);
extern s32 func_8005385C(u8 *, u32);
extern void func_8004840C(u8 *);
extern void func_800479B8(u8 *, u32);
extern void func_80031B58(u8 *);
extern void func_80034470(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_80053B44(u8 *);
extern void func_8003257C(u8 *);
extern void func_8002A83C(u8 *, u32);
extern void func_8005B908(u8 *);

void func_800318AC(u8 *actor)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 state = actor[0x397];
    /* This initialized value also preserves the saved-register state seen by
       func_8002A83C on its unusual selector path. */
    register u32 one __asm__("$17") = 1;
    u32 compareOne;
    compareOne = 1;
    actor[0x3A7] = one;
    if (state == compareOne) goto case1;
    if ((s32)state < 2) {
        if (state == 0) goto case0;
        goto finish;
    }
    if (state == 2) goto case2;
    if (state == 3) goto case3;
    goto finish;
case0:
        actor[0x3D1] = 4;
        *(u16 *)(actor + 0x3C6) = 3;
        if (actor[0x38D] == scratch[0x2A8]) {
            if (*(u32 *)(actor + 0x3A0) != 0) {
                func_8005BA78(actor, 0x26, actor[0x390]);
            } else if (*(u16 *)(actor + 0x38E) != compareOne) {
                func_8005BA30(actor, 1, 0);
            }
            actor[0x397] = 2;
        } else {
            actor[0x397] = one;
        }
        actor[0x3A4] = actor[0x3AA];
        func_8005BD1C(actor);
        goto finish;
case1:
        func_8005BD1C(actor);
        if ((*(u16 *)(actor + 0x3D4) & *(u16 *)(scratch + 0x1A + actor[0x398] * 2)) != 0)
            *(u16 *)(actor + 0x3C6) += 2;
        func_80047F6C(actor, 1);
        if (func_8005385C(actor, 5)) actor[0x397] = 2;
        goto finish;
case2:
        func_8005BD1C(actor);
        if (*(u32 *)(actor + 0x3A0) != 0) {
            func_8004840C(actor);
            func_800479B8(actor, 1);
        }
        if ((*(u16 *)(actor + 0x3D4) & *(u16 *)(scratch + 0x1A + actor[0x398] * 2)) != 0 &&
            *(s16 *)(actor + 0x3C6) < 16) goto increment;
        func_80031B58(actor);
        if (*(s16 *)(actor + 0x3C2) == 0xFE) goto result254;
        if (*(s16 *)(actor + 0x3C2) == 0xFF) goto result255;
        goto finish;
result254:
        actor[0x396] = 10;
        actor[0x397] = one;
        goto finish;
result255:
        *(u16 *)(actor + 0x3CC) = 1;
        *(u16 *)(actor + 0x3C4) = 0;
        actor[0x3B1] = 0;
        actor[0x396] = 9;
        actor[0x397] = 0;
        func_80034470(actor);
        goto finish;
increment:
        *(u16 *)(actor + 0x3C6) += 2;
        goto finish;
case3:
        func_8005BD1C(actor);
        actor[0x3AA] = func_8005B7CC(actor[0x3AB], actor[0x3AA], 10);
        if (actor[0x390] == 0x1A) {
            if (func_80053B44(actor)) func_8003257C(actor);
            actor[0x396] = 4;
            actor[0x397] = 4;
            actor[0x3AB] = actor[0x3AA];
        }
        goto finish;
finish:
    func_8002A83C(actor, actor[0x3C6]);
    func_8005B908(actor);
}
