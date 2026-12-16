#include "common.h"

#if defined(__mips__)
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

typedef s32 (*Compare)(const void *, const void *);
extern void func_800AD7F8(void *, void *, u32);

void func_800AD6A8(void *records, u32 length, u32 width, Compare compare)
{
    u8 *base = records;
    u8 *scan = (u8 *)((unsigned long)base + width);
    register u8 *pivot __asm__("s1");
    u32 before = 0;
    u32 i;

    if (length < 2)
        return;
    if (length == 2) {
        if (compare(base, scan) > 0)
            func_800AD7F8(base, scan, width);
        return;
    }

    {
        u32 middle = (length >> 1) * width;
        register u8 *first REG("a0") = base;
        register u32 bytes REG("a2") = width;
        /* Preserve the pivot swap arguments across the loop setup. */
        __asm__("" : "=r"(first) : "0"(first));
        pivot = base;
        i = 1;
        func_800AD7F8(first, base + middle, bytes);
    }
    for (; i < length; ++i, scan += width) {
        if (compare(scan, base) < 0) {
            pivot += width;
            ++before;
            if (scan != pivot)
                func_800AD7F8(scan, pivot, width);
        }
    }
    if (pivot != base)
        func_800AD7F8(base, pivot, width);
    func_800AD6A8(base, before, width, compare);
    func_800AD6A8(pivot + width, length - before - 1, width, compare);
}
