#include "common.h"

typedef void (*CdCallback)(u32, u8 *);
extern CdCallback D_800D394C;
extern u32 D_800D38C4[];
extern u8 D_800D395C;
extern s32 func_800B80BC(u8, u8 *, u8 *, s32);

u32 func_800B7170(u32 command_arg, u8 *parameters_arg)
{
    u8 *parameters = parameters_arg;
    u32 command = command_arg;
    s32 retries = 3;
    u32 sync_command = 1;
    u32 code = (u8)command;
    /* Split the table address and index to keep GCC's retail register order. */
    register u32 *parameter_table __asm__("$3") = D_800D38C4;
    register CdCallback saved __asm__("$20") = D_800D394C;
    register u32 offset __asm__("$2") = code * 4;
    u32 *parameter_info = (u32 *)(offset + (u32)parameter_table);
    register s32 completion __asm__("$22") = 0;
    s32 terminal = -1;

again:
    /* Suppress callbacks during the preliminary commands. */
    D_800D394C = 0;
    if (code != sync_command && (D_800D395C & 0x10))
        func_800B80BC(1, 0, 0, 0);
    if (parameters && *parameter_info && func_800B80BC(2, parameters, 0, 0) != 0)
        goto retry;

    D_800D394C = saved;
    if (func_800B80BC((u8)command, parameters, 0, 1) == 0)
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
