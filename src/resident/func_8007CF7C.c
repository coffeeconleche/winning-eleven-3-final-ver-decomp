#include "common.h"

/* Call-site views describe only the values consumed by this routine. */
extern void func_8005C49C(void);
extern u32 func_8004F3CC(void);
extern u32 func_800526C8(u32);
extern void func_8005896C(u8 *);
extern void func_8002283C(void);
extern void func_8004A2D0(void);
extern void func_800AB620(s32);
extern s32 func_8001E6B8(s32);
extern u32 func_800815C8(u8 *);
extern void func_800171DC(void);
extern u8 D_800FF748[];
extern u8 D_80105D54, D_80105D2C;
extern s16 D_8010A370[], D_8010A374, D_8010A376;
extern s16 D_8010A378, D_8010A37A, D_8010A37C, D_8010A384;
extern u8 D_800E6D5A, D_800E6D5B, D_800E6D5C;
extern u16 D_800F3566;

void func_8007CF7C(void)
{
    u8 *arena = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record;
    u8 first, second, high;
    u8 minute;

    scratch[0x2F1] = 0;
    scratch[0x2F0] = 0;
    scratch[0x309] = 0;
    scratch[0x2A1] = 0;
    scratch[0x2C2] = 0;
    scratch[0x1EC] = 0;
    scratch[0x1E8] = 1;
    D_80105D54 = 0;
    D_80105D2C = 0;
    func_8005C49C();
    /* Separate lifetimes for the two actual indexed halfword destinations. */
    {
        s16 *position = D_8010A370;
        position += scratch[0x2E0];
        *position = -225;
    }
    {
        s16 *position = D_8010A370;
        position += scratch[0x2E0] ^ 1;
        *position = 216;
    }
    record = arena + (u8)(scratch[0x2AD] % 24U) * 1000;
    /* Initialized, consumed pointer identity; emits no instructions. */
    __asm__("" : "=r"(arena) : "0"(arena));
    D_8010A374 = D_8010A376 = -36;
    D_8010A378 = D_8010A37A = 544;
    D_8010A37C = D_8010A384 = -32;
    /* Only the final byte is stored: each byte contribution is modulo 256. */
    if (scratch[0x2DF] < 2) {
        u32 elapsed = func_8004F3CC();
        minute = scratch[0x2DF] * 45 + elapsed / 3600U;
    } else {
        u32 elapsed = func_8004F3CC();
        u8 phaseOffset = (scratch[0x2DF] - 2) * 15;
        u8 quotient = elapsed / 3600U + 90;
        minute = phaseOffset + quotient;
    }
    {
        u8 *event = arena + ((scratch + record[0x398])[0x2D1] * 3 + record[0x398] * 96);
        event[0x88FE] = 255;
    }
    if (arena[0xABDB] == 0) {
        if ((scratch + record[0x398])[0x2D1] < 32) {
            {
                u8 *event = arena + ((scratch + record[0x398])[0x2D1] * 3 + record[0x398] * 96);
                event[0x88FD] = record[0x392];
            }
            {
                u8 *event = arena + ((scratch + record[0x398])[0x2D1] * 3 + record[0x398] * 96);
                event[0x88FF] = minute;
            }
            if (scratch[0x2AB] != 255 && record[0x38D] != scratch[0x2AB]) {
                {
                    u8 sideResult = func_800526C8(record[0x38D]);
                    u8 otherSide = func_800526C8(scratch[0x2AB]);
                    if (sideResult == otherSide) {
                        u8 *other = arena + (u8)(scratch[0x2AB] % 24U) * 1000;
                        u32 side = record[0x398];
                        u32 count = (scratch + side)[0x2D1];
                        u8 *event = arena + (count * 3 + side * 96);
                        event[0x88FE] = other[0x392];
                    }
                }
            }
        }
    } else if ((scratch + (record[0x398] ^ 1))[0x2D1] < 32) {
        u8 *event = arena + ((scratch + (record[0x398] ^ 1))[0x2D1] * 3 + (record[0x398] ^ 1) * 96);
        event[0x88FF] = minute;
    }
    func_8005896C(record);
    if ((scratch + (record[0x398] ^ arena[0xABDB]))[0x2D1] < 99) {
        (scratch + (record[0x398] ^ arena[0xABDB]))[0x2D1] += 1;
    }
    {
        u8 *row = (u8 *)((record[0x398] ^ arena[0xABDB]) * 4 + (u32)scratch + 0x2D3);
        u8 phase = scratch[0x2DF];
        if (row[phase] < 99) {
            row[phase] += 1;
        }
    }
    {
        /* A source view of the real signed difference, not an original type. */
        struct { s32 value; } captured = {
            (scratch + record[0x398])[0x2D1] - (scratch + (record[0x398] ^ 1))[0x2D1]
        };
        *(u16 *)(scratch + 0x294) = 0;
        D_800E6D5A = captured.value < -1;
    }
    func_8002283C();
    func_8004A2D0();
    func_800AB620(0x521);
    func_800AB620(0x522);
    high = func_8001E6B8(3) != 0;
    if (high != 0) {
        first = func_8001E6B8(3);
        if (first == 0) {
            second = func_8001E6B8(3) + 3;
        } else {
            second = func_8001E6B8(6);
        }
        if (second == 3) {
            first = 0;
        }
    } else {
        first = func_8001E6B8(3) + 1;
        second = func_8001E6B8(4);
        if ((u8)(second - 2) < 2) {
            first = 3;
        }
    }
    if (D_800E6D5A != 0) {
        second = 0;
        first = 0;
        high = 0;
    }
    if (arena[0xABDB] != 0) {
        second = 0;
        first = 0;
        high = 0;
    }
    D_800E6D5B = *(u16 *)(record + 0x394) == 0x30A;
    if (D_800E6D5B != 0) {
        D_800F3566 = 0;
    } else {
        D_800F3566 = high * 128 + first * 16 + second;
    }
    record = arena + (u8)(scratch[0x2AD] % 24U) * 1000;
    if (high == 0 && (u8)(second - 2) < 2) {
        D_800E6D5C = func_800815C8(record);
    } else {
        D_800E6D5C = 0;
    }
    func_800171DC();
}
