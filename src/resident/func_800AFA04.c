#include "common.h"

extern volatile u32 *D_800CEBAC, *D_800CEBB0, *D_800CEBB4, *D_800CEBB8;
extern void func_800B0A80(void);
extern s32 func_800B0AB4(void);

s32 func_800AFA04(u32 address, s32 words)
{
    u32 offset;
    volatile u32 *address_slot;
    volatile u32 *flags;
    volatile u32 *control;

    flags = D_800CEBB8;
    *flags |= 0x08000000U;
    control = D_800CEBB4;
    *control = 0;
    /* Keep the end-address calculation after the zero write to control. */
    __asm__("" : "=r"(words) : "0"(words), "m"(*control));
    offset = 4U * (u32)words - 4U;
    address_slot = D_800CEBAC;
    *address_slot = address + offset;
    *D_800CEBB0 = (u32)words;

#if defined(_PSYQ) && defined(__mips__)
    /* The matched compiler schedules this launch store before transfer
     * to the timer helper by placing it in the call's delay slot. */
    *(u32 *)D_800CEBB4 = 0x11000002U;
#else
    *D_800CEBB4 = 0x11000002U;
#endif
    func_800B0A80();
    if (*D_800CEBB4 & 0x01000000U) {
        u32 busy;
        /* Give the repeated status check its own saved mask. */
        __asm__("" : : : "$3");
        busy = 0x01000000U;
        do {
            if (func_800B0AB4() != 0) return -1;
        } while (*D_800CEBB4 & busy);
    }
    return words;
}
