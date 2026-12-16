#include "common.h"

typedef struct {
    u16 value;
    u16 unknown2;
    u16 mode;
    u16 unknown6;
    u16 parameter;
    u16 unknownA[3];
} AudioRecord;

extern u8 *volatile D_800CEA48;

s32 func_800ACF18(u32 index, s32 parameter, s32 flags)
{
    s32 slot = (u16)index;
    register u32 mode __asm__("$7") = 0x48;
    volatile AudioRecord *entry;
    volatile AudioRecord *first;
    register volatile AudioRecord *last __asm__("$4");
    u32 displacement;
    s32 result;

    if (slot < 3)
        goto readRecord;
    result = 0;
    goto done;

readRecord:
    first = (volatile AudioRecord *)D_800CEA48;
    displacement = (u32)slot * sizeof(*first);
    entry = (AudioRecord *)(displacement + (u32)first);

    entry->mode = 0;
    entry->parameter = parameter;
    /* The first two records use a different mode encoding from slot 2. */
    if ((u32)slot < 2) {
        if (flags & 0x10)
            mode = 0x49;
        if (!(flags & 1))
            mode |= 0x100;
    } else if (slot == 2 && !(flags & 1)) {
        mode = 0x248;
    }
    if (!(flags & 0x1000)) {
        result = 1;
        goto commit;
    }
    mode |= 0x10;
    result = 1;

commit:
    /* The original reloads the table pointer before committing the mode. */
    last = (volatile AudioRecord *)D_800CEA48;
    displacement = (u32)slot * sizeof(*last);
    entry = (AudioRecord *)(displacement + (u32)last);
    entry->mode = mode;
done:
    return result;
}
