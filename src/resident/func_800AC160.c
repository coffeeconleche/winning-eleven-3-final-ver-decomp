#include "common.h"

extern s16 D_800E6AEE;
extern u16 D_800E6AD6, D_800E6ADC, D_800E6AE8, D_800E6BD4, D_800E6B4C;
extern u8 D_800E6B00, D_800E6AE0[];
extern u32 D_800E6AAC, D_800E6AB0, D_800E6AB4;
extern u32 D_800CE9C8[];
extern u16 D_800CE9CC[], D_8010CD7E[];
extern u8 D_800CE9CF[], D_800CE9D2[], D_800CE9D0[];
extern u8 *func_800B7494(s32, u8 *);

/* Keep each absolute address in $at and preserve separate table reads. */
#define READ_AT(type, symbol, offset) ({ \
    register u32 address __asm__("$1"); \
    __asm__ volatile("" : : : "memory"); \
    address = (u32)(symbol); \
    __asm__ volatile("" : "=r"(address) : "0"(address)); \
    address += (offset); \
    *(type *)address; \
})

void func_800AC160(u32 input)
{
    u32 measured_frame[12];
    register u32 adjusted __asm__("$4") = input - 0x300;
    s32 i = 15;
    u32 cursor = (u32)D_8010CD7E;
    s32 index;
    register u32 offset __asm__("$2");
    u32 sector;
    u32 count;
    u32 one;
    u32 samples;

    D_800E6AEE = adjusted;
    do {
        *(u16 *)cursor = 0;
        --i;
        cursor -= 2;
    } while (i >= 0);

    index = D_800E6AEE;
    /* The selected row starts at a signed index with a 12-byte stride. */
    offset = (u32)index * 12;
    count = READ_AT(u8, D_800CE9D2, offset);
    sector = READ_AT(u32, D_800CE9C8, offset);
    D_800E6AD6 = count;
    count = READ_AT(u8, D_800CE9D2 + 1, offset);
    D_800E6ADC = count;
    count = READ_AT(u8, D_800CE9CF, offset);
    D_800E6AE8 = count;
    count = READ_AT(u8, D_800CE9D0, offset);
    D_800E6B00 = 0;
    D_800E6BD4 = count;
    count = READ_AT(u8, D_800CE9D0, offset);
    func_800B7494((s32)(count + sector), D_800E6AE0);

    index = D_800E6AEE;
    one = 1;
    D_800E6AAC = 0;
    D_800E6AB0 = one;
    D_800E6B00 = 0;
    offset = (u32)index * 12;
    samples = READ_AT(u16, D_800CE9CC, offset);
    count = 30;
    D_800E6B4C = count;
    D_800E6AB4 = samples << 5;

    /* Retail reserves 48 extra bytes with no observed accesses or known use. */
    __asm__ volatile("" : "=m"(measured_frame));
}
