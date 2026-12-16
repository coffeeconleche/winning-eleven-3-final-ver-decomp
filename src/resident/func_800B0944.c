#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MEM() __asm__ __volatile__("" : : : "memory")

extern void func_800B0A80(void);
extern void func_800B0594(void);
extern s32 func_800B0AB4(void);
extern volatile u32 *D_800CEBA8, *D_800CEB9C;
extern u32 D_800CEBBC, D_800CEBC0;

s32 func_800B0944(s32 mode)
{
    if (mode == 0) {
        /* Initialize the timeout, then drain and wait for hardware readiness. */
        func_800B0A80();
        goto check_queue;
    drain_queue:
        func_800B0594();
        if (func_800B0AB4())
            return -1;
    check_queue:
        if (D_800CEBBC != D_800CEBC0)
            goto drain_queue;
        goto check_status;
    retry:
        if (func_800B0AB4())
            return -1;
    check_status:
        if (*D_800CEBA8 & 0x1000000)
            goto retry;
        if (!(*D_800CEB9C & 0x4000000))
            goto retry;
        return 0;
    } else {
        register u32 put __asm__("$2") = D_800CEBBC;
        register u32 get __asm__("$3") = D_800CEBC0;
        register s32 pending __asm__("$16");
        register u32 status __asm__("$2");
        put -= get;
        KEEP(put);
        pending = put & 0x3F;
        if (pending != 0)
            func_800B0594();
        status = *D_800CEBA8;
        if (status & 0x1000000)
            goto busy;
        status = *D_800CEB9C;
        if (status & 0x4000000)
            goto done;
    busy:
        if (pending != 0)
            goto done;
        /* Keep the busy fallback on the zero-pending branch. */
        MEM();
        return 1;
    done:
        return pending;
    }
}
