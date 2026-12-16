#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#else
#define MATCHING_PS1 0
#define REG(name)
#endif

typedef void (*Callback)(void);
extern void func_800B9A08(u32 request, u32 sector, u32 limit);
extern u32 D_8010CD4C, D_800E81D4, D_800F3560, D_800F0F68, D_800E7654;
extern u16 D_800E81CC;
extern Callback D_800EF8AC;
extern u32 D_800EF8B4;

void func_800B97C8(u32 flags, u32 sector, u32 limit, Callback callback, u32 context)
{
    register u32 state REG("$16") = flags;
    register Callback pending REG("$17") = callback;
    register u32 savedContext REG("$18") = context;
    /* The request setter receives the original second and third arguments. */
    func_800B9A08(1, sector, limit);
    D_8010CD4C = 0;
    D_800EF8AC = pending;
    D_800E81D4 = state & 1;
    D_800F3560 = 0;
    D_800F0F68 = 0;
    D_800E81CC = 0;
    D_800E7654 = 0;
    D_800EF8B4 = savedContext;
}
