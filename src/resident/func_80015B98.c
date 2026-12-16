#include "common.h"

extern volatile u32 elapsed __asm__("0x1F8001A0");
extern volatile s32 threshold __asm__("0x1F80019C");
extern volatile u32 armed __asm__("0x1F8001A4");
extern volatile u32 D_8010CDDC;
extern void func_800BB248(void);

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define S(type, offset) (*(volatile type *)(scratch + (offset)))

void func_80015B98(void)
{
    register u8 *scratch __asm__("$4") = (u8 *)0x1F800000;
    register u32 mode __asm__("$2");
    s32 first, second;

    elapsed = elapsed + 1U;
    (void)elapsed; /* Independent scratchpad read retained by the original. */
    if ((s32)elapsed >= threshold && armed != 0) {
        D_8010CDDC = elapsed;
        armed = 0;
        elapsed = armed;
    }
    KEEP(scratch);
    mode = S(u8, 0x2C2);
    KEEP(mode);
    /* These gates affect the countdown writes. The service call is shared. */
    if ((u8)mode == 1 && S(u8, 0x2A0) == 0) {
        first = S(s32, 0x2C4);
        if (first > 0) {
            *(s32 *)(scratch + 0x2C4) = first - 1;
        } else {
            second = (s32)((u32)S(s32, 0x2C8) - 1U);
            *(s32 *)(scratch + 0x2C8) = second;
            if (second <= 0) {
                S(s32, 0x2C8) = 0;
                S(u8, 0x2C2) = 0;
            }
        }
    }
    func_800BB248();
}
