#include "common.h"

/* Observed word-call and byte/halfword access views, not complete layouts.
 * 525A4 is a no-argument predicate in the initialized selector domain 0..4;
 * outside that domain its original default path has register residue. */
extern void func_800477A0(u8 *, u32);
extern void func_8002283C(void);
extern void func_8004A2D0(void);
extern void func_80051810(void);
extern s32 func_800525A4(void);
extern void func_800AB620(s32);
extern void func_800171FC(u32);
extern void func_8001CEE0(s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800FF748[];
extern s16 D_800E6D58;
extern u16 D_80105952;
extern s16 D_8010597A;

void func_8007D7E0(void)
{
    u8 *arena = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *position;
    s16 *value;
    s16 moved;
    u32 timer;

    func_800477A0(arena + ((scratch[0x2AD] % 24U) & 255) * 1000, 5);
    func_8002283C();
    func_8004A2D0();
    func_80051810();
    *(u16 *)(arena + scratch[0x2E0] * 2 + 0xAC28) += 4;
    value = (s16 *)(arena + scratch[0x2E0] * 2 + 0xAC28);
    if (*value >= -79) {
        *value = -80;
    }
    *(u16 *)(arena + (scratch[0x2E0] ^ 1) * 2 + 0xAC28) -= 4;
    value = (s16 *)(arena + (scratch[0x2E0] ^ 1) * 2 + 0xAC28);
    if (*value < 80) {
        *value = 80;
    }
    if (D_8010597A > 0) {
        D_8010597A -= 2;
        D_80105952 -= 2;
    }
    if (*(u16 *)(scratch + 0x294) == 40) {
        /* Matching allocation aid for the actual displayed number. */
        register u32 number __asm__("$5");
        number = scratch[scratch[0x2E0] + 0x2D1];
        if (number >= 10U) {
            func_8001CEE0(29, ((number / 10U) & 255) + 51, 0, -52, -72, 6, 0, 1);
            number = scratch[scratch[0x2E0] + 0x2D1];
            func_8001CEE0(30, ((number % 10U) & 255) + 51, 0, -28, -72, 6, 0, 1);
        } else {
            func_8001CEE0(29, number + 51, 0, -52, -72, 6, 0, 1);
        }
        number = (scratch + (scratch[0x2E0] ^ 1))[0x2D1];
        if (number >= 10U) {
            func_8001CEE0(31, ((number / 10U) & 255) + 51, 0, 24, -72, 6, 0, 1);
            number = (scratch + (scratch[0x2E0] ^ 1))[0x2D1];
            func_8001CEE0(32, ((number % 10U) & 255) + 51, 0, 48, -72, 6, 0, 1);
        } else {
            func_8001CEE0(31, number + 51, 0, 48, -72, 6, 0, 1);
        }
        D_800E6D58 = -0x4000;
    }
    {
        u8 *record = arena;
        record += (scratch[0x2AD] & 255) * 1000;

        position = arena + ((record[0x399] ^ arena[0xABDB]) * 80 + 0x6248);
    }
    timer = *(u16 *)(scratch + 0x294) & 65535;
    if (timer >= 41U) {
        /* Keep the initialized comparison value separate from the later copy.
         * The empty identity is a measured scheduling aid and emits no code. */
        register s32 copy __asm__("$2");
        if (timer >= 181U && (copy = 4096, ({
            __asm__("" : "=r"(copy) : "0"(copy));
            *(s16 *)(position + 0x1E) == copy;
        }))) {
            copy = 4096;
            *(s16 *)(position + 0x1E) = copy;
        } else {
            moved = *(u16 *)(position + 0x1E) + D_800E6D58;
            *(s16 *)(position + 0x1E) = moved;
            if (moved >= 4097) {
                *(s16 *)(position + 0x1E) = 4096;
                D_800E6D58 = -1024;
            }
            if (*(s16 *)(position + 0x1E) < -4096) {
                *(s16 *)(position + 0x1E) = -4096;
                D_800E6D58 = 1024;
            }
            copy = *(s16 *)(position + 0x1E);
        }

        *(s16 *)(position + 0x46) = copy;
    }
    *(u16 *)(scratch + 0x294) += 1;
    if (func_800525A4() != 0) {
        func_800AB620(17);
        goto finish;
    }
    if (*(u16 *)(scratch + 0x294) >= 211U) {
finish:
        func_800171FC(3);
    }
}
