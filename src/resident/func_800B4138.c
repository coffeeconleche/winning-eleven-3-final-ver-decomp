#include "common.h"

extern s16 D_8010CD54;
extern void func_800B41AC(u32, u32, u32, u32, u32);
extern void func_800B5B78(void);
extern void func_800B4330(u32, u32);
extern void func_800B47C8(void);
extern void func_800B4698(void);

void func_800B4138(u32 first, u32 second, u32 third, u32 fourth, u32 fifth)
{
    u32 savedFirst = (u16)first;
    u32 savedSecond = (u16)second;
    func_800B41AC(savedFirst, savedSecond, (u16)third, (u16)fourth, (u16)fifth);
    func_800B5B78();
    D_8010CD54 = 0;
    func_800B4330(savedFirst, savedSecond);
    func_800B47C8();
    func_800B4698();
}
