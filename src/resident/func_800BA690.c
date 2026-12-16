#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

extern volatile s32 D_800D4EB4;
extern char D_8001544C[];
extern void func_800B8D80(char *message);
extern void func_800ACF08(s32 mode);
extern void func_800BA728(s32 event, s32 option);

void func_800BA690(s32 target, s32 wait)
{
    /* The 32-bit countdown wraps when it expires. */
    volatile u32 remaining = (u32)wait << 15;

    while (D_800D4EB4 < target) {
        remaining = remaining - 1U;
        if (remaining == (u32)-1) {
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
            /* The fixed address of D_8001544C lets the low add fill the call delay slot. */
            register u32 page __asm__("$4") = 0x80010000U;
            KEEP(page);
            func_800B8D80((char *)(page + 0x544CU));
#else
            func_800B8D80(D_8001544C);
#endif
            func_800ACF08(0);
            func_800BA728(3, 0);
            break;
        }
    }
}
