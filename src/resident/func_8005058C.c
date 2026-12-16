#include "common.h"

#ifdef __mips__
#define MATCH_REG(name) __asm__(name)
#else
#define MATCH_REG(name)
#endif

extern u8 D_800FF748[];
extern s32 func_80053728(s32 index);

/* Partial byte-storage views only. Complete extents, selector domains,
 * helper API and historical return convention remain provisional. */
void func_8005058C(void)
{
    u8 *base = D_800FF748;
    s32 count;

#ifdef __mips__
    u32 frameGap[2];
#endif

    if (*(u8 *)0x1F8002DD != *(u8 *)0x1F8002DE) {
        switch (*(u8 *)0x1F8002E2) {
        case 0:
        case 2:
        case 3:
            count = 1;
            break;
        case 1:
            count = 2;
            break;
        default:
            return;
        }
#ifdef __mips__
        /* Keep the measured eight-byte gap without reading or writing it. */
        __asm__ volatile("" : "=m"(frameGap));
#endif
        if (count != 0) {
            register s32 index MATCH_REG("s0") = 0;
            register u32 destinationOffset MATCH_REG("s5") = 0x8AEA;
            u32 sourceOffset = 0x8E9C;
            register u8 *source MATCH_REG("s2");
            register u8 *selector MATCH_REG("s1");

            /* Keep the three independent pass cursors in their retail registers. */
            source = base;
            selector = (u8 *)0x1F800000;
            do {
                s32 allow = func_80053728(index);
                if (allow != 0) {
                    u8 *compare = source + sourceOffset;
                    s32 byte = 0;
                    u8 *scratch = selector;
                    /* Read the selector again for every comparison and copy. */
                    for (;;) {
                        u8 value = (base + (u32)scratch[0x2DD] * 22U + destinationOffset)[byte];
                        u8 known = *compare;
                        ++byte;
                        if (value != known) {
                            base[0x8F14] |= 1;
                            break;
                        }
                        ++compare;
                        if (byte >= 22)
                            break;
                    }
                    byte = 0;
                    {
                        u8 *src;
                        u8 *scratch = selector;
                        src = source + sourceOffset;
                        do {
                            (base + (u32)scratch[0x2DD] * 22U + destinationOffset)[byte] = *src;
                            ++src;
                        } while (++byte < 22);
                    }
                }
                source += 22;
                ++index;
                ++selector;
            } while (index < count);
        }
    }
}
