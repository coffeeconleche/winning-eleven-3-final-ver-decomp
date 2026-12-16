#include "common.h"

typedef struct {
    u8 reserved[0x1A6];
    volatile u16 transfer_address;
    volatile u16 transfer_data;
    volatile u16 control;
    u16 field_1ac;
    volatile u16 status;
} SpuTransferRegisters;

extern SpuTransferRegisters *volatile D_800D558C;
extern u16 D_800D55A4;
extern char D_8001551C[], D_8001553C[], D_80015550[];
extern s32 func_800AD698(char *, ...);
extern void func_800C1E10(void);

void func_800C15B8(const u16 *input, u32 bytes)
{
    SpuTransferRegisters *spu = D_800D558C;
    register u32 address __asm__("$3") = D_800D55A4;
    u32 length;
    const u16 *data;
    register u32 status __asm__("$5");
    u32 previous;

    length = bytes;
    status = spu->status;
    data = input;
    /* Keep the initial status read and preserved input before the address write. */
    __asm__("" : : "r"(status), "r"(data));
    previous = status & 0x7FFU;

    spu->transfer_address = address;
    func_800C1E10();
    while (length != 0) {
        s32 size;
        s32 offset;
        u32 poll;
        register u32 small __asm__("$2") = length < 0x41U;
        size = 0x40;
        if (small) {
            size = length;
        }
        /* The native transfer writes halfwords even for an odd byte count. */
        offset = 0;
        if (size > 0) {
            SpuTransferRegisters *fifo = D_800D558C;
            do {
                u16 sample = *data++;
                offset += 2;
                fifo->transfer_data = sample;
            } while (offset < size);
        }

        {
            SpuTransferRegisters *registers = D_800D558C;
            register u32 control __asm__("$4") = registers->control;
            __asm__("" : "=r"(control) : "0"(control));
            {
                register u32 update __asm__("$2") = (control & 0xFFCFU) | 0x10U;
                registers->control = update;
            }
        }
        func_800C1E10();
        poll = 0;
        while (D_800D558C->status & 0x400U) {
            if (++poll >= 0xF01U) {
                func_800AD698(D_8001551C, D_8001553C);
                goto first_done;
            }
        }
first_done:
        func_800C1E10();
        length -= size;
        func_800C1E10();
    }

    spu = D_800D558C;
    {
        register u32 control __asm__("$4") = spu->control;
        register u32 update __asm__("$3");
        register u32 poll __asm__("$3");
        u32 target;
        __asm__("" : "=r"(previous) : "0"(previous), "r"(control));
        target = (u16)previous;
        __asm__("" : "=r"(target) : "0"(target));
        update = control & 0xFFCFU;
        spu->control = update;
        poll = 0;
        while ((spu->status & 0x7FFU) != target) {
            if (++poll >= 0xF01U) {
                func_800AD698(D_8001551C, D_80015550);
                break;
            }
            spu = D_800D558C;
        }
    }
}
