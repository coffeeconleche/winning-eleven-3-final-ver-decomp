#include "common.h"

typedef struct {
    u8 reserved[0xC];
    volatile u16 active;
    u8 tail[2];
} SpuVoiceRegisters;

extern SpuVoiceRegisters *volatile D_800D558C;
extern volatile u32 D_800D5118;

void func_800C441C(u8 *destination)
{
    register s32 limit __asm__("$10") = 24;
    s32 index = 0;
    register u8 *incoming __asm__("$4") = destination;
    u8 *output;
    u32 one = 1;
    u32 three = 3;
    u32 two = 2;
    /* Preserve the input in a0 until the loop constants are materialized. */
    output = incoming;

    do {
        /* Sample the register base, flags, and voice halfword on each iteration. */
        SpuVoiceRegisters *voice = D_800D558C;
        u32 flags = D_800D5118;
        u16 active = voice[index].active;

        if (flags & (one << index)) {
            if (active != 0)
                *output = one;
            else
                *output = three;
        } else {
            if (active != 0)
                *output = two;
            else
                *output = 0;
        }
        ++index;
        ++output;
    } while (index < limit);
}
