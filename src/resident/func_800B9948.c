#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

/* Only the halfword status and the 32-byte record stride are known. */
typedef struct {
    u16 status;
    u8 reserved[30];
} Entry;

extern volatile u32 D_8010C1CC;
extern Entry * volatile D_8010CD8C;
extern volatile u32 D_8010CD58;
extern volatile u32 D_8010CE68;

s32 func_800B9948(Entry **bankArg, Entry **selectedArg)
{
    register Entry **bank __asm__("$7") = bankArg;
    register Entry **selected __asm__("$8");
    register Entry **source __asm__("$5") = selectedArg;
    register u32 offset __asm__("$2");
    register Entry *base __asm__("$3");
    register Entry *entry __asm__("$6");
    register u32 status __asm__("$3");

    offset = D_8010C1CC;
    base = D_8010CD8C;
    offset <<= 5;
    entry = (Entry *)((u32)base + offset);
    /* Retain the indexed record in a2 across the status dispatch. */
    KEEP(entry);
    status = entry->status;

    /* Preserve the second output argument until the first status read. */
    __asm__("" : "=r"(source) : "0"(source), "r"(status));
    selected = source;
    if (status == 1) {
        u32 clear = D_8010CD58;
        D_8010C1CC = 0;
        if (clear != 0)
            entry->status = 0;
        offset = D_8010C1CC;
        base = D_8010CD8C;
        offset <<= 5;
        entry = (Entry *)((u32)base + offset);
    }
    /* The hardware path rereads status even when the index is unchanged. */
    __asm__ volatile("" : : : "memory");
    status = entry->status;
    if (status == 2) {
        register u32 bankOffset __asm__("$3");
        register Entry *base2 __asm__("$4");
        register u32 index __asm__("$5");
        register u32 claimed __asm__("$2") = 4;

        *(volatile u16 *)&entry->status = claimed;

        bankOffset = D_8010CE68;
        base2 = D_8010CD8C;
        index = D_8010C1CC;
        *bank = (Entry *)((u32)base2 + (bankOffset << 5) + index * (63U * sizeof(Entry)));
        *selected = entry;
        return 0;
    }
    return 1;
}
