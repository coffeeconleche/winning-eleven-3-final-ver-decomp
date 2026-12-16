#include "common.h"

/* Access views of existing mapped storage; no local object is allocated. */
typedef struct { s16 pad, x, y, z; } Position;
typedef struct { u8 gap[0xF8]; u16 x; u16 padFA; u16 z; u8 gapFE[0x2F4 - 0xFE]; Position *current; } Scratch;
extern u8 D_800FF748[], D_8010C1D8[];
extern s16 scratchF8 __asm__("0x1F8000F8");
extern Position *scratch2F4 __asm__("0x1F8002F4");
extern u8 scratchA __asm__("0x1F80000A");
extern s16 func_8005A76C(s32, s32, s16);

void func_8006B044(u8 *input)
{
    u8 *record = input;
    s16 sign = -1;
    Scratch *scratch = (Scratch *)0x1F800000;
    u8 *controls = D_8010C1D8;
    u8 *base;
    Position *current;
    s32 blend;
    s32 zSign;
    u8 direction;

    direction = record[0x399];
    base = D_800FF748;
    if (direction == 0) {
        sign = 1;
    }
    current = scratch2F4;
    blend = (scratchF8 * 3 + current->x) / 4;
    scratchF8 = blend;
    if (scratchA != 0) {
        switch (*(u8 *)(0x1F8002FFU + record[0x398])) {
        case 0:
            scratchF8 = ((s16)blend * 3 + current->x) / 4;
            break;
        case 1:
            scratchF8 = ((s16)blend * 2 + current->x + sign * 1024) / 3;
            break;
        case 2:
            scratchF8 = ((s16)blend + current->x + sign * 2048) / 2;
            break;
        }
    }
    direction = record[0x399];
    if ((direction == 0 && scratch->current->x < 0) ||
        (direction == 1 && scratch->current->x > 0)) {
        if (record[0x38D] == controls[12]) {
            s32 signedSign = sign;
            s32 offset = signedSign * 2816;
            Position *currentFirst;
            u32 currentX;
            s16 weight;
            currentFirst = scratch->current;
            weight = 3;
            currentX = (u16)currentFirst->x;
            scratch->x = currentX - offset;
            scratch->z = func_8005A76C((s16)scratch->z, scratch->current->z, weight);
        }
    } else {
        {
        Position *current2 = scratch->current;
        s32 magnitude = current2->x;
        if (magnitude < 0) {
            magnitude = -magnitude;
        }
        if (magnitude >= 1637) {
            zSign = 1;
            if ((s32)((u32)scratch->z << 16) < 0) {
                zSign = -1;
            }
            if (zSign == (current2->z < 0 ? -1 : 1)) {
                s32 z = (s16)scratch->z;
                s32 adjusted;
                adjusted = (z < 0 ? -z : z) / 10 + 4852;
                if (z < 0) {
                    adjusted = -adjusted;
                }
                scratch->z = adjusted;
                scratch->x = ((s16)scratch->x * 3 + scratch->current->x + 768) / 4;
            } else {
                u8 mode;
                s32 expected;
                u32 field;
                /* The team selector retains its entire byte domain. */
                mode = *(u8 *)((u32)controls + (13U + record[0x398]));
                if (mode != 2) {
                    if (mode == 3) {
                        field = record[0x391];
                        if (field == 20) {
                            goto adjust;
                        }
                        expected = 18;
                        goto compare;
                    }
                } else {
                    field = record[0x391];
                    if (field == 19) {
                        goto adjust;
                    }
                    expected = 17;
compare:
                    if (field == expected) {
adjust:
                        scratch->x = ((s16)scratch->x * 3 + scratch->current->x + 768) / 4;
                        scratch->z = sign * 4852;
                    }
                }
            }
            {
            u32 flag = *(u8 *)((u32)base + (0xABDCU + record[0x398]));
            if (flag != 0) {
                scratch->x -= (s32)sign * 1024;
            }
            }
        }
        }
    }
    {
    u16 captured = scratch->x;
    s32 value = (s16)captured;
    s32 magnitude;
    if (value < 0) {
        /* A real negative word view, consumed by the following negation. */
        s32 negative = value;
        __asm__("" : "=r"(negative) : "0"(negative));
        magnitude = -negative;
    } else {
        magnitude = value;
    }
    if (magnitude >= 9187) {
        s16 limited = value < 0 ? -9186 : 9186;
        scratch->x = limited;
    }
    }
}
