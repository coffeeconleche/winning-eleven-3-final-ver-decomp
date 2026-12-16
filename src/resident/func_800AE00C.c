#include "common.h"

typedef struct {
    s16 clip[4];
    s16 offset[2];
    s16 window[4];
    u16 page;
    u8 dtd;
    u8 dfe;
} DrawEnv;

extern s32 (*D_800CEAC0)(const char *, ...);
extern char D_80014D84[], D_80014D9C[], D_80014DAC[];
extern char D_80014DC4[], D_80014DD0[], D_80014D5C[];

void func_800AE00C(DrawEnv *env)
{
    s32 page;

    /* Each callback can change the environment or replace the callback. */
    D_800CEAC0(D_80014D84, env->clip[0], env->clip[1], env->clip[2], env->clip[3]);
    D_800CEAC0(D_80014D9C, env->offset[0], env->offset[1]);
    D_800CEAC0(D_80014DAC, env->window[0], env->window[1], env->window[2], env->window[3]);
    D_800CEAC0(D_80014DC4, env->dtd);
    D_800CEAC0(D_80014DD0, env->dfe);

    /* Decode the texture page after the previous callback returns. */
    page = env->page;
    D_800CEAC0(D_80014D5C, (page >> 7) & 3, (page >> 5) & 3, (page << 6) & 0x7C0,
               ((page << 4) & 0x100) + ((page >> 2) & 0x200));
}
