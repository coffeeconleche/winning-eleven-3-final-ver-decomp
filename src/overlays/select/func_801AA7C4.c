#if defined(WE3_REFERENCE_MODEL)
/* Defined, address-space reference for func_801AA7C4.  The memory callbacks
 * implement little-endian MIPS memory and preserve the requested access width.
 * The descriptor and RNG callbacks model the actual callees, including any
 * writes they perform before returning.  No range is imposed on their results.
 */
#include <stdint.h>

typedef struct WE3ReferenceMachine {
    void *context;
    uint8_t (*read8)(void *, uint32_t);
    uint16_t (*read16)(void *, uint32_t);
    uint32_t (*read32)(void *, uint32_t);
    void (*write8)(void *, uint32_t, uint8_t);
    void (*write32)(void *, uint32_t, uint32_t);
    uint32_t (*descriptor)(void *, uint8_t);
    int32_t (*random)(void *, int32_t);
    uint32_t sp, saved[8], fp, ra;
} WE3ReferenceMachine;

void func_801AA7C4_reference(WE3ReferenceMachine *m, uint8_t argument)
{
    const uint32_t base = UINT32_C(0x800FF748);
    const uint32_t scratch = UINT32_C(0x1F800000);
    const uint32_t packed = UINT32_C(0x8011CB94);
    uint32_t frame = m->sp - 0x50u;
    uint32_t left = m->saved[1], right = m->saved[0];
    uint32_t desc, side, i, j, selected, remaining, threshold, addr, row;
    uint32_t score, value, selection, random_word;
    int32_t choice;
    int k;
#define R8(a) m->read8(m->context, (uint32_t)(a))
#define R16(a) m->read16(m->context, (uint32_t)(a))
#define W8(a, v) m->write8(m->context, (uint32_t)(a), (uint8_t)(v))
#define W32(a, v) m->write32(m->context, (uint32_t)(a), (uint32_t)(v))
#define RNG(n) m->random(m->context, (int32_t)(n))

    W8(frame + 0x20, argument);
    argument = R8(frame + 0x20);
    W32(frame + 0x4c, m->ra);
    W32(frame + 0x48, m->fp);
    for (k = 7; k >= 0; --k) W32(frame + 0x28u + (uint32_t)k * 4u, m->saved[k]);
    desc = m->descriptor(m->context, argument);
    if (R8(desc) == 3) {
        right = R8(desc + 3);
        left = right;
    } else {
        uint32_t winner = R8(desc + 1);
        if (winner == R8(scratch + 0x2dd)) {
            left = R8(desc + 3);
            right = R8(desc + 4);
        } else if (winner == R8(scratch + 0x2de)) {
            left = R8(desc + 4);
            right = R8(desc + 3);
        }
    }
    W8(scratch + 0x2d3, RNG((uint8_t)left));
    W8(scratch + 0x2d7, RNG((uint8_t)right));
    score = R8(scratch + 0x2d3);
    value = R8(scratch + 0x2d7);
    W8(scratch + 0x2d1, left);
    W8(scratch + 0x2d2, right);
    W8(scratch + 0x2d4, left - score);
    W8(scratch + 0x2d8, right - value);
    for (i = 0; i < 22; ++i) {
        W8(base + 0x88e7 + i, 0);
        W8(base + 0x88d1 + i, 0);
    }
    for (i = 0; i < 32; ++i) {
        addr = base + i * 3;
        W8(addr + 0x895f, 255); W8(addr + 0x895e, 255); W8(addr + 0x895d, 255);
        W8(addr + 0x88ff, 255); W8(addr + 0x88fe, 255); W8(addr + 0x88fd, 255);
    }
    for (side = 0; side < 2; ++side) {
        for (i = 0; i < 4; ++i) {
            value = R8(scratch + 0x2dd + side);
            W8(frame + 0x10 + i, (R16(packed + value * 4) >> (i * 4)) & 15);
            value = R8(scratch + 0x2dd + side);
            W8(frame + 0x18 + i, (R16(packed + 2 + value * 4) >> (i * 4)) & 15);
        }
        i = 0;
        if (R8(scratch + 0x2d1 + side) != 0) {
            do {
                threshold = (uint8_t)RNG(11);
                remaining = 10;
                selected = 255;
                for (j = 0; j < 4; ++j) {
                    value = R8(frame + 0x18 + j);
                    if (value != 0) {
                        remaining -= value;
                        if ((uint8_t)remaining < threshold) {
                            selected = R8(frame + 0x10 + j);
                            break;
                        }
                    }
                }
                if ((uint8_t)selected == 255) selected = (uint32_t)RNG(10) + 1u;
                addr = base + side * 96 + (uint8_t)i * 3;
                W8(addr + 0x88fd, selected);
                W8(addr + 0x88ff, (uint32_t)RNG(111) & 1u);
                random_word = (uint32_t)RNG(5);
                addr = base + 0x88d1 + side * 22 + (uint8_t)selected;
                value = R8(addr);
                ++i;
                W8(addr, value + 1u + random_word);
            } while ((uint8_t)i < R8(scratch + 0x2d1 + side));
            i = 0;
            if (R8(scratch + 0x2d1 + side) != 0) {
                do {
                    threshold = (uint8_t)RNG(12);
                    if (threshold >= 2) {
                        if (threshold == 2) selected = (uint32_t)RNG(10) + 1u;
                        else selected = R8(frame + 0x10 + (uint8_t)RNG(4));
                        addr = base + side * 96 + (uint8_t)i * 3;
                        if ((uint8_t)selected != R8(addr + 0x88fd)) W8(addr + 0x88fe, selected);
                        else W8(addr + 0x88fe, selected - 1u);
                    }
                } while ((uint8_t)++i < R8(scratch + 0x2d1 + side));
            }
        }
    }
    if (R8(frame + 0x20) != 2) {
        for (i = 0; i < 22; ++i) {
            W8(base + 0x88bb + i, 0);
            W8(base + 0x88a5 + i, 0);
        }
        W8(UINT32_C(0x80108618), 0); W8(UINT32_C(0x80108619), 0);
        W8(UINT32_C(0x80108616), 0); W8(UINT32_C(0x80108617), 0);
        for (side = 0; side < 2; ++side) {
            choice = RNG(8);
            switch (choice) {
            case 0: case 1: selection = 0; break;
            case 2: case 3: case 4: selection = 1; break;
            default: selection = 2; break;
            }
            row = base + side * 22 + 0x88a5;
            while ((int32_t)(uint8_t)selection < RNG(4)) {
                random_word = (uint32_t)RNG(10) + 1u;
                addr = row + (uint8_t)random_word;
                value = R8(addr);
                if (value == 0) W8(addr, 1);
                else if (value < 3) W8(addr, value * 2);
                addr = base + side + 0x8ed0;
                value = R8(addr);
                ++selection;
                W8(addr, value + 1);
            }
            if (RNG(100) < 10) {
                random_word = (uint32_t)RNG(10) + 1u;
                addr = base + side * 22 + 0x88a5 + (uint8_t)random_word;
                value = R8(addr);
                if ((value & 4u) == 0) W8(addr, value | 4u);
                addr = base + side + 0x8ece;
                value = R8(addr);
                W8(addr, value + 1);
            }
        }
    }
    m->ra = m->read32(m->context, frame + 0x4c);
    m->fp = m->read32(m->context, frame + 0x48);
    for (k = 7; k >= 0; --k) m->saved[k] = m->read32(m->context, frame + 0x28u + (uint32_t)k * 4u);
    m->sp = frame + 0x50u;
#undef R8
#undef R16
#undef W8
#undef W32
#undef RNG
}
#else
#include "common.h"

