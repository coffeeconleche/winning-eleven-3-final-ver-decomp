#include "common.h"

/*
 * The register names and empty value-identity constraints reproduce the
 * original compiler's placement and ordering of these initialized values.
 * They emit no instructions. Defining WE3_801B3D9C_REFERENCE removes them,
 * leaving the same calculations, loads, stores, and helper calls in C.
 */
#ifdef WE3_801B3D9C_REFERENCE
#define BIND(r)
#else
#define BIND(r) __asm__(r)
#endif

extern u8 D_800FF748[], D_801D94E8[];
extern u8 D_801D878C, D_801D878D, D_801D878E, D_801D878F, D_801D8790;

/* Word-wide call-site views; complete original helper APIs remain unknown. */
extern u8 *func_801B4C84(u32);
extern u32 func_8001D004(u32);
extern u8 *func_801B0368(u8 *, s32);
extern u8 *func_801A9168(u8 *, u8, u8, s32);

u8 *func_801B3D9C(u32 arg) {
    register s32 idx BIND("$23");
    register s32 i BIND("$17");
    s32 j;
    register s32 k BIND("$5");
    register s32 s0 BIND("$16");
    register s32 s1 BIND("$17");
    register s32 s3 BIND("$19");
    register u32 select_word BIND("$2");
    register u32 matrix_sel4 BIND("$10");
    register u32 expected_cell BIND("$9");
    register u8 *cell BIND("$8");
    register s32 scaled_row BIND("$3");
    register s32 triple_row BIND("$2");
    register u32 final_selector BIND("$7");
    register u32 final_map BIND("$10");
    register u32 final_blank BIND("$11");
    register u32 final_space BIND("$9");
    register u32 final_nine BIND("$8");
    register s32 final_next BIND("$4");
    register u32 final_product BIND("$5");
    /* The second row pass keeps the full selector across helper calls. */
    volatile u32 row_sel4;
    register u32 row_selector BIND("$12");
    register u32 map_a BIND("$21");
    register u32 map_b BIND("$20");
    register u8 control BIND("$22");
    register u8 *row_base BIND("$21");
    u8 *fp;
    register u8 *base BIND("$18");
    register u8 *scratch BIND("$19");
    register u8 *a2 BIND("$6");
    register u8 *a3 BIND("$7");
    u8 *first, *row;
    register u8 *entry BIND("$3");
    register u32 matrix_index BIND("$2");
    register u32 relation BIND("$4");
    register s32 relation_narrow BIND("$3");
    register u8 *cursor BIND("$20");
    register u8 *record_cursor BIND("$16");
    register u8 *out BIND("$6");
    register u8 *record BIND("$2");
    register u8 *record2 BIND("$3");
    register u8 *row_origin BIND("$3");
    u32 lookup_ret;
    register u32 flags BIND("$7");
    register u32 mapped BIND("$3");
    u32 code;
    register u32 selected BIND("$2");
    register u8 *mapped_addr BIND("$2");
    register u8 *output_row BIND("$6");
    register u32 next_selector BIND("$4");
    register u32 index_byte BIND("$4");
    register u32 rank_byte BIND("$2");
    register u32 scratch_limit BIND("$2");
    register u32 scratch_value BIND("$3");

    idx = arg;
    base = D_800FF748;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(base) : "0"(base));
#endif
    scratch = (u8 *)0x1F800000;
    if ((u8)idx >= 0x41) idx = arg - 0x41;
    D_801D878C = (u8)((u8)idx * 4);
    fp = func_801B4C84((u8)idx);

    row = D_801D94E8;
    for (i = 0; i < 0x41; i++, row += 0x2D) {
        for (j = 0; j < 0x2D; j++) row[j] = 0;
    }

    /* The lookup results address fixed-format output records. */
    first = (u8 *)func_8001D004(0x30A1);
    next_selector = 0x30AB;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(first) : "0"(first), "r"(next_selector));
