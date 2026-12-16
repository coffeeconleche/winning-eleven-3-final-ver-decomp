#include "common.h"

extern s16 D_800CE738[];

/* The o32 ABI places the three trailing words at sp+0x10 through sp+0x18.
 * The grouped argument lets this compiler fill those words in retail order. */
typedef struct {
    u32 flags;
    s32 left;
    s32 right;
} VoiceStackArgs;

extern s32 func_800BD468(s32 bank, s32 voice, s32 field, s32 mode, VoiceStackArgs args);

void func_800AB240(s32 index)
{
    u32 shifted = (u32)index << 16;
    u32 base;
    s16 *value;
    s32 voice;
    s32 field;

    /* Scale the signed low halfword by the two-byte table stride. */
    base = (u32)D_800CE738;
    __asm__("" : "=r"(base), "=r"(shifted) : "0"(base), "1"(shifted));
    value = (s16 *)((u32)((s32)shifted >> 15) + base);
    /* Place the two register arguments before filling the stack words. */
    voice = 3;
    field = 2;
    __asm__("" : "=r"(value), "=r"(voice), "=r"(field) : "0"(value), "1"(voice), "2"(field));
    func_800BD468(0, voice, field, 0x41,
        (VoiceStackArgs){
            0,
            *value,
            ({
                /* Reload the table halfword for the right value. */
                __asm__("" : "=r"(value) : "0"(value));
                *value;
            })
        });
}
