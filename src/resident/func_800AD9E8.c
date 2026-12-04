#include "common.h"

typedef struct {
    s16 x, y, width, height;
    s16 offset_x, offset_y;
    s16 window[4];
    s16 mode;
    u8 enabled;
    u8 fits;
    u8 reserved[4];
} DisplayEnvironment;

extern s32 func_800BB22C(void);

DisplayEnvironment *func_800AD9E8(DisplayEnvironment *env, s32 x, s32 y, s32 width, s32 height)
{
    s32 standard = func_800BB22C();

    env->x = x;
    env->y = y;
    env->width = width;
    env->window[0] = 0;
    env->window[1] = 0;
    env->window[2] = 0;
    env->window[3] = 0;
    env->reserved[1] = 0;
    env->reserved[2] = 0;
    env->reserved[3] = 0;
    env->enabled = 1;
    env->height = height;
    /* Fit is tested with the full signed height before returning the view. */
    if (standard) {
        env->fits = height < 0x121;
    } else {
        env->fits = height < 0x101;
    }
    env->offset_x = x;
    env->offset_y = y;
    env->mode = 10;
    env->reserved[0] = 0;
    return env;
}
