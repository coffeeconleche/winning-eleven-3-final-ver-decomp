#include "common.h"

extern s32 func_8001E6B8(s32);
extern void func_800ADD6C(void *);
extern void func_800ADCB8(u8 *, u32);
extern s32 func_800ADAD8(s32, s32, s32, s32);
extern u32 func_800ADB14(s32, u32);
/* Native mapped access view: 84-byte rows, with no six-row extent claim. */
typedef struct { u16 x, y, z; } NativeCoord;
extern NativeCoord D_800CB434[][14];
extern u8 D_800E6E20[], D_800E6E22[], D_800E6E24[];
extern u8 D_800E6E28[], D_800E6E2C[], D_800E6E2D[];
extern u8 D_800CAA7B[], D_800CAA7C[];

/* Existing 16-byte records and 40-byte packets only; no storage is allocated.
 * Signed RNG(2) results narrow directly to bytes, including -1 -> 255.
 * The bank counter is a real local; the original frame contains its spill. */
void func_8009ADD4(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 i = 0;
    u8 *enabled = D_800E6E2D;
    /* Measured allocation aid retains the real first-phase byte offset. */
    register s32 outputOffset __asm__("s0") = 0;
    s32 bank, bankOffset;
    s32 packetOffset;
    s32 flagOffset;
    u8 *packet;

    do {
        if (i < 7) {
            D_800E6E2C[outputOffset] = 0;
            *(u16 *)(D_800E6E20 + outputOffset) = D_800CB434[scratch[0x2E3]][i].x;
            *(u16 *)(D_800E6E22 + outputOffset) = D_800CB434[scratch[0x2E3]][i].y;
            *(u16 *)(D_800E6E24 + outputOffset) = D_800CB434[scratch[0x2E3]][i].z;
        } else if (i < 14) {
            D_800E6E2C[outputOffset] = 0;
            *(u16 *)(D_800E6E20 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 7].x;
            *(u16 *)(D_800E6E22 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 7].y;
            *(u16 *)(D_800E6E24 + outputOffset) = -(s32)D_800CB434[scratch[0x2E3]][i - 7].z;
        } else if (i < 21) {
            D_800E6E2C[outputOffset] = func_8001E6B8(2);
            *(u16 *)(D_800E6E20 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 7].x;
            *(u16 *)(D_800E6E22 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 7].y;
            *(u16 *)(D_800E6E24 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 7].z;
        } else {
            D_800E6E2C[outputOffset] = func_8001E6B8(2);
            *(u16 *)(D_800E6E20 + outputOffset) = -(s32)D_800CB434[scratch[0x2E3]][i - 14].x;
            *(u16 *)(D_800E6E22 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 14].y;
            *(u16 *)(D_800E6E24 + outputOffset) = D_800CB434[scratch[0x2E3]][i - 14].z;
        }
        switch (i % 4) {
        case 0:
        case 4: *(u8 **)(D_800E6E28 + outputOffset) = D_800CAA7B; break;
        case 1:
        case 5: *(u8 **)(D_800E6E28 + outputOffset) = D_800CAA7C; break;
        case 2:
        case 6: *(u8 **)(D_800E6E28 + outputOffset) = D_800CAA7C + 1; break;
        case 3: *(u8 **)(D_800E6E28 + outputOffset) = D_800CAA7C + 2; break;
        }
        if (func_8001E6B8(3) == 0) *enabled = 0;
        else *enabled = 1;
        enabled += 16;
        outputOffset += 16;
        i++;
    } while (i < 28);
    bank = 0;
    do {
        bankOffset = bank * 0x3AC0;
        i = 0;
        flagOffset = 0;
        packetOffset = 0x3660;
        do {
            packet = *(u8 **)(scratch + 0x190) + bankOffset + packetOffset;
            func_800ADD6C(packet);
            func_800ADCB8(packet, 0);
            *(u16 *)(packet + 0x16) = func_800ADAD8(1, 0, 0x280, 0x100);
            if (D_800E6E2C[flagOffset] != 0) {
                *(u16 *)(packet + 0xE) = func_800ADB14(0, 0x1FB);
            } else {
                *(u16 *)(packet + 0xE) = func_800ADB14(0, 0x1FA);
            }
            switch ((u8)scratch[0x2E3]) {
            case 0:
            case 4:
            case 5:
                if (scratch[0x2E5] == 1) {
                    packet[4] = 120; packet[5] = 120; packet[6] = 120;
                } else {
                    packet[4] = 128; packet[5] = 128; packet[6] = 128;
                }
                break;
            case 2:
                if (scratch[0x2E5] == 1) {
                    packet[4] = 120; packet[5] = 120; packet[6] = 120;
                } else {
                    packet[4] = 112; packet[5] = 112; packet[6] = 112;
                }
                break;
            case 3:
                if (scratch[0x2E5] != 1) goto store152;
                packet[4] = 144; packet[5] = 144; packet[6] = 144;
                break;
            case 1:
                packet[4] = 144; packet[5] = 144; packet[6] = 144;
                break;
            /* Selectors >= 6 bypass all RGB stores. */
store152:
                packet[4] = 152; packet[5] = 152; packet[6] = 152;
                break;
            }
            flagOffset += 16;
            i++;
            packetOffset += 40;
        } while (i < 28);
        bank++;
    } while (bank < 2);
}
