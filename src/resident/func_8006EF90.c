#include "common.h"

extern u8 modeByte __asm__("0x1F8002E2");
extern u16 D_800C8544[];
extern s32 func_800174E0(u32, s32, s32);

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

u32 func_8006EF90(u32 player)
{
    register s32 mode __asm__("$2") = modeByte;
    register u32 limit __asm__("$19");
    register u32 slot __asm__("$18");
    register u32 index __asm__("$16");
    register u16 *entry __asm__("$17");
    register u16 *maskTable __asm__("$20");
    if (mode != 0)
        goto select_limit;
    {
        __asm__("" : : : "$2");
        player = 0;
        limit = 1;
        goto start;
    }
match:
    return *entry;
select_limit:
    KEEP(mode);
    /* Read the incoming, initialized s3 value at this ABI boundary.
     * The hard-register output captures that value without a CPU move. */
    __asm__("" : "=r"(limit));
    /* The original signed branch follows the unsigned byte load. */
    if (mode < 0)
        goto start;
    if (mode >= 5) {
        slot = player;
        goto check;
    }
    player = 0;
    limit = 2;
start:
    slot = player;
check:
    if ((u8)slot >= (u8)limit)
        return 0;
    maskTable = D_800C8544;
    do {
        index = 0;
        do {
            entry = (u16 *)((u32)((u8)index * 2) + (u32)maskTable);
            if (func_800174E0((u8)slot, 0, *entry))
                goto match;
            index++;
        } while ((u8)index < 0x12);
        slot++;
    } while ((u8)slot < (u8)limit);
    return 0;
}
