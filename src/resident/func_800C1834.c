#include "common.h"

typedef struct {
    u8 prefix[0x1A6];
    volatile u16 address;
    u16 unused;
    volatile u16 status;
} TransferRegisters;

extern TransferRegisters *D_800D558C;
extern volatile u32 *D_800D5590, *D_800D5594, *D_800D5598;
extern u32 D_800D55DC;
extern void func_800C1E10(void);
extern void func_800C1DE8(void);

void func_800C1834(u32 source, u32 address, u32 blockCount)
{
    TransferRegisters *registers;
    volatile u32 *control;
    u32 start;

    D_800D558C->address = address;
    func_800C1E10();
    registers = D_800D558C;
    registers->status = registers->status | 0x30;
    __asm__ volatile("" : : : "memory");
    /* Keep the block count shift in the second wait call's delay slot. */
    blockCount <<= 16;
    func_800C1E10();
    func_800C1DE8();

    /* Materialize the start command before loading the three DMA pointers. */
    start = 0x01000200;
    __asm__("" : : "r"(start));
    *D_800D5590 = source;
    *D_800D5594 = blockCount | 0x10;
    control = D_800D5598;
    D_800D55DC = 1;
    *control = start;
}
