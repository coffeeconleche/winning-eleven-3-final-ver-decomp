#include "common.h"

extern u8 *D_800EF8A8;
extern u16 D_800F1070, D_800F1072;
extern u8 *func_800B3578(void *, void *, u32, u32);

/* Packet access views only; the original complete descriptor types are unknown.
 * Capture the first offset before the first word store, and retain the later
 * interleaved reloads because the byte, halfword and word views may alias.
 * Callers ignore the helper-result residue; the helper advances the global
 * packet cursor after linking the packet into the supplied row. */
void func_800B3808(u8 *source, void *row, u32 selector) {
    u8 *out = D_800EF8A8;
    u32 count = 4;
    u32 firstWord = *(u32 *)(source + 4);
    u32 flags = source[7];
    u16 firstOffset = D_800F1070;
    u32 colored = flags & 0x10;
    u32 quad = flags & 8;
    u32 textured = flags & 4;

    *(u32 *)(out + 4) = firstWord;
    *(u16 *)(out + 8) = *(u16 *)(source + 8) + firstOffset;
    *(u16 *)(out + 10) = *(u16 *)(source + 10) + D_800F1072;
    if (textured) {
        *(u32 *)(out + 12) = *(u32 *)(source + 12);
        source += 4; count = 5; out += 4;
    }
    if (colored) {
        *(u32 *)(out + 12) = *(u32 *)(source + 12);
        source += 4; count++; out += 4;
    }
    *(u16 *)(out + 12) = *(u16 *)(source + 12) + D_800F1070;
    *(u16 *)(out + 14) = *(u16 *)(source + 14) + D_800F1072;
    if (textured) {
        *(u32 *)(out + 16) = *(u32 *)(source + 16);
        source += 4; count++; out += 4;
    }
    if (colored) {
        *(u32 *)(out + 16) = *(u32 *)(source + 16);
        source += 4; count++; out += 4;
    }
    *(u16 *)(out + 16) = *(u16 *)(source + 16) + D_800F1070;
    *(u16 *)(out + 18) = *(u16 *)(source + 18) + D_800F1072;
    if (textured) {
        *(u32 *)(out + 20) = *(u32 *)(source + 20);
        source += 4; count++; out += 4;
    }
    if (quad) {
        if (colored) {
            *(u32 *)(out + 20) = *(u32 *)(source + 20);
            source += 4; count++; out += 4;
        }
        *(u16 *)(out + 20) = *(u16 *)(source + 20) + D_800F1070;
        *(u16 *)(out + 22) = *(u16 *)(source + 22) + D_800F1072;
        count++;
        if (textured) {
            *(u32 *)(out + 24) = *(u32 *)(source + 24);
            count++;
        }
    }
    D_800EF8A8 = func_800B3578(D_800EF8A8, row, selector & 0xFFFF, count);
}
