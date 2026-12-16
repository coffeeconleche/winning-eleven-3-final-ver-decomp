#include "common.h"

typedef union MatrixView {
    struct {
        s16 m[3][3];
        s16 unused;
        s32 t[3];
    } narrow;
    u32 words[8];
} MatrixView;

extern MatrixView D_800F1078;

void func_800B5924(MatrixView *destination)
{
    register const u32 *words __asm__("$6") = D_800F1078.words;
    u32 a;
    u32 b;
    u32 c;

    /* Keep the full source address in a2 for all three groups. */
    __asm__("" : "=r"(words) : "0"(words));

    /* Each group takes its inputs before writing any destination words. */
    a = words[0];
    b = words[1];
    c = words[2];
    destination->words[0] = a;
    destination->words[1] = b;
    destination->words[2] = c;

    a = words[3];
    b = words[4];
    c = words[5];
    destination->words[3] = a;
    destination->words[4] = b;
    destination->words[5] = c;

    a = words[6];
    b = words[7];
    destination->words[6] = a;
    destination->words[7] = b;
}
