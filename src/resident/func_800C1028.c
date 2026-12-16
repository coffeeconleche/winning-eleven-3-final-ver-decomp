#include "common.h"

extern volatile u8 D_8010A3F0[];
extern volatile u32 D_800D50FC;
extern s16 D_800D5100;

extern void func_800C3E18(s32);
extern void func_800C3DB8(u32);
extern void func_800C3F88(s32);
extern u32 func_800C3E48(const void *, u32);

s32 func_800C1028(void *destination, u32 size, s32 request)
{
    s32 index;
    s32 active;
    u32 transfer;
    u32 byteOffset;

    if ((u16)request >= 0x11) {
        goto reject;
    }
    {
        u32 shifted = (u32)request << 16;
        index = (s32)shifted >> 16;
    }
    /* Keep the signed index available before loading the shared address page. */
    __asm__("" : "=r"(index) : "0"(index) : "$3");
    /* D_8010A3F0 is 0x5C10 bytes below the 0x80110000 page. */
    {
        register u32 statePage __asm__("$3") = 0x80110000U;
        __asm__("" : "=r"(statePage) : "0"(statePage));
        statePage += (u32)index;
        if (*(volatile u8 *)(statePage - 0x5C10) != 2) {
            goto reject;
        }
    }
    byteOffset = (u32)index * 4U;
    if (D_800D50FC == 0) {
        u32 pending;
        /* D_8010CD98 and D_8010CDE0 share the same page. */
        u32 pendingPage = 0x80110000U;
        __asm__("" : "=r"(pendingPage) : "0"(pendingPage));
        pendingPage += byteOffset;
        pending = *(u32 *)(pendingPage - 0x3268);
        D_800D5100 = request;
        D_800D50FC = pending;
        func_800C3E18(0);
        {
            register u32 positionPage __asm__("$4") = 0x80110000U;
            __asm__("" : "=r"(positionPage) : "0"(positionPage));
            positionPage += byteOffset;
            func_800C3DB8(*(u32 *)(positionPage - 0x3220));
        }
    }
    /* The startup callbacks can change the active request and transfer size. */
    active = D_800D5100;
    transfer = size;
    if (active != index) {
    reject:
        func_800C3F88(0);
        return -1;
    }

    {
        u32 pending = D_800D50FC;
        if (pending < transfer) {
            transfer = pending;
        }
    }
    func_800C3F88(1);
    func_800C3E48(destination, transfer);
    {
        u32 remaining = D_800D50FC - transfer;
        D_800D50FC = remaining;
        if (remaining != 0) {
            return -2;
        }
    }
    D_800D5100 = -1;
    D_800D50FC = 0;
    D_8010A3F0[active] = 1;
    return active;
}
