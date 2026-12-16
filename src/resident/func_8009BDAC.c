#include "types.h"
extern void func_800ADD6C(void *);
extern void func_800ADCB8(u8 *, u32);
extern s32 func_800ADAD8(s32, s32, s32, s32);
extern u16 func_80050308(s32, u32);
extern u8 D_800CB39C[], D_800CB39D[], D_800CB39E[], D_800CB39F[];
extern u8 D_800CB3A0[], D_800CB3A1[], D_800CB3A2[], D_800CB3A3[];

typedef struct PacketUVClut {
    u8 u;
    u8 v;
    u16 clut;
} PacketUVClut;

void func_8009BDAC(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 bank = 0;
    s32 bankOffset = 0;
    s32 item;
    s32 packetOffset;
    s32 tile;
    u8 uOffset;
    u8 selector;
    u8 *packet;
    s32 tableOffset;
    register u32 u __asm__("$4");
    u8 lastV;
    u32 mode;

    /* Both packet banks use the same 48-entry layout. */
    do {
        item = 0;
        packetOffset = 0x2A30;
        do {
            tile = item % 8;
            packet = *(u8 **)(scratch + 0x190) + bankOffset + packetOffset;
            func_800ADD6C(packet);
            func_800ADCB8(packet, 0);
            *(u16 *)(packet + 0x16) = func_800ADAD8(0, 0, 0x1C0, 0);
            /* The second half uses a different palette and U origin. */
            mode = 0;
            if (item < 24) {
                selector = scratch[0x2DD];
                uOffset = 0;
            } else {
                uOffset = 64;
                selector = scratch[0x2DE];
            }
            packetOffset += 40;
            {
                u16 clut = func_80050308(selector, mode);
                ((PacketUVClut *)(packet + 0xC))->clut = clut;
                /* Keep the palette store ahead of texture indexing. */
                __asm__ volatile("" : : : "memory");
            }
            u = uOffset;
            tableOffset = tile * 8;
            packet[0xC] = D_800CB39C[tableOffset] + u;
            packet[0xD] = D_800CB39D[tableOffset] + 128;
            packet[0x14] = D_800CB39E[tableOffset] + u;
            packet[0x15] = D_800CB39F[tableOffset] + 128;
            packet[0x1C] = D_800CB3A0[tableOffset] + u;
            packet[0x1D] = D_800CB3A1[tableOffset] + 128;
            item++;
            packet[0x24] = D_800CB3A2[tableOffset] + u;
            lastV = D_800CB3A3[tableOffset];
            {
                register s32 color __asm__("$2") = 128;
                packet[4] = color;
                packet[5] = color;
                packet[6] = color;
            }
            packet[0x25] = lastV + 128;
        } while (item < 48);
        bank++;
        bankOffset += 0x3AC0;
    } while (bank < 2);
}
