#include "common.h"

typedef void (*TickCallback)(void);
typedef TickCallback (*SetCallback)(u32, TickCallback);

extern TickCallback D_800D4E94[];
extern volatile s32 D_800D4EB4;
extern volatile u32 *D_800D4EB8;
extern void func_800BAF48(TickCallback *, u32);
/* This call site supplies a selector and a callback. */
extern u32 installTickCallback(u32, TickCallback) __asm__("func_800BA768");
extern void func_800BAEB0(void);
extern TickCallback func_800BAF1C(u32, TickCallback);

SetCallback func_800BAE58(void)
{
    *D_800D4EB8 = 0x107;
    D_800D4EB4 = 0;
    func_800BAF48(D_800D4E94, 8);
    installTickCallback(0, func_800BAEB0);
    return func_800BAF1C;
}
