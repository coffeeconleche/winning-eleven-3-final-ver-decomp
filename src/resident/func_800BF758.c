#include "types.h"

/* Partial 32-bit guest views, not original record/array declarations.
 * Native driver initialization/callers constrain argument.low8 and count to
 * 0..24; bank/record/SPU addresses must be valid as in the original program.
 * Signed products are bounded in that domain; later products wrap as u32.
 * Empty outputs hand off initialized values that are actually consumed.
 */

extern s32 func_800C2DD8(s32);
extern u8 *D_800F20AC;
extern s16 D_8010A3DE;
extern s8 D_8010A3D3, D_8010A3CD;
extern u8 D_8010A3DC;
extern u8 *D_8010C2A8[];
extern s16 D_800F0F70;
extern u8 D_8010A418[], D_8010A41A[], D_800E81E0[];
extern u8 D_800E78DC[], D_800E78F5[];
extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern u16 D_800E75F8, D_800E75FA, D_800E75FC, D_800E75FE;
extern u16 D_8010CE6C, D_8010CE6E, D_800E7600, D_800E764C;

#define BYTE(o) (*(s8 *)(state + (o)))

void func_800BF758(s32 argument)
{
    register u32 state __asm__("$8") = (u32)&D_8010A3DE;
    u32 master = D_800F20AC[0x18];
    register s32 coefficient __asm__("$3");
    register s32 level __asm__("$2");
    register u32 pan __asm__("$4");
    u32 left, right, first, second;
    u8 *record;
    u32 rawTag;
    s32 tag;
    u32 recordOffset;
    u32 tailState;
    u32 flagPage;
    u32 flags;
    register u32 index __asm__("$16");
    u32 highMask, lowMask;
    s16 channel;
    s32 count;
    u16 low, high;

    __asm__("" : "=r"(state), "=r"(master) : "0"(state), "1"(master));
    coefficient = BYTE(-0x12);
    __asm__("" : "=r"(coefficient) : "0"(coefficient));
    {
        s32 factor = master * 16383;
        coefficient = coefficient * factor;
        first = coefficient / 16129;
    }
    {
        register s32 middle __asm__("$3") = (s32)first * BYTE(-0xC);
        level = middle * BYTE(-9);
    }
    second = (u32)level / 16129U;
    rawTag = *(u16 *)state;
    recordOffset = (rawTag & 255)*4;
    tag = (s16)rawTag;
    record = *(u8 **)((u8 *)D_8010C2A8+recordOffset) + ((tag & 0xFF00) >> 8)*176;
    first = second;
    if (tag != 33) {
        __asm__("" : "=r"(second) : "0"(second));
        first = (second * *(u16 *)(record+0x58)) / 127U;
        second = (second * *(u16 *)(record+0x5A)) / 127U;
    }
    pan = BYTE(-8);
    if ((u32)pan < 64U) {
        {
            register u32 product __asm__("$2") = second*pan;
            right = product / 63U;
        }
        left = first;
    } else {
        right = second;
        left = (first * (127-pan)) / 63U;
    }
    pan = D_8010A3D3;
    if ((u32)pan < 64U) {
        {
            register u32 product __asm__("$2") = right*pan;
            __asm__ volatile("" : "=r"(product) : "0"(product));
            right = product / 63U;
        }
    }
    else
        left = (left * (127-pan)) / 63U;
    pan = D_8010A3CD;
    if ((u32)pan < 64U) {
        {
            register u32 product __asm__("$2") = pan*right;
            right = product / 63U;
        }
    }
    else
        left = (left * (127-pan)) / 63U;
    if (D_800F0F70 == 1) {
        if (left < right)
            left = right;
        else
            right = left;
    }
    tailState = (u32)&D_8010A3DE;
    if (*(s16 *)tailState != 33) {
        left = (left * left) / 16383U;
        right = (right * right) / 16383U;
    }
    func_800C2DD8((*(s8 *)(tailState-0x14)-*(s8 *)(tailState-6)) & 63);
    index = argument & 255;
    *(u16 *)(D_8010A41A+index*16) = right;
    __asm__ volatile("" : "=r"(left) : "0"(left));
    flagPage = 0x800F0000U;
    __asm__("" : "=r"(flagPage) : "0"(flagPage));
    flagPage += index;
    flags = *(u8 *)(flagPage-0x7E20U);
    *(u16 *)(D_8010A418+index*16) = left;
    D_800E81E0[index] = flags | 3;
    if (index < 16) {
        lowMask = 1U << index;
        highMask = 0;
    } else {
        register u32 highPart __asm__("$3");
        lowMask = 0;
        highPart = index-16;
        highMask = 1U << highPart;
    }
    count = D_800FB578;
    *(u16 *)(D_800E78DC+(argument&255)*54) = 10;
    channel = 0;
    if (count > 0) {
        do {
            if (!(D_800D4F0C & (1U << channel))) {
                u32 offset = channel*54;
                u32 value;
                value = D_800E78F5[offset];
                D_800E78F5[offset] = value & 1;
            }
            channel++;
        } while (channel < D_800FB578);
    }
    D_800E78F5[(argument&255)*54] = 2;
    low = D_800E75F8 | lowMask;
    high = D_800E75FA | highMask;
    D_800E75F8 = low;
    D_800E75FA = high;
    D_8010CE6C &= ~low;
    D_8010CE6E &= ~high;
    if (D_8010A3DC & 4) {
        register u32 lowValue __asm__("$2") = D_800E75FC | lowMask;
        u32 highValue = D_800E75FE | highMask;
        register u8 *page __asm__("$1");
        D_800E75FC = lowValue;
        __asm__ volatile("" : "=r"(highValue) : "0"(highValue));
        page = (u8 *)0x800E0000;
        __asm__("" : "=r"(page) : "0"(page));
        *(u16 *)(page+0x75FE) = highValue;
    } else {
        D_800E75FC &= ~lowMask;
        D_800E75FE &= ~highMask;
    }
    {
        register u8 *storePage __asm__("$1") = (u8 *)0x800E0000U;
        __asm__("" : "=r"(storePage) : "0"(storePage));
        *(u16 *)(storePage+0x7600) = lowMask;
        storePage = (u8 *)0x800E0000U;
        __asm__("" : "=r"(storePage) : "0"(storePage));
        *(u16 *)(storePage+0x764C) = highMask;
    }
}
