#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define REG(reg) __asm__(reg)
#define COPY_BARRIER() __asm__ __volatile__("" : : : "memory")
#else
#define REG(reg)
#define COPY_BARRIER() ((void)0)
#endif

/* The first four words are the BIOS entry and its padding. */
extern const u32 biosCode[] __asm__("func_800C5AA8");
extern const u32 D_800C5B28[];

void func_800C5C54(void)
{
    register volatile u32 *dest REG("$2") = (volatile u32 *)0xDF80U;
    register const volatile u32 *src REG("$10") = biosCode + 4;
    register const u32 *end REG("$9") = D_800C5B28;

    do {
        *dest = *src;
        /* Leave the load-delay slot before the store and advance after it. */
        COPY_BARRIER();
        ++src;
        ++dest;
    } while (src != end);
}
