#include "types.h"

/* Partial view of an allocator descriptor. D_800D55B4 is initialized to 3
 * in retail data and reset to 3 by func_800C1338. Signed shifts follow the
 * PS1 compiler's arithmetic-right-shift behavior. */
typedef struct {
    u32 header;
    u32 size;
} Descriptor;

extern u32 D_800D5124, D_800D5128, D_800D55B4, D_800D55BC;
extern s32 D_800D55EC, D_800D55F0;
extern Descriptor *D_800D55F4;
extern void func_800C21D8(void);

u32 func_800C1F08(u32 size)
{
    s32 i = 0;
    s32 found = -1;
    u32 reserve;
    Descriptor *d;
    u32 head;

    if (D_800D5124 == 0)
        reserve = 0;
    else
        reserve = (0x10000U - D_800D5128) << D_800D55B4;
    if (size & ~D_800D55BC)
        size += D_800D55BC;
    {
        u32 shift = D_800D55B4;
        Descriptor *initial = D_800D55F4;
        register s32 aligned __asm__("s1") = (s32)size;

        aligned >>= shift;
        size = (u32)aligned << shift;
        if (initial[0].header & 0x40000000U) {
            found = 0;
        } else {
            func_800C21D8();
            if (i < D_800D55EC) {
                do {
                    head = D_800D55F4[i].header;
                    if ((head & 0x40000000U) ||
                        ((head & 0x80000000U) && D_800D55F4[i].size >= size)) {
                        found = i;
                        break;
                    }
                    i++;
                } while (i < D_800D55EC);
            }
        }
    }
    if (found == -1)
        return 0xFFFFFFFFU;
    {
        Descriptor *base = D_800D55F4;
        Descriptor *cur = (Descriptor *)(((u32)found << 3) + (u32)base);
        u32 h = cur->header;
        d = cur;
        head = h;
        __asm__ volatile("" : : : "memory");
        if (head & 0x40000000U) {
            if (found >= D_800D55EC || d->size - reserve < size)
                return 0xFFFFFFFFU;
            {
                s32 next_index;
                Descriptor *next;
                u32 lowmask = 0x0FFFFFFFU;

                next_index = found + 1;
                next = (Descriptor *)(((u32)next_index << 3) + (u32)base);
                next->header = ((d->header & lowmask) + size) | 0x40000000U;
                next->size = d->size - size;
                D_800D55F0 = next_index;
                d->size = size;
                d->header = d->header & lowmask;
            }
            func_800C21D8();
            return D_800D55F4[found].header;
        }
        {
            u32 available = d->size;
            if (size < available && D_800D55F0 < D_800D55EC) {
                s32 n = D_800D55F0;
                Descriptor *slot;
                u32 oldhead;
                u32 oldsize;
                register u32 word __asm__("v1") = head + size;
                u32 flag;

                slot = (Descriptor *)(((u32)n << 3) + (u32)base);
                flag = 0x80000000U;
                word |= flag;
                oldhead = slot->header;
                oldsize = slot->size;
                slot->header = word;
                word = available - size;
                slot->size = word;
                word = n + 1;
                D_800D55F0 = word;
                slot[1].header = oldhead;
                slot[1].size = oldsize;
            }
        }
    }
    D_800D55F4[found].size = size;
    D_800D55F4[found].header &= 0x0FFFFFFFU;
    func_800C21D8();
    return D_800D55F4[found].header;
}
