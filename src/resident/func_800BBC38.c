#include "common.h"

extern u8 *D_8010C2A8[];
extern void func_800BBF78(s32, s32);

void func_800BBC38(s32 bank, s32 index)
{
    register u32 packed_bank __asm__("$7") = (u32)bank << 16;
    register s32 bank_offset __asm__("$4") = (s32)packed_bank >> 14;
    register u32 packed_index __asm__("$5") = (u32)index << 16;
    register s32 row __asm__("$3") = (s32)packed_index >> 16;
    register s32 row_words __asm__("$2");
    register u8 *base __asm__("$3");
    u8 *record;
    register s32 limit __asm__("$2");
    register s32 initial __asm__("$3");
    u32 raw_limit;
    register s32 delta __asm__("$6");
    s32 below;
    s32 total;
    u32 saved_bank;
    u32 saved_index;
    s32 output;

    /* Form the row offset in two stages to retain the original address loads. */
    row_words = row * 11;
    __asm__("" : "=r"(row_words) : "0"(row_words), "r"(bank_offset));
    base = *(u8 **)((u32)D_8010C2A8 + (u32)bank_offset);
    record = (u8 *)((u32)base + (u32)row_words * 16);
    limit = *(s16 *)(record + 0x54);
    initial = *(s32 *)(record + 0x90);
    __asm__ volatile("" : : : "memory");
    /* Preserve the separate raw halfword load used by the counter reset. */
    raw_limit = *(u16 *)(record + 0x54);
    delta = (u32)initial - (u32)limit;
    below = limit < initial;
    if (delta <= 0)
        goto refill;
    {
        s32 counter = *(s16 *)(record + 0x52);
        u32 decremented;
        __asm__ volatile("" : : : "memory");
        decremented = (u32)*(u16 *)(record + 0x52) - 1;
        if (counter > 0) {
            *(u16 *)(record + 0x52) = decremented;
            return;
        }
        if (counter == 0) {
            output = *(volatile u32 *)(record + 0x90);
            *(u16 *)(record + 0x52) = raw_limit;
            output = (u32)output - 1;
            goto store;
        }
        *(s32 *)(record + 0x90) = delta;
        return;
    }
refill:
    /* The signed comparison also covers wrap in the initial subtraction. */
    total = initial;
    if (below)
        return;
    saved_bank = packed_bank;
    saved_index = packed_index;
    do {
        s32 step;
        s32 step_limit;
        do {
            func_800BBF78((s32)saved_bank >> 16, (s32)saved_index >> 16);
            step = *(s32 *)(record + 0x90);
        } while (step == 0);

        step_limit = *(s16 *)(record + 0x54);
        total = (u32)total + (u32)step;
        if (total < step_limit)
            continue;
        output = (u32)total - (u32)step_limit;
        break;
    } while (1);
store:
    *(s32 *)(record + 0x90) = output;
}
