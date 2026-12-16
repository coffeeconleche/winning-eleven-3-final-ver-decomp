typedef unsigned int u32;
typedef void (*Command)(u32, u32);
typedef void (*Completion)(void);

typedef struct {
    u32 pending;
    Completion callback;
} CompletionState;

extern volatile u32 *volatile D_800CEBA8;
extern volatile u32 *D_800CEB9C;
extern volatile u32 D_800CEBBC;
extern volatile u32 D_800CEBC0;
extern u32 D_800CEBC8;
extern volatile CompletionState D_800CEACC;
/* The callback field at D_800CEACC + 4 also gates the full-queue service. */
extern Completion D_800CEAD0;
extern Command D_8010A9B8;
extern u32 D_8010A9BC;
extern u32 D_8010A9C0;
extern u32 func_800BA8B4(u32);
extern void func_800BA798(u32, u32);

u32 func_800B0594(void)
{
    u32 busy = 0x01000000;
    if (*D_800CEBA8 & busy)
        return 1;

    /* Retain the initial mask across the interrupt-state call. */
    __asm__("" : "=r"(busy) : "0"(busy));

    D_800CEBC8 = func_800BA8B4(0);
    if (D_800CEBBC != D_800CEBC0 && !(*D_800CEBA8 & busy)) {
        u32 available = 0x04000000;
        busy = 0x01000000;
        do {
            volatile u32 *ready;

            if (((D_800CEBC0 + 1) & 63) == D_800CEBBC && !D_800CEAD0)
                func_800BA798(2, 0);

            ready = D_800CEB9C;
            if (!(*ready & available)) {
                u32 polling = 0x04000000;
                do {
                } while (!(*ready & polling));
            }
            {
                u32 index;
                u32 offset;
                u32 dispatch;
                u32 arg0;
                u32 arg1;
                Command command;

                /* Each word is 96 bytes from its counterpart in the next slot. */
                index = D_800CEBC0;
                offset = (D_800CEBC0 * 3) << 5;
                dispatch = index * 3;
                arg0 = *(volatile u32 *)(offset + (u32)&D_8010A9BC);
                index = D_800CEBC0;
                dispatch <<= 5;
                offset = (index * 3) << 5;
                arg1 = *(u32 *)(offset + (u32)&D_8010A9C0);
                command = *(Command *)(dispatch + (u32)&D_8010A9B8);
                command(arg0, arg1);
            }
            D_800CEBC0 = (D_800CEBC0 + 1) & 63;
        } while (D_800CEBBC != D_800CEBC0 && !(*D_800CEBA8 & busy));
    }

    func_800BA8B4(D_800CEBC8);
    if (D_800CEBBC == D_800CEBC0 && !(*D_800CEBA8 & 0x01000000)) {
        volatile CompletionState *state = &D_800CEACC;
        __asm__("" : "=r"(state) : "0"(state));
        if (state->pending) {
            Completion callback = state->callback;
            if (callback) {
                /* Keep the measured base and displacement of the pending store. */
                u32 base = (u32)state - 8;
                __asm__("" : "=r"(base) : "0"(base));
                *(volatile u32 *)(base + 8) = 0;
                callback();
            }
        }
    }

    return (D_800CEBBC - D_800CEBC0) & 63;
}

