#include "common.h"

extern s16 D_800E6A9A;
extern u16 D_800E6A90;
extern u32 D_800E6A94;
extern s16 D_800CE7B8[32];

void func_800AAB74(u32 command)
{
    /* The volatile register copy retains the leaf frame and separate low-halfword reads. */
    register volatile u32 raw __asm__("$3") = command;
    if ((u16)(command - 0xBE9U) < 0x7CFU) {
        register s32 index __asm__("$2");
        u32 offset;
        u32 encoded;
        register u32 table __asm__("$1");
        s32 in_range;

        encoded = (u16)raw;
        index = D_800E6A9A;
        encoded -= 0xBE8U;
        /* Keep the shift before the wrapped index update and table address setup. */
        offset = (u32)(index * 2);
        __asm__("" : : "r"(offset), "r"(encoded));
        ++index;
        D_800E6A9A = (s16)index;
        in_range = (s16)index < 0x20;
        __asm__("" : "=r"(in_range) : "0"(in_range), "m"(D_800E6A9A) : "$1");
        table = (u32)D_800CE7B8;
        __asm__("" : "=r"(table) : "0"(table));
        table += offset;
        __asm__("" : "=r"(table) : "0"(table));
        *(volatile s16 *)table = encoded;
        if (!in_range) {
            D_800E6A9A = 0;
        }
    } else if ((u16)(command - 0x13B9U) < 0x162U) {
        register u32 decoded __asm__("$2") = (u16)raw;
        __asm__("" : "=r"(decoded) : "0"(decoded));
        D_800E6A90 = decoded - 0xBE8U;
    } else if ((u16)(command - 0x17A1U) < 7U) {
        register u32 decoded __asm__("$2");
        /* Keep command decoding after the final range branch and its delay slot. */
        __asm__("" : : : "$2");
        decoded = (u16)raw;
        __asm__("" : "=r"(decoded) : "0"(decoded));
        D_800E6A94 = decoded - 0xBE8;
    }
}
