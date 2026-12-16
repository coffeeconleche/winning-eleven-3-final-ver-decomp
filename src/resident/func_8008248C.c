#include "types.h"

/* Scratch and record accesses retain the observed byte and halfword widths.
 * Field names and helper APIs beyond these calls remain provisional. */
extern u8 D_800E6D60;
extern u8 D_800E7DE9;
extern u8 D_8010A400;
extern u8 D_800FF748[];
extern u8 *func_8001D004(u32);
extern void func_80083CC0(void);
extern s32 func_80083D94(u8, u8);
extern void func_8005BA30(u8 *, s32, s32);
extern s32 func_8001E6B8(s32);
extern void func_800A8B94(u8 *);
extern void func_800477A0(u8 *, s32);
extern void func_8002283C(void);
extern void func_8004A2D0(void);
extern void func_800A8F3C(void);
extern void func_80051810(void);
extern void func_800171DC(void);
extern s32 func_8004FBC4(s32);
extern void func_800171FC(s32);
#define B(x) (*(u8 *)(scratch + (x)))
#define H(x) (*(u16 *)(scratch + (x)))
#define W(x) (*(u32 *)(scratch + (x)))
#define PEER (*(u8 **)(scratch + 0x2F4))
void func_8008248C(void)
{
    u8 *actor = D_800FF748;
    u8 *scratch = (u8 *)0x1f800000;
    u8 *packet;
    u8 index;
    if (D_800E6D60 != 255) {
        packet = func_8001D004(63);
        packet[D_800E6D60 * 12 + 10] = (W(0x290) & 4) ? 93 : 91;
    }
    /* Helper calls may update scratch or actor fields, so retain each read. */
    switch (D_800E7DE9) {
    case 255:
        func_80083CC0();
        break;
    case 1:
        actor += (u8)(B(0x2AE) % 24) * 1000;
        if (actor[0x396] == 130) {
            actor[0x396] = 54;
            *(u32 *)(actor + 0x3A0) = 0;
            if ((u8)func_80083D94(B(0x2DB), B(0x2DC))) {
                func_8005BA30(actor, 60, 0);
                actor[0x397] = 128;
            } else {
                if (*(u16 *)(actor + 0x38E) != 1)
                    func_8005BA30(actor, 1, 0);
                if (func_8001E6B8(2))
                    actor[0x397] = 96;
                else
                    actor[0x397] = 152;
            }
        }
        func_800A8B94(PEER);
        break;
    case 0:
        actor += (u8)(B(0x2AE) % 24) * 1000;
        if (actor[0x396] == 130) {
            actor[0x396] = 54;
            *(u32 *)(actor + 0x3A0) = 0;
            if (*(u16 *)(actor + 0x38E) != 1)
                func_8005BA30(actor, 1, 0);
            actor[0x397] = 152;
        }
        func_800A8B94(PEER);
        break;
    }
    func_800477A0(PEER, 2);
    func_8002283C();
    PEER[0x3B0] = 1;
    func_8004A2D0();
    func_800A8F3C();
    func_80051810();
    H(0x294)++;
    if (H(0x294) >= 81) {
        packet = func_8001D004(63);
        { u32 round = D_8010A400;
          index = (round & 1) * 5 + (u8)(round % 10) / 2; }
        D_800E6D60 = index;
        packet[index * 12 + 10] = 93;
        D_800E6D60 = 255;
        if ((u8)func_80083D94(B(0x2DB), B(0x2DC))) {
            H(0x294) = 60;
            func_800171DC();
        } else if (func_8004FBC4(0)) {
            D_8010A400++;
            func_800171FC(2);
        }
    }
}
