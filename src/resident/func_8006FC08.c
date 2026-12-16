#include "common.h"

extern u8 D_800FF748[];
extern void func_800AE840(s16 *, u32 *);
extern void func_800AE7E0(s16 *, u32 *);
extern void func_800AE534(u32);

void func_8006FC08(u32 item, u32 from_input, u32 to_input)
{
    /* Keep the source index in s0 across the initial callbacks. */
    register u32 from __asm__("$16") = from_input;
    s16 request[4];
    union {
        u32 words[8];
        u16 halfwords[16];
    } buffer;
    u16 *entries;
    register u32 location __asm__("$2") = (u8)item;
    register s16 *description __asm__("$4");
    register u32 table __asm__("$3");
    u32 following;
    register u32 index __asm__("$4");
    u32 limit;
    u32 to;
    u32 end_index;
    u32 skip;
    u16 saved;
    u16 first;
    u16 second;

    /* Capture the request in a0 before computing the table entry. */
    description = request;
    __asm__("" : : "r"(description));
    table = (u32)D_800FF748;
    location = location * 4U + table;
    entries = buffer.halfwords;

    first = *(u16 *)(location + 0x7FA6);
    to = to_input;

    request[0] = first;
    second = *(u16 *)(location + 0x7FA4);
    request[2] = 16;
    request[3] = 1;
    request[1] = second;
    func_800AE840(description, (u32 *)entries);
    func_800AE534(0);

    following = from + 1U;
    index = (u8)following;
    /* Reuse s0 for the native address before loading the saved halfword. */
    from = ((u8)from * 2U) + (u32)entries;
    __asm__("" : "=r"(from) : "0"(from));
    limit = (u8)to;
    skip = limit < index;
    saved = *(u16 *)from;
    /* The byte index wraps and the loop shifts each successive halfword left. */
    if (!skip) {
        ++following;
        do {
            u16 *entry = (u16 *)(index * 2U + (u32)entries);
            u16 value = *entry;
            __asm__("" : : "r"(value));
            index = (u8)following;
            *(u16 *)((u32)entry - 2U) = value;
            ++following;
        } while (index <= limit);
    }
    /* Keep the destination index in v0 at the shared writeback. */
    end_index = (u8)to;
    __asm__("" : "=r"(end_index) : "0"(end_index));
    *(u16 *)(end_index * 2U + (u32)entries) = saved;
    func_800AE7E0(request, buffer.words);
    func_800AE534(0);
}
