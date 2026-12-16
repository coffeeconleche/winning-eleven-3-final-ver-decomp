#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))
#define FENCE() __asm__ volatile("" : : : "memory")

#define H(p, off) (*(u16 *)((p) + (off)))
#define W(p, off) (*(u32 *)((p) + (off)))

/* Native entry ABI: a0 is the packet cursor, a1 is the descriptor,
 * and t0-t3 are four vertex pointers. The advanced cursor returns in a0. */
void func_800B3408(u8 *cursor, const u8 *descriptor)
{
    register u8 *out REG("$4") = cursor;
    register const u8 *p0 REG("$8"), *p1 REG("$9"), *p2 REG("$10"), *p3 REG("$11");
    register u32 high REG("$12");
    register u32 uv0 REG("$13"), uv1 REG("$14"), uv2 REG("$15"), uv3 REG("$24");

    /* Capture incoming registers with output-only operands. */
    __asm__("" : "=r"(p0), "=r"(p1), "=r"(p2), "=r"(p3), "=r"(out) : "4"(out));
    high = H(descriptor, 0xC);
    uv0 = H(p0, 8);
    high <<= 16;
    KEEP(high);
    uv0 += high;
    high = H(descriptor, 0xE);
    uv1 = H(p1, 8);
    high <<= 16;
    KEEP(high);
    uv1 += high;
    __asm__ volatile("" : : "r"(uv1) : "memory");
    uv2 = H(p2, 8);
    uv3 = H(p3, 8);
    high = W(descriptor, 0x10);
    W(out, 0xC) = uv0;
    W(out, 0x14) = uv1;
    W(out, 0x1C) = uv2;
    W(out, 0x24) = uv3;
    W(out, 4) = high;
    {
        register u32 a REG("$12"), b REG("$13"), c REG("$14"), d REG("$15");
        a = W(p0, 0x10);
        b = W(p1, 0x10);
        c = W(p2, 0x10);
        d = W(p3, 0x10);
        W(out, 8) = a;
        W(out, 0x10) = b;
        W(out, 0x18) = c;
        W(out, 0x20) = d;
    }
    FENCE();
    {
        register u32 *bucket REG("$12") = *(u32 **)(descriptor + 0x14);
        register u32 link REG("$25") = (u32)(unsigned long)out;
        register u32 tag REG("$24");
        register u32 count REG("$14");

        USE(bucket);
        link <<= 8;
        link >>= 8;
        tag = *bucket;
        USE(tag);
        *bucket = link;
        FENCE();
        count = 0x9000000;
        tag |= count;
        W(out, 0) = tag;
    }
    out += 0x28;
    __asm__ volatile(".Lquad_return:" : : "r"(out) : "memory");
}
