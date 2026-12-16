#include "common.h"

extern u8 D_800C6DA8[];
extern u8 D_800C6DB8[];
extern u8 D_800C6DC0[];
extern u8 D_800C6DE4[];
extern u8 D_800C6E34[];
extern u8 D_800C6E54[];
extern u8 D_800C6E90[];
extern u8 D_800C6EA8[];
extern u8 D_800C6EB0[];
extern u8 D_800C6EB8[];
extern u8 D_800C6EC0[];
extern u8 D_800C6F58[];
extern u8 D_800C7018[];
extern u8 D_800C703C[];
extern u8 D_800C7074[];
extern u8 D_800C707C[];
extern u8 D_800C708C[];
extern u8 D_800C7094[];
extern u8 D_800C709C[];
extern u8 D_800C70A4[];
extern u8 D_800C70AC[];
extern u8 D_800C70C0[];
extern u8 D_800C70C8[];
extern u8 D_800C70D0[];
extern u8 D_800C7118[];
extern u8 D_800C71B4[];
extern u8 D_800C71BC[];
extern u8 D_800C71C4[];
extern u8 D_800C71CC[];
extern u8 D_800C71D4[];
extern u8 D_800C71DC[];
extern u8 D_800C71E4[];
extern u8 D_800C7210[];
extern u8 D_800C7278[];
extern u8 D_800C72F0[];
extern u8 D_800C73C8[];
extern u8 D_800C7458[];
extern u8 D_800C7500[];
extern u8 D_800C7578[];
extern u8 D_800C75D4[];
extern u8 D_800C76AC[];
extern u8 D_800C7744[];
extern u8 D_800C774C[];
extern u8 D_800C779C[];
extern u8 D_800C782C[];
extern u8 D_800C7964[];
extern u8 D_800C79DC[];
extern u8 D_800C7A68[];
extern u8 D_800C7A70[];
extern u8 D_800C7AE4[];
extern u8 D_800C7B74[];

/* Native resident data addresses; these symbols do not declare table bounds. */
u8 *func_8004E6D4(u32 key, u32 index)
{
    switch ((u8)key) {
    case 0x58:
        if ((u8)index >= 6U) index = 5;
        return (u8 *)((u8)index * 6U + (u32)D_800C6DC0);
    case 0x56:
        return D_800C6DB8;
    case 0x10:
        return D_800C6EA8;
    case 0x28:
        return D_800C6EB0;
    case 0x12:
        return D_800C6EB8;
    case 0xF:
        return D_800C70A4;
    case 0xA:
        if ((u8)index >= 3U) index = 2;
        return (u8 *)((u8)index * 6U + (u32)D_800C6DE4);
    case 0xC:
        if ((u8)index >= 5U) index = 4;
        return (u8 *)((u8)index * 6U + (u32)D_800C6E34);
    case 0x6:
        return (u8 *)((u8)index * 6U + (u32)D_800C6E54);
    case 0x8:
        if ((u8)index >= 4U) index = 3;
        return (u8 *)((u8)index * 6U + (u32)D_800C6E90);
    case 0x1D:
        if ((u8)index >= 0xCU) index = 0xB;
        return (u8 *)((u8)index * 6U + (u32)D_800C6EC0);
    case 0x1E:
        if ((u8)index >= 0xCU) index = 0xB;
        return (u8 *)((u8)index * 6U + (u32)D_800C70D0);
    case 0x18:
        return (u8 *)((u8)index * 6U + (u32)D_800C6F58);
    case 0xB:
        if ((u8)index >= 6U) index = 5;
        return (u8 *)((u8)index * 6U + (u32)D_800C7018);
    case 0x20:
        if ((u8)index >= 9U) index = 8;
        return (u8 *)((u8)index * 6U + (u32)D_800C703C);
    case 0x24:
        return D_800C7074;
    case 0x2B:
        return D_800C707C;
    case 0x2C:
        return D_800C708C;
    case 0x2D:
        return D_800C7094;
    case 0x2E:
        return D_800C709C;
    case 0x13:
        if ((u8)index >= 3U) index = 2;
        return (u8 *)((u8)index * 6U + (u32)D_800C70AC);
    case 0x31:
        return D_800C70C0;
    case 0x32:
        return D_800C70C8;
    case 0x4C:
        return (u8 *)((u8)index * 6U + (u32)D_800C7118);
    case 0x4D:
        return D_800C71B4;
    case 0x53:
        return D_800C71BC;
    case 0x1C:
        return D_800C71C4;
    case 0x23:
        return D_800C71CC;
    case 0x54:
        return D_800C71D4;
    case 0x5B:
        return D_800C71DC;
    case 0x5C:
        return (u8 *)((u8)index * 6U + (u32)D_800C71E4);
    case 0x5D:
        return (u8 *)((u8)index * 6U + (u32)D_800C7210);
    case 0x5F:
        return (u8 *)((u8)index * 6U + (u32)D_800C7278);
    case 0x60:
        return (u8 *)((u8)index * 6U + (u32)D_800C72F0);
    case 0x62:
        return (u8 *)((u8)index * 6U + (u32)D_800C7458);
    case 0x71:
        return (u8 *)((u8)index * 6U + (u32)D_800C7500);
    case 0x63:
        if ((u8)index < 0xAU) index = 0;
        else index -= 9;
        return (u8 *)((u8)index * 6U + (u32)D_800C7578);
    case 0x67:
        return (u8 *)((u8)index * 6U + (u32)D_800C75D4);
    case 0x68:
        if ((u8)index >= 0x19U) index = 0x18;
        return (u8 *)((u8)index * 6U + (u32)D_800C76AC);
    case 0x6A:
        return D_800C7744;
    case 0x6B:
        if ((u8)index >= 0x16U) {
            index = 0xC;
        } else {
            if ((u8)index < 9U) index = 0;
            else index -= 9;
        }
        return (u8 *)((u8)index * 6U + (u32)D_800C774C);
    case 0x69:
        return (u8 *)((u8)index * 6U + (u32)D_800C782C);
    case 0x6F:
        return (u8 *)((u8)index * 6U + (u32)D_800C779C);
    case 0x70:
        if ((u8)index >= 0x14U) index = 0x13;
        return (u8 *)((u8)index * 6U + (u32)D_800C7964);
    case 0x61:
        return (u8 *)((u8)index * 6U + (u32)D_800C73C8);
    case 0x72:
        return (u8 *)((u8)index * 6U + (u32)D_800C79DC);
    case 0x6D:
        return (u8 *)((u8)index * 6U + (u32)D_800C7A70);
    case 0x6E:
        return (u8 *)((u8)index * 6U + (u32)D_800C7AE4);
    case 0x73:
        if ((u32)(u8)index < 0xDU) {
            return D_800C7A68;
        }
    case 0x77:
        return D_800C7B74;
    default:
        return D_800C6DA8;
    }
}
