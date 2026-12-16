#include "common.h"

#if defined(__mips__)
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

typedef struct {
    volatile u32 start;
    volatile u32 destination;
    u32 unused08;
    volatile u32 mode;
    u32 sectorSize;
    u32 unused14[2];
    u32 tick;
    u32 unused20;
    volatile u32 callback24, callback28, callback2C;
    volatile u32 flags;
} CdReadState;

extern CdReadState D_800D3C68;
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
/* This call site supplies a0 and forwards the existing a2 and a3. */
extern u32 func_800B7450();
extern s32 func_800BA518(s32);
extern u32 func_800B6E88(void);
extern s32 func_800B72A4(u32, u8 *, u8 *);
extern s32 func_800B90C4(s32);

s32 func_800B9348(u32 start, u8 *destination, u32 mode)
{
    u32 first = start;
    register CdReadState *read REG("a0") = &D_800D3C68;
    CdReadState *state;
    u32 format;
    u32 otherSectorSize;

    __asm__("" : "=r"(read) : "0"(read));
    read->mode = mode;
    format = read->mode & 0x30;

    if (format == 0)
        goto sector200;
    if (format == 0x20)
        goto sector249;
    otherSectorSize = 0x246;
    goto sector_other;

sector200:
    read->sectorSize = 0x200;
    goto apply;

sector249:
    read->sectorSize = 0x249;
    goto apply;

sector_other:
    {
        register CdReadState *other REG("v1") = &D_800D3C68;

        __asm__("" : "=r"(other) : "0"(other));
        other->sectorSize = otherSectorSize;
    }
apply:
    state = &D_800D3C68;
    __asm__("" : "=r"(state) : "0"(state));
    state->mode |= 0x20;
    state->destination = (u32)(unsigned long)destination;
    state->start = first;
    state->callback24 = func_800B700C(0);
    state->callback28 = func_800B7020(0);
    if (state->flags & 1)
        state->callback2C = func_800B7450(0);
    state->tick = func_800BA518(-1);
#if defined(__mips__)
    /* Keep the tick store before the next call. The label emits no instruction. */
    __asm__ volatile(".L800B9348_tick_saved:");
#endif
    if (func_800B6E88() & 0xE0)
        func_800B72A4(9, 0, 0);
    return func_800B90C4(0) > 0;
}
