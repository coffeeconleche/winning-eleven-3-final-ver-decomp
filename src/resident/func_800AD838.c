#include "common.h"

extern void func_800AE7E0(s16 *, u32 *);
extern s32 func_800ADAD8(s32, s32, s32, s32);

u32 func_800AD838(u32 *buffer, s32 mode, s32 flags, s32 x, s32 y, s32 width, s32 height)
{
    s16 request[4];

    request[0] = x;
    request[1] = y;
    request[3] = height;
    /* Other modes leave the native width slot untouched. */
    switch (mode) {
    case 0:
        request[2] = width / 4;
        break;
    case 1:
        request[2] = width / 2;
        break;
    case 2:
        request[2] = width;
        break;
    }
    func_800AE7E0(request, buffer);
    return (u16)func_800ADAD8(mode, flags, x, y);
}