#endif
    s1 = (u8)idx;
    first[3] = s1 * 24;
    a2 = (u8 *)func_8001D004(next_selector);
    a2[0xA] = 10;
    a2[0x16] = 0xD5;
    a2[0x22] = 0xD5;
    a2[0x2E] = 10;
    a2[0x3A] = 10;
    a2[0x46] = 0xD5;
    a2[0x52] = 0xD5;
    if (s1 == 0) {
        a2[0xA] = 0x5B;
        a2[0x16] = 0x5B;
        a2[0x22] = 0x5B;
    } else if (s1 == 7) {
        a2[0x2E] = 0x5B;
        a2[0x3A] = 0x5B;
        a2[0x46] = 0x5B;
        a2[0x52] = 0x5B;
    }

    if (j >= 4) {
        lookup_ret = func_8001D004(0x30A4);
        scratch_value = scratch[0x29B];
        a2 = (u8 *)lookup_ret;
        scratch_limit = 10;
#ifndef WE3_801B3D9C_REFERENCE
        __asm__ ("" : "=r"(scratch_value) : "0"(scratch_value), "r"(scratch_limit));
#endif
        if ((u8)scratch_value == scratch_limit) {
            a2[0xA] = 0x5B;
            a2[0x16] = 0xDE;
        } else {
            a2[0xA] = 14;
            rank_byte = fp[1];
            a2[0x16] = 0x5B;
            a2[3] = rank_byte * 8 - 80;
        }
        lookup_ret = func_8001D004(0x30A5);
        scratch_value = scratch[0x29B];
        a2 = (u8 *)lookup_ret;
        scratch_limit = 10;
#ifndef WE3_801B3D9C_REFERENCE
        __asm__ ("" : "=r"(scratch_value) : "0"(scratch_value), "r"(scratch_limit));
#endif
        if ((u8)scratch_value == scratch_limit) {
            a2[0xA] = 0x5B;
            a2[0x16] = 0xDE;
        } else {
            a2[0xA] = 14;
            rank_byte = fp[3];
            a2[0x16] = 0x5B;
            a2[3] = rank_byte * 8 - 80;
        }
        a2 = (u8 *)func_8001D004(0x30A6);
        a2[0xA] = 14;
        a2[3] = fp[5] * 8 - 80;
        a2 = (u8 *)func_8001D004(0x30A7);
        a2[0xA] = 14;
        a2[3] = fp[7] * 8 - 80;
    }

    a2 = (u8 *)func_8001D004(0x30A8);
    i = 0;
    record_cursor = fp;
rank_loop:
    D_801D878D = record_cursor[0];
    record = base + D_801D878D * 36;
    a2[3] = record[0x8F28] * 8 - 80;
    a2 += 0xC;
    record = base + D_801D878D * 36;
    a2[3] = record[0x8F29] * 8 - 80;
    a2 += 0xC;
    record = base + D_801D878D * 36;
    a2[3] = record[0x8F2A] * 8 - 80;
    a2 += 0xC;
    record = base + D_801D878D * 36;
    a2[3] = record[0x8F2B] * 8 - 80;
    index_byte = D_801D878D;
    record_cursor += 2;
    record = base + index_byte * 36;
    a2 = func_801B0368(a2 + 0xC, *(u16 *)(record + 0x8F2C));
    index_byte = D_801D878D;
    i++;
    record2 = base + index_byte * 36;
    a2 = func_801B0368(a2, *(u16 *)(record2 + 0x8F2E));
    if (i < 4) goto rank_loop;

    /* Fill the relation matrix, retaining the prior values on default. */
    a2 = (u8 *)func_8001D004(0x30A9);
    select_word = (u8)idx * 4;
    D_801D878C = (u8)select_word;
    s1 = 0;
    matrix_sel4 = select_word;
matrix_row:
    s0 = 0;
    a3 = a2;
matrix_cell:
    a3[0xA] = 0x5B;
    if (s1 != s0) {
        k = 0;
        expected_cell = matrix_sel4 + s0;
        cell = a3;
matrix_entry:
        matrix_index = D_801D878C + s1;
        entry = base + (matrix_index * 3 + k) * 4;
        relation = entry[0xA9D0];
        D_801D878E = relation;
        D_801D878D = entry[0xA9D1];
#ifndef WE3_801B3D9C_REFERENCE
        __asm__ ("" : "=r"(relation) : "0"(relation));
#endif
        relation_narrow = (u8)relation;
        if (D_801D878D == expected_cell) {
            switch (relation_narrow) {
            case 1:
                D_801D8790 = 0x7D;
                D_801D878F = 0;
                break;
            case 2:
                D_801D8790 = 0x7E;
                D_801D878F = 0x10;
                break;
            case 3:
                D_801D8790 = 0x7F;
                D_801D878F = 0x20;
                break;
            }
            cell[0xA] = D_801D8790;
            cell[3] = D_801D878F;
        }
        k++;
        if (k < 3) goto matrix_entry;
    }
    s0++;
    a3 += 0xC;
    if (s0 < 4) goto matrix_cell;
    s1++;
    a2 += 0x30;
    if (s1 < 4) goto matrix_row;

    /* The append helper can change globals: read them again after it. */
    s0 = 0;
    s1 = 0;
    map_a = 0xAB80;
    control = 0x1C;
    cursor = fp;
    s3 = 0;
