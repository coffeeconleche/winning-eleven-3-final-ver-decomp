#include "common.h"

typedef void (*DmaCallback)(void);
typedef struct {
    u32 control;
    u32 field_04, field_08, field_0c;
} DmaChannel;

extern volatile u32 *D_800D4EC4;
extern DmaCallback D_800D4EC8[7];
extern volatile DmaChannel *D_800D4EE8;
extern char D_800154CC[], D_800154E8[];
extern s32 func_800AD698(char *, ...);

void func_800BAFC4(void)
{
    u32 flags = *D_800D4EC4 >> 24;
    u32 pending;
    pending = flags & 0x7FU;
    if (pending != 0) {
        DmaCallback *callbacks;
        u32 one = 1;
        u32 low_mask = 0xFFFFFFU;
        /* Keep the acknowledgement constants live across callbacks. */
        __asm__("" : "=r"(one), "=r"(low_mask) : "0"(one), "1"(low_mask));
        callbacks = D_800D4EC8;
        do {
            /* The callback cursor and channel survive each indirect call. */
            register s32 channel __asm__("$16") = 0;
            register DmaCallback *callback __asm__("$18");

            if (pending == 0) {

                goto reload;

            }
            callback = callbacks;
            while (pending != 0) {
                if (channel >= 7) {
                    break;
                }
                if (pending & 1U) {
                    volatile u32 *status = D_800D4EC4;
                    DmaCallback run;
                    /* The preceding check bounds the shift count to 24 through 30. */
                    *status &= (one << (channel + 24)) | low_mask;
                    run = *callback;
                    if (run != 0) {
                        run();
                    }
                }
                ++callback;
                pending >>= 1;
                ++channel;
            }
reload:
            flags = *D_800D4EC4 >> 24;
            pending = flags & 0x7FU;
        } while (pending != 0);
    }

    {
        volatile u32 *status = D_800D4EC4;
        if ((*status & 0xFF000000U) == 0x80000000U || (*status & 0x8000U)) {
            register s32 channel __asm__("$16");
            register char *format __asm__("$4") = D_800154CC;
            /* Preserve format materialization before the diagnostic read. */
            __asm__("" : "=r"(format) : "0"(format));
            func_800AD698(format, *status);
            channel = 0;
            do {
                register s32 index __asm__("$5");
                format = D_800154E8;
                index = channel;
                /* Set the channel argument before reading its DMA control word. */
                __asm__("" : : "r"(index));
                func_800AD698(format, index, D_800D4EE8[channel].control);
                ++channel;
            } while (channel < 7);
        }
    }
}
