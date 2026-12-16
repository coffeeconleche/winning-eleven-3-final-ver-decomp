#include "common.h"

extern s32 func_800AD698(char *, ...);
extern void func_800B8D80(char *);
extern s32 D_800D3958;
extern u32 D_800D395C, D_800D3960, D_800D3964;
extern u8 D_800D396D;
extern s32 D_800D3A14[], D_800D3B14[];
extern volatile u8 *D_800D3C14, *D_800D3C18, *D_800D3C1C, *D_800D3C20;
/* Byte access view of the existing status storage, not an allocation. */
typedef struct { u8 a, b, c; } State;
extern volatile State D_800D3C2C;
extern u8 D_800E71C8[], D_800E71D0[], D_800E71D8[];

/* Existing string page; initialized identities retain native split addresses. */
#define MESSAGE(offset) ({ u32 page; page = 0x80010000; __asm__("" : "+r"(page)); (char *)(page + (offset)); })

#define COPY(dst) { \
    u8 *to = (dst); \
    u8 *from = (u8 *)result; \
    s32 n; \
    if (to) { \
        n = 7; \
        do { \
            u8 value = *from++; \
            --n; \
            *to++ = value; \
        } while (n != -1); \
    } \
}

/* gcc281 -quiet -O2 -G0 -mno-split-addresses; natural 48-byte frame.
 * Register pointers below are target MMIO views. The local selector and state
 * qualifiers retain observed reloads; a native backend needs explicit I/O.
 * Empty constraints consume initialized values and emit no instructions.
 */
s32 func_800B7618(void)
{
    volatile u8 intr;
    u8 result[8];
    s32 count, i;
    s32 status = 0;

    *D_800D3C14 = 1;
    intr = *D_800D3C20 & 7;
    if (intr != 0) {
        while (intr != (*D_800D3C20 & 7)) {
            intr = *D_800D3C20 & 7;
        }
        for (count = 0; count < 8; ++count) {
            if (!(*D_800D3C14 & 0x20)) break;
            result[count] = *D_800D3C18;
        }
        for (i = count; i < 8; ++i) result[i] = 0;
        *D_800D3C14 = 1;
        *D_800D3C20 = 7;
        *D_800D3C1C = 7;
        if (intr != 3 || D_800D3B14[D_800D396D]) {
            s32 value, second;
            if (!(D_800D395C & 0x10) && (result[0] & 0x10)) ++D_800D3964;
            value = result[0];
            second = result[1];
            /* Preserve the byte pair loads before the explicit 0xff mask. */
            __asm__("" : : "r"(value));
            value &= 0xFF;
            status = value & 0x1D;
            D_800D395C = value;
            D_800D3960 = second;
        }
        if (intr == 5 && D_800D3958 > 0) {
            func_800AD698(MESSAGE(0x52F4));
            if (D_800D3958 > 0) {
                u32 index = (u32)D_800D396D << 2;
                u32 first = D_800D395C;
                u32 second = D_800D3960;
                register u32 page asm("$5");
                char *command;
                /* Keep command-page setup after the consumed status loads. */
                __asm__ __volatile__("");
                page = 0x800D0000;
                __asm__("" : "+r"(page));
                command = *(char **)(page + index + 0x3974);
                __asm__("" : : "r"(command));
                func_800AD698(MESSAGE(0x5300), command, first, second);
            }
        }
        switch (intr) {
        case 3:
            if (status) {
                D_800D3C2C.a = 5;
                COPY(D_800E71C8);
                return 2;
            }
            if (D_800D3A14[D_800D396D]) {
                D_800D3C2C.a = 3;
                COPY(D_800E71C8);
                return 1;
            }
            D_800D3C2C.a = 2;
            COPY(D_800E71C8);
            return 2;
        case 2:
            D_800D3C2C.a = status ? 5 : 2;
            COPY(D_800E71C8);
            return 2;
        case 1: {
            volatile State *state;
            u8 event;
            if (status && count == 1) status = 0;
            event = status ? 5 : 1;
            state = &D_800D3C2C;

            state->b = event;
            COPY(D_800E71D0);
            *D_800D3C14 = 0;
            /* Measured ordinary store view permits the native return delay. */
            *(u8 *)D_800D3C20 = 0;
            return 4;
        }
        case 4: {
            u8 *destination = D_800E71D8;
            volatile State *state = &D_800D3C2C;

            state->c = 4;
            state->b = ((State *)state)->c;
            COPY(destination);
            COPY(D_800E71D0);
            return 4;
        }
        case 5:
            D_800D3C2C.a = D_800D3C2C.b = 5;
            COPY(D_800E71C8);
            COPY(D_800E71D0);
            return 6;
        default: {
            s32 interrupt;
            func_800B8D80(MESSAGE(0x531C));
            interrupt = intr;
            func_800AD698(MESSAGE(0x5330), interrupt);
        }
        }
    }
    return 0;
}
