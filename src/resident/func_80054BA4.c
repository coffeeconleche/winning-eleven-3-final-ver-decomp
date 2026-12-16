#include "common.h"

extern u8 D_800FF748[];
extern u32 func_80049D58(u8 *);

u32 func_80054BA4(u8 *record, u32 rawSelection)
{
    u8 *players = D_800FF748;
    u32 selection = (u8)rawSelection;
    u32 keep;
    u32 replacement;

    if (selection == 0) {
        return 0;
    }
    /* Side zero accepts selections below 12. The other side checks the byte offset from 12. */
    if (record[0x399] == 0) {
        keep = selection < 12U;
    } else {
        keep = (u8)(rawSelection - 12U) < 11U;
    }
    if (keep) {
        return selection;
    }
    /* The helper's low byte selects a row within the 24-entry table. */
    replacement = (u8)func_80049D58(record) % 24U;
    {
        register u32 displacement __asm__("$3") = (u8)replacement * 1000U;
        register u8 *entry __asm__("$4");
        entry = (u8 *)(displacement + (u32)players);
        return entry[0x38D];
    }
}
