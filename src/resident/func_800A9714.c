#include "common.h"

extern s16 D_800E6AA0;
extern u16 D_800E6BD2;
extern u32 D_800F0F2C;
extern u16 D_800F0F30, D_800F0F32;
extern volatile u16 D_800CE758[];

extern void func_800AB080(void);
extern void func_800C44A8(void *attributes);

void func_800A9714(s32 input)
{
    u32 *mask;
    s32 index;
    volatile u16 *volume;
    u32 table;
    u16 right;

    D_800E6AA0 = input;
    func_800AB080();
    /* This pointer names the mask word at offset four in the attribute record. */
    mask = &D_800F0F2C;
    __asm__("" : "=r"(mask) : "0"(mask));
    *mask = 3;
    index = (s16)input;
    *(u32 *)((u32)mask - 4U) = 0x400000U;
    /* Preserve the address setup after the write to the record base. */
    __asm__("");
    table = (u32)D_800CE758;
    volume = (volatile u16 *)((u32)(index * 2) + table);
    D_800F0F30 = (u32)*volume << 7;
    /* The right channel uses a fresh lookup of the same halfword. */
    right = (u32)*volume << 7;
    D_800F0F32 = right;
    D_800E6BD2 = right;
    func_800C44A8((void *)((u32)mask - 4U));
}
