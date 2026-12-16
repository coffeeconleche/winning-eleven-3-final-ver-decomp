#include "common.h"

extern u8 D_800FF748[];
extern void func_800AE840(s16 *, u32 *);
extern void func_800AE534(u32);
extern void func_800AE7E0(s16 *, u32 *);

/* The memory operand supplies the address of the real stack object.
 * This emits one stack-relative ADDIU. Its only effect is to set the
 * address register, letting the compiler calculate the later addresses. */
#if defined(_PSYQ) && defined(__mips__)
#define BUFFER_ADDRESS(result, object) __asm__("la %0,%1" : "=r"(result) : "m"(object))
#else
#define BUFFER_ADDRESS(result, object) ((result) = (void *)&(object))
#endif

void func_8006FCFC(u32 item)
{
    s16 request[4];
    union {
        u32 words[8];
        u16 halfwords[16];
    } buffer;
    u32 location = (u8)item;
    u32 table;
    s16 *description;
    u32 *data;
    u16 second;

    description = request;
    __asm__("" : : "r"(description));
    table = (u32)D_800FF748;
    location = location * 4U + table;
    {
        register u16 value __asm__("$3") = *(u16 *)(location + 0x7FA6);
        BUFFER_ADDRESS(data, buffer);
        request[0] = value;
    }
    second = *(u16 *)(location + 0x7FA4);
    request[2] = 16;
    request[3] = 1;
    request[1] = second;
    /* Read the entries, synchronize, and publish the rotated result. */
    func_800AE840(description, data);
    func_800AE534(0);

    {
        u16 *entries;
        u32 limit;
        u16 valueSaved;
        u32 raw;
        entries = buffer.halfwords;

        /* Keep entry zero and move entries 2 through 15 one slot left. */
        raw = 2;
        limit = 15;

        valueSaved = buffer.halfwords[1];
        do {
            u32 offset = (u8)raw;
            u16 *entry;
            u16 value;
            offset <<= 1;
            entry = (u16 *)(offset + (u32)entries);
            value = *entry;
            raw++;
            entry[-1] = value;
        } while ((u8)raw <= limit);
        entries[15] = valueSaved;
    }
    func_800AE7E0(request, buffer.words);
    func_800AE534(0);
}
