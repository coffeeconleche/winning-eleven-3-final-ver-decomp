#include "common.h"

typedef struct {
    u32 preceding_words[2];
    s32 (*submit)(u32, u32, u32, u32);
    u32 reserved[3];
    u32 address;
} CallbackTable;

extern volatile u8 D_800CEAC6;
extern s32 (*D_800CEAC0)(char *, ...);
extern CallbackTable *D_800CEABC;
extern char D_80014FA8[];

s32 func_800AEB28(u32 command)
{
    CallbackTable *table;

    if (D_800CEAC6 >= 2)
        D_800CEAC0(D_80014FA8, command);
    /* Sample the active table after the optional diagnostic callback. */
    table = D_800CEABC;
    return table->submit(table->address, command, 0, 0);
}
