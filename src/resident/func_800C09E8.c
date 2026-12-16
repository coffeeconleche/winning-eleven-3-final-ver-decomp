#include "common.h"

#ifdef __mips__
#define REG(r) __asm__(r)
#else
#define REG(r)
#endif
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__("" : : "r"(x))

extern s8 D_8010A3C8[];
extern u8 *D_800F20B0;

u32 func_800C09E8(u8 *indices, u8 *values)
{
    u8 *outIndices = indices;
    u32 count = 0;
    u32 i;
    const s8 *base = D_8010A3C8;
    register const s8 *bank REG("t0");
    const s8 *size;
    s32 limit;
    u32 initial;

    KEEP(outIndices);
    limit = *base;
    i = 0;
    if (limit <= 0)
        goto done;
    bank = base + 7;
    size = base;

    do {
        s32 slot;
        register s32 key REG("v1");
        u8 *entry;
        register s32 minimum REG("v0");
        u32 next;

        initial = i << 24;
        KEEP(initial);
        /* Sign-extend the bank byte and scan index before computing the offset. */
        slot = *bank;
        key = (s32)initial >> 24;
        slot = (s32)((u32)slot << 4) + key;
        {
            register u8 *table REG("v1") = D_800F20B0;
            slot = (s32)((u32)slot << 5);
            entry = (u8 *)((unsigned long)slot + (unsigned long)table);
        }
        minimum = entry[6];
        key = bank[-5];
        if (key < minimum)
            goto advance;
        {
            s32 maximum = entry[7];
            if (maximum < key)
                goto advance;
        }
        {
            u32 valueIndex = (u8)count;
            register u32 indexIndex REG("v1") = count;
            register u8 *valueOut REG("v0");
            u8 *indexOut;
            u32 value;
            __asm__("" : "=r"(valueIndex), "=r"(indexIndex) : "0"(valueIndex), "1"(indexIndex));
            ++count;
            valueOut = values + valueIndex;
            indexIndex &= 0xFF;
            __asm__("" : : "r"(valueOut), "r"(indexIndex));
            value = entry[0x16];
            indexOut = outIndices + indexIndex;
            *valueOut = value;
            *indexOut = i;
        }
advance:
        /* Both rejected entries and accepted entries advance the scan. */
        next = i + 1;
        i = next;
        {
            s32 bound;
            next <<= 24;
            bound = *size;
            next = (u32)((s32)next >> 24);
            if ((s32)next >= bound)
                break;
        }
    } while (1);
done:
    return (u8)count;
}
