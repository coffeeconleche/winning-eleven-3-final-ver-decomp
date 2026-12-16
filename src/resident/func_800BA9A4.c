#include "common.h"

typedef void (*IrqCallback)(void);
typedef struct {
    u16 active;
    u16 in_handler;
    IrqCallback callback[11];
    u16 mask;
} IrqState;

extern IrqState D_800D3DEC;
extern u16 D_800D3DEE, D_800D3E1C;
extern volatile u16 *D_800D4E78, *D_800D4E7C;
extern s32 D_800D4E84;
extern char D_80015490[], D_800154AC[];
extern s32 func_800AD698(char *, ...);
extern void func_800BAE18(void);

void func_800BA9A4(void)
{
    register IrqState *state __asm__("$17") = &D_800D3DEC;
    u32 pending;
    u32 ready;
    /* Keep the state base in s1 across the entry diagnostic. */
    __asm__("" : "=r"(state) : "0"(state));

    if (state->active == 0) {
        func_800AD698(D_80015490, *D_800D4E78);
        func_800BAE18();
    }

    {
        volatile u16 *status = D_800D4E78;
        u32 enabled = state->mask;
        __asm__("" : "=r"(status), "=r"(enabled) : "0"(status), "1"(enabled));
        {
            u32 active = 1;
            volatile u16 *source;
            register u32 status_bits __asm__("$4");
            register u32 mask_bits __asm__("$2");
            state->in_handler = active;
            /* Publish the handler state before reading the IRQ registers. */
            __asm__ volatile ("" : : "m"(state->in_handler));
            source = D_800D4E7C;
            __asm__("" : "=r"(source) : "0"(source));
            status_bits = *status;
            mask_bits = *source;
            __asm__("" : : "r"(status_bits), "r"(mask_bits));
            enabled &= status_bits;
            __asm__("" : "=r"(enabled) : "0"(enabled));
            ready = mask_bits & enabled;
        }
    }
    pending = ready;
    if (ready != 0) {
        u32 one = 1;
        IrqCallback *callbacks;
        __asm__("" : "=r"(one) : "0"(one));
        callbacks = state->callback;
        do {
            s32 channel = 0;
            register IrqCallback *callback __asm__("$18");
            if (pending == 0) {
                goto reload;
            }
            callback = callbacks;
            do {
                {
                    s32 inside = channel < 11;
                    if (!inside) {
                        break;
                    }
                }
                if (pending & 1) {
                    IrqCallback run;
                    /* Channel is in the range 0 through 10. */
                    *D_800D4E78 = (u16)~(one << channel);
                    run = *callback;
                    if (run != 0) {
                        run();
                    }
                }
                ++callback;
                pending >>= 1;
                ++channel;
            } while ((u16)pending != 0);
reload:
            /* A callback can change the enabled mask or raise another IRQ. */
            {
                register volatile u16 *status __asm__("$4") = D_800D4E78;
                register u32 enabled __asm__("$3") = D_800D3E1C;
                __asm__("" : "=r"(status), "=r"(enabled) : "0"(status), "1"(enabled));
                {
                    register volatile u16 *source __asm__("$2") = D_800D4E7C;
                    register u32 status_bits __asm__("$4");
                    register u32 mask_bits __asm__("$2");
                    __asm__("" : "=r"(source) : "0"(source));
                    status_bits = *status;
                    mask_bits = *source;
                    __asm__("" : : "r"(status_bits), "r"(mask_bits));
                    enabled &= status_bits;
                    ready = mask_bits & enabled;
                }
                pending = ready;
            }
        } while (ready != 0);
    }

    {
        volatile u16 *status = D_800D4E78;
        volatile u16 *mask = D_800D4E7C;
        register u32 irq __asm__("$2");
        register u32 imask __asm__("$3");
        irq = *status;
        imask = *mask;
        /* Keep the two halfword snapshots before the residual IRQ check. */
        __asm__("" : "=r"(irq), "=r"(imask) : "0"(irq), "1"(imask));
        if ((irq & imask) != 0) {
            s32 *counter = &D_800D4E84;
            register s32 count __asm__("$4");
            s32 next;
            next = *counter;
            count = next;
            next = (s32)((u32)next + 1U);
            *counter = next;
            if (count >= 0x801) {
                volatile u16 *clear;
                func_800AD698(D_800154AC, *status, *mask);
                clear = D_800D4E78;
                D_800D4E84 = 0;
                *clear = 0;
            }
        } else {
            D_800D4E84 = 0;
        }
    }
    D_800D3DEE = 0;
    func_800BAE18();
}
