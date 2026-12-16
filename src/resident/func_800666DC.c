#include "common.h"

extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005E0E8(u32 code);
extern u8 D_800FF748[];
extern u8 D_8010C1D8[];
extern u8 D_8010C1DB;

void func_800666DC(u8 *record_arg, u32 target, u32 option_arg, u32 value_arg)
{
    u8 *record;
    register u32 option __asm__("s2");
    register u32 value __asm__("s0");
    u8 *other;
    u32 direction;
    u8 *table;
    u32 incoming = target;
    u32 target_number = incoming & 0xFF;
    s32 source_x;
    s32 source_z;
    register u32 stored __asm__("$5");

    /* Retain the independent selector used by the modulo calculation. */
    __asm__("" : "=r"(target_number) : "0"(target_number));

    record = record_arg;
    __asm__("" : "=r"(incoming) : "0"(incoming), "r"(target_number));
    stored = incoming & 0xFF;
    option = option_arg;
    value = value_arg;
    source_x = *(s16 *)(record + 2);
    table = D_800FF748;
    *(u16 *)(record + 0x3C2) = stored;

    /* The selector wraps at 24 before applying the 1,000-byte stride. */
    other = table + ((target_number % 24) & 0xFF) * 1000;
    source_z = *(s16 *)(record + 6);
    direction = func_8005E0E8(func_8005B36C(
        source_x, source_z,
        *(s16 *)(other + 2), *(s16 *)(other + 6)) & 0xFF);
    *(u16 *)(record + 0x3D6) = value;
    {
        register u8 *state __asm__("s0") = D_8010C1D8;
        u32 selected;
        __asm__("" : "=r"(option) : "0"(option), "r"(state));
        selected = option & 0xFF;
        *(u16 *)(record + 0x3D4) = direction;
        /* Retail masks the original option separately on each use. */
        __asm__("" : "=r"(option) : "0"(option), "r"(selected));
        if (selected == 0xFF) {
            D_8010C1DB = D_8010C1DB >> 1;
        } else {
            register u32 chosen __asm__("v0") = option & 0xFF;
            *(u16 *)(record + 0x3C4) = chosen;
        }
        *(u32 *)(state + 0x28) = 0;
        state[0x14] = 0;
        state[0x15] = 0;
        state[3]++;
    }
}
