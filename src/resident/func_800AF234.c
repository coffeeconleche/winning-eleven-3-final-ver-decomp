#include "common.h"

typedef struct {
    u8 prefix[3];
    u8 count;
    u32 first, last;
} DrawingAreaPacket;

typedef struct {
    u16 x, y, width, height;
} DrawingArea;

extern u32 func_800AF820(s32, s32);
extern u32 func_800AF8B8(s32, s32);

void func_800AF234(DrawingAreaPacket *packet, DrawingArea *area)
{
    packet->count = 2;
    packet->first = func_800AF820((s16)area->x, (s16)area->y);
    /* The first helper and store precede all four halfword reloads. */
    packet->last = func_800AF8B8((s16)(area->x + area->width - 1),
                                (s16)(area->y + area->height - 1));
}
