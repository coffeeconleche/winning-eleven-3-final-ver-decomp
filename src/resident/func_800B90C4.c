#include "common.h"

#if defined(__mips__)
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

typedef struct {
    s32 count;
    u8 *destination;
    u8 *cursor;
    u32 mode, sectorSize;
    s32 remaining;
    s32 lastTick, timeout;
    u32 position, callback24, callback28, callback2C, flags;
} CdReadState;

extern CdReadState D_800D3C68;
/* BIOS debug-print trampoline at the original alias. */
extern s32 func_800B8D80(const char *, ...);
extern void func_800B8D98(u32, u8 *);
extern void func_800B8FF8(void);
extern const char D_800153F4[], D_8001540C[];
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
/* The callback wrapper forwards the untouched argument registers. */
extern u32 func_800B7450();
extern u32 func_800B6E88(void);
extern s32 func_800BA518(s32);
extern s32 func_800B7170(u32, u8 *);
extern u32 func_800B7034(u32, const void *, u8 *);
extern void *func_800B6EB8(void);
extern void func_800B6F30(void);
extern u32 func_800B6E98(void);
extern u32 func_800B7598(const void *);

s32 func_800B90C4(s32 reset)
{
    CdReadState *read;
    u8 *flagBase;
    u8 *modeBase;
    u8 mode;
    u32 desired;
    s32 tick;

    func_800B700C(0);
    func_800B7020(0);
    flagBase = (u8 *)&D_800D3C68.flags;
    __asm__("" : "=r"(flagBase) : "0"(flagBase));
    if (*(u32 *)flagBase & 1)
        func_800B7450(0);
    if (func_800B6E88() & 0x10) {
        if ((func_800BA518(-1) & 63) == 0)
            func_800B8D80(D_800153F4);
        func_800B7170(1, 0);
        tick = func_800BA518(-1);
        {
            register CdReadState *state REG("v1") = (CdReadState *)(flagBase - 0x30);
            __asm__("" : "=r"(state) : "0"(state));
            state->timeout = tick;
            state->remaining = -1;
            __asm__ volatile("" : : : "memory");
            return state->remaining;
        }
    }

    if (reset) {
        func_800B8D80(D_8001540C);
        func_800B7034(9, 0, 0);
        if (!func_800B7034(2, func_800B6EB8(), 0)) {
            register CdReadState *errorState REG("v0") = (CdReadState *)(flagBase - 0x30);
            __asm__("" : "=r"(errorState) : "0"(errorState));
            errorState->remaining = -1;
            __asm__ volatile("" : : : "memory");
            return *(volatile s32 *)(flagBase - 0x1C);
        }
    }
    func_800B6F30();
    modeBase = (u8 *)&D_800D3C68.mode;
    __asm__("" : "=r"(modeBase) : "0"(modeBase));
    desired = *(u32 *)modeBase;
    mode = desired;
    if ((u8)desired != func_800B6E98() || reset) {
        if (!func_800B7034(0xE, &mode, 0)) {
            register CdReadState *errorState REG("v0") = (CdReadState *)(modeBase - 0xC);
            __asm__("" : "=r"(errorState) : "0"(errorState));
            errorState->remaining = -1;
            __asm__ volatile("" : : : "memory");
            return errorState->remaining;
        }
    }
    tick = func_800B7598(func_800B6EB8());
    {
        register u32 cb REG("a0") = (u32)(unsigned long)func_800B8D98;
        __asm__ volatile("" : : "r"(cb));
        read = &D_800D3C68;
        __asm__("" : "=r"(read) : "0"(read));
        read->position = tick;
        func_800B7020(cb);
    }
    if (read->flags & 1)
        func_800B7450((u32)(unsigned long)func_800B8FF8);
    read->cursor = read->destination;
    func_800B7170(6, 0);
    read->remaining = read->count;
    read->lastTick = func_800BA518(-1);
    return read->remaining;
}
