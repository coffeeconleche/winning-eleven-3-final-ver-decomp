#include "common.h"

#ifdef __mips__
#define PS1_REG(reg) __asm__(reg)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#else
#define PS1_REG(reg)
#define KEEP(value) ((void)0)
#endif

extern u8 D_800D3DEC[];
extern volatile u16 *D_800D4E7C;
extern volatile u32 *D_800D4E80;
extern void func_800BAE38(void *);
extern void func_800ACE68(void);

u8 *func_800BAD5C(void)
{
    u8 *state = D_800D3DEC;
    /* Hardware destinations and transfer values share the retail load slots. */
    register volatile u16 *target PS1_REG("$4");
    register volatile u32 *wordTarget PS1_REG("$3");
    register u32 halfword PS1_REG("$3");
    register u32 word PS1_REG("$2");

    /* Materialize the state base before testing its busy halfword. */
    KEEP(state);
    if (*(u16 *)state)
        return 0;
    func_800BAE38(state + 0x38);
    target = D_800D4E7C;
    halfword = *(u16 *)(state + 0x32);
    *(u16 *)state = 1;
    *target = halfword;
    wordTarget = D_800D4E80;
    word = *(u32 *)(state + 0x34);
    *wordTarget = word;
    func_800ACE68();
    return state;
}
