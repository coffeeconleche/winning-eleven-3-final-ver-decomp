#include "common.h"

extern u8 D_8010A5B2, D_8010A5A8[], D_800FF748[];
extern s16 D_8010A5A2;
extern u8 D_800C6B48[], D_800C6B49[];
extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
/* Partial guest packet access view; no local instance is allocated. */
typedef struct {
    u8 prefix00[1]; u8 byte01;
    u8 gap02[1]; u8 byte03; u8 byte04;
    u8 gap05[5]; u8 byte0A;
    u8 gap0B[11]; u8 byte16;
    u8 gap17[15]; u8 byte26;
    u8 gap27[1]; u8 byte28;
    u8 gap29[5]; u8 byte2E;
    u8 gap2F[3]; u8 byte32;
    u8 gap33[1]; u8 byte34;
    u8 gap35[5]; u8 byte3A;
} PacketView;

/* Consumed MIPS views; historical helper names and APIs are provisional. */
extern PacketView *func_8001D004(u16);
extern u32 func_800219F4(u8 *, u32, u32);
extern void func_80020C14(void), func_80072904(void), func_8004F25C(void);
extern void func_8004ED68(u32), func_80020AB4(void);

#define SCRATCH(address) (*(u8 *)(address))

void func_800204D8(void)
{
    u8 *state;
    u8 *settings;
    u8 *scratch = (u8 *)0x1F800000;
    PacketView *packet;
    u8 *walk;
    s32 i;
    u8 value;
    u8 initial_flags;
    s32 initial_y;
    u32 initial_layer;
    s32 initial_selected;

    initial_flags = D_8010A5B2;
    __asm__("" : "=r"(initial_flags) : "0"(initial_flags));
    initial_y = -98;
    initial_layer = 6;
    initial_selected = 0;
    /* Actual later call arguments: retain their known signed/byte ranges. */
    __asm__("" : : "r"(initial_y), "r"(initial_layer));
    state = D_800FF748;
    settings = D_8010A5A8;
    /* Keep the real settings pointer symbolic for byte/stack alias analysis. */
    __asm__("" : : "r"(settings));
    /* Separate the consumed state view without pinning its hardware lifetime. */
    __asm__("" : "=r"(state) : "0"(state));
    func_8001CEE0(43, 3, 0, -138, (s16)initial_y, (u8)initial_layer,
        ({ __asm__(""); 0; }),
        ({
            if (initial_flags & 0x10)
                initial_selected = SCRATCH(0x1F8002E1) != 5;
            initial_selected;
        }));
    func_8001CEE0(44, 2, 0, -2, 78, (u8)initial_layer, 0, D_8010A5B2 & 3);
    func_8001CEE0(42, 5, 0, 104, (s16)initial_y, (u8)initial_layer, 0, ({ s32 selected = 0; if (D_8010A5B2 & 8) selected = SCRATCH(0x1F8002E1) != 5; selected; }));
    func_8001CEE0(45, 6, 0, 8, 0, 7, 0, (D_8010A5B2 & 4) || SCRATCH(0x1F8002E1) == 5);
    packet = func_8001D004(6);
    if (scratch[0x2E1] == 5) packet->byte16 = 91;
    else packet->byte16 = 8;
    {
        u32 flags = settings[10];
        func_8001CEE0(46, 44, 0, 8, 0, 6, 0, ({ s32 selected = 0; if ((flags & 4) || scratch[0x2E1] == 5) selected = 1; selected; }));
    }
    packet = func_8001D004(44);
    if (scratch[0x2E1] == 5) packet->byte16 = 91;
    else packet->byte16 = 89;
    func_8001CEE0(47, 0, 0, 8, 0, 6, 0, 1);
    {
        u32 mode = scratch[0x2E1];
        func_8001CEE0(48, 1, 0, 8, 0, 6, 0, mode != 5);
    }
    i = 0;
    do {
        packet = func_8001D004((u16)i);
        if (settings[10] & 0x20) {
            u32 colorWord = 208;
            packet->byte28 = colorWord;
            colorWord = 224;
            packet->byte26 = 16;
            packet->byte34 = colorWord;
            packet->byte32 = 16;
        } else {
            packet->byte28 = 200;
            packet->byte26 = 8;
            packet->byte34 = 200;
            packet->byte32 = 8;
        }
        ++i;
        packet->byte2E = 91;
        packet->byte3A = 91;
    } while (i < 2);
    {
        u32 flags = settings[10];
        func_8001CEE0(49, 39, 0x60000000, 8, 0, 6, 0, ({ s32 selected = 0; if ((flags & 4) || scratch[0x2E1] == 5) selected = 1; selected; }));
    }
    packet = func_8001D004(39);
    if (scratch[0x2E1] == 5) {
        packet->byte16 = 91;
        packet->byte2E = 91;
    } else {
        packet->byte16 = 89;
        packet->byte2E = 89;
    }
    func_8001CEE0(50, 7, 0, 8, 0, 6, 0, 1);
    func_8001CEE0(51, 8, 0, 8, 0, 6, 0, 1);
    {
        u32 rawMode = *(u8 *)(scratch + 0x298);
        D_8010A5A2 = 0;
        if (rawMode == 3) {
            i = 45;
            walk = state + 1800;
            do {
                walk[0x5DC4] = 0;
                ++i;
                walk += 40;
            } while (i < 52);
        }
    }
    func_8001CEE0(52, 37, 0, 0, 0, 6, 0, 1);
    func_8001CEE0(53, 38, 0, 0, 0, 6, 0, 1);
    packet = func_8001D004(37);
    packet->byte0A = D_800C6B48[scratch[0x2E2] * 2];
    packet = func_8001D004(38);
    value = D_800C6B49[scratch[0x2E2] * 2];
    packet->byte04 = 40;
    packet->byte0A = value;
    switch (scratch[0x2E2]) {
    case 0:
    case 1:
    case 4:
        ((u8 *)((u32)scratch | scratch[0x2E0]))[0x244] = 2;
        {
            u32 otherSide = scratch[0x2E0];
            u8 *sidePointer;
            sidePointer = scratch + (otherSide ^ 1U);
            sidePointer[0x244] = 13;
        }
        break;
    case 3:
        packet->byte04 = 72;
    case 2: {
        u32 sideValue = scratch[0x2E0] * 11 + 2;
        scratch[0x245] = sideValue;
        scratch[0x244] = sideValue;
        break;
    }
    }
    packet = func_8001D004(3);
    i = 0;
    do {
        u8 *sideBase = scratch + i;
        func_800219F4((u8 *)packet + ((scratch[0x2E0] ^ i) * 12), sideBase[0x2DD], 0);
        ++i;
    } while (i < 2);
    packet = func_8001D004(5);
    packet->byte03 = scratch[0x2DF] * 40;
    func_80020C14();
    func_80072904();
    packet = func_8001D004(7);
    packet->byte01 = 0;
    packet = func_8001D004(8);
    packet->byte01 = 0;
    func_8004F25C();
    func_8004ED68(0);
    func_8004ED68(1);
    func_80020AB4();
}
