#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

extern s16 D_8010CD80, D_8010CD54;
extern u16 D_800EF868[], D_800E7800[], D_800E789C[];
extern u16 D_800F0F80[], D_800F1070, D_800F1072;

extern void func_800AEB98(void *);
extern void func_800B47A8(u32, u32);

void func_800B4698(void)
{
    if (D_8010CD80 != 0) {
        register const u16 *base REG("a2") = D_800EF868;
        s32 index;
        register u32 count REG("v0");
        u32 adjustment;
        u16 *out;
        u8 *packet;

        KEEP(base);
        index = D_8010CD54;
        count = base[0];
        adjustment = D_800E7800[index];
#ifdef __mips__
        /* Delay setup of the packet view until after the table load. */
        __asm__ volatile("" : : "r"(adjustment) : "a1");
#endif
        out = D_800F0F80;
        KEEP(out);
        /* Clear saved offsets before publishing the new packet fields. */
        D_800F1072 = 0;
        D_800F1070 = 0;
        __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
        count += adjustment;
        out[0] = count;
        count = base[1];
        USE(count);
        {
            u32 correction = D_800E789C[index];
            USE(correction);
            packet = (u8 *)((unsigned long)out - 8);
            count += correction;
        }
        out[1] = count;
        func_800AEB98(packet);
    } else {
        const u16 *xs = D_800E7800;
        const u16 *ys;
        register const u16 *base REG("s0") = D_800EF868;
        s32 index;
        s32 x0;
        register s32 dx REG("v0"), y0;
        register s32 x, dy, y REG("s0");

        __asm__("" : "=r"(xs), "=r"(base) : "0"(xs), "1"(base));
        index = D_8010CD54;
        x0 = (s16)base[0];
        /* Here the index selects entry 1 only when it is zero. */
        if (!index)
            ++xs;
        dx = (s16)*xs;
        ys = D_800E789C;
        x = x0 + dx;
        y0 = (s16)base[1];
        if (!index)
            ++ys;
        dy = (s16)*ys;
        y = y0 + dy;
        func_800B47A8(x, y);
        D_800F1070 = x;
        D_800F1072 = y;
    }
}
