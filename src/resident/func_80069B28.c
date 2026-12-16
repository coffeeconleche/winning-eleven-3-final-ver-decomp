#include "common.h"

extern void func_800A3450(u8 *record);
extern s16 func_8005A76C(s32 first, s32 second, s16 weight);
extern s32 func_8001E6B8(s32 divisor);

/* Partial native record and scratch access views, not portable objects or
 * recovered gameplay field names. The callback may change scratch state.
 * Halfword stores deliberately retain their low 16 bits. The direction is
 * always +/-1; random remainders for 3 and 9 are within +/-2 and +/-8, so
 * their scaled products fit signed words. Unsigned shifts also define the
 * negative-direction bit patterns without signed-left-shift overflow. */
#define U8(o) (*(u8 *)(scratch + (o)))
#define U16(o) (*(u16 *)(scratch + (o)))
#define S16(o) (*(s16 *)(scratch + (o)))
#define P16(o) (*(s16 **)(scratch + (o)))
#define B(o) (*(u8 *)(record + (o)))
#define H(o) (*(u16 *)(record + (o)))

void func_80069B28(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s16 direction = -1;
    s16 blend;
    s32 x;

    if (B(0x399) == 0) {
        direction = 1;
    }
    func_800A3450(record);
    switch (U8(0x30B)) {
    case 0:
        U16(0xF8) = ((s16)U16(0xF8) + S16(0x310 + B(0x399) * 2)) / 2;
        U16(0xFC) = func_8005A76C((s16)U16(0xFC), P16(0x2F4)[3], 1);
        break;
    case 1: case 2: case 3:
        H(0x3DE) = 0;
        H(0x3DC) = 0;
        break;
    case 4:
        if (P16(0x2F4)[3] * direction < 0) {
            if (B(0x391) == 9 || B(0x391) == 12) {
                U16(0xFC) = (s16)U16(0xFC) / 3;
            }
        } else if (B(0x391) == 10 || B(0x391) == 11) {
            U16(0xFC) = (s16)U16(0xFC) / 3;
        }
        if ((u8)(B(0x3DA) % 3U) == 0) {
            switch ((scratch + B(0x398))[0x2FF]) {
            case 0:
                H(0x3DC) = func_8001E6B8(3) * (s32)((u32)(s32)direction << 8);
                break;
            case 1:
                H(0x3DC) = func_8001E6B8(3) * (s32)((u32)(direction * 5) << 7);
                break;
            case 2:
                H(0x3DC) = func_8001E6B8(3) * (s32)((u32)(s32)direction << 10);
                break;
            }
            H(0x3DE) = func_8001E6B8(9) * 0x100 - 0x400;
        }
        U16(0xF8) += H(0x3DC);
        U16(0xFC) += H(0x3DE);
        x = (s16)U16(0xF8);
        if ((x < 0 ? -x : x) >= 0x28F6) {
            s32 limit = 0x28F5;
            if (x < 0) {
                limit = -0x28F5;
            }
            S16(0xF8) = limit;
        }
        break;
    case 5:
        U16(0xF8) = func_8005A76C((s16)U16(0xF8), P16(0x2F4)[1], 1);
        U16(0xFC) = (s16)U16(0xFC) / 2;
        break;
    }
    blend = 0;
    switch ((u8)U8(0x30B)) {
    case 0: case 1:
        break;
    case 2:
        blend = 1;
        break;
    case 3:
        blend = 2;
        break;
    case 4: case 5:
        blend = 4;
        break;
    }
    switch ((scratch + B(0x398))[0x2FD]) {
    case 0: case 4:
        if ((P16(0x2F4)[3] < 0 ? -1 : 1) != ((s16)U16(0xFC) < 0 ? -1 : 1)) {
            U16(0xFC) = ((s16)U16(0xFC) * 4) / 5;
        }
        switch ((u8)U8(0x30B)) {
        case 0: case 1:
            U16(0xF8) = (S16(0x310 + B(0x399) * 2) + S16(0x30C + B(0x399) * 2)) / 2;
            break;
        case 2: case 3:
            U16(0xF8) += direction * 0x500;
            break;
        case 4: case 5:
            U16(0xF8) += direction * 0x700;
            break;
        }
        break;
    case 11: case 12: case 13: case 14: case 15:
        U16(0xF8) = func_8005A76C((s16)U16(0xF8), S16(0x30C + B(0x399) * 2), blend);
        break;
    }
}
