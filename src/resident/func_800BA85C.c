#include "common.h"

/* Forward the observed callback arguments and the callback's result word. */
typedef u32 (*ResidentCallback)(u32, u32, u32, u32);
extern ResidentCallback *D_800D4E74;

u32 func_800BA85C(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    return D_800D4E74[6](arg0, arg1, arg2, arg3);
}
