#include "common.h"

extern s32 abs(s32 value);
extern u8 D_800CB654[];
extern u8 D_800CB656[];
extern u8 D_800E7000;
extern void func_8005A85C(u8 *record, s16 *x, s16 *z);
extern s32 func_80067F78(u32 first, u32 second);
extern s16 func_8005A76C(s32 first, s32 second, s16 weight);

/* PS1 scratchpad RAM; offsets are byte offsets, not a recovered struct. */
#define CURRENT (*(u8 **)(scratch + 0x2F4))
#define S16(p, n) (*(s16 *)((p) + (n)))

void func_800A4D30(u8 *record, s16 *out_x, s16 *out_z) {
    s16 x, z;
    s16 direction;
    /* Keep the initialized scratchpad base in its native saved register. */
    register u8 *scratch __asm__("$18");
    s32 first_sign;
    s32 selected;

    direction = -1;
    scratch = (u8 *)0x1F800000;
    if (record[0x399] == 0) direction = 1;
    func_8005A85C(record, &x, &z);
    if (func_80067F78(scratch[0x2AD], record[0x38D]) == 0) {
        if (record[0x3E3] == 0 || record[0x3E3] != 0xFD) {
            switch (record[0x391]) {
            default:
                first_sign = 1;
                if (S16(CURRENT, 6) < 0) first_sign = -1;
                if (S16(record, 6) < 0) {
                    if (first_sign == -1) goto blend_default;
                } else {
                    if (first_sign == 1) goto blend_default;
                }
                break;
blend_default:
                z = func_8005A76C(z, 0, 4);
                break;
            case 9: case 10: case 11: case 12: case 13:
                if (D_800E7000 >= 5U) x = 0;
                break;
            case 14: case 15: case 16:
                x = direction * 0x1490;
                z += (-z * 40) / 100;
                if (D_800E7000 >= 4U) x = 0;
                break;
            case 19: case 20: {
                s32 case_sign;
                u8 *sign_record;
                s32 sign_value;
                case_sign = 1;
                sign_record = CURRENT;
                sign_value = S16(sign_record, 6);
                x = direction * 0x500;
                if (sign_value < 0) case_sign = -1;
                if (S16(record, 6) < 0) {
                    if (case_sign != -1) goto adjust_case19;
                } else {
                    if (case_sign != 1) goto adjust_case19;
                }
                break;
adjust_case19:
                x += direction * 0x900;
                break;
            }
            case 17: case 18: case 21: case 22: case 23: case 24: case 25:
                x = 0;
                if (record[0x391] == 24) x = -(direction * 0x300);
                break;
            }
        } else {
            selected = S16(D_800CB654, record[0x3E4] * 4);
            if (S16(CURRENT, 2) < 0) selected = -selected;
            x = selected;
            /* Preserve this real base value across the two selected-coordinate reads. */
            __asm__("" : "=r"(scratch) : "0"(scratch));
            selected = S16(D_800CB656, record[0x3E4] * 4);
            if (S16(CURRENT, 6) < 0) selected = -selected;
            z = selected;
            switch (record[0x3E4]) {
            case 0: case 1: case 3:
                break;
            case 2: case 4:
                z = func_8005A76C(z, -S16(CURRENT, 6) / 10, 1);
                break;
            case 5: case 6:
                switch (*(u8 *)((u32)scratch + record[0x398] + 0x2FF)) {
                case 0: break;
                case 1:
                    x = func_8005A76C(x, S16(scratch, 0x30C + record[0x398] * 2), 2);
                    break;
                case 2:
                    x = func_8005A76C(x, S16(scratch, 0x30C + record[0x398] * 2), 7);
                    break;
                }
                break;
            }
        }
    } else {
        switch (record[0x391]) {
        case 1: case 2: case 3: case 4: case 5:
            x = S16(CURRENT, 2) < 0 ? -0x15E2 : 0x15E2;
            break;
        case 6: case 7: case 8:
            x = S16(CURRENT, 2) < 0 ? -0x1BE2 : 0x1BE2;
            z += (-z * 40) / 100;
            break;
        case 9: case 10: case 11: case 12: case 13:
            x = S16(CURRENT, 2) < 0 ? -0x22E2 : 0x22E2;
            z += -z / 2;
            break;
        case 14: case 15: case 16:
            x = S16(CURRENT, 2) < 0 ? -0x25E2 : 0x25E2;
            z += (-z * 70) / 100;
            break;
        case 17: case 18: case 19: case 20:
            x -= direction * 0x180;
            z += (-z * 70) / 100;
            break;
        case 21: case 22: case 23: case 24: case 25:
            x = -(direction * 0x32A0);
            z += (-z * 70) / 100;
            break;
        }
    }
    if (abs(x) >= 0x32C1) x = x > 0 ? 0x32C0 : -0x32C0;
    if (abs(z) >= 0x1F81) z = z > 0 ? 0x2080 : -0x1F80;
    *out_x = x;
    *out_z = z;
}

