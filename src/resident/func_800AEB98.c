#include "common.h"

typedef void (*GpuCommand)(u32 *, u32);

typedef struct {
    u32 first[2];
    s32 (*submit)(GpuCommand, u32 *, u32, u32);
    u32 middle[3];
    GpuCommand command;
} SubmitTable;

extern u8 D_800CEAC6[];
extern s32 (*D_800CEAC0)(const char *, ...);
extern SubmitTable *D_800CEABC;
extern char D_80014FBC[];
extern void func_800AF590(u32 *, const void *);
extern void func_800B1118(void *, const void *, u32);

void *func_800AEB98(void *environment)
{
    register u8 *settings __asm__("$18") = D_800CEAC6;
    register u8 *env __asm__("$17") = environment;
    register u32 *packet __asm__("$16");
    SubmitTable *table;
    u32 tag;

    if (settings[0] >= 2)
        D_800CEAC0(D_80014FBC, env);
    packet = (u32 *)(env + 0x1C);
    func_800AF590(packet, env);
    tag = *packet;
    table = D_800CEABC;
    *packet = tag | 0xFFFFFFU;
    table->submit(table->command, packet, 0x40, 0);
    func_800B1118(settings + 0xE, env, 0x5C);
    return env;
}
