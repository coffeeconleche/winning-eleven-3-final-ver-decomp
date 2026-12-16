#include "types.h"

extern s32 func_800C2838(u32, u32);
extern void func_800C3DB8(u32);
extern void func_800C3FC8(void *);
extern void func_800C44A8(void *);
extern s32 D_800E6B70;
extern u16 D_800E6B84, D_800E6AD4, D_800CE750;
extern u32 D_800EF870;
extern u16 D_800EF874, D_800EF876;
extern u32 D_800F0F2C, D_800F0EEC;
extern u16 D_800F0F30, D_800F0F32, D_800F0F3C;
extern u32 D_800F0F44, D_800F0F48, D_800F0F4C, D_800F0F50, D_800F0F54;
extern u16 D_800F0F58, D_800F0F5A, D_800F0F5C, D_800F0F5E, D_800F0F60;
extern u16 D_800F0EF0, D_800F0EF2, D_800F0EFC;
extern u32 D_800F0F04, D_800F0F08, D_800F0F0C, D_800F0F10, D_800F0F14;
extern u16 D_800F0F18, D_800F0F1A, D_800F0F1C, D_800F0F1E, D_800F0F20;

/* Existing PS1 RAM views, not complete owner declarations. Each voice's mask
 * word precedes its flags symbol by four bytes. Unsigned guest-address
 * arithmetic accesses that word without arithmetic before a C subobject.
 * The sound driver and these aligned attribute buffers must already be valid.
 * Volume is an unsigned halfword: its shift fits u32, then stores retain the
 * low halfword. Helpers consume only fields selected by the initialized flags.
 * The checked caller ignores the original return-register residue. */
#define VOICE_BASE(flags) ((void *)((u32)(flags) - 4U))

void func_800A995C(void)
{
    u16 volume;
    u32 *common;
    u8 *first;
    register u8 *second __asm__("$17");

    D_800E6B70 = func_800C2838(0x1010, 0x20000);
    D_800E6B70 = func_800C2838(0x21010, 0x20000);
    func_800C3DB8(0x1010);
    common = &D_800EF870;
    *common = 3;
    D_800EF874 = 0x7FFF;
    D_800EF876 = 0x7FFF;
    func_800C3FC8(common);

    first = (u8 *)&D_800F0F2C;
    second = (u8 *)&D_800F0EEC;
    /* Matching-only initialized pointer identities retain the measured base
     * accesses. The second base uses the observed s1 allocation across calls.
     * Both outputs are consumed; the empty template emits no instructions. */
    __asm__("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
    *(u32 *)second = 0xFF93;
    *(u32 *)first = 0xFF93;
    *(u32 *)VOICE_BASE(first) = 0x400000;
    D_800F0F30 = 0x3FFF;
    D_800F0F32 = 0x3FFF;
    D_800F0F3C = 0x5CE;
    D_800F0F44 = 0x1010;
    D_800F0F4C = 1;
    D_800F0F50 = 1;
    D_800F0F54 = 3;
    D_800F0F58 = 0;
    D_800F0F5A = 0;
    D_800F0F5C = 0;
    D_800F0F5E = 0;
    D_800F0F60 = 15;
    D_800F0F48 = 0x1050;
    func_800C44A8(VOICE_BASE(first));

    *(u32 *)VOICE_BASE(second) = 0x800000;
    volume = D_800CE750;
    D_800F0EFC = 0xA20;
    D_800F0F04 = 0x21010;
    D_800F0F0C = 1;
    D_800F0F10 = 1;
    D_800F0F14 = 3;
    D_800F0F18 = 0;
    D_800F0F1A = 0;
    D_800F0F1C = 0;
    D_800F0F1E = 0;
    D_800F0F20 = 15;
    D_800F0F08 = 0x21050;
    D_800F0EF0 = (u32)volume << 7;
    D_800F0EF2 = (u32)volume << 7;
    func_800C44A8(VOICE_BASE(second));
    D_800E6B84 = 0;
    D_800E6AD4 = 0;
}

#undef VOICE_BASE
