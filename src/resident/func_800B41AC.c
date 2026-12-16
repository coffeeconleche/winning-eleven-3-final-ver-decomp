#include "common.h"

typedef struct {
    u16 half[7];
    u8 field14, field15, field16;
} PacketFields;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect display, screen;
    u8 interlace, rgb24, mode, pad;
} DisplayEnv;

extern PacketFields D_800F0F80;
extern DisplayEnv D_800F0FD8;
extern u16 D_8010CD80;
extern s32 func_800AE1B8(s32);
extern void *func_800AEB98(void *);
extern s32 func_800BB22C(void);
extern DisplayEnv *func_800AED64(DisplayEnv *);

void func_800B41AC(s16 first, s16 second, u32 flags, s8 parameter, u16 option)
{
    s32 mode;
    register u32 depth __asm__("$2");
    u32 limit;
    register s8 saved_parameter __asm__("$16");
    s8 input_parameter = parameter;
    s32 standard;
    register DisplayEnv *destination __asm__("$4");
    register u32 mask_result __asm__("$2");
    Rect *screen;
    register u32 bits __asm__("s2");
    register u32 original __asm__("s4") = flags;
    register PacketFields *packet __asm__("v0");
    register DisplayEnv *display __asm__("s0");

    /* Keep the two flag copies and the order of the input register moves. */
    __asm__("" : "=r"(original) : "0"(original));
    bits = original;
    mode = 0;
    __asm__("" : "=r"(input_parameter) : "0"(input_parameter), "r"(bits));
    saved_parameter = input_parameter;
    depth = (bits >> 4) & 3;
    limit = 3;
    /* Keep the compare constant separate from the helper argument. */
    __asm__ volatile("" : "=r"(limit) : "0"(limit), "r"(depth));
    if (depth == limit)
        mode = 3;
    func_800AE1B8(mode);

    packet = &D_800F0F80;
    packet->half[1] = 0;
    packet->half[0] = 0;
    packet->half[5] = 0;
    packet->half[4] = 0;
    packet->half[3] = 0;
    packet->half[2] = 0;
    packet->half[6] = 0;
    packet->field14 = saved_parameter;
    packet->field15 = 0;
    packet->field16 = 0;
    func_800AEB98((void *)((u32)packet - 8U));

    display = &D_800F0FD8;
    screen = &display->screen;
    display->display.x = 0;
    display->display.y = 0;
    display->display.w = first;
    display->display.h = second;
    display->screen.x = 0;
    screen->y = 0;
    screen->w = 0;
    screen->h = 0;
    standard = func_800BB22C();
    destination = display;
    if (standard == 1) {
        display->screen.y = 24;
        display->mode = standard;
    }
    mask_result = bits & 1;
    destination->interlace = mask_result;
    mask_result = original & 4;
    D_8010CD80 = mask_result;
    destination->rgb24 = option;
    func_800AED64(destination);
}
