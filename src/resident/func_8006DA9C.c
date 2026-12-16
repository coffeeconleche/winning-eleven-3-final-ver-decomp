#include "common.h"

extern u8 *scratchActor __asm__("0x1F8002F4");

struct Record;

s32 func_8006DA9C(struct Record *subject, struct Record *reference, s16 rawPosition,
                   u32 compatibilityDistance)
{
    const u8 *record = (const u8 *)subject;
    const u8 *comparison = (const u8 *)reference;
    u8 *current = scratchActor;
    u32 facing = (u32)comparison[0x399] << 7;
    u32 direction = current[0x3A4];
    u32 forward = (u8)(facing - direction);
    u32 page = 0x1F800000U;
    u32 side;
    s32 limit;
    register s32 position __asm__("$2");
    u32 offset;
    register u32 threshold __asm__("$2");
    s32 result;

    /* The known caller also passes its squared distance in a3. */
    (void)compatibilityDistance;
    /* Choose the direction with an unsigned wrapped byte comparison. */
    if (forward > 128U) {
        s32 reverse = (u8)(direction - facing);
        if (reverse < 25) {
            goto inside;
        }
        return 0;
    }
    if ((s32)forward >= 25) {
        goto reject;
    }
inside:
    side = record[0x399];
    offset = side * 4U;
    offset += page;
    threshold = *(u32 *)(offset + 0x314U);
    limit = (s32)(threshold - 0x400U);
    position = (s16)rawPosition;
    if (side != 0) {
        /* The negation is modulo 32 bits before the signed comparison. */
        limit = (s32)(0U - (u32)limit);
        position = (s32)(0U - (u32)position);
        if (position < limit) {
            result = 1;
            goto done;
        }
        return 0;
    }
    if (position < limit) {
        result = 1;
    } else {
    reject:
        result = 0;
    }
done:
    return result;
}
