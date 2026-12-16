#include "common.h"

extern void func_800C59A8(void);
extern s32 func_800C5998(s32, s32, u8 *);
extern s32 func_800C6058(s32, s32, u8 *);
extern u32 func_800C6068(s32);
extern void func_800AD658(void *, u32);
extern s32 func_800AD698(const char *, ...);
extern const char D_8001569C[];

s32 func_800C5D08(s32 channel_arg, s32 sector_arg, u8 *data_arg)
{
    u8 check[128];
    s32 channel = channel_arg;
    s32 sector = sector_arg;
    u8 *data = data_arg;
    s32 attempt = 0;
    u8 *cursor = data;
    u32 checksum = 0;
    s32 i = 126;
    u32 ready;
    u32 actual;
    u8 *check_buffer;
    s32 success;
    register u32 value __asm__("$2");

    /* XOR the first 127 bytes into the sector checksum byte. */
    do {
        value = *cursor++;
        --i;
        value = checksum ^ value;
        checksum = value;
    } while (i >= 0);
    *cursor = value;
    success = 1;
    /* Both the clear and the read helper use this 128-byte local. */
    check_buffer = check;

    do {
        u8 *verify_cursor;
        s32 left;

        if (attempt >= 8)
            return 0;
        func_800C59A8();
        if (func_800C5998(channel, sector, data) != success)
            return 0;

        while (!(func_800C6068(channel >> 4) & 1)) {
        }
        func_800AD658(check_buffer, 128);
        func_800C59A8();
        if (func_800C6058(channel, sector, check_buffer) != success) {
            func_800AD698(D_8001569C);
        } else {
            while (!(func_800C6068(channel >> 4) & 1)) {
            }
        }

        verify_cursor = check;
        checksum = 0;
        left = 126;
        do {
            checksum ^= *verify_cursor++;
            --left;
        } while (left >= 0);
        ready = data[127];
        actual = (u8)checksum;
        ++attempt;
    } while (ready != actual);

    return 1;
}
