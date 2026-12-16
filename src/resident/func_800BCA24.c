#include "common.h"

typedef void (*Callback)(void);

extern volatile u32 D_800D4F60;
extern Callback volatile D_800D4F54;

void func_800BCA24(void)
{
    if (D_800D4F60 == 0) {
        D_800D4F60 = 1;
    } else {
        Callback callback = D_800D4F54;

        /* The callback observes the cleared flag. */
        D_800D4F60 = 0;
        callback();
    }
}
