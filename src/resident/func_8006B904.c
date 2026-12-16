#include "common.h"

/* Partial native record/scratch views; complete field meanings are provisional.
 * The only mapped caller passes one record and ignores the return registers.
 * The three-input blend helpers narrow signed halves; the four-input helper
 * receives the real two scratch pointers and distance word. Side is always
 * -1 or 1. All products, averages and absolute magnitudes fit signed words,
 * including abs(-32768); stores deliberately retain low halfwords.
 * Natural frame: 40 bytes, ra plus s0..s3, 16 outgoing bytes, no locals.
 * One initialized value binding and four empty tied value identities retain
 * the measured copies; they emit no instructions or clobbers. */

extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);
extern s32 func_8006B7F4(u8 *);
extern void func_800A1484(u8 *, s16 *, s16 *, u32);
extern u8 D_800E6CB8;
extern u8 D_800E6CB9;
extern s16 D_1F8000FC;

#define U(off) (*(u16 *)(scratch + (off)))
#define H(off) ((s16)U(off))
#define S(off) (*(s16 *)(scratch + (off)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))

void func_8006B904(u8 *record)
{
    s16 side;
    s16 blend;
    s32 original;
    s32 absolute;
    register s32 other __asm__("$5");
    s32 mode;
    u8 *count = &D_800E6CB9;
    u8 *scratch = (u8 *)0x1F800000;

    if (*count != 0) {
        (*count)--;
        D_1F8000FC = func_8005A76C(D_1F8000FC, 0, 6);
    }
    side = -1;
    if (record[0x399] == 0) {
        side = 1;
    }
    if (*(s16 *)(record + 2) * side > 0) {
        u8 identity = record[0x38D];
        *count = 20;
        D_800E6CB8 = identity;
    }
    U(0xF8) = func_8006B7F4(record);
    switch (scratch[0x30B]) {
    case 0:
        break;
    case 1:
        U(0xFC) = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 1);
        if (record[0x391] != 23) {
            func_800A1484(record, (s16 *)(scratch + 0xF8), (s16 *)(scratch + 0xFC), 0x400);
        }
        break;
    case 2:
        blend = func_8005A76C(H(0xFC), *(s16 *)(CURRENT + 6), 1);
        U(0xFC) = blend;
        if ((u32)(record[0x391] - 17) < 2U) {
            other = *(s16 *)(CURRENT + 6);
            absolute = other;
            if (other < 0) {
                absolute = -absolute;
            }
            if (absolute >= 4853) {
                U(0xFC) = func_8005A76C(blend, other, 2);
            }
        }
        original = H(0xF8);
        absolute = original;
        if (absolute < 0) {
            __asm__("" : "=r"(absolute) : "0"(absolute)); /* aid_abs_1 */
            absolute = -absolute;
        }
        if (absolute >= 9187) {
            S(0xF8) = original < 0 ? -9186 : 9186;
        }
        func_800A1484(record, (s16 *)(scratch + 0xF8), (s16 *)(scratch + 0xFC), 0x600);
        break;
    case 3:
        blend = func_8005A7E4(H(0xFC), *(s16 *)(CURRENT + 6), 15);
        U(0xFC) = blend;
        if ((u32)(record[0x391] - 17) < 2U) {
            other = *(s16 *)(CURRENT + 6);
            absolute = other;
            if (other < 0) {
                absolute = -absolute;
            }
            if (absolute >= 4853) {
                U(0xFC) = func_8005A76C(blend, other, 2);
            }
        }
        original = H(0xF8);
        absolute = original;
        if (absolute < 0) {
            __asm__("" : "=r"(absolute) : "0"(absolute)); /* aid_abs_2 */
            absolute = -absolute;
        }
        if (absolute >= 9187) {
            S(0xF8) = original < 0 ? -9186 : 9186;
        }
        func_800A1484(record, (s16 *)(scratch + 0xF8), (s16 *)(scratch + 0xFC), 0x900);
        break;
    case 4:
        U(0xFC) = func_8005A76C(H(0xFC), 0, 2);
        U(0xF8) = (H(0xF8) + (*(s16 *)(CURRENT + 2) - side * 768)) / 2;
        func_800A1484(record, (s16 *)(scratch + 0xF8), (s16 *)(scratch + 0xFC), 0xC00);
        original = H(0xF8);
        absolute = original;
        if (absolute < 0) {
            __asm__("" : "=r"(absolute) : "0"(absolute)); /* aid_abs_3 */
            absolute = -absolute;
        }
        if (absolute >= 11785) {
            S(0xF8) = original < 0 ? -11784 : 11784;
        }
        break;
    case 5:
        U(0xF8) = *(u16 *)(CURRENT + 2) - side * 1280;
        U(0xFC) = func_8005A76C(H(0xFC), 0, 2);
        func_800A1484(record, (s16 *)(scratch + 0xF8), (s16 *)(scratch + 0xFC), 0x800);
        original = H(0xF8);
        absolute = original;
        if (absolute < 0) {
            __asm__("" : "=r"(absolute) : "0"(absolute)); /* aid_abs_4 */
            absolute = -absolute;
        }
        if (absolute >= 11273) {
            S(0xF8) = original < 0 ? -11272 : 11272;
        }
        break;
    }
    mode = (scratch + record[0x398])[0x2FD];
    if (mode >= 20) goto final_switch;
    if (mode < 18) goto final_switch;
    U(0xFC) = H(0xFC) * 4 / 5;
final_switch:
    switch (record[0x391]) {
    case 25:
        if (H(0xF8) * side >= 769) {
            U(0xF8) = side * 768;
        }
        break;
    case 17:
    case 18:
    case 21:
    case 22:
    case 23:
    case 24:
        if (H(0xF8) * side > 0) {
            U(0xF8) = 0;
        }
        break;
    }
}
