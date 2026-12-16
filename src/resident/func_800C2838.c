#include "common.h"

extern u32 D_800D5124, D_800D5128;
extern u32 D_800D55B4, D_800D55BC;
extern s32 D_800D55EC, D_800D55F0;
extern u32 *volatile D_800D55F4;
extern void func_800C21D8(void);
extern s32 func_800C24D8(u32 slot, u32 start, u32 size);

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
/* Variable shifts on the PS1 use the low five bits of the count. */
#define ASR(value, shift) \
    ({ \
        s32 result; \
        __asm__("srav %0, %1, %2" : "=r"(result) : "r"(value), "r"(shift)); \
        result; \
    })
#define LSL(value, shift) \
    ({ \
        u32 result; \
        __asm__("sllv %0, %1, %2" : "=r"(result) : "r"(value), "r"(shift)); \
        result; \
    })
#else
#define ASR(value, shift) ((s32)(value) >> ((u32)(shift) & 31U))
#define LSL(value, shift) ((u32)(value) << ((u32)(shift) & 31U))
#endif

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

s32 func_800C2838(u32 address, u32 size)
{
    register u32 input __asm__("$6") = address;
    register s32 start __asm__("$16");
    register s32 count __asm__("$17") = size;
    register u32 reserved __asm__("$18");
    register u32 mask __asm__("$4");
    register u32 outside __asm__("$5");
    register u32 shift __asm__("$3");
    register u32 end __asm__("$7");
    register u32 includeFlag __asm__("$8");
    register u32 *head __asm__("$4");
    register s32 remaining __asm__("$6");
    register s32 prefixSize __asm__("$5");
    register s32 lastSlot __asm__("$2");
    register u32 index __asm__("$4");
    register u32 begin __asm__("$5");
    register u32 *entry __asm__("$3");
    register u32 addrMask __asm__("$7");
    register u32 descriptor __asm__("$5");
    register s32 available __asm__("$6");

    if (D_800D5124)
        goto reserve;
    reserved = 0;
    goto aligned;
reserve:
    {
        register u32 base __asm__("$2") = 0x10000U;
        register u32 cut __asm__("$3") = D_800D5128;
        register u32 units __asm__("$4") = D_800D55B4;
        base -= cut;
        reserved = LSL(base, units);
    }
aligned:
    mask = D_800D55BC;
    outside = ~mask;
    if ((u32)count & outside)
        count = (s32)((u32)count + mask);
    shift = D_800D55B4;
    start = input;
    {
        register u32 padding __asm__("$2") = (u32)start & outside;
        count = ASR(count, shift);
        count = (s32)LSL(count, shift);
        if (padding)
            start = (s32)((u32)start + mask);
    }
    start = ASR(start, shift);
    start = (s32)LSL(start, shift);
    /* Reject requests outside the usable address range before touching the list. */
    if (start < 0x1010)
        return -1;
    end = (u32)start + (u32)count;
    {
        register u32 capacity __asm__("$2") = 0x10000U;
        capacity = LSL(capacity, shift);
        if ((s32)(capacity - reserved) < (s32)end)
            return -1;
    }

    head = D_800D55F4;
    includeFlag = 0x40000000U;
    if (!(head[0] & includeFlag))
        goto search;
    prefixSize = (s32)((u32)start - 0x1010U);
    {
        register u32 bytes __asm__("$2") = head[1];
        bytes += 0x1010U;
        KEEP(bytes);
        bytes -= (u32)start;
        remaining = (s32)(bytes - (u32)count);
    }
    if (prefixSize <= 0)
        goto resize;
    if ((s32)((u32)D_800D55EC - 2U) >= D_800D55F0)
        goto split;
failure:
    /* Keep a shared failure path separate from the early bounds returns. */
    __asm__ __volatile__("");
    return -1;
split:
    {
        register u32 flag __asm__("$2") = 0x80000000U;
        KEEP(flag);
        flag |= 0x1010U;
        head[0] = flag;
        flag = end | includeFlag;
        head[4] = flag;
    }
    lastSlot = 2;
    head[1] = prefixSize;
    head[2] = start;
    head[3] = count;
    head[5] = remaining;
    goto update;

resize:
    if ((s32)((u32)D_800D55EC - 1U) < D_800D55F0)
        return -1;
    {
        register u32 flag __asm__("$2") = end | includeFlag;
        head[2] = flag;
    }
    lastSlot = 1;
    head[0] = start;
    head[1] = count;
    head[3] = remaining;
update:
    D_800D55F0 = lastSlot;
    goto finish;

search:
    func_800C21D8();
    index = 0;
    addrMask = 0x0FFFFFFFU;
    includeFlag = 0x40000000U;
next:
    {
        register u32 *table __asm__("$3") = D_800D55F4;
        register u32 offset __asm__("$2") = index << 3;
        entry = (u32 *)(offset + (u32)table);
    }
    descriptor = entry[0];
    if ((s32)descriptor >= 0)
        goto special;
    begin = descriptor & addrMask;
    if ((u32)start < begin)
        goto before;
    {
        register u32 limit __asm__("$2") = begin + entry[1];
        if ((u32)start < limit)
            goto inside;
    }
    if (!(entry[2] & includeFlag))
        goto advance;
inside:
    {
        register u32 *table __asm__("$2") = D_800D55F4;
        register u32 offset __asm__("$3");
        register u32 raw __asm__("$2");
        register u32 span __asm__("$3");
        __asm__("" : "=r"(index), "=r"(table) : "0"(index), "1"(table));
        offset = index << 3;
        entry = (u32 *)(offset + (u32)table);
        raw = entry[0];
        span = entry[1];
        raw = (u32)start - (raw & addrMask);
        available = (s32)(span - raw);
    }
    begin = start;
    {
        register s32 tooSmall __asm__("$2") = available < count;
        if (tooSmall)
            goto advance;
    }
    goto allocate;
before:
    available = (s32)entry[1];
    {
        register s32 tooSmall __asm__("$2") = available < count;
        if (!tooSmall)
            goto allocate;
    }
    index++;
    goto next;
special:
    if (descriptor & includeFlag)
        goto finalEntry;
    __asm__("" : : "r"(descriptor));
advance:
    /* Preserve the distinct advance target for the descriptor scan. */
    __asm__ __volatile__("" : : : "memory");
    index++;
    goto next;

finalEntry:
    {
        register u32 span __asm__("$2") = entry[1];
        register s32 tooSmall __asm__("$2");
        available = (s32)(span - reserved);
        tooSmall = available < count;
        begin = descriptor & addrMask;
        if (tooSmall)
            goto failure;
    }
allocate:
    start = func_800C24D8(index, begin, count);
finish:
    func_800C21D8();
    return start;
}
