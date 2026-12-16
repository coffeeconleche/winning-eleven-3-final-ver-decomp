#include "common.h"

#if defined(__mips__)
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif

typedef union DimensionView4330 {
    s32 word;
    u16 low;
} DimensionView4330;

typedef struct {
    u32 words[4];
    u32 *tag;
} PacketGroup;

extern s16 D_8010CD54;
extern u8 D_800E7198[], D_800E719C[], D_800E719D[], D_800E719E[];
extern u8 D_800E71A0[], D_800E71A2[], D_800E71A4[], D_800E71A6[];
extern u16 D_800E7800[], D_800E789C[];
extern u8 D_800F0FE9;
extern DimensionView4330 D_800FB57C, D_800FB5AC;
extern void func_800ADC04(u32 *, u32 *);

#define FIELD(sym, offset) (*(u16 *)((u8 *)(sym) + (offset)))

void func_800B4550(u32 red, u32 green, u32 blue, PacketGroup *packets)
{
    register s32 index REG("v0");
    register s32 halfOffset REG("a0");
    register s32 offset REG("a1");
    u16 volume;
    u16 flags;

    D_800E719C[D_8010CD54 * 16] = red;
    D_800E719D[D_8010CD54 * 16] = green;
    D_800E719E[D_8010CD54 * 16] = blue;

    index = D_8010CD54;
    /* Keep the signed sample separate from its two scaled offsets. */
    __asm__("" : "=r"(index) : "0"(index));
    halfOffset = index * 2;
    offset = index * 16;

    volume = FIELD(D_800E7800, halfOffset);
    /* Read the first table entry before reading the global dimension. */
    __asm__ volatile("" : : : "memory");
    flags = D_800FB5AC.low;
    FIELD(D_800E71A0, offset) = volume;
    volume = FIELD(D_800E789C, halfOffset);
    FIELD(D_800E71A6, offset) = flags;
    FIELD(D_800E71A2, offset) = volume;

    if (D_800F0FE9) {
        /* Wrap the product to a word before division toward zero. */
        s32 tripled = (s32)(3U * (u32)D_800FB57C.word);
        FIELD(D_800E71A4, offset) = tripled / 2;
    } else {
        FIELD(D_800E71A4, offset) = D_800FB57C.low;
    }
    func_800ADC04(packets->tag, (u32 *)(D_800E7198 + D_8010CD54 * 16));
}
