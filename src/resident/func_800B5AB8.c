#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

/* Keep the same five-word descriptor view used by the resident caller. */
typedef struct { s32 word[5]; } OrderView;

void *func_800B5AB8(OrderView *input, OrderView *dest)
{
    OrderView *source = input;
    OrderView *row = dest;
    register u32 mask REG("a1") = 0xFFFFFF;
    register u32 *cursor REG("a2");
    u32 *previous;
    u32 *writeAt;
    u32 index;
    u32 first;
    u32 *table;
    register u32 link REG("v0");

    __asm__("" : "=r"(source), "=r"(row) : "0"(source), "1"(row));
    cursor = (u32 *)(unsigned long)(u32)source->word[1];
    index = (u32)source->word[3];
    first = (u32)row->word[2];
    table = (u32 *)(unsigned long)(u32)row->word[1];
    /* Track two positions behind the traversal cursor. */
    previous = cursor;
    writeAt = cursor;
    link = *writeAt & mask;
    index -= first;
    if (link != mask) {
        u32 chainMask = 0xFFFFFF;
        do {
            writeAt = previous;
            link = *cursor;
            previous = cursor;
            cursor = (u32 *)(unsigned long)(link & chainMask);
            link = *cursor & chainMask;
        } while (link != chainMask);
    }

    mask = 0xFFFFFF;
    {
        register u32 *bucket =
            (u32 *)((unsigned long)(s32)(index * 4U) + (unsigned long)table);
        u32 high = 0xFF000000;
        register u32 word REG("v1");

        KEEP(bucket);
        word = *writeAt;
        link = *bucket;
        word = (word & high) | (link & mask);
        *writeAt = word;
        /* Re-read the bucket after the splice because both words may alias. */
        word = *bucket;
        link = (u32)source->word[4];
        word = (word & high) | (link & mask);
        *bucket = word;
        return row;
    }
}
