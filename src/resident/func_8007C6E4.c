#include "common.h"

/* Partial view compatible with the recovered func_800537D0 definition. */
typedef struct {
    u8 before38E[0x38E];
    u16 key38E;
    u8 between390[6];
    u8 mode396;
    u8 state397;
} Record537;

extern u8 D_800FF748[], D_800EF9C8;
extern u16 D_800E6B86;
extern s32 func_8004FB68(u32), func_8004FBC4(u32);
extern s32 func_800537D0(Record537 *);
extern void func_800477A0(u8 *, u32);
extern u8 *func_8001D004(u16);
extern void func_8004A2D0(void), func_800171C4(u32);

/* These unprototyped views preserve the observed call-site registers.
 * 59E7C's recovered body consumes the first record; the original caller
 * also computes a second record into $a1. 2283C and 51810 forward some
 * incoming register residue through helper paths; their native APIs need
 * reconciliation before treating these views as portable C prototypes. */
extern void func_80059E7C(), func_8002283C(), func_80051810(), func_8007CC00();

#define H(p, o) (*(u16 *)((p) + (o)))
#define S(p, o) (*(s16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))

void func_8007C6E4(void)
{
    u8 *base = D_800FF748, *scratch = (u8 *)0x1F800000, *row, *desc;
    s32 i;
    u8 player;

    if (H(scratch, 0x294) < 10)
        func_8004FB68(0);
    row = base + 1000;
    for (i = 0; i < 22; i++, row += 1000) {
        if (func_800537D0((Record537 *)row)) {
            row[0x396] = 50;
            row[0x397] = 0;
        }
    }

    row = base + (u8)(scratch[0x2AD] % 24U) * 1000;
    if (H(scratch, 0x294) == 22) {
        func_80059E7C(row, base + (u8)(scratch[0x2AE] % 24U) * 1000);
    }
    /* Reread the timer after the callback. */
    if (H(scratch, 0x294) >= 41) {
        {
            u32 side = row[0x398];
            u32 col = row[0x392];

            {
                u32 off = side * 22 + (u32)base;
                u32 bias = 0x88A5;

                player = *(u8 *)(off + bias + col);
            }
        }
        desc = func_8001D004(48);
        if (scratch[0x2AF] == 2) {
            if (!(W(scratch, 0x290) & 8))
                desc[player * 12 + 0x22] = 7;
            else
                desc[player * 12 + 0x22] = 91;
        } else {
            if (!(W(scratch, 0x290) & 8))
                desc[0x2E] = 11;
            else
                desc[0x2E] = 91;
        }
    }

    if (S(base, 0x6232) > 0) {
        H(base, 0x6232) -= 2;
        H(base, 0x620A) -= 2;
        H(base, 0x61E2) -= 2;
    }
    func_800477A0(row, 5);
    func_8002283C();
    func_8004A2D0();
    func_80051810();
    func_8007CC00();

    H(scratch, 0x294)++;
    if (H(scratch, 0x294) >= 301 &&
        (!D_800E6B86 || H(scratch, 0x294) >= 501)) {
        if (func_8004FBC4(0)) {
            base[0x59D8] = 0;
            D_800EF9C8 = 4;
            func_800171C4(11);
        }
    }
}
