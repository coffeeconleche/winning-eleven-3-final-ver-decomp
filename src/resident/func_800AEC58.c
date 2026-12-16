#include "common.h"

typedef struct {
    u32 fields[7];
    u32 command[16];
} Environment;

typedef struct {
    u32 preceding_words[2];
    s32 (*submit)(u32, void *, u32, u32);
    u32 reserved[3];
    u32 address;
} CallbackTable;

typedef struct {
    u8 log_level;
    u8 intervening_bytes[13];
    u8 saved[0x5C];
} DebugState;

extern DebugState D_800CEAC6;
extern CallbackTable *D_800CEABC;
extern s32 (*D_800CEAC0)(char *, ...);
extern char D_80014FD4[];

extern void func_800AF590(void *command, Environment *environment);
extern void *func_800B1118(void *destination, const void *source, u32 size);

void *func_800AEC58(u32 address, Environment *environment)
{
    DebugState *debug = &D_800CEAC6;
    u32 *command;
    CallbackTable *table;
    register u32 size __asm__("$6");
    register u32 *argument __asm__("$5");
    u32 address_bits;
    u32 low_mask;
    u32 high_mask;
    u32 high;
    u32 word;

    if (debug->log_level >= 2) {
        D_800CEAC0(D_80014FD4, address, environment);
    }

    command = environment->command;
    func_800AF590(command, environment);

    low_mask = 0x00FFFFFFU;
    argument = command;
    size = 0x40;
    /* Keep the native submit arguments in a1 and a2 during header packing. */
    __asm__("" : : "r"(size));
    high_mask = 0xFF000000U;
    word = command[0];
    address_bits = address & low_mask;
    high = word & high_mask;
    /* Sample the table pointer before changing the caller-owned command. */
    table = D_800CEABC;
    command[0] = high | address_bits;
    table->submit(table->address, argument, size, 0);
    return func_800B1118(debug->saved, environment, 0x5C);
}
