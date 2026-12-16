#include "common.h"

/* The scalar scratchpad symbols below also retain their retail access widths. */
extern void func_8005BD1C(u8 *), func_80049F90(u8 *), func_8005B908(u8 *);
extern u32 func_80052E68(u8 *);
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
extern void func_80038F18(u8 *, s32, s32, s32);
extern s32 func_80039A5C(u8 *);

extern s16 selection_phase __asm__("0x1F80031C");
extern u8 active_id __asm__("0x1F8002A9");
extern s16 vertical_position __asm__("0x1F80004E");
extern u8 *reference __asm__("0x1F8002F4");
extern u8 match_phase __asm__("0x1F80029A");
extern u8 phase_block __asm__("0x1F8002FC");
extern u8 side_id[] __asm__("0x1F80031E");
extern u8 offset_index __asm__("0x1F800328");
extern u16 position __asm__("0x1F8000F2");
extern u8 D_800C6D84[];

void func_80044E40(u8 *actor)
{
    u8 *next_actor;
    s32 offset;
    u32 state;
    u16 next_position;

    actor[0x3A7] = 1;
    actor[0x3D1] = 1;
    func_8005BD1C(actor);
    if (selection_phase < 17) {
        func_80049F90(actor);
        next_actor = actor;
        goto tail;
    }
    if ((u8)func_80052E68(actor) != 0 || active_id != 0)
        goto reset;
    /* Preserve the signed comparisons and the wrapping negation of the speed. */
    if (vertical_position >= -255) {
        s32 speed = *(s32 *)(reference + 0xC);
        if (speed < 0)
            speed = (s32)(0U - (u32)speed);
        if (speed < 0x1700)
            goto reset;
    }
    if (match_phase != 1 || phase_block)
        goto reset;
    if (actor[0x38D] == side_id[actor[0x399] * 2])
        goto run;
reset:
    next_actor = actor;
    next_actor[0x396] = 1;
    next_actor[0x397] = 0;
    goto tail;

run:
    if (*(s16 *)(actor + 0x3C2) == 0) {
        u32 adjustment;
        func_8005C2AC(actor, 0x24, 0, actor[0x3AA], actor[0x3AC]);
        adjustment = D_800C6D84[offset_index];
        offset = 0;
        next_position = position - adjustment;
    } else {
        func_8005C2AC(actor, 0x20, 0, actor[0x3AA], actor[0x3AC]);
        offset = 0x180;
        if (!actor[0x399])
            offset = -0x180;
        next_position = position - 0x30;
    }
    position = next_position;
    /* Keep the signed halfword conversion at the call site. */
    __asm__("" : "=r"(offset) : "0"(offset));
    func_80038F18(actor, (s16)offset, 0, 0);
    state = func_80039A5C(actor);
    switch ((u8)state) {
    case 13:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 39:
    case 41:
        actor[0x396] = state;
        actor[0x397] = 0;
        break;
    }
    next_actor = actor;
tail:
    func_8005B908(next_actor);
}
