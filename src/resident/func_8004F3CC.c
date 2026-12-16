#include "common.h"

extern u8 D_8010A5A8;

/* Requires the native-game selector domain D_8010A5A8 in [0,5].
 * Initialization and menu transitions establish this domain; restoring an
 * unmodified game-produced match save preserves it. The native save loader
 * does NOT validate an edited/corrupt selector. For selector >=6 retail
 * returns inherited v1 register residue; that path is outside this C contract,
 * not an invented default value or a recovered invalid-input API.
 *
 * Budgets are selected by scratch[0x2DF] < 2. Subtraction and multiplication
 * wrap as u32 for every countdown word. The /2 and /5 cases interpret the
 * wrapped product as target two's-complement s32 before truncating division.
 * Partial guest-memory views only; original names and complete types unknown.
 * No assembly handoffs, fixed-register bindings, padding or extra arguments.
 */
u32 func_8004F3CC(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u32 result;

    switch (D_8010A5A8) {
    case 0:
        if (scratch[0x2DF] < 2)
            result = (0x2328U - *(u32 *)(scratch + 0x2C4)) * 18U;
        else
            result = (0xBB8U - *(u32 *)(scratch + 0x2C4)) * 18U;
        break;
    case 1:
        if (scratch[0x2DF] < 2)
            result = (0x4650U - *(u32 *)(scratch + 0x2C4)) * 9U;
        else
            result = (0x1770U - *(u32 *)(scratch + 0x2C4)) * 9U;
        break;
    case 2:
        if (scratch[0x2DF] < 2)
            result = (0x6978U - *(u32 *)(scratch + 0x2C4)) * 6U;
        else
            result = (0x2328U - *(u32 *)(scratch + 0x2C4)) * 6U;
        break;
    case 3:
        if (scratch[0x2DF] < 2)
            result = (s32)((0x8CA0U - *(u32 *)(scratch + 0x2C4)) * 9U) / 2;
        else
            result = (s32)((0x2EE0U - *(u32 *)(scratch + 0x2C4)) * 9U) / 2;
        break;
    case 4:
        if (scratch[0x2DF] < 2)
            result = (s32)((0xAFC8U - *(u32 *)(scratch + 0x2C4)) * 18U) / 5;
        else
            result = (s32)((0x3A98U - *(u32 *)(scratch + 0x2C4)) * 18U) / 5;
        break;
    case 5:
        if (scratch[0x2DF] < 2)
            result = (0xD2F0U - *(u32 *)(scratch + 0x2C4)) * 3U;
        else
            result = (0x4650U - *(u32 *)(scratch + 0x2C4)) * 3U;
        break;
    }
    return result;
}
