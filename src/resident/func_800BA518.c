typedef unsigned int u32;
typedef int s32;

extern volatile u32 *D_800D3D7C, *D_800D3D80;
extern volatile u32 D_800D3D84;
extern u32 D_800D3D88, D_800D4EB4;
extern void func_800BA690(s32, s32);

s32 func_800BA518(s32 mode)
{
    volatile u32 *status = D_800D3D7C;
    volatile u32 *timer = D_800D3D80;
    u32 statusWord = *status;
    volatile u32 sample;
    u32 elapsed;
    register u32 target __asm__("v0");
    s32 timeout;

    /* Keep the first hardware sample in the measured stack slot. */
    do {
        sample = *timer;
    } while (sample != *timer);

    {
        u32 sampleWord = sample;
        u32 base = D_800D3D84;
        elapsed = (sampleWord - base) & 0xFFFFU;
    }
    if (mode < 0)
        return D_800D4EB4;
    if (mode == 1)
        return elapsed;

    /* The original tests mode separately for each helper argument. */
    if (mode > 0) {
        target = D_800D3D88 - 1;
        target += (u32)mode;
    } else {
        target = D_800D3D88;
    }
    if (mode > 0)
        timeout = mode - 1;
    else
        timeout = 0;
    func_800BA690((s32)target, timeout);

    /* Capture the hardware state before reading the second deadline. */
    statusWord = *D_800D3D7C;
    __asm__ volatile("" : : "r"(statusWord));
    {
        u32 deadline = D_800D4EB4;
        func_800BA690((s32)(deadline + 1), 1);
    }

    /* Under this flag, wait for the hardware sign bit to change. */
    if (statusWord & 0x00400000U) {
        volatile u32 *status = D_800D3D7C;
        u32 sign = 0x80000000U;
        if ((s32)(statusWord ^ *status) < 0)
            goto synchronize;
        do {
        } while (!((statusWord ^ *status) & sign));
    }

synchronize:
    {
        u32 snapshot = D_800D4EB4;
        volatile u32 *counter = D_800D3D80;
        D_800D3D88 = snapshot;
        do {
            D_800D3D84 = *counter;
        } while (D_800D3D84 != *counter);
    }
    return elapsed;
}
