#include "common.h"

/* Native byte/halfword/pointer views only. Extents and field meanings are
 * provisional; the bank retains its observed 1,000-byte record stride. */
extern u8 D_800FF748[];
extern u8 D_8010C1D8[];

/* The known caller supplies a stack output buffer and ignores v0.
 * Only the low selector byte is inspected; indirect users remain unknown. */
void func_80068A38(u8 *buffer, u32 selector)
{
    u8 *output = buffer;
    /* Both ten-element arrays are live; padding/save layout is compiler-made. */
    u8 identifiers[10];
    u32 distances[10];
    u8 *order;
    /* Measured bindings retain real loop/address values, not spare registers. */
    register s32 first __asm__("$24");
    register u8 count __asm__("$8");
    register u8 position __asm__("$7");
    u8 back;
    u8 written;
    register u32 start __asm__("$4");
    s32 special;
    u32 fill;
    register u8 *scratch __asm__("$13");
    u8 *table;
    u8 *state;
    u8 *record;
    u8 *identifier;
    u8 *other;
    register u32 previousWords __asm__("$15");
    s32 referenceX;
    s32 referenceZ;

    /* Measured identity retains the incoming output-copy scheduling. */
    __asm__("" : "=r"(output) : "0"(output));
    first = 13;
    scratch = (u8 *)0x1F800000;
    table = D_800FF748;
    state = D_8010C1D8;
    if (!(u8)selector) first = 2;
    order = identifiers;
    for (count = 0; count < 10; count++) {
        order[count] = first + count;
        distances[count] = 0;
    }
    record = table + (u8)first * 1000;
    count = 0;
    /* Numeric address matching aid for the original previous-word base.
     * It is never a before-array C pointer; all reads below use valid indices. */
    previousWords = (u32)distances - 4U;
    other = *(u8 **)(scratch + 0x2F4);
    /* Empty identity captures initialized address values without a clobber. */
    __asm__("" : "=r"(record) : "0"(record), "r"(previousWords));
    referenceX = *(s16 *)(other + 2);
    referenceZ = *(s16 *)(other + 6);
    identifier = record + 0x38D;
    for (; count < 10; count++, identifier += 1000, record += 1000) {
        if (record[0]) {
            s32 dx = referenceX - *(s16 *)(identifier - 0x38B);
            s32 dz = referenceZ - *(s16 *)(identifier - 0x387);
            /* Unsigned products preserve low-word squares and the wrapping sum. */
            u32 distance = (u32)dx * (u32)dx + (u32)dz * (u32)dz;
            for (position = 0; position < 10; position++) {
                if (distances[position] < distance) {
                    for (back = 9; back > position; back--) {
                        order[back] = order[back - 1];
                        distances[back] = distances[back - 1];
                    }
                    /* Keep the identifier load after the shifts. */
                    order[position] = *identifier;
                    distances[position] = distance;
                    position = 10;
                }
            }
        }
    }
    written = 0;
    special = 5;
    start = (u8)first;
    fill = 255;
    for (count = 0; count < 10; count++) {
        record = table + order[count] * 1000;
        if (record[0] && (scratch[0x2E1] != special || record[0x38D] != scratch[0x2AD])) {
            s32 value = record[0x391];
            if (value < 17) {
                if (value >= 6) {
                    output[written] = record[0x38D];
                    written++;
                }
            }
        }
    }
    record = table + start * 1000;
    if ((state + record[0x398])[13] != 6) {
        for (count = 0; count < 10; count++) {
            record = table + order[count] * 1000;
            if (record[0] && (scratch[0x2E1] != special || record[0x38D] != scratch[0x2AD])) {
                s32 value = record[0x391];
                if (value < 6 && value != 0) {
                    output[written] = record[0x38D];
                    written++;
                }
            }
        }
    }
    for (count = 0; count < 10; count++) {
        record = table + order[count] * 1000;
        if (record[0] && (scratch[0x2E1] != special || record[0x38D] != scratch[0x2AD])) {
            s32 value = record[0x391];
            if (value < 25) {
                if (value >= 17) {
                    output[written] = record[0x38D];
                    written++;
                }
            }
        }
    }
    /* The known caller consumes ten bytes, with 0xFF as the empty sentinel. */
    for (; written < 10; written++) output[written] = fill;
}
