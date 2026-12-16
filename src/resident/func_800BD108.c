typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct {
    u8 unknown00[0x4E];
    s16 interval;
    s16 scale;
    u16 unknown52;
    s16 output;
    u8 unknown56[0x3E];
    u32 current;
    u32 flags;
    u8 unknown9C[0xC];
    u32 timer;
    u32 target;
} Entry;

extern Entry *D_8010C2A8[];
extern u32 D_8010C1BC;

void func_800BD108(s32 row, s32 index)
{
    /* Preserve the incoming row while row later carries the interval. */
    register s32 savedRow __asm__("$6");
    Entry **rowSlot;
    Entry *base = D_8010C2A8[(s16)row];
    u32 offset = (u32)((s16)index * 176);
    Entry *record;
    rowSlot = &D_8010C2A8[(s16)row];
    /* Initialized value handoff; this template emits no instructions. */
    __asm__ ("" : "=r"(savedRow) : "0"(row));
    record = (Entry *)((u32)base + offset);

    record->timer--;
    if ((s32)record->timer < 0) {
        ((Entry *)(offset + (u32)*rowSlot))->flags &= ~0x40U;
        ((Entry *)(offset + (u32)*rowSlot))->flags &= ~0x80U;
        return;
    }
    row = record->interval;
    if (row > 0) {
        u32 next;
        u32 current;
        u32 target;
        if ((s32)record->timer % row != 0)
            return;
        current = record->current;
        target = record->target;
        if (target < current)
            next = current - 1;
        else if (current < target)
            next = current + 1;
        else
            goto update_output;
        record->current = next;
    } else {
        u32 current;
        u32 target;
        current = record->current;
        target = record->target;
        if (target < current) {
            record->current = current + (u32)row;
            if (record->current < target)
                record->current = target;
        } else if (current < target) {
            record->current = current - (u32)row;
            if (record->target < record->current)
                record->current = record->target;
        }
    }
update_output:
    /* Native DIVU requires wrapped(rate * 60) != 0 on a successful execution. */
    record->output = ((u32)record->scale * record->current * 10U) / (D_8010C1BC * 60U);
    if (record->output <= 0)
        record->output = 1;
    if (record->timer == 0 || record->current == record->target) {
        D_8010C2A8[(s16)savedRow][(s16)index].flags &= ~0x40U;
        D_8010C2A8[(s16)savedRow][(s16)index].flags &= ~0x80U;
    }
}
