#include "common.h"

typedef struct {
    s16 x, y, width, height;
} Rect;

typedef union {
    Rect rect;
    u32 words[2];
} Request;

typedef struct {
    u32 reserved[2];
    s32 (*submit)(u32, void *, u32, u32);
    u32 reserved2[3];
    u32 channel;
} GpuCommands;

extern GpuCommands *D_800CEABC;
extern u32 D_800CEB64[];
extern const char D_80014F6C[];
extern void func_800AE59C(const char *, const Rect *);

s32 func_800AE8A0(Request *request, u32 x, u32 y)
{
    register u32 *packet __asm__("$3");
    register u32 first __asm__("$5");
    GpuCommands *commands;
    u32 upper;
    register u32 lower __asm__("$4");
    u32 packed;
    void *start;
    u32 size;
    s32 result;

    func_800AE59C(D_80014F6C, &request->rect);
    /* The diagnostic callback may have changed the rectangle. */
    if (request->rect.width == 0)
        return -1;

    if (request->rect.height != 0)
        goto submit;
    result = -1;
    goto done;

submit:
    upper = y << 16;
    packet = D_800CEB64;
    __asm__ volatile("" : : "r"(packet));
    lower = (u16)x;
    packed = upper | lower;
    first = request->words[0];
    commands = D_800CEABC;
    size = 0x14;
    packet[1] = packed;
    packet[0] = first;
    packed = request->words[1];
    start = (void *)((u32)packet - 8);
    packet[2] = packed;
    result = commands->submit(commands->channel, start, size, 0);
done:
    return result;
}
