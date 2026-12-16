#include "types.h"

extern u32 func_8009FEDC(u8 *);
extern void func_8005A85C(u8 *, s16 *, s16 *);
extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);
extern void func_80068FC0(u8 *, u32, u32);

#define SC_F8 (*(u16 *)(spad + 0xF8))
#define SC_FC (*(u16 *)(spad + 0xFC))
#define SC_ACTOR (*(u8 **)(spad + 0x2F4))
#define SC_FLAGS ((u8 *)0x1F8002CF)
#define SC_HALVES ((s16 *)(spad + 0x30C))

void func_8009EBC0(u8 *actor)
{
    register u8 *record = actor;
    s32 sign;
    register u8 *spad = (u8 *)0x1F800000;
    register u16 *first;
    s32 peer_sign;
    s32 val;
    u32 side;
    register s32 anchor __asm__("$2");
    register u32 raw_first __asm__("$3");

    if (func_8009FEDC(record)) return;
    first = (u16 *)0x1F8000F8;
    func_8005A85C(record, (s16 *)0x1F8000F8, (s16 *)0x1F8000FC);
    sign = record[0x399] == 0 ? 1 : -1;
    if (SC_FLAGS[record[0x398]] == 0) {
        *first += sign * 2816;
        switch (record[0x391]) {
        case 6: case 7: case 9: case 10: case 11: case 12:
            peer_sign = *(s16 *)(SC_ACTOR + 6) < 0 ? -1 : 1;
            if (peer_sign == ((s16)SC_FC < 0 ? -1 : 1)) {
                SC_FC = func_8005A76C((s16)SC_FC, 0, 3);
            }
            /* These two reads precede the shared signed average. */
            side = *(volatile u8 *)(record + 0x399);
            raw_first = (u32)*(volatile u16 *)(spad + 0xF8) << 16;
            anchor = SC_HALVES[side];
            goto average_common;
        case 17: case 18: case 19: case 20: case 21:
        case 22: case 23: case 24: case 25:
            break;
        default:
            SC_F8 += sign * 2048;
            break;
        }
    } else {
        *first -= sign * 2304;
        switch (record[0x391]) {
        case 17: case 18: case 19: case 20: case 21:
        case 22: case 23: case 24: case 25:
            SC_F8 -= sign * 1280;
            break;
        case 14: case 15:
            SC_FC = func_8005A76C((s16)SC_FC, 0, 4);
        case 16:
            {
                register u32 index = *(u8 *)(record + 0x399);
                register s32 initial = *(u16 *)(spad + 0xF8);
                register u32 word __asm__("$3");
                register s32 factor;
                register s32 averaged;
                register u8 *address __asm__("$2");
                index *= 4;
                /* Keep the byte index as a word-scaled scratchpad offset. */
                __asm__("" : "=r"(index) : "0"(index));
                address = (u8 *)(index + (u32)spad);

                initial = (s16)initial;

                word = *(u32 *)(address + 0x314);

                factor = sign * 1280;
                averaged = (s32)(word + (u32)initial - (u32)factor);

                SC_F8 = averaged / 2;
            }
            break;
        case 9: case 10: case 11: case 12: case 13:
            side = *(u8 *)(record + 0x399);
            raw_first = *(u16 *)(spad + 0xF8);
            side *= 4;

            side = (u32)(side + (u32)spad);

            raw_first <<= 16;
            anchor = *(s32 *)(side + 0x314);
average_common:
            val = (s32)((u32)anchor + (u32)((s32)raw_first >> 16));
            SC_F8 = val / 2;
            break;
        default:
            *first -= sign * 1536;
            break;
        }
    }

    peer_sign = *(s16 *)(SC_ACTOR + 6) < 0 ? -1 : 1;
    if (peer_sign != (*(s16 *)(record + 6) < 0 ? -1 : 1) &&
        (*(s16 *)(record + 2) < 0 ? -1 : 1) !=
        (*(s16 *)(SC_ACTOR + 2) < 0 ? -1 : 1)) {
        register s32 magnitude = *(s16 *)(record + 2);
        if (magnitude < 0) magnitude = -magnitude;

        if (magnitude < 2048) {
            SC_FC = func_8005A7E4((s16)SC_FC, 0, 40);
            SC_F8 = func_8005A7E4((s16)SC_F8, (s16)SC_F8 > 0 ? -2048 : 2048, 30);
        }
    }
    func_80068FC0(record, (s16)SC_F8, (s16)SC_FC);
    if (*(u8 *)(spad + 0x2FC) == 0) {
        record[0x3E2] = 0;
        record[0x3E3] = 0;
    }
}
