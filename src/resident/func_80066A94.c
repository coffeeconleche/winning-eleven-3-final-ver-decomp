#include "common.h"

extern void func_80066BD8(u32);
extern void func_800A27C0(void), func_800A03FC(void), func_8009FFB0(void), func_800A18D4(void);
extern void func_80067D10(void), func_80067B20(void);
extern void func_800680E8(void), func_80068474(void), func_80067FAC(void);
extern s32 tick_word __asm__("0x1F800290");

#define TICK(base) (*(s32 *)((base) + 0x290))
#define COUNTER(base) (*(u16 *)((base) + 0x31C))

void func_80066A94(u32 raw0, u32 raw1, u32 raw2, u32 raw3)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 tick = tick_word;
    u16 count;

    if (tick & 1)
        func_80066BD8(2);
    else
        func_80066BD8(13);
    /* GCC lowers the signed remainders to reciprocal multiplies. */
    switch (TICK(scratch) % 5) {
    case 0:
        if (TICK(scratch) % 20 == 0)
            func_800A27C0();
        break;
    case 1:
        func_800A03FC();
        break;
    case 3:
        func_8009FFB0();
        func_800A18D4();
        break;
    case 2:
    case 4:
        func_80067D10();
        func_80067B20();
        break;
    }
    /* Only the exact halfword value 255 suppresses the increment. */
    count = COUNTER(scratch);
    if ((s16)count != 255)
        COUNTER(scratch) = count + 1;
    func_800680E8();
    func_80068474();
    func_80067FAC();
}
