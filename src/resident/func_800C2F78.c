#include "common.h"

extern volatile u32 D_800D55B4;
extern const u32 *volatile D_800D55F4;

s32 func_800C2F78(u32 input)
{
    register u32 shift __asm__("$2") = D_800D55B4;
    register const u32 *head __asm__("$3") = D_800D55F4;
    register u32 position __asm__("$4") = input;
    const u32 *entry;
    u32 skip;
    u32 stop;
    u32 startMask;

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
    /* The R3000 masks the count and shifts on both branch paths. The label
     * operand keeps the scan block in this compiler's output. The shift
     * changes only the input register. */
    __asm__ volatile(
        ".set\tnoreorder\n"
        "bne %1,$0,%3\n"
        "sllv %0,%0,%2\n"
        ".set\treorder"
        : "=r"(position) : "r"(head), "r"(shift), "i"(&&scan), "0"(position));
    goto empty;
#else
    position <<= shift & 31U;
    if (head == 0)
        goto empty;
#endif
scan:
    /* Keep the three header constants together on the nonempty path. */
    skip = 0x80000000U;
    stop = 0x40000000U;
    startMask = 0x0FFFFFFFU;
    entry = head;

    for (;;) {
        register u32 start __asm__("$3") = entry[0];
        if (!(start & skip)) {
            if (start & stop)
                goto empty;
            start &= startMask;
            /* The length is read only after passing the inclusive start test. */
            if (position <= start)
                return 1;
            if (position < start + entry[1])
                return 1;
        }
        entry += 2;
    }
empty:
    return 0;
}
