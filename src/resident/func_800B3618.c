#include "common.h"

typedef struct {
    u32 word0;
    u16 half4, half6, half8, halfA;
    u8 byteC, byteD, byteE, byteF, byte10, byte11;
} Descriptor20;

#define AT(type, base, offset) (*(volatile type *)((base) + (offset)))

extern u8 *D_800EF8A8;
extern volatile u16 D_800F1070, D_800F1072;
extern u8 *func_800B3578(u8 *, u8 *, u32, u32);

void func_800B3618(Descriptor20 *desc, u8 *link, u16 selector)
{
    register u8 *input __asm__("$7") = (u8 *)desc;
    register u32 flags __asm__("$8") = AT(u32, input, 0);
    register u8 *packet __asm__("$4");
    register u32 mode __asm__("$3");
    register u32 value __asm__("$2");
    register u32 color __asm__("$3");

    /* Preserve the position of the draw-command high word in the branch slot. */
    __asm__ __volatile__("" : : "r"(flags));
    mode = 0xE1000000U;
    if ((s32)flags < 0)
        return;
    mode |= 0x200U;

    value = ((s32)flags >> 23) & 0x60;
    packet = D_800EF8A8;
    AT(u32, packet, 4) = value | mode;
    AT(u8, packet, 8) = AT(u8, input, 0xC);
    value = AT(u8, input, 0xD);
    AT(u8, packet, 9) = value;
    value = ((s32)flags >> 29) & 2;
    color = AT(u8, input, 0xE);
    AT(u8, packet, 0xB) = value | 0x50;
    AT(u8, packet, 0xA) = color;
    AT(u16, packet, 0xC) = AT(u16, input, 4) + D_800F1070;
    AT(u16, packet, 0xE) = AT(u16, input, 6) + D_800F1072;
    AT(u8, packet, 0x10) = AT(u8, input, 0xF);
    AT(u8, packet, 0x11) = AT(u8, input, 0x10);
    AT(u8, packet, 0x12) = AT(u8, input, 0x11);
    AT(u16, packet, 0x14) = AT(u16, input, 8) + D_800F1070;
    /* This halfword is stored in the link call delay slot. */
    *(u16 *)(packet + 0x16) = AT(u16, input, 0xA) + D_800F1072;
    D_800EF8A8 = func_800B3578(packet, link, (u16)selector, 5);
}
