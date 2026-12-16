#include "common.h"

typedef union {
    u32 word;
    u16 halfword[2];
} DmaRequestHeader;

extern void func_800C5228(u32 *request, u32 bytes);

void func_800C4FDC(u32 *request, u32 flags)
{
    volatile DmaRequestHeader *header = (volatile DmaRequestHeader *)request;
    u32 value;

    /* The low two flag bits update header bits 27 and 25 separately. */
    if (flags & 1U) {
        register u32 mask __asm__("$3") = ~0x08000000U;
        value = header->word;
        value &= mask;
    } else {
        register u32 mask __asm__("$3") = 0x08000000U;
        value = header->word;
        value |= mask;
    }
    header->word = value;

    {
        /* Give the scheduler the set mask before the second branch. */
        register u32 setMask __asm__("$3") = 0x02000000U;
        register u32 checked __asm__("$2") = flags & 2U;
        if (checked) {
            value = header->word;
            value |= setMask;
        } else {
            register u32 mask __asm__("$3") = ~0x02000000U;
            value = header->word;
            value &= mask;
        }
    }
    header->word = value;

    /* The little-endian header starts with the transfer byte count. */
    func_800C5228((u32 *)&header->word, header->halfword[0]);
}
