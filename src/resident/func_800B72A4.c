#include "common.h"

typedef void (*CdCallback)(u32, u8 *);
extern CdCallback D_800D394C;
extern u32 D_800D38C4[];
extern u8 D_800D395C;
extern s32 func_800B80BC(u8, u8 *, u8 *, s32);
extern u32 func_800B7B74(u32, void *);

s32 func_800B72A4(u32 command_arg, u8 *parameters_arg, u8 *result_arg)
{
    u8 *parameters = parameters_arg;
    u8 *result = result_arg;
    u32 command = command_arg;
    s32 retries = 3;
    u32 sync_command = 1;
    u32 code = (u8)command;
    /* Split the table address and index to keep GCC's retail register order. */
    register u32 *parameter_table __asm__("$3") = D_800D38C4;
    register CdCallback saved __asm__("$21") = D_800D394C;
    register u32 offset __asm__("$2") = code * 4;
    u32 *parameter_info = (u32 *)(offset + (u32)parameter_table);
    s32 terminal = -1;
    s32 status;

again:
    /* Suppress callbacks during the preliminary commands. */
    D_800D394C = 0;
    if (code != sync_command && (D_800D395C & 0x10))
        func_800B80BC(1, 0, 0, 0);
    if (parameters && *parameter_info && func_800B80BC(2, parameters, result, 0) != 0)
        goto retry;

    D_800D394C = saved;
    if (func_800B80BC((u8)command, parameters, result, 0) == 0) {
        status = 0;
        goto done;
    }
retry:
    retries--;
    if (retries != terminal)
        goto again;
    status = -1;
    D_800D394C = saved;
done:
    {
        /* Keep the literal zero in the call's argument register. */
        register u32 mode __asm__("$4") = 0;

        if (status != 0)
            return 0;
        return func_800B7B74(mode, result) == 2;
    }
}
