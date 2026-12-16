#include "common.h"

extern s32 D_800F1014;
extern s16 D_8010A3E2;
extern s16 D_800E78F0[], D_800E78EC[], D_800E78EE[], D_800E78E6[];
extern s16 D_800E78D8[], D_800E7902[], D_800E78F6[];
extern void func_800BFCD8(u8);
extern void func_800BFD18(s32);

#define BIND(reg) asm(reg)
#define USE(x) asm("" : : "r"(x))

/* Release a voice when its stored bank, program, tone and note agree. */
s32 func_800BD7C8(s32 voice, s32 bank, s32 program, s32 tone, s32 note)
{
    register s32 original BIND("$16") = voice;
    register s32 input BIND("$4") = voice;
    register s32 noteInput BIND("$8") = note;
    register s32 result BIND("$2");

    if (D_800F1014 == 1)
        return -1;
    D_800F1014 = 1;

    if ((u16)original < 24) {
        /* Each field is interleaved in a 54-byte voice record. */
        register u32 bits BIND("$3");
        register s32 index BIND("$3");
        register u32 scaled BIND("$2");
        register u32 offset BIND("$4");
        register u32 compareBits BIND("$2");
        register s32 value BIND("$3");
        register s32 compare BIND("$2");
        bits = (u32)input << 16;
        index = (s32)bits >> 16;
        scaled = (u32)index * 27U;
        USE(scaled);
        offset = scaled * 2;

        value = *(s16 *)((u8 *)D_800E78F0 + offset);
        compareBits = (u32)bank << 16;
        compare = (s32)compareBits >> 16;
        if (value != compare)
            goto mismatch;

        compareBits = (u32)program << 16;
        value = *(s16 *)((u8 *)D_800E78EC + offset);
        compare = (s32)compareBits >> 16;
        if (value != compare)
            goto mismatch;

        compareBits = (u32)tone << 16;
        value = *(s16 *)((u8 *)D_800E78EE + offset);
        compare = (s32)compareBits >> 16;
        if (value != compare)
            goto mismatch;

        compareBits = (u32)noteInput << 16;
        value = *(s16 *)((u8 *)D_800E78E6 + offset);
        compare = (s32)compareBits >> 16;
        if (value != compare)
            goto mismatch;

        compare = 255;
        value = *(s16 *)((u8 *)D_800E78D8 + offset);
        if (value != compare)
            goto mismatch;

        func_800BFCD8((u8)original);
        result = 0;
        goto clear_voice;
mismatch:
        D_8010A3E2 = original;
        func_800BFD18(0);
        result = 0;
clear_voice:
        {
            register s32 slot BIND("$4") = (s16)original;
            register s32 field BIND("$3");
            USE(result);
            USE(slot);
            field = slot * 54;
            *(s16 *)((u8 *)D_800E7902 + field) = 0;
            *(s16 *)((u8 *)D_800E78F6 + field) = 0;
        }
        D_800F1014 = 0;
        return result;
    }

    D_800F1014 = 0;
    return -1;
}
