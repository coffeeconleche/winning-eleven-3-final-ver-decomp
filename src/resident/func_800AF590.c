typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    s16 x, y, w, h;
    s16 dx, dy;
    u8 settings[8];
    u16 page;
    u8 mode, depth;
    u8 fill, red, green, blue;
} DrawSettings;

typedef union {
    struct {
        s16 x, y, w, h;
    } rect;
    u32 words[2];
} Rectangle;

extern s16 D_800CEAC8;
extern s16 D_800CEACA;
/* The clipping code reads signed limits and then their raw halfwords. */
extern u16 LastWidth __asm__("D_800CEAC8");
extern u16 LastHeight __asm__("D_800CEACA");
extern u32 func_800AF820(s16, s16);
extern u32 func_800AF8B8(s16, s16);
extern u32 func_800AF950(s16, s16);
extern u32 func_800AF800(u8, u8, u16);
extern u32 func_800AF96C(u8 *);

void func_800AF590(u32 *packetArg, DrawSettings *settingsArg)
{
    Rectangle fill;
    int length;
    DrawSettings *settings = settingsArg;
    u32 *packet = packetArg;

    /* The input pointers are full words. The coordinate helpers take signed halfwords. */
    packet[1] = func_800AF820(settings->x, settings->y);
    packet[2] = func_800AF8B8(settings->w + settings->x - 1,
                            settings->y + settings->h - 1);
    packet[3] = func_800AF950(settings->dx, settings->dy);
    packet[4] = func_800AF800(settings->depth, settings->mode, settings->page);
    packet[5] = func_800AF96C(settings->settings);
    packet[6] = 0xE6000000;
    length = 7;
    if (settings->fill) {
        u32 rawWidth;
        int width;
        register u32 shiftedWidth __asm__("v0");
        register int height __asm__("v1");
        register u32 rawHeight __asm__("a0");
        register int clippedWidth __asm__("v0");
        register int clippedHeight __asm__("v0");
        u16 rawX;

        fill.rect.x = settings->x;
        fill.rect.y = settings->y;
        rawWidth = (u16)settings->w;
        fill.rect.w = rawWidth;
        {
            register u16 initialHeight __asm__("v0") = (u16)settings->h;
            fill.rect.h = initialHeight;
        }

        shiftedWidth = rawWidth << 16;
        width = (int)shiftedWidth >> 16;
        clippedWidth = 0;
        if (width >= 0) {
            int last = D_800CEAC8 - 1;
            int over;
            u16 bits;
            over = last < width;
            bits = LastWidth;
            if (over)
                clippedWidth = bits - 1;
            else
                clippedWidth = rawWidth;
        }

        height = fill.rect.h;
        rawHeight = *(volatile u16 *)&fill.rect.h;
        fill.rect.w = clippedWidth;

        if (height >= 0) {
            int last = D_800CEACA - 1;
            int over;
            u16 bits;
            over = last < height;
            bits = LastHeight;
            if (over)
                clippedHeight = bits - 1;
            else
                clippedHeight = rawHeight;
        } else {
            clippedHeight = 0;
        }
        rawX = (u16)fill.rect.x;
        fill.rect.h = clippedHeight;

        if ((rawX & 63) || (fill.rect.w & 63)) {
            u32 colorOffset = (u32)(length++ * 4);
            u32 positionOffset = (u32)(length++ * 4);
            u32 sizeOffset = (u32)(length++ * 4);

            u32 dx = (u16)settings->dx;
            u32 *colorAddress = (u32 *)(colorOffset + (u32)packet);
            u16 adjustedX;
            adjustedX = rawX - dx;
            fill.rect.x = adjustedX;
            fill.rect.y -= settings->dy;
            {
                u32 blue = (u32)settings->blue << 16;
                u32 greenWord = ((u32)settings->green << 8) | 0x60000000;
                *colorAddress = blue | greenWord | settings->red;
            }
            *(u32 *)(positionOffset + (u32)packet) = fill.words[0];
            *(u32 *)(sizeOffset + (u32)packet) = fill.words[1];
        } else {
            u32 offset = (u32)(length++ * 4);
            u32 posOffset = (u32)(length++ * 4);
            u32 sizeOffset = (u32)(length++ * 4);
            offset += (u32)packet;
            /* Keep the packet address ready before constructing the color word. */
            __asm__("" : "=r"(offset) : "0"(offset));
            {
                register u32 blue __asm__("v0") = (u32)settings->blue << 16;
                register u32 greenWord __asm__("v1") = ((u32)settings->green << 8) | 0x02000000;
                *(u32 *)offset = blue | greenWord | settings->red;
            }
            *(u32 *)(posOffset + (u32)packet) = fill.words[0];
            *(u32 *)(sizeOffset + (u32)packet) = fill.words[1];
        }
    }
    ((u8 *)packet)[3] = length - 1;
}
