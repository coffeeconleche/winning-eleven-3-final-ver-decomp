#include "common.h"

typedef void (*BiosEntry)(void);

void func_800AD4A8(void)
{
    register BiosEntry entry __asm__("$10") = (BiosEntry)0xA0U;
    register u32 service __asm__("$9") = 0x44U;

    /* The BIOS vector reads its selector from t1 and returns to our caller. */
    __asm__("" : : "r"(service), "r"(entry));
    goto *(void *)entry;
}
