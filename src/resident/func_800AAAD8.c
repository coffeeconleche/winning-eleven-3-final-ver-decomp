#include "common.h"

extern u8 D_8010A5D6;
extern volatile u16 D_800E6B2A;
extern s16 D_800E6AA0;
extern s16 D_800CE758[];
extern u16 D_800E6B4C;
extern u16 D_800F0F30, D_800F0F32;
extern void func_800AAC6C(void);
extern void func_800C44A8(void *attributes);

void func_800AAAD8(void)
{
    register u32 next __asm__("$2");
    s32 idx;
    register u32 wide __asm__("$2");
    s32 narrowed;
    s32 limit;
    register s32 tableValue __asm__("$4");
    register s32 clamped __asm__("$2");
    s32 beforeLimit;
    u16 volume;
    register u16 *left __asm__("$4");
    u32 frameReservation[2];

    if (!D_8010A5D6) {
        func_800AAC6C();
        D_800E6B2A = 0;
    }

    /* Reserve the retail frame's unused 8 bytes. Their original purpose is unknown. */
    __asm__ __volatile__("" : "=m"(frameReservation));

    /* Advance the halfword counter and compare its signed value to the limit. */
    next = D_800E6B2A;
    idx = D_800E6AA0;
    next += 50;
    D_800E6B2A = next;
    wide = next << 16;
    __asm__("" : "=r"(wide), "=r"(idx) : "0"(wide), "1"(idx));
    limit = *(s16 *)((u32)D_800CE758 + (u32)idx * 2U);
    narrowed = (s32)wide >> 16;
    tableValue = limit;
    __asm__("" : "=r"(limit), "=r"(tableValue) : "0"(limit), "1"(tableValue), "r"(narrowed));
    beforeLimit = narrowed < limit * 128;
    if (!beforeLimit) {
        clamped = tableValue * 128;
        D_800E6B2A = clamped;
        D_800E6B4C = 0;
    }

    /* Both volume fields use the final counter snapshot. */
    volume = D_800E6B2A;
    left = &D_800F0F30;
    *left = volume;
    D_800F0F32 = volume;
    func_800C44A8((void *)((u32)left - 8));
}