extern u8 D_800FF748[];
extern u8 D_80108616, D_80108617, D_80108618, D_80108619;
typedef struct { u16 code, weight; } NibblePair;
extern NibblePair D_8011CB94[];
extern u8 *func_801AAE5C(u8);
extern s32 func_8001E6B8(s32);

/* The native unmatched-descriptor path retains the caller's s0/s1.  The
 * first empty output constraint captures those actual ABI registers after the
 * preserving helper; the defined reference above accepts them in saved[].
 * Remaining empty constraints use initialized values to retain
 * observed register allocation and scheduling.  They emit no instructions or
 * memory clobbers.  The reference models a 32-bit address space, including
 * unchecked stack-relative byte reads and callback-visible memory effects.
 */
void func_801AA7C4(u8 arg0) {
    u8 input = arg0;
    u8 codes[4];
    u8 weights[4];
    register u32 code_or_offset;
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *desc;
    register u32 clear_low __asm__("$5");
    register u32 left __asm__("$17");
    register u32 right __asm__("$16");
    u32 i, j, side;
    u32 threshold, selected;
    s32 random;
    register s32 selection;
    u8 *entry, *cell;

    desc = func_801AAE5C(input);
    /* The unmatched descriptor path consumes the incoming preserved registers. */
    __asm__("" : "=r"(left), "=r"(right));
    if (desc[0] == 3) {
        right = desc[3];
        left = right;
    } else if (desc[1] == scratch[0x2DD]) {
        left = desc[3];
        right = desc[4];
    } else if (desc[1] == scratch[0x2DE]) {
        left = desc[4];
        right = desc[3];
    }
    scratch[0x2D3] = func_8001E6B8((u8)left);
    scratch[0x2D7] = func_8001E6B8((u8)right);
    side = 0;
    clear_low = 0x88D1;
    scratch[0x2D1] = left;
    scratch[0x2D2] = right;
    {
        register u32 delta_left __asm__("$2") = left - scratch[0x2D3];
        register u32 delta_right __asm__("$3") = right - scratch[0x2D7];
        scratch[0x2D4] = delta_left;
        scratch[0x2D8] = delta_right;
    }
    do {
        register u32 index = (u8)side;
        register u8 *shared_ptr __asm__("$3");
        register u8 *first_ptr;
        ++side;
        shared_ptr = (u8 *)((u32)base + index);
        first_ptr = shared_ptr + 0x88E7;
        shared_ptr += clear_low;
        *first_ptr = 0;
        *shared_ptr = 0;
    } while ((u8)side < 22);
    for (side = 0; (u8)side < 32; ++side) {
        u8 *clear_entry = base + (u8)side * 3;
        clear_entry[0x895F] = 255; clear_entry[0x895E] = 255; clear_entry[0x895D] = 255;
        clear_entry[0x88FF] = 255; clear_entry[0x88FE] = 255; clear_entry[0x88FD] = 255;
    }
    side = 0;
    code_or_offset = (u32)codes;
    for (; (u8)side < 2; ++side) {
        {
            register u32 team_index;
            u8 *team_ptr;
            i = 0;
            team_index = (u8)side;
            team_ptr = scratch + team_index;
            do {
                ((u8 *)code_or_offset)[(u8)i] = ((s32)D_8011CB94[team_ptr[0x2DD]].code >> ((u8)i * 4)) & 15;
                weights[(u8)i] = ((s32)D_8011CB94[team_ptr[0x2DD]].weight >> ((u8)i * 4)) & 15;
            } while ((u8)++i < 4);
        }
        {
            register u32 first_side = (u8)side;
            register u8 *first_count __asm__("$4");
            __asm__("" : "=r"(first_side) : "0"(first_side));
            first_count = scratch + first_side;
            i = 0;
            if (first_count[0x2D1] != 0) {
                register u32 work __asm__("$2");
                register u32 row_triple;
                register u8 *score_base __asm__("$23");
                register u8 *count_ptr __asm__("$22");
                work = first_side << 1;
                row_triple = work + first_side;
                work = (row_triple * 4 - first_side) * 2;
                score_base = (u8 *)(work + (u32)base);
                count_ptr = first_count;
                do {
                    register u32 item_offset;
                    register u8 *score_cell __asm__("$4");
                    register u32 score_value;
                    register u32 narrowed_index __asm__("$2");
                    register u32 weighted_threshold;
                    register s32 weighted_remaining;
                    random = func_8001E6B8(11);
                    j = 0;
                    weighted_remaining = 10;
                    selected = 255;
                    weighted_threshold = (u8)random;
                    for (; (u8)j < 4; ++j) {
                        u8 w = weights[(u8)j];
                        if (w != 0) {
                            weighted_remaining -= w;
                            if ((u8)weighted_remaining < weighted_threshold) { selected = ((u8 *)code_or_offset)[(u8)j]; break; }
                        }
                        __asm__ __volatile__("" : "=r"(j) : "0"(j));
                    }
                    if ((u8)selected == 255) selected = func_8001E6B8(10) + 1;
                    narrowed_index = (u8)i;
                    __asm__("" : "=r"(narrowed_index) : "0"(narrowed_index));
                    item_offset = narrowed_index * 3;
                    item_offset += row_triple << 5;
                    entry = base + item_offset;
                    entry[0x88FD] = selected;
                    entry[0x88FF] = func_8001E6B8(111) & 1;
                    random = func_8001E6B8(5);
                    score_cell = score_base + 0x88D1;
                    score_cell += (u8)selected;
                    score_value = *score_cell;
                    ++i;
                    score_value++;
                    score_value += random;
                    *score_cell = score_value;
                } while ((u8)i < count_ptr[0x2D1]);
                {
                    register u32 count_side = (u8)side;
                    register u8 *initial_count __asm__("$4");
                    __asm__("" : "=r"(count_side) : "0"(count_side));
                    initial_count = scratch + count_side;
                    i = 0;
                    if (initial_count[0x2D1] != 0) {
                        register u32 row_offset __asm__("$20");
                        register u32 triple __asm__("$2");
                        register u8 *second_count;
                        triple = count_side * 3;
                        row_offset = triple << 5;
                        second_count = initial_count;
                        do {
                            register u32 combined_index;
                            u8 *entry;
                            threshold = (u8)func_8001E6B8(12);
                            if (threshold >= 2) {
                                if (threshold < 3) selected = func_8001E6B8(10) + 1;
                                else {
                                    random = func_8001E6B8(4);
                                    selected = *(u8 *)(code_or_offset + (u8)random);
                                }
                                combined_index = (u8)i * 3 + row_offset;
                                entry = base + combined_index;
                                if ((u8)selected != entry[0x88FD]) entry[0x88FE] = selected;
                                else entry[0x88FE] = selected - 1;
                            }

                        } while ((u8)++i < second_count[0x2D1]);
                    }
                }
            }
        }
    }
    if (input != 2) {
        {
            register u32 second_low __asm__("$5");
            side = 0;
            second_low = 0x88A5;
            do {
                register u32 index = (u8)side;
                register u8 *shared_ptr __asm__("$3");
                register u8 *first_ptr;
                ++side;
                shared_ptr = (u8 *)((u32)base + index);
                first_ptr = shared_ptr + 0x88BB;
                shared_ptr += second_low;
                *first_ptr = 0;
                *shared_ptr = 0;
            } while ((u8)side < 22);
        }
        D_80108618 = 0; D_80108619 = 0; D_80108616 = 0; D_80108617 = 0;
        side = 0;
        code_or_offset = 0x88A5;
        for (; (u8)side < 2; ++side) {
            register s32 choice;
            register u32 bound __asm__("$16");
            register u32 tail_side __asm__("$3"), row_index __asm__("$2");
            u8 *row_base;
            register u8 *row_access;
            register u8 *counter_base __asm__("$17");
            switch (func_8001E6B8(8)) {
            case 0: case 1: choice = 0; break;
            case 2: case 3: case 4: choice = 1; break;
            case 5: case 6: case 7: default: choice = 2; break;
            }
            bound = 4;
            __asm__("" : "=r"(choice), "=r"(bound) : "0"(choice), "1"(bound));
            selection = choice;
            tail_side = (u8)side;
            row_index = ((tail_side * 3 * 4) - tail_side) * 2;
            row_base = (u8 *)(row_index + (u32)base);
            row_access = row_base + code_or_offset;
            counter_base = (u8 *)((u32)base + tail_side);
            while ((u8)selection < func_8001E6B8((u8)bound)) {
                u8 *increment_ptr;
                register u32 count_offset __asm__("$3");
                u32 count_value;
                random = func_8001E6B8(10) + 1;
                cell = row_access + (u8)random;
                {
                    register u32 raw_cell = *cell;
                    register s32 checked_cell __asm__("$2");
                    register s32 range_cell __asm__("$2");
                    __asm__("" : "=r"(raw_cell) : "0"(raw_cell));
                    checked_cell = (u8)raw_cell;
                    range_cell = checked_cell;
                    if (checked_cell == 0) checked_cell = 1;
                    else if (checked_cell >= 0 && range_cell < 3) checked_cell = raw_cell * 2;
                    else goto keep_cell;
                    *cell = checked_cell;
                keep_cell:;
                }
                count_offset = 0x8ED0;
                increment_ptr = counter_base + count_offset;
                count_value = *increment_ptr;
                ++selection;
                *increment_ptr = count_value + 1;
            }
            if (func_8001E6B8(100) < 10) {
                register u32 second_side, second_row_offset;
                register u8 *second_cell;
                register u8 *second_counter __asm__("$3");
                register u32 second_counter_offset;
                register u32 second_counter_value;
                u8 *second_row;
                random = func_8001E6B8(10) + 1;
                second_side = (u8)side;
                second_row_offset = ((second_side * 3 * 4) - second_side) * 2;
                second_row = (u8 *)(second_row_offset + (u32)base);
                second_row += code_or_offset;
                second_cell = second_row + (u8)random;
                if (((s32)~*second_cell >> 2) & 1) *second_cell |= 4;
                second_counter = base + second_side;
                second_counter_offset = 0x8ECE;
                second_counter += second_counter_offset;
                second_counter_value = *second_counter;
                second_counter_value++;
                *second_counter = second_counter_value;
            }
        }
    }
}
#endif
