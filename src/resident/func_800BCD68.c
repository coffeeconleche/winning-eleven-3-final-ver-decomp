#include "common.h"

extern s32 D_800D4F4C, D_800D4F50;
extern s32 func_800BB22C(void);

/* Separate the address page from each store so the final instruction
 * can occupy the original branch delay slot. */
#define PUT_AT(base, offset, value) do { \
    register u32 page __asm__("$1"); \
    __asm__ volatile("" : : "r"(value) : "$1"); \
    page = (base); \
    __asm__("" : "=r"(page) : "0"(page), "r"(value)); \
    *(s32 *)(page + (offset)) = (value); \
} while (0)
#define STORE_RATE(value) PUT_AT(0x80110000U, -0x3E44, value)
#define STORE_REQUEST(value) PUT_AT(0x800D0000U, 0x4F4C, value)

void func_800BCD68(s32 request)
{
    s32 mode = func_800BB22C();
    s32 setting;
    s32 selected;

    /* Bit 12 selects the masked request format. The request word precedes the flag. */
    if (request & 0x1000) {
        s32 *flag = &D_800D4F50;
        *flag = 1;
        *(s32 *)((u32)flag - 4U) = request & 0xFFF;
    } else {
        s32 *flag = &D_800D4F50;
        *flag = 0;
        *(s32 *)((u32)flag - 4U) = request;
    }

    /* Only 0 through 5 dispatch through jtbl_800154FC. */
    selected = D_800D4F4C;
    if (selected >= 6) {
        goto useRequest;
    }
    switch (selected) {
    case 4:
        {
            s32 rate = 50;
            s32 one;
            STORE_RATE(rate);
            one = 1;
            __asm__("" : : "r"(one));
            if (mode == one) {
                setting = 5;
                goto update;
            }
            STORE_REQUEST(rate);
            goto done;
        }
    case 1:
        setting = 60;
        STORE_RATE(setting);
        if (mode == 0) {
            setting = 5;
        }
    update:
        STORE_REQUEST(setting);
        goto done;
    case 3:
        {
            s32 rate = 120;
            STORE_RATE(rate);
            goto done;
        }
    case 2:
        {
            s32 rate = 240;
            STORE_RATE(rate);
            goto done;
        }
    case 5:
        {
            s32 one;
            if (mode == 0) {
                goto use60;
            }
            one = 1;
            if (mode == one) {
                goto use50;
            }
            setting = 60;
            goto apply60;
        }
    case 0:
        {
            s32 one;
            if (mode == 0) {
                goto use60;
            }
            one = 1;
            __asm__("" : : "r"(one));
            if (mode != one) {
                setting = 60;
                goto apply60;
            }
        }
    use50:
        {
            s32 rate = 50;
            STORE_RATE(rate);
            goto done;
        }
    default:
    use60:
        setting = 60;
    apply60:
        STORE_RATE(setting);
        goto done;
    }
useRequest:
    STORE_RATE(selected);
done:
    return;
}
