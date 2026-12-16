#include "types.h"

/*
 * Header layout and helper contracts are partial views of the native code.
 * The local length array covers every byte-valued final index (0..255).
 * Empty constraints preserve observed register/load scheduling and have
 * identity or no-op C reference forms; no constraint supplies a new value.
 */

typedef struct {
    u8 present;
    u8 unknown[7];
    u32 ordinal;
    u16 offsets[2];
} Entry;

extern u8 D_8010A3F0[];
extern u16 D_8010CDD8;
extern s16 D_800F106C;
extern u8 *D_800EF940[];
extern Entry *D_800EF8B8[];
extern u16 *D_800EF988[];
extern u32 D_8010CDE0[];
extern u32 D_8010CD98[];
extern s32 func_800C3FB0(void);
extern void func_800C3F88(s32);
extern s32 func_800C1F08(u32);

s32 func_800C0C58(u8 *header, s16 wanted, s16 mode, u32 address)
{
    u32 lengths[256];
    register u8 *saved_header __asm__("$19") = header;
    register s16 requested __asm__("$16") = wanted;
    s16 slot;
    u32 supplied_address = address;
    s16 selected_mode = mode;
    s32 one;
    register s32 selected __asm__("$6");
    s32 i;
    u32 total;
    u32 magic_word;
    u32 base;
    Entry *entries;
    register u16 *samples __asm__("$7");
    register u32 count __asm__("$19");
    s32 work_count;
    register u8 *read_header __asm__("$4");
    register u8 *entry_start __asm__("$7");
    s32 unlock_arg;
    s32 limit;
    s32 header_count;
    /* The native loop stores each length and reads it back before summing. */
    volatile u32 *length_cursor;
    u16 *sample_cursor;

    slot = 16;
    {
        s32 busy = func_800C3FB0();
        one = 1;
        if (busy == one) return -1;
    }
    func_800C3F88(1);
    if (requested >= 16) goto unlock_fail;
    if (requested == -1) {
        for (i = 0; i < 16; i++) {
            u32 page;
            __asm__ volatile ("" : : "r"(i));
            /* 0x80110000 - 0x5C10 is the native flag-array address. */
            page = 0x80110000U;
            __asm__ volatile ("" : "=r"(page) : "0"(page));
            if (!*(u8 *)(page + (u32)i - 0x5C10U)) {
                D_8010A3F0[i] = 1;
                slot = i;
                D_8010CDD8++;
                goto selection_done;
            }
        }
        {
            register u32 shifted __asm__("$2") = (u32)(u16)slot << 16;
            selected = (s32)shifted >> 16;
        }
        goto selected_ready;
    } else {
        u32 page;
        __asm__ volatile ("" : : "r"(requested));
        page = 0x80110000U;
        __asm__ volatile ("" : "=r"(page) : "0"(page));
        if (!*(u8 *)(page + (u32)(s32)requested - 0x5C10U)) {
            D_8010A3F0[requested] = one;
            slot = requested;
            D_8010CDD8++;
        }
    }
selection_done:
    {
        register u32 shifted __asm__("$2") = (u32)(u16)slot << 16;
        selected = (s32)shifted >> 16;
    }
selected_ready:
    if (selected < 16) goto valid_slot;
unlock_fail:
    func_800C3F88(0);
    return -1;
valid_slot:
    entry_start = saved_header;
    __asm__("" : "=r"(entry_start) : "0"(entry_start));
    D_800EF940[selected] = entry_start;
    __asm__ volatile ("" : : "r"(entry_start));
    {
        register u32 magic_high __asm__("$3") = 0x560000U;
        __asm__("" : "=r"(magic_high) : "0"(magic_high) : "memory");
        read_header = saved_header;
        entry_start += 0x20;
        magic_word = *(u32 *)read_header;
        if ((magic_word >> 8) != (magic_high | 0x4142U)) {
            D_8010A3F0[selected] = 0;
            unlock_arg = 0;
            goto release;
        }
    }
    {
        register s32 initial_limit __asm__("$2");
        u32 low = (u8)magic_word;

        if (low != 0x70) goto limit64;
        {
            s32 version = *(s32 *)(read_header + 4);
            register s32 old __asm__("$2") = version < 5;
            if (old) goto limit64;
        }
        initial_limit = 128;
        goto set_limit;
limit64:
        initial_limit = 64;
set_limit:
        D_800F106C = initial_limit;
    }
    header_count = *(u16 *)(read_header + 0x12);
    __asm__("" : : "r"(header_count) : "memory");
    limit = D_800F106C;

    entries = (Entry *)entry_start;
    if (header_count > limit) goto fail;
    D_800EF8B8[slot] = (Entry *)entry_start;
    {
        register s32 stride __asm__("$2") = limit * 16;
        samples = (u16 *)((u8 *)entries + stride);
    }
    {
        s32 j = 0;
        register s32 order __asm__("$16");
        __asm__("" : "=r"(j) : "0"(j));
        order = 0;
        if (limit > 0) {
            s32 stop = limit;
            Entry *cursor = entries;
            do {
                cursor->ordinal = order;
                if (cursor->present) order++;
                cursor++;
                j++;
            } while (j < stop);
        }
    }
    total = 0;
    __asm__("" : "=r"(total) : "0"(total));
    i = 0;
    __asm__("" : : "r"(i), "r"((s32)slot * 4));
    length_cursor = lengths;

    D_800EF988[slot] = samples;
    header_count = *(u16 *)(read_header + 0x12);
    count = read_header[0x16];
    samples += header_count * 256;
    __asm__("" : "=r"(count) : "0"(count), "r"(samples));
    work_count = (u8)count;

    sample_cursor = samples;
    for (; i < 256; sample_cursor++, i++, length_cursor++) {
        if (i <= work_count) {
            s32 version = *(s32 *)(read_header + 4);
            u32 sample;
            u32 length;

            sample = *sample_cursor;
            if (version < 5) length = sample * 4;
            else length = sample * 8;

            *length_cursor = length;
            total += *length_cursor;
        }
    }
    {
        u32 mode_bits = (u32)(u16)selected_mode << 16;
        if (mode_bits == 0) {
            base = func_800C1F08(total);
            if (base != 0xFFFFFFFFU) goto validate;
            unlock_arg = 0;
            goto fail_slot;
        }
        base = supplied_address;
    }
validate:
    {
        u32 checked_sum = base + total;
        total = 0;
        if (checked_sum <= 0x80000U) goto success;
    }
fail:
    unlock_arg = 0;
fail_slot:
    {
        u32 shifted_slot = (u32)(u16)slot << 16;
        s32 failure_slot;

        failure_slot = (s32)shifted_slot >> 16;
        D_8010A3F0[failure_slot] = 0;
    }
release:
    func_800C3F88(unlock_arg);
    {
        u32 counter = D_8010CDD8;
        __asm__("" : "=r"(counter) : "0"(counter));
        counter -= 1;
        D_8010CDD8 = counter;
    }
    return -1;
success:
    D_8010CDE0[slot] = base;
    {
        /* The captured count is a byte; the comparison retains native control. */
        register s32 last __asm__("$3") = (u8)count;
        s32 first = 0;
        s32 bound;
        register s32 negative __asm__("$2");
        volatile u32 *walk;
        negative = last < first;
        i = 0;
        if (negative) goto final_done;
        bound = last;
        walk = lengths;
        do {
            total += *walk;
            if ((i & 1) == 0) entries[i / 2].offsets[0] = (base + total) >> 3;
            else entries[i / 2].offsets[1] = (base + total) >> 3;
            i++;
            walk++;
        } while (i <= bound);
final_done:
    ;
    }
    D_8010CD98[slot] = total;
    D_8010A3F0[slot] = 2;
    return slot;
}
