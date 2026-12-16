#include "common.h"
typedef signed long long s64;
/* Actual call-coordinate value carrier; not a recovered historical API. */
typedef struct { s16 value; } CallCoordinate;
extern u8 D_8010C1D8[];
extern u8 D_800FF748[];
extern u8 D_800C851C[];
extern s32 func_8005CE30(u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
#define S(p, o) (*(s16 *)((p) + (o)))
#define W(p, o) (*(u32 *)((p) + (o)))
#define COUNT(i) (*(metadata + (u8)(i) + 0x16))

static __inline__ u32 circular_byte(s32 value)
{
    register u32 byte __asm__("$2") = (u8)value;
    __asm__("" : "=r"(byte) : "0"(byte));
    return byte;
}

void func_80064B44(u8 *actor)
{
    u8 *metadata;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *row;
    u8 i, tier;
    u8 direction;
    u8 restrict_rows;
    s32 clock;
    {
        register u8 *metadata_value __asm__("$18") = D_8010C1D8;
        register u8 *pool_value __asm__("$17") = D_800FF748;
        __asm__("" : "=r"(metadata_value), "=r"(pool_value) : "0"(metadata_value), "1"(pool_value));
        metadata = metadata_value;
        row = pool_value;
    }
    switch (scratch[0x328]) {
    case 0:
        if (*(s32 *)(scratch + 0x290) % 10 != 0) return;
        break;
    case 1:
        clock = *(s32 *)(scratch + 0x290);
        if (clock % 5 != 0) return;
        if (clock % 240 < 120 && clock % 10 != 0) return;
        break;
    case 2:
        break;
    }
    restrict_rows = *(s32 *)(scratch + 0x290) % 360 < 180;
    for (i = 0; i < 8; i++) COUNT(i) = 0;
    {
        register u8 *selected __asm__("$3") = row + ((u8)func_8005CE30(actor[0x38D]) % 24) * 1000;
        __asm__("" : "=r"(selected) : "0"(selected));
        row = selected;
    }
    for (i = 0; i < 11; i++, row += 1000) {
        register s32 row_x __asm__("$4");
        s32 row_z;
        s32 base_z;
        s32 dx;
        s32 dz;
        u32 square_x;
        s32 heading;
        s16 target_x;
        u32 target_z;
        u32 distance;
        if (restrict_rows) {
            u32 opposite = (actor[0x399] ^ 1) * 2;
            register u32 key __asm__("$4") = row[0x38D];
            u8 *fields = scratch;
            fields += opposite;
            if (key != fields[0x31E] && key != fields[0x31F]) goto next_row;
        }
        dx = S(actor, 2);
        row_x = S(row, 2);
        dx -= row_x;
        square_x = (u32)((s64)dx * dx);
        row_z = S(row, 6);
        dz = S(actor, 6) - row_z;
        distance = square_x + (u32)((s64)dz * dz);
        base_z = row_z;
        __asm__("" : "=r"(base_z) : "0"(base_z));
        if (!actor[0] || distance > 0xFFFFFFU) goto next_row;
        if (row[0x396] == 13) {
            target_x = row_x;
            target_z = base_z;
            distance /= 2U;
        } else {
            u32 velocity_x;
            u32 velocity_z;
            if (row[0x396] == 16) goto next_row;
            velocity_x = W(row, 8);
            velocity_z = W(row, 16);
            target_x = (s16)((u32)row_x + velocity_x * 2U);
            target_z = (u32)base_z + velocity_z * 2U;
        }
        {
            CallCoordinate call_x = { target_x };
            CallCoordinate call_z = { (s16)target_z };
            heading = func_8005B36C(S(actor, 2), S(actor, 6), call_x.value, call_z.value);
        }
        for (tier = 0; tier < 4; tier++) {
            u32 radius;
            u8 band;
            u32 flag;
            {
                register u32 selection __asm__("$5");
                switch (tier) {
                default: radius = 0x40000; selection = 3; break;
                case 0: radius = 0x40000; selection = 3; break;
                case 1: radius = 0x100000; selection = 2; break;
                case 2: radius = 0x240000; selection = 1; break;
                case 3: radius = 0x1000000; selection = 0; break;
                }
                band = (u8)selection;
            }
            flag = metadata[0];
            if (flag) radius = radius * 2U / 3U;
            if (distance >= radius) continue;
            if (tier == 0 && flag) goto next_row;
            direction = 0;
            {
                s32 active_band = (u8)band;
                for (; direction < 8; direction++) {
                    register u32 direction_index __asm__("$2") = (u8)direction;
                    register s32 center __asm__("$4");
                    register s32 forward __asm__("$3");
                    register s32 delta __asm__("$5");
                    __asm__("" : "=r"(direction_index) : "0"(direction_index));
                    center = direction_index * 32;
                    forward = center - heading;
                    if ((u8)forward < 129) delta = forward;
                    else delta = heading - center;
                    switch (active_band) {
                    case 0:
                        if (circular_byte(delta) < 32 && COUNT(direction) == 0) COUNT(direction)++;
                        break;
                    case 1:
                        if (circular_byte(delta) < 40) {
                            if (COUNT(direction) == 0) COUNT(direction)++;
                            if (COUNT(direction) < 3) COUNT(direction)++;
                        }
                        break;
                    case 2:
                        if ((u8)delta < 48 && COUNT(direction) == 0) COUNT(direction)++;
                        if (circular_byte(delta) < 56 && COUNT(direction) < 4) COUNT(direction)++;
                        break;
                    case 3:
                        if ((u8)delta < 72 && COUNT(direction) == 0) COUNT(direction)++;
                        if ((u8)delta < 64 && COUNT(direction) < 4) COUNT(direction)++;
                        switch (row[0x396]) {
                        case 3: case 12: case 13: case 15: case 22: case 23:
                            if (circular_byte(delta) < 96) COUNT(direction)++;
                            break;
                        }
                        break;
                    }
                }
            }
        }
    next_row:;
    }
    for (direction = 0; direction < 8; direction++) {
        register u32 table_heading __asm__("$5");
        register u32 actor_heading __asm__("$4");
        s32 forward;
        register s32 delta __asm__("$5");
        table_heading = D_800C851C[direction];
        __asm__("" : "=r"(direction) : "0"(direction));
        actor_heading = actor[0x3AA];
        forward = (s32)table_heading - (s32)actor_heading;
        delta = (s32)actor_heading - (s32)table_heading;
        if ((u8)forward < 129) delta = forward;
        if (circular_byte(delta) >= 96) COUNT(direction)++;
    }
    if (S(actor, 2) > 0x2A20) {
        if (COUNT(0) == 0) COUNT(0)++;
        if (COUNT(1) == 0) COUNT(0)++;
        if (COUNT(7) == 0) COUNT(0)++;
    }
    if (S(actor, 2) > 0x2E20) {
        COUNT(0) = 16; COUNT(1) = 16; COUNT(7) = 16;
    }
    if (S(actor, 2) < -0x2B20) {
        for (i = 3; i < 6; i++) if (COUNT(i) == 0) COUNT(i)++;
    }
    if (S(actor, 2) < -0x2E20) {
        COUNT(3) = 16; COUNT(4) = 16; COUNT(5) = 16;
    }
    if (S(actor, 6) > 0x1C00) {
        COUNT(1) = 16; COUNT(2) = 16; COUNT(3) = 16;
    }
    if (S(actor, 6) > 0x1B00) {
        for (i = 1; i < 4; i++) if (COUNT(i) == 0) COUNT(i)++;
    }
    if (S(actor, 6) < -0x1C00) {
        COUNT(6) = 16; COUNT(5) = 16; COUNT(7) = 16;
    }
    if (S(actor, 6) < -0x1B00) {
        for (i = 5; i < 8; i++) if (COUNT(i) == 0) COUNT(i)++;
    }
}
