#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern s32 D_800FB57C, D_800FB5AC;
extern u16 D_800EF868[];
extern u32 D_8010C29C, D_8010C298, D_800FF704;
extern void func_800B4698(void);

void func_800B52E8(void)
{
    register s32 x REG("v0") = D_800FB57C;
    register u16 *out REG("a0");
    register s32 y REG("v1");
    register u32 value REG("v0");

#ifdef __mips__
    /* Place the output address between the X read and the frame save. */
    __asm__("" : : "r"(x) : "a0");
#endif
    out = D_800EF868;
    KEEP(out);

    /* Bias negative values by one before shifting to divide toward zero. */
    {
        register u32 bias REG("v1") = (u32)x >> 31;
        x = (s32)((u32)x + bias);
    }
    y = D_800FB5AC;
    out[0] = x >> 1;
    out[1] = (s32)((u32)y + ((u32)y >> 31)) >> 1;
    func_800B4698();

    value = 10;
    D_8010C29C = value;
    value = 0x3FFF;
    D_8010C298 = 0;
    D_800FF704 = value;
}
