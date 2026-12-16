#include "common.h"

/* The helper's partial view is shared with its recovered definition. */
typedef struct {
    u8 before2[2];
    u16 half2;
    u8 between4[2];
    u16 half6;
    u32 word8;
    u8 betweenC[4];
    u32 word10;
    u8 between14[0x12];
    u16 half26;
    u8 between28[0x37C];
    u8 copied3A4;
    u8 between3A5[5];
    u8 phase3AA;
} RecordView820;

extern u8 D_800FF748[], D_8010A400, D_800FB5AA[], D_8010C330[];
extern u8 D_800E6D60, D_800E7DE9;
extern void func_80098428(void), func_80081DEC(void);
extern void func_80078CE4(u8 *, u32), func_800512B8(u8 *, u32);
extern void func_8005BA30(u8 *, u32, u32), func_8005C8D0(u8 *, u32, u32);
extern void func_8005B864(RecordView820 *, u16);
extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
extern void func_80051810(void), func_800AB620(s32), func_800171DC(void);
extern u8 *func_8001D004(u16);

#define B(p, o) ((p)[(o)])
#define H(p, o) (*(u16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))

void func_800820A0(void)
{
    u8 *base = D_800FF748, *scratch = (u8 *)0x1F800000, *actor, *ptr;
    s32 i;
    u32 a;

    func_80098428();
    if (D_8010A400 % 10 == 0) {
        ptr = func_8001D004(63);
        {
            register u32 color __asm__("$3") = 91;
            for (i = 9; i >= 0; i--)
                ptr[10 + i * 12] = color;
        }
    }

    func_80081DEC();
    {
        register u32 raw __asm__("$2") = D_8010A400 & 1;
        s32 team = raw;
        __asm__("" : "=r"(team) : "0"(team), "r"(raw));
        {
            /* Initialized matching operand: this is the reciprocal used by
             * the compiler's signed divide by six below. */
            u32 reciprocal = 0x2AAAAAAB;
            __asm__("" : : "r"(reciprocal));
        }
        {
            s32 triple = team * 3;

            {
                register s32 temp __asm__("$2") = triple * 4;
                register s32 side __asm__("$6") = temp - team;
                s32 quotient;
                u8 *roster;
                s32 index;
                u32 partial;

                {
                    u32 bias = 0xABAA;
                    partial = side * 2 + (u32)base;

                    roster = (u8 *)((u32)partial + bias);
                }
                index = (u8)(D_800FB5AA[team] % 11);

                /* team is the low bit just read, so side is 0 or 11.
                 * This decomposition equals side / 24 on all reached paths.
                 * The initialized reciprocal marker and register bindings
                 * recover the original division schedule. */
                {
                    s32 high;
                    register s32 fixed __asm__("$5");
                    register s32 shifted __asm__("$3");
                    high = side / 6 + (side >> 31);
                    fixed = high;

                    shifted = fixed >> 2;

                    partial = side >> 31;
                    quotient = shifted - partial;
                }
            again:
                {
                    u8 *slot = roster + index;
                    s32 multiple = quotient * 24;

                    actor = base + (*slot + (side - multiple)) * 1000;
                }
                if (!B(actor, 0)) {
                    index++;
                    index = index - (index / 11) * 11;
                    goto again;
                }
                __asm__("" : "=r"(index) : "0"(index));
                D_800FB5AA[team] = index + 1;
            }
        }
    }

    B(actor, 0x397) = 1;
    B(actor, 0x3D3) = 1;
    scratch[0x2AD] = B(actor, 0x38D);
    a = *(u32 *)(D_8010C330 + B(actor, 0x392) * 12 + B(actor, 0x398) * 264);
    B(actor, 0x3AC) = (a >> 4) & 1;
    func_80078CE4(actor, 128);
    func_800512B8(actor, 5);
    func_8005BA30(actor, 47, 0);
    func_8005C8D0(actor, 0, 44);

    /* The helpers above may update the selector. */
    if (D_8010A400 & 1)
        actor = base + 1000;
    else
        actor = base + 12000;
    func_8005BA30(actor, 90, 0);
    {
        u8 *dst = actor;
        u32 identity = B(dst, 0x38D);

        B(dst, 0x397) = 0x88;
        scratch[0x2AE] = identity;
        W(dst, 0x3A0) = 0;
        {
            /* The original reloads the low halfword after the word store. */
            u32 arg = *(volatile u16 *)(dst + 0x3A0);
            s32 x = -0x32E0;

            H(dst, 2) = x;

            H(dst, 6) = 0;
            H(dst, 4) = 0;
            B(dst, 0x3AA) = 0;
            func_8005B864((RecordView820 *)dst, arg);
        }
    }
    H(base, 0x64D8) -= 72;
    H(base, 0x64DA) -= 64;
    H(base, 0x6500) -= 72;
    H(base, 0x6502) -= 64;
    func_8001CEE0(50, 63, 0x60000000, 16, 16, 6, 0, 1);
    *(u16 *)(scratch + 0x294) = 0;
    D_800E6D60 = 255;
    D_800E7DE9 = 255;
    scratch[0x2AA] = 255;
    func_80051810();
    func_800AB620(0x51A);
    func_800171DC();
}
