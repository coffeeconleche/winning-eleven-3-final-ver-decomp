#include "common.h"

struct TransferState {
    u16 active;
    u8 unknown[0x30];
    u16 savedEnable;
    u32 savedMask;
};

extern struct TransferState D_800D3DEC;
extern volatile u16 *D_800D4E78;
extern volatile u16 *D_800D4E7C;
extern volatile u32 *volatile D_800D4E80;
extern void func_800AD3D8(void);
extern void func_800BAE28(void);

struct TransferState *func_800BACBC(void)
{
    volatile struct TransferState *state = &D_800D3DEC;
    if (state->active != 0) {
        volatile u16 *enable;
        volatile u16 *shadowEnable;
        volatile u32 *mask;
        /* Keep the captured halfword and word in v1 across the MMIO accesses. */
        register u32 captured __asm__("$3");
        volatile struct TransferState *result;

        func_800AD3D8();
        enable = D_800D4E7C;
        mask = D_800D4E80;
        captured = *enable;
        state->savedEnable = (u16)captured;
        captured = *mask;
        shadowEnable = D_800D4E78;
        state->savedMask = captured;
        /* The shadow halfword receives a fresh read of the cleared register. */
        *enable = 0;
        *shadowEnable = *enable;
        mask = D_800D4E80;
        *mask = *mask & 0x77777777U;
        func_800BAE28();
        result = state;
        /* Store through v0, which also carries the native pointer result. */
        __asm__("" : "=r"(result) : "0"(result));
        result->active = 0;
        return (struct TransferState *)result;
    }
    return 0;
}
