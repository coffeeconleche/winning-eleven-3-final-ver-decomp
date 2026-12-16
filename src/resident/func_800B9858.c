#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#else
#define MATCHING_PS1 0
#define REG(name)
#define KEEP(v) ((void)(v))
#endif

extern u32 D_8010CE68;
extern u8 *volatile D_8010CD8C;
extern s32 D_8010C1CC;

s32 func_800B9858(const u8 *address)
{
    register s32 magic REG("$5") = (s32)0x82082083U;
    register u32 origin REG("$2") = D_8010CE68;
    register u8 *base REG("$3") = D_8010CD8C;
    register s32 difference REG("$4");
    register s32 coarse REG("$2");
    register s32 high REG("$7");
    register s32 sign REG("$4");
    register s32 index REG("$5");
    register const u8 *entry REG("$3");
    register s32 releasable REG("$4");
    register s32 kind REG("$2");
    register u32 span REG("$3");
    register s32 length REG("$2");
    register s32 stop REG("$6");
    register s32 offset REG("$4");
    long long product;
    s32 hardwareHigh;

#if MATCHING_PS1
    origin = (u32)base + (origin << 5);
    difference = (s32)((u32)address - origin);
#else
    difference = (s32)((u32)((unsigned long)address - (unsigned long)base) - (origin << 5));
#endif
    /* First round the byte delta down to words, then divide by 504 toward zero. */
    coarse = difference >> 2;
    product = (long long)coarse * magic;
    sign = difference >> 31;
#if MATCHING_PS1
    __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(sign));
#else
    hardwareHigh = (s32)(product >> 32);
#endif
    high = hardwareHigh;
    KEEP(high);
    index = ((high + coarse) >> 8) - sign;
#if MATCHING_PS1
    entry = (const u8 *)((u32)base + ((u32)index << 5));
#else
    entry = base + index * 32;
#endif
    KEEP(entry);
    releasable = 4;
    kind = *(const s16 *)entry;
    KEEP(kind);
    span = *(const u16 *)(entry + 6);
    if (kind != releasable)
        return 1;
    length = (s16)span;
    offset = 0;
    /* Each status clear uses the table pointer read during that iteration. */
    if (length > 0) {
        stop = length;
        do {
            register u32 slot REG("$2") = (u32)offset + (u32)index;
            register u8 *table REG("$3");
            ++offset;
            table = D_8010CD8C;
#if MATCHING_PS1
            table = (u8 *)((u32)table + (slot << 5));
#else
            table += (s32)slot * 32;
#endif
            *(u16 *)table = 0;
        } while (offset < stop);
    }
    {
        register s32 end REG("$2") = (s32)((u32)offset + (u32)index);
        D_8010C1CC = end;
    }
    return 0;
}
