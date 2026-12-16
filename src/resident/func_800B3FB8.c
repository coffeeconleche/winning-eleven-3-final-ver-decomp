#include "common.h"

typedef struct {
    s32 flags;
    u16 x, y;
    u16 width, height;
    u16 texturePage;
    u8 u, v;
    s16 textureX, textureY;
    u8 red, green, blue;
} SpriteDescriptor;

typedef struct {
    u32 unknown;
    u32 *links;
    u32 baseIndex;
} OrderingRow;

extern u8 *D_800EF8A8;
extern u16 D_800F1070, D_800F1072;

void func_800B3FB8(const SpriteDescriptor *input, const OrderingRow *ordering, u32 index)
{
    const SpriteDescriptor *sprite = input;
    const OrderingRow *row = ordering;
    u32 flags = sprite->flags;
    u32 selector = index;
    u32 *packet;
    u32 packetAddress;

    if ((s32)flags < 0 || sprite->width == 0 || sprite->height == 0) {
        return;
    }
    /* Match the packet's store order, including descriptor fields read after stores. */
    {
        register u32 modeBase __asm__("$4") = 0xE1000200U;
        u32 modeBits;
        u32 addressMask = 0xFF0000U;
        u32 page;
        u32 y;
        register u32 x __asm__("$2");
        u32 modeExtra;
        u32 offsetX;
        u32 offsetY;
        register u32 blue __asm__("$6");
        u32 green;
        register u32 red __asm__("$9");

        /* Keep the upper mask word live until the other mode bits are ready. */
        __asm__("" : "=r"(addressMask) : "0"(addressMask));
        modeBits = (flags >> 17) & 0x180;
        modeBits |= modeBase;
        modeExtra = (flags >> 23) & 0x60;

        addressMask |= 0xFFFFU;
        page = sprite->texturePage;
        packet = (u32 *)D_800EF8A8;
        y = sprite->y;
        page &= 0x1F;
        page |= modeBits;
        page |= modeExtra;
        x = sprite->x;
        packetAddress = (u32)packet & addressMask;
        packet[1] = page;
        offsetX = D_800F1070;
        offsetY = D_800F1072;
        blue = sprite->blue;
        green = sprite->green;
        red = sprite->red;

        x += offsetX;
        y += offsetY;
        x &= 0xFFFF;
        y <<= 16;
        x |= y;
        packet[3] = x;
        {
            u32 command = flags >> 5;
            u32 dither;
            command &= 0x02000000U;
            dither = flags << 18;
            dither &= 0x01000000U;
            dither |= 0x64000000U;

            command |= dither;
            command |= blue << 16;
            command |= green << 8;
            command |= red;
            packet[2] = command;
        }
    }
    {
        u32 v = sprite->v;
        u32 uv = sprite->u;
        s32 textureY = sprite->textureY;
        register s32 textureX __asm__("$3");
        v <<= 8;
        uv |= v;
        uv |= (u32)textureY << 22;
        textureX = sprite->textureX;
        uv |= ((u32)textureX << 12) & 0x003F0000U;
        packet[4] = uv;
    }
    {
        u32 height = sprite->height;
        u32 width = sprite->width;
        height <<= 16;
        width |= height;
        packet[5] = width;
    }
    {
        register u32 offset __asm__("$3") = (selector & 0xFFFFU) << 2;
        u32 *link = (u32 *)((u32)row->links + offset - (row->baseIndex << 2));
        packet[0] = *link + 0x05000000U;
        *link = packetAddress;
        D_800EF8A8 = (u8 *)(packet + 6);
    }
}