row_a_loop:
    row_origin = D_801D94E8;
    selected = cursor[0];
    output_row = row_origin + s3;
    D_801D878D = selected;
    mapped_addr = (u8 *)(selected + (u32)base);
    mapped = mapped_addr[map_a];
    record = base + mapped * 36;
    flags = record[0x8F24];
    out = func_801A9168(output_row, 4, flags & 0xC0, (flags & 0x3F) + 1);
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(out) : "0"(out));
#endif

    *out++ = 9;
    *out++ = control;
    *out = 0x1E;
    selected = D_801D878D;
    mapped_addr = base + selected;
    mapped = mapped_addr[map_a];
    s3 += 0x2D;
    record = base + mapped * 36;
    code = record[0x8F25];
    out++;
    *out++ = code;
    *out++ = 0x20;
    *out = control;
    selected = D_801D878D;
    s0++;
    mapped_addr = base + selected;
    mapped = mapped_addr[map_a];
    record = base + mapped * 36;
    code = record[0x8F25];
    out[1] = code;
    cursor += 2;
    if (++s1 < 4) goto row_a_loop;

    s1 = 0;
    row_sel4 = (u8)idx * 4;
    map_b = 0xAB80;
    control = 0x1C;
    triple_row = s0 * 3;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(triple_row) : "0"(triple_row));
#endif
    scaled_row = triple_row * 16;
    s3 = scaled_row - triple_row;
row_b_loop:
    row_base = D_801D94E8;
    row_selector = row_sel4;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(row_base) : "0"(row_base), "r"(row_selector));
#endif
    output_row = (u8 *)((u32)s3 + (u32)row_base);
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(output_row) : "0"(output_row));
#endif
    select_word = row_selector + s1;
    D_801D878D = select_word;
    selected = (u8)select_word;
    mapped_addr = base + selected;
    mapped = mapped_addr[map_b];
    record = base + mapped * 36;
    flags = record[0x8F24];
    out = func_801A9168(output_row, 4, flags & 0xC0, (flags & 0x3F) + 1);
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(out) : "0"(out));
#endif
    *out++ = 9;
    *out++ = control;
    *out = 0x1E;
    selected = D_801D878D;
    mapped_addr = base + selected;
    mapped = mapped_addr[map_b];
    record = base + mapped * 36;
    code = record[0x8F25];
    out++;
    *out++ = code;
    *out++ = 0x20;
    *out = control;
    selected = D_801D878D;
    s3 += 0x2D;
    mapped_addr = base + selected;
    mapped = mapped_addr[map_b];
    record = base + mapped * 36;
    code = record[0x8F25];
    out[1] = code;
    s0++;
    if (++s1 < 4) goto row_b_loop;

    scaled_row = s0 * 45;
    a2 = (u8 *)((u32)scaled_row + (u32)row_base);
    s1 = 0;
    final_blank = 0x1E;
    selected = (u8)idx;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(selected) : "0"(selected));
#endif
    final_selector = selected * 4;
    final_map = 0xAB80;
    final_space = 0x20;
    final_nine = 9;
row_c_loop:
    *a2++ = final_blank;
    selected = final_selector + s1;
    mapped_addr = base + selected + final_map;
    mapped = *mapped_addr;
#ifndef WE3_801B3D9C_REFERENCE
    __asm__ ("" : "=r"(s1) : "0"(s1), "r"(mapped_addr));
#endif
    final_next = s1 + 1;
    final_product = final_next * 36;
    record = base + mapped * 36;
    code = record[0x8F25];
    s1 = final_next;
    *a2++ = code;
    *a2++ = final_space;
    *a2++ = final_nine;
    *a2 = final_product;
    a2++;
    if (s1 < 4) goto row_c_loop;
    return fp;
}
