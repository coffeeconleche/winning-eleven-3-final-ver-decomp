#include "common.h"

extern u8 D_8010A3F0[], D_8010A3C8[];
extern s16 D_800F106C;
extern u8 *D_800EF940[], *D_800EF8B8[], *D_800EF988[];
extern u8 *D_800F20AC, *D_800F1098, *D_800F20B0;

s32 func_800C0AB8(s32 bank, s32 row)
{
    register s32 raw_bank __asm__("$7") = bank;
    register s32 raw_row __asm__("$8") = row;
    u32 masked;
    s32 bank_index;
    u32 table_offset;
    s32 row_index;
    u32 active;
    register u8 *bank_start __asm__("$3");
    register u8 *row_start __asm__("$5");
    u8 *aux_base;
    u8 *selection;
    register s32 status __asm__("$2");
    s32 bank_input = bank;
    s32 row_input = row;

    /* Keep the unsigned bounds test distinct from the signed index. */
    masked = (u16)raw_bank;
    if (masked >= 16)
        goto fail;

    {
        u32 bank_half = (u32)bank_input << 16;
        bank_index = (s32)bank_half >> 16;
    }
    active = D_8010A3F0[bank_index];
    if (active != 1) {
        status = -1;
        goto done;
    }

    {
        register u32 row_half __asm__("$3") = (u32)row_input << 16;
        row_index = (s32)row_half >> 16;
    }
    if (row_index < D_800F106C)
        goto select;
fail:
    status = -1;
    goto done;

select:
    table_offset = (u32)bank_index * 4;
    bank_start = *(u8 **)((u32)D_800EF940 + table_offset);
    row_start = *(u8 **)((u32)D_800EF8B8 + table_offset);
    aux_base = *(u8 **)((u32)D_800EF988 + table_offset);
    /* Finish loading the three pointers before reusing a0 for the selection. */
    __asm__ volatile("" : : "r"(bank_start), "r"(row_start), "r"(aux_base) : "$4");
    selection = D_8010A3C8 + 1;
    __asm__("" : "=r"(selection) : "0"(selection));
    selection[0] = raw_bank;
    selection[5] = raw_row;
    D_800F20B0 = aux_base;
    D_800F20AC = bank_start;
    D_800F1098 = row_start;
    selection[6] = *(u8 *)((u32)row_start + (u32)(row_index * 16) + 8);
    status = 0;
done:
    return status;
}
