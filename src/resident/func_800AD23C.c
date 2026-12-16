#include "common.h"

typedef s32 (*ExceptionCallback)(void);

extern volatile u32 D_800E7008;
extern ExceptionCallback volatile D_800E700C[2];
extern volatile u32 D_800E7014;
extern s32 func_800AD2EC(void);
extern s32 func_800AD354(void);
extern void func_800AD3D8(void);
extern void func_800AD3F8(s32, u8 *);
extern void func_800AD3E8(s32, u8 *);
extern void func_800ACE68(void);

s32 func_800AD23C(void)
{
    register ExceptionCallback volatile *callbacks __asm__("$3");
    u8 *entry;
    register s32 mode __asm__("$4");

    func_800AD3D8();
    /* Keep the first service's selector in a0 during descriptor setup. */
    mode = 1;
    __asm__("" : : "r"(mode));
    callbacks = D_800E700C;
    /* The descriptor starts one word before its two callback slots. */
    entry = (u8 *)((unsigned long)callbacks - 4);
    callbacks[0] = func_800AD2EC;
    callbacks[1] = func_800AD354;
    D_800E7008 = 0;
    D_800E7014 = 0;
    /* Keep the service argument move after publishing the descriptor. */
    __asm__("" : "=r"(entry) : "0"(entry) : "memory");
    func_800AD3F8(mode, entry);
    func_800AD3E8(1, entry);
    func_800ACE68();
    {
        /* Materialize the result before the saved registers are restored. */
        register s32 result __asm__("$2") = 1;
        __asm__ volatile("" : : "r"(result));
        return result;
    }
}
