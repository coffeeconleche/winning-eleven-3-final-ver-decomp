#include "common.h"

extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);
extern u32 func_8009FE1C(u8 *);
extern void func_800A1484(u8 *, u8 *, u8 *, u32);
extern u8 D_8010C1D8[];

#define U(off) (*(u16 *)(scratch + (off)))
#define H(off) ((s16)U(off))
#define S(off) (*(s16 *)(scratch + (off)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define TARGET(side) (*(s32 *)(scratch + 0x314 + (side) * 4))

/* Partial native record/scratch views. The sole mapped caller supplies one
 * record and ignores return registers; complete layouts and meanings remain
 * provisional. Full byte selectors are retained, without a two-side bound.
 * The nested average wraps its word sum before signed division. Halfword
 * limits compare after signed promotion and stores retain their low 16 bits.
 * Natural 32-byte frame; ordinary C needs no matching aids. */
void func_8006AC4C(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *state = D_8010C1D8;
    u32 side = record[0x399];
    u16 current;
    u16 limit;

    if (scratch[9] != 0) {
        switch (scratch[0x2FF + record[0x398]]) {
        case 0:
            S(0xF8) = func_8005A7E4(S(0xF8), TARGET(side), 25);
            break;
        case 1:
            S(0xF8) = func_8005A7E4(S(0xF8), TARGET(side), 18);
            break;
        case 2:
            S(0xF8) = func_8005A7E4(S(0xF8), TARGET(side), 10);
            break;
        }
    }
    switch (scratch[0x30B]) {
    case 0:
        U(0xFC) = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 5);
        U(0xF8) = (s32)((u32)H(0xF8) +
            (u32)((s32)((u32)TARGET(record[0x399]) +
                (u32)S(0x30C + (record[0x399] ^ 1) * 2)) / 2)) / 2;
        break;
    case 1:
        U(0xFC) = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 4);
        if (func_8009FE1C(record) != 0) {
            func_800A1484(record, scratch + 0xF8, scratch + 0xFC, 0x1000);
        }
        break;
    case 2:
        U(0xFC) = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 3);
        if (func_8009FE1C(record) != 0) {
            func_800A1484(record, scratch + 0xF8, scratch + 0xFC, 0x1000);
            U(0xF8) = func_8005A76C(H(0xF8), TARGET(record[0x399]), 1);
        }
        break;
    case 3:
        U(0xFC) = func_8005A76C(H(0xFC), 0, 2);
        func_800A1484(record, scratch + 0xF8, scratch + 0xFC, 0xC00);
        break;
    case 4:
    case 5:
        U(0xFC) = func_8005A76C(H(0xFC), 0, 2);
        func_800A1484(record, scratch + 0xF8, scratch + 0xFC, 0xA00);
        break;
    }
    if (record[0x399] == 0) {
        current = U(0xF8);
        limit = U(0x30E);
        if ((s16)current > (s16)limit + 0x100) U(0xF8) = limit + 0x100;
    } else {
        current = U(0xF8);
        limit = U(0x30C);
        if ((s16)current < (s16)limit - 0x100) U(0xF8) = limit - 0x100;
    }
    if ((record[0x398] + state)[0xD] == 4) {
        u32 selected = record[0x399];
        if ((selected == 0 && *(s16 *)(CURRENT + 2) > 0) ||
            (selected == 1 && *(s16 *)(CURRENT + 2) < 0)) {
            U(0xF8) = func_8005A76C(H(0xF8), TARGET(record[0x399]), 8);
        }
    }
    if (*(u16 *)(state + 0x3A) != 0) {
        U(0xF8) = func_8005A76C(H(0xF8), TARGET(record[0x399]), 9);
        U(0xFC) = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 3);
    }
}
