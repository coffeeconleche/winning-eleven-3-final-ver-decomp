#include "common.h"

/* Forward the observed callback arguments and the callback's result word. */
typedef u32 (*ResidentCallback)(u32, u32);
extern ResidentCallback *D_800D4E74;

u32 func_800BA7FC(u32 arg0, u32 arg1)
{
    return D_800D4E74[5](arg0, arg1);
}
