#include "common.h"

extern u8 D_800FF748[];
extern void func_8001D470(u8, u8, s16, s16, u8, u32, u32, u32, u8);
extern void func_8001E138(u8, u8, u8);
extern void func_8001F7C4(void);
extern u8 *func_8001D004(u32);

void func_8001FA1C(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    register u32 scale __asm__("s0") = 4096;
    u32 key;
    u8 *packet;

    func_8001D470(3, 0, 0, 0, 0, scale, scale, scale, 4);
    func_8001D470(4, 0, 0, 0, 128, scale, scale, scale, 5);
    func_8001D470(13, 1, 0, 0, 0, scale, scale, scale, 6);
    func_8001D470(15, 2, 0, 0, 0, scale, scale, scale, 8);
    if (scratch[0x2E3] != 3) {
        func_8001D470(16, 2, 0, 0, 128, scale, scale, scale, 9);
    } else {
        func_8001D470(16, 3, 0, 0, 0, scale, scale, scale, 9);
    }
    func_8001D470(12, 4, 0, 0, 0, 4096, 4096, 4096, 10);
    func_8001D470(14, 1, 0, 0, 128, 4096, 4096, 4096, 7);
    if ((u8)scratch[0x2E3] != 4) func_8001D470(5, 5, 0, 0, 0, 4096, 4096, 4096, 1);
    func_8001D470(8, 7, -13088, 0, 0, 4096, 4096, 4096, 11);
    func_8001D470(9, 7, 13088, 0, 128, 4096, 4096, 4096, 12);
    func_8001D470(2, 6, 0, 0, 128, 4096, 4096, 4096, 3);
    func_8001D470(1, 6, 0, 0, 0, 4096, 4096, 4096, 2);
    if ((u8)scratch[0x2E3] == 5) {
        func_8001D470(6, 10, 0, 0, 0, 4096, 4096, 4096, 30);
        func_8001D470(7, 10, 0, 0, 128, 4096, 4096, 4096, 31);
    }
    if (scratch[0x2E1] != 5) {
        func_8001D470(10, 8, 0, 0, 0, 4096, 4096, 4096, 13);
        func_8001D470(11, 8, 0, 0, 128, 4096, 4096, 4096, 14);
        if ((u8)scratch[0x2E5] == 1) func_8001D470(17, 9, 0, 0, 0, 4096, 4096, 4096, 15);
    } else {
        func_8001D470(10, 8, 0, 0, 0, 4096, 4096, 4096, 28);
        func_8001D470(11, 8, 0, 0, 128, 4096, 4096, 4096, 29);
    }
    base[0xABE1] = 1;
    if ((u8)scratch[0x2E1] == 5) {
        func_8001E138(72, 96, 48);
    } else {
        switch ((u8)scratch[0x2E3]) {
        case 0:
        case 4: func_8001E138(64, 96, 48); break;
        case 1:
        case 5: func_8001E138(64, 96, 40); break;
        case 2:
        case 3: func_8001E138(72, 96, 48); break;
        }
    }
    /* Three packet keys select existing byte-addressed objects. */
    {
        register u32 i __asm__("s1");
        func_8001F7C4();
        i = 0;
        do {
            u32 current = i & 255;
            register u8 mode __asm__("v0");
            u32 lastIndex;
            u32 fill16;
            u32 fill8;
            lastIndex = 2;
            fill8 = 8;
            fill16 = 16;
            if (current == 0) key = 40;
            else {
                u32 one = 1;
                if (current == one) key = 66;
                else key = 67;
            }
            packet = func_8001D004(key);
            mode = scratch[0x2E3];
            switch ((u32)mode & 255) {
            case 0:
                packet[2] = 0; packet[14] = 0; packet[26] = 0;
                if ((i & 255) == lastIndex) {packet[38] = 0; packet[50] = 0; packet[62] = 0;}
                break;
            case 2:
                packet[2] = fill16; packet[14] = fill16; packet[26] = fill16;
                if ((i & 255) == lastIndex) {packet[38] = fill16; packet[50] = fill16; packet[62] = fill16;}
                break;
            case 1:
            case 3:
            case 4:
            default:
                __asm__("" : : "r"(fill8));
                packet[2] = fill8; packet[14] = fill8; packet[26] = fill8;
                if ((i & 255) == lastIndex) {packet[38] = fill8; packet[50] = fill8; packet[62] = fill8;}
                break;
            }
            i++;
        } while ((i & 255) < 3);
    }
}
