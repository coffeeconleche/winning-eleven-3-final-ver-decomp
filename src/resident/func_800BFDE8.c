#include "common.h"

extern u8 *D_800F20AC;
extern u8 D_8010A3E2[], D_8010A3DE[];
extern u8 D_8010A3D3, D_8010A3CD, D_8010A3DC;
extern u8 *D_8010C2A8[];
extern s16 D_800F0F70;
extern u8 D_800E81E0[], D_800E78DC[];
extern u16 D_8010A418[], D_8010A41A[], D_8010A41C[];
extern u16 D_800E75FC, D_800E75FE, D_800E7600, D_800E75FA, D_800E764C, D_800E75F8;
extern u16 D_8010CE6C, D_8010CE6E;

/* Native state: the selected channel is 0..23, as established by all three
 * mapped call paths. The global context must be initialized and non-reentrant.
 * The page views below address existing state, not new storage or host APIs.
 * Empty constraints have initialized tied outputs consumed by real later work.
 * They emit no instructions; types/names are matching views, not SDK claims.
 */
void func_800BFDE8(u32 unused, u32 packedValue)
{
    u8 *person = D_800F20AC;
    u8 *base = D_8010A3E2;
    s32 scaled;
    s32 amplitude;
    register s32 factor __asm__("$3");
    s32 outputIndex;
    register s32 nativeIndex __asm__("$10");
    u32 selector;
    s32 mode;
    register u32 lowOffset __asm__("$5");
    u8 *entry;
    s32 a;
    u32 b;
    u32 left, right;
    u32 mix;
    s16 *modeBase;
    u32 low, high;
    u32 flagHigh;
    u32 captured = packedValue;

    amplitude = person[0x18];
    factor = *(s8 *)(base - 0x16);
    scaled = amplitude * 0x3FFF;
    /* These signed products fit s32; later products wrap as unsigned words. */
    a = (factor * scaled) / 16129;
    factor = a * *(s8 *)(base - 0x10);
    b = (u32)(factor * *(s8 *)(base - 0xD)) / 16129U;
    {
        register s32 halfIndex __asm__("$3") = *(s16 *)base;
        /* Eight-halfword stride in an unsigned word; SH indexing narrows later. */
        nativeIndex = (u32)halfIndex << 3;
        __asm__ __volatile__("" : "=r"(nativeIndex) : "0"(nativeIndex));
    }
    outputIndex = nativeIndex;
    __asm__("" : "=r"(b) : "0"(b));
    selector = *(u16 *)(base - 4);
    lowOffset = (selector & 0xFF) * 4;
    mode = (s16)selector;
    {
        u32 row = ((mode & 0xFF00) >> 8) * 11;
        __asm__ __volatile__("" : "=r"(row), "=r"(mode), "=r"(lowOffset) : "0"(row), "1"(mode), "2"(lowOffset));
        {
            /* 0x80110000 - 0x3D58 is D_8010C2A8. */
            u8 *tablePage = (u8 *)0x80110000;
            __asm__("" : "=r"(tablePage) : "0"(tablePage));
            tablePage += lowOffset;
            entry = *(u8 **)(tablePage - 0x3D58) + row * 16;
        }
    }
    a = b;
    if (mode != 0x21) {
        a = b * *(u16 *)(entry + 0x58) / 127U;
        b = b * *(u16 *)(entry + 0x5A) / 127U;
    }
    mix = base[-0xC];
    if (mix < 0x40) {
        left = a;
        right = b * mix / 63U;
    } else {
        left = a * (0x7FU - mix) / 63U;
        right = b;
    }
    mix = D_8010A3D3;
    if (mix < 0x40) {
        right = right * mix / 63U;
    } else {
        left = left * (0x7FU - mix) / 63U;
    }
    mix = D_8010A3CD;
    if (mix < 0x40) {
        right = right * mix / 63U;
    } else {
        left = left * (0x7FU - mix) / 63U;
    }
    if (D_800F0F70 == 1) {
        if (left < right) {
            left = right;
        } else {
            right = left;
        }
    }
    modeBase = (s16 *)D_8010A3DE;
    if (modeBase[0] != 0x21) {
        left = left * left / 16383U;
        right = right * right / 16383U;
    }
    D_8010A41C[(u16)outputIndex] = captured;
    D_8010A418[(u16)outputIndex] = left;
    D_8010A41A[(u16)outputIndex] = right;
    {
        s32 flagIndex = modeBase[2];
        __asm__("" : "=r"(flagIndex) : "0"(flagIndex));
        {
            /* 0x800F0000 - 0x7E20 is D_800E81E0. */
            u8 *flagPage = (u8 *)0x800F0000;
            __asm__("" : "=r"(flagPage) : "0"(flagPage));
            flagPage += flagIndex;
            D_800E81E0[flagIndex] = flagPage[-0x7E20] | 7;
        }
    }
    *(u16 *)(D_800E78DC + modeBase[2] * 54) = captured;
    /* Valid selected channels give shift counts 0..15 or 0..7. */
    if (modeBase[2] < 16) {
        low = 1U << modeBase[2];
        high = 0;
    } else {
        low = 0;
        high = 1U << (modeBase[2] - 16);
    }
    if (D_8010A3DC & 4) {
        D_800E75FC |= low;
        D_800E75FE |= high;
    } else {
        D_800E75FC &= ~low;
        D_800E75FE &= ~high;
    }
    D_800E7600 &= ~low;
    D_800E764C &= ~high;
    flagHigh = D_800E75FA | high;
    D_800E75FA = flagHigh;
    D_800E75F8 |= low;
    D_8010CE6C &= ~D_800E75F8;
    {
        /* The real final mask read; its pointer output preserves this epoch. */
        u16 *readPage = (u16 *)0x80110000;
        u32 endValue;
        __asm__ __volatile__("" : "=r"(readPage) : "0"(readPage));
        endValue = readPage[-0x18C9] & ~flagHigh;
        __asm__ __volatile__("" : "=r"(endValue) : "0"(endValue));
        {
            register u16 *endPage __asm__("$1") = (u16 *)0x80110000;
            __asm__("" : "=r"(endPage) : "0"(endPage));
            endPage[-0x18C9] = endValue;
        }
    }

}
