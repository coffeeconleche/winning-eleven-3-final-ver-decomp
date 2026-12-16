#include "common.h"

typedef void (*CdCallback)(u32, u8 *);
extern CdCallback D_800D394C;
extern u32 D_800D38C4[];
extern u8 D_800D395C;
extern s32 func_800B80BC(u8, u8 *, u8 *, s32);

u32 func_800B7034(u32 command_arg, void *parameters_arg, u8 *result_arg)
{
    u8 *parameters = parameters_arg;
    u8 *result = result_arg;
    register u32 command __asm__("$20") = command_arg;
    s32 retries = 3;
    register u32 code __asm__("$19") = (u8)command;
    /* Split the table address and index to keep GCC's retail register order. */
    register u32 *parameter_table __asm__("$3") = D_800D38C4;
    register CdCallback saved __asm__("$21") = D_800D394C;
    register u32 offset __asm__("$2") = code * 4;
    u32 *parameter_info = (u32 *)(offset + (u32)parameter_table);
    register s32 completion __asm__("$23") = 0;
    s32 terminal = -1;

again:
    /* Suppress callbacks during the preliminary commands. */
    {
        /* Keep command 1 in the original scratch register. */
        register u32 sync_command __asm__("$8");
        D_800D394C = 0;

        sync_command = 1;
        if (code != sync_command && (D_800D395C & 0x10))
            func_800B80BC(1, 0, 0, 0);
    }
    if (parameters && *parameter_info && func_800B80BC(2, parameters, result, 0) != 0)
        goto retry;

    D_800D394C = saved;
    if (func_800B80BC((u8)command, parameters, result, 0) == 0)
        goto done;
retry:
    retries--;
    if (retries != terminal)
        goto again;
    D_800D394C = saved;
    completion = -1;
done:
    return completion + 1;
}
