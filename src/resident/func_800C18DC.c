typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    unsigned char pad[0x1A6];
    volatile u16 address;
    u16 pad1A8;
    volatile u16 status;
} Registers;

extern Registers *volatile D_800D558C;
extern u32 *D_800D5590;
extern u32 *D_800D5594;
extern u32 *D_800D5598;
extern u16 D_800D55A4;
extern u32 D_800D55B4;
extern u32 D_800D55DC;
extern volatile u32 D_800D55E0;
extern u32 D_800D55E4;

extern void func_800C1DE8(void);
extern void func_800C1DC0(void);

int func_800C18DC(int mode, ...)
{
    /* PsyQ O32 puts the variadic words after the named argument home. */
    u32 *args = (u32 *)(&mode + 1);
    u32 control;

    if (mode == 1)
        goto use_mode_1;
    if (mode < 2) {
        /* Capture the upper selector in the lower-range branch delay slot. */
        register int boundary __asm__("v0") = 2;
        __asm__("" : : "r"(boundary));
        if (mode == 0)
            goto use_mode_0;
        goto success;
    }
    if (mode == 2)
        goto use_mode_2;
    if (mode == 3)
        goto use_mode_3;
    goto success;

use_mode_2: {
        register u32 address __asm__("a0") = *(volatile u32 *)args;
        u32 shifted = D_800D55B4;
        Registers *port = D_800D558C;
#if defined(_PSYQ) && defined(__mips__)
        /* R3000 SRLV uses the low five bits of the shift count. */
        __asm__("srlv %0,%1,%2" : "=r"(shifted) : "r"(address), "0"(shifted));
#else
        shifted = address >> (shifted & 31);
#endif
        D_800D55A4 = shifted;
        port->address = shifted;
        goto success;
    }
use_mode_1: {
        Registers *port = D_800D558C;
        u32 address = D_800D55A4;
        u32 readback = port->address;
        u32 polls = 0;
        Registers *statusPort;

        D_800D55DC = 0;
        if (readback != address) {
            do {
                if (++polls >= 0xF01)
                    return -2;
                readback = port->address;
            } while (readback != address);
        }
        statusPort = D_800D558C;
        statusPort->status = (statusPort->status & 0xFFCF) | 0x20;
        goto success;
    }
use_mode_0: {
        Registers *port = D_800D558C;
        u32 address = D_800D55A4;
        u32 readback = port->address;
        u32 polls = 0;
        Registers *statusPort;

        D_800D55DC = 1;
        if (readback != address) {
            do {
                if (++polls >= 0xF01)
                    return -2;
                readback = port->address;
            } while (readback != address);
        }
        statusPort = D_800D558C;
        statusPort->status = statusPort->status | 0x30;
        goto success;
    }
use_mode_3: {
        u32 want;
        Registers *port;
        u32 count;
        u32 state;

        want = D_800D55DC == 1 ? 0x30 : 0x20;
        port = D_800D558C;
        state = port->status;
        /* Keep the counter setup with the first status observation. */
        count = 0;
        __asm__("" : "=r"(count) : "0"(count), "r"(want) : "memory");
        want &= 0xFFFF;
        if ((state & 0x30) != want) {
            ++count;
            do {
                if (count >= 0xF01)
                    return -2;
                state = port->status;
                ++count;
            } while ((state & 0x30) != want);
        }
        if (D_800D55DC == 1) {
            ++args;
            func_800C1DE8();
        } else {
            ++args;
            func_800C1DC0();
        }
        control = 0x01000000;
        __asm__("" : "=r"(control) : "0"(control));
        {
            u32 data;
            register u32 bytes __asm__("a0");
            u32 blocks;
            register u32 remainder __asm__("v0");
            register u32 *dest __asm__("a1");

            data = *(volatile u32 *)(args - 1);
            D_800D55E0 = data;
            bytes = args[0];
            dest = D_800D5590;
            blocks = bytes >> 6;
            remainder = (bytes & 63) != 0;
            __asm__("" : : "r"(blocks), "r"(remainder) : "memory");
            data = D_800D55E0;
            blocks += remainder;
            D_800D55E4 = blocks;
            *dest = data;
        }
        *D_800D5594 = (D_800D55E4 << 16) | 0x10;
        {
            int direction = D_800D55DC;
            __asm__("" : "=r"(control) : "0"(control), "r"(direction));
            control |= 0x201;
            if (direction == 1)
                control = 0x01000200;
        }
        *D_800D5598 = control;
    }
success:
    return 0;
}
