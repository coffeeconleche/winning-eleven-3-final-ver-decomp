#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

extern u8 *D_800EF8A8;
extern u16 D_800F1070, D_800F1072;
extern u8 *func_800B3578(void *, void *, u32, u32);

void func_800B3728(u8 *source, void *row, u32 selector)
{
    u8 *src = source;
    void *table = row;
    s32 flags;
    u32 mode = 0xE1000000U;
    register u32 value REG("v0");
    register u32 other REG("v1");
    u8 *out;

    u32 index = selector;

    flags = *(s32 *)src;
    if (flags < 0)
        return;

    /* The opcode high half is set in the sign-check delay slot. */
    mode |= 0x200;
    other = (s32)flags >> 17;
    other &= 0x180;
    value = (s32)flags >> 23;
    value &= 0x60;
    value |= mode;
    out = D_800EF8A8;
    KEEP(out);
    other |= value;
    *(u32 *)(out + 4) = other;
    value = src[12];
    out[8] = value;
    value = src[13];
    out[9] = value;
    value = (s32)flags >> 29;
    value &= 2;
    other = src[14];
    /* Store the command byte before the final color byte. */
    out[11] = 0x60 | value;
    out[10] = other;

    value = *(u16 *)(src + 4);
    other = D_800F1070;
    value += other;
    *(u16 *)(out + 12) = value;
    value = *(u16 *)(src + 6);
    other = D_800F1072;
    value += other;
    *(u16 *)(out + 14) = value;
    value = *(u16 *)(src + 8);
    index &= 0xFFFF;
    *(u16 *)(out + 16) = value;
    value = *(u16 *)(src + 10);
    *(u16 *)(out + 18) = value;
    D_800EF8A8 = func_800B3578(out, table, index, 4);
}
