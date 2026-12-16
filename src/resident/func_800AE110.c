#include "common.h"

typedef s32 (*DisplayLog)(const char *format, ...);

extern DisplayLog D_800CEAC0;
extern const char D_80014DDC[], D_80014DF8[];

typedef struct {
    s16 display[4];
    s16 screen[4];
    u8 interlaced;
    u8 rgb24;
} DisplaySettings;

void func_800AE110(const DisplaySettings *settings)
{
    /* Each callback can update the descriptor or select another callback. */
    {
        s32 first = settings->display[0];
        s32 second = settings->display[1];
        s32 third = settings->display[2];
        s32 fourth = settings->display[3];
        DisplayLog log = D_800CEAC0;
        log(D_80014DDC, first, second, third, fourth);
    }
    {
        s32 first = settings->screen[0];
        s32 second = settings->screen[1];
        s32 third = settings->screen[2];
        s32 fourth = settings->screen[3];
        DisplayLog log = D_800CEAC0;
        log(D_80014DF8, first, second, third, fourth);
    }
    /* The two one-value formats share page 0x80010000. Separating the low
     * displacements lets the compiler put each in its call's delay slot. */
    {
        s32 value = settings->interlaced;
        DisplayLog log;
        u32 format;
        log = D_800CEAC0;
        __asm__("" : "=r"(log) : "0"(log), "r"(value) : "$4");
        format = 0x80010000U;
        __asm__("" : "=r"(format) : "0"(format));
        log((const char *)(format + 0x4E14), value);
    }
    {
        s32 value = settings->rgb24;
        DisplayLog log;
        u32 format;
        log = D_800CEAC0;
        __asm__("" : "=r"(log) : "0"(log), "r"(value) : "$4");
        format = 0x80010000U;
        __asm__("" : "=r"(format) : "0"(format));
        log((const char *)(format + 0x4E20), value);
    }
}
