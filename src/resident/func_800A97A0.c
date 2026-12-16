#include "common.h"

extern s16 D_800E6AA0;
extern u16 D_800E6BD2;
extern u8 D_800E6BD8;
extern u32 D_800F0F2C;
extern u16 D_800F0F30, D_800F0F32;
extern volatile u16 D_800CE758[];

extern void func_800AB080(void);
extern void func_800C44A8(void *attributes);
extern void func_800AB240(s32 index);

void func_800A97A0(s32 input)
{
    u32 *mask;
    s32 index;
    volatile u16 *volume;
    u32 table;
    u16 right;

    D_800E6AA0 = input;
    func_800AB080();
    /* Address the attribute record via its mask word at offset four. */
    mask = &D_800F0F2C;
    __asm__("" : "=r"(mask) : "0"(mask));
    *mask = 3;
    index = (s16)input;
    *(u32 *)((u32)mask - 4U) = 0x400000U;
    /* Keep the voice mask store before the table address and index shift. */
    __asm__("");
    table = (u32)D_800CE758;
    __asm__("" : "=r"(table) : "0"(table));
    volume = (volatile u16 *)((u32)(index * 2) + table);
    D_800F0F30 = (u32)*volume << 7;
    /* Retail reads the table again after writing the left attribute. */
    right = (u32)*volume << 7;
    D_800F0F32 = right;
    D_800E6BD2 = right;
    func_800C44A8((void *)((u32)mask - 4U));
    if (D_800E6BD8 == 0) {
        func_800AB240(index);
    }
}
