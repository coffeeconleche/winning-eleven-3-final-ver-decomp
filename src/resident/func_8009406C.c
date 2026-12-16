#include "types.h"

/* These are partial views of the target's record and scratchpad. The helper
 * API is provisional; the native call uses two signed halfwords, one byte,
 * and zero, and neither caller consumes this function's return value. */
extern u8 D_8010C32F[];
extern u8 D_8010C330[];
extern u32 func_800484F8(s32, s32, u32, u32);

void func_8009406C(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 state;
    s32 mode;
    u32 raw_mode;
    u8 selector;
    register u32 mask0 __asm__("$2");
    u32 mask1;
    u32 mask2;
    u32 selector2;
    u16 *pair1;
    u32 selector1;
    u32 held1;
    u32 held230;
    u32 overlap2;
    u16 word0;
    u16 word80;
    u16 *pair;
    u32 pair_word;
    register u32 threshold __asm__("$3");
    register s32 cutoff __asm__("$2");
    s32 index;
    s32 scale;

    if ((*(u8 *)0x1F8002A9 != 0) ||
        (*(s16 *)0x1F80031C >= 23 - ((record[0x3B9] / 10) & 255))) {
        state = record[0x396];
        selector = record[0x398];
        switch (state) {
        case 0: case 1: case 2: case 3: case 4: case 5:
        case 8: case 10: case 11: case 14: case 0x81: case 0x95: case 0x97:
            raw_mode = scratch[0x2E2];
            __asm__("" : "=r"(raw_mode) : "0"(raw_mode));
            mode = raw_mode & 255;
            switch (mode) {
            case 0:
                selector = 0;
                break;
            case 2:
                selector = 1;
                break;
            case 1:
                break;
            }
            pair = (u16 *)(scratch + selector * 8);
            pair_word = pair[0x230 / 2];
            *(u16 *)(record + 0x3D4) = pair_word;
            *(u16 *)(record + 0x3D6) = pair[0x234 / 2];
            raw_mode = scratch[0x2E7];
            __asm__("" : "=r"(raw_mode) : "0"(raw_mode));
            mode = raw_mode & 255;
            switch (mode) {
            case 0:
                word0 = *(u16 *)(record + 0x3D4);
                scratch[0x28C] = ((word0 & 0x7000) >> 11) | (word0 >> 15);
                break;
            case 0x80:
                word80 = *(u16 *)(record + 0x3D4);
                scratch[0x28C] = (word80 >> 13) | ((word80 & 0x1000) >> 9);
                break;
            default:
                scratch[0x28C] = *(u16 *)(record + 0x3D4) >> 12;
                break;
            }
            break;
        default:
            if (scratch[0x2A9] != 0) {
                if ((scratch + record[0x398])[0x2CF] == 0) {
                    goto selected;
                }
            } else {
                threshold = *(u16 *)(scratch + 0x31C);
                __asm__("" : "=r"(threshold) : "0"(threshold));
                cutoff = 23;
                __asm__("" : "=r"(cutoff) : "0"(cutoff), "r"(threshold));
                if ((s16)threshold < cutoff - ((record[0x3B9] / 10) & 255)) {
                    goto selected;
                }
            }
            raw_mode = scratch[0x2E2];
            __asm__("" : "=r"(raw_mode) : "0"(raw_mode));
            mode = raw_mode & 255;
            switch (mode) {
            case 3:
            case 0:
                mask0 = *(u16 *)(scratch + 0x32 + record[0x398] * 2);
                if (mask0 & *(u16 *)(scratch + 0x230)) {
                    *(u16 *)(record + 0x3D4) = mask0;
                }
                break;
            case 1:
                /* The identities below retain initialized values and the
                 * observed load order; they emit no instructions. */
                __asm__("" : "=r"(scratch) : "0"(scratch));
                pair1 = (u16 *)((u32)scratch + (u32)selector * 8);
                selector1 = *(u8 *)(record + 0x398);
                held1 = *(u16 *)((u8 *)pair1 + 0x230);
                mask1 = *(u16 *)(scratch + 0x32 + selector1 * 2);
                if (mask1 & held1) {
                    *(u16 *)(record + 0x3D4) = mask1;
                }
                break;
            case 2:
                /* The first scratch halfword is loaded between the selector
                 * byte and its indexed halfword, including when they alias. */
                selector2 = *(u8 *)(record + 0x398);
                held230 = *(u16 *)(scratch + 0x230);
                mask2 = *(u16 *)(scratch + 0x32 + selector2 * 2);
                overlap2 = mask2 & held230;
                if (overlap2 ||
                    (mask2 & *(u16 *)(scratch + 0x238))) {
                    *(u16 *)(record + 0x3D4) = mask2;
                }
                break;
            }
            break;
        }
selected:
        if (*(u16 *)(record + 0x3D4) ==
            *(u16 *)(scratch + 0x32 + record[0x398] * 2)) {
            record[0x3B2] = 0;
            index = record[0x392] * 12 + record[0x398] * 264;
            scale = ((*(u32 *)(D_8010C330 + index) >> 11) & 127) + 100;
            *(u16 *)(scratch + 0xF2) = -(scale * 736) / 180 - (D_8010C32F[index] & 15) + 70;
            func_800484F8(*(s16 *)(record + 2), *(s16 *)(record + 6), record[0x3B4], 0);
        }
    }
}
