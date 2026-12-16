#include "common.h"

extern u8 D_800FF748[];
extern u8 scratch2A9[] __asm__("0x1F8002A9");
extern u32 func_8005B36C(s32 x, s32 y, s32 rx, s32 ry);

/* A byte selector, two low-halfword coordinates, two byte filters and a
 * word distance limit arrive through six O32 argument words. */
u8 func_80067860(u8 side, s32 rawX, s32 rawY, u8 angle, u8 tolerance, u32 limit)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *record = base + (side == 0 ? 0x3E8 : 0x2EE0);
    register s32 i __asm__("$23");
    u32 second = -1;
    u32 best = -1;
    u32 addr;
    u8 *out;
    register s32 x __asm__("$20");
    register s32 y __asm__("$19");
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
    register s32 inX __asm__("$5");
    register s32 inY __asm__("$6");
#endif

    i = 0;
    /* Narrow both coordinates before publishing the scratchpad defaults. */
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
    inX = rawX;
    inY = rawY;
    __asm__ volatile(
        "sll $2,%2,16\n"
        "sra %0,$2,16\n"
        "sll $2,%3,16\n"
        "sra %1,$2,16"
        : "=r"(x), "=r"(y)
        : "r"(inX), "r"(inY), "r"(i)
        : "$2");
#else
    x = (s16)rawX;
    y = (s16)rawY;
#endif
    addr = (u32)scratch + side * 2;
    out = (u8 *)addr;

    out[0x322] = 0xFF;
    out[0x323] = 0xFF;
    do {
        if (record[0] != 0) {
            u32 m = scratch2A9[0];

            if (record[0x38D] != m) {
                s32 dx = *(s16 *)(record + 2) - x;
                s32 dy = *(s16 *)(record + 6) - y;
                /* Each square and the sum retain the low 32 bits. */
                u32 distance = (u32)((long long)dx * dx) + (u32)((long long)dy * dy);
                if (distance <= limit) {
                    u32 a = func_8005B36C(x, y, *(s16 *)(record + 2), *(s16 *)(record + 6));
                    u8 delta;

                    /* The second helper call rereads both record halfwords. */
                    if ((u8)(a - angle) >= 0x81) {
                        u32 c = func_8005B36C(x, y, *(s16 *)(record + 2), *(s16 *)(record + 6));
                        delta = angle - c;
                    } else {
                        u32 c = func_8005B36C(x, y, *(s16 *)(record + 2), *(s16 *)(record + 6));
                        delta = c - angle;
                    }
                    if (distance <= 0x3FFFF ? delta >= 0x20 : tolerance < delta) {
                        goto skip;
                    }
                    if (distance <= best) {
                        second = best;
                        out[0x323] = out[0x322];
                        best = distance;
                        out[0x322] = record[0x38D];
                    } else if (distance <= second) {
                        second = distance;
                        out[0x323] = record[0x38D];
                    }
                }
            }
        }
    skip:
        i++;
        record += 0x3E8;
    } while (i < 11);
    addr = (u32)scratch + side * 2;
    return ((u8 *)addr)[0x322];
}
