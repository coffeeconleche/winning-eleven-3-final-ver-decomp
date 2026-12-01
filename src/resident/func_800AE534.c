#include "common.h"

typedef struct {
    u32 preceding_words[15];
    s32 (*sync)(u32);
} CallbackTable;

extern volatile u8 D_800CEAC6;
extern s32 (*D_800CEAC0)(char *, ...);
extern CallbackTable *D_800CEABC;
extern char D_80014F04[];

s32 func_800AE534(u32 mode)
{
    if (D_800CEAC6 >= 2)
        D_800CEAC0(D_80014F04, mode);
    /* Read the dispatch pointer after the log callback. */
    return D_800CEABC->sync(mode);
}
