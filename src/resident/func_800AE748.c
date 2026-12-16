#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

typedef struct {
    s16 x, y, width, height;
} Rect;

typedef void (*GpuCommand)(Rect *, u32);

typedef struct {
    u32 first[2];
    s32 (*submit)(GpuCommand, Rect *, u32, u32);
    GpuCommand clear;
} SubmitTable;

extern void func_800AE59C(const char *name, const Rect *rect);
extern char D_80014F48[];
extern SubmitTable *D_800CEABC;

s32 func_800AE748(Rect *rect, u32 red, u32 green, u32 blue)
{
    Rect *area = rect;
    register u32 r __asm__("$18");
    register u32 g __asm__("$16");
    register u32 b __asm__("$17");
    register SubmitTable *table __asm__("$3");
    register const char *label __asm__("$4");
    register Rect *submitArea __asm__("$5");
    register const Rect *checkArea __asm__("$5");

    label = D_80014F48;
    KEEP(label);
    r = red;
    checkArea = area;
    g = green;
    b = blue;
    func_800AE59C(label, checkArea);

    submitArea = area;
    /* The command consumes the low byte of each color argument. */
    b = (b & 0xFF) << 16;
    g = (g & 0xFF) << 8;
    g |= 0x80000000U;
    b |= g;
    r &= 0xFF;
    table = D_800CEABC;
    return table->submit(table->clear, submitArea, 8, b | r);
}
