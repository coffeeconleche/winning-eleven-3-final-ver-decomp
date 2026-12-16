#include "common.h"

/* Forward the observed callback arguments and the callback's result word. */
typedef u32 (*ResidentCallback)(u32, u32);
extern ResidentCallback *D_800D4E74;

u32 func_800BA7C8(u32 argument)
{
    return D_800D4E74[5](4, argument);
}
