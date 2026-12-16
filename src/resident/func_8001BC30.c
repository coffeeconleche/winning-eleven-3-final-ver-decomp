#include "common.h"

#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

typedef struct {
    u8 code;
    u8 reserved[3];
    void *address;
} Entry;

extern void func_800B4978(u32 parent, void *destination);
extern void func_8001BCF4(u8 *record, u32 slot, void *source);
extern void *D_80139E00[];

void func_8001BC30(u8 *arg)
{
    register u8 *record = arg;
    register Entry *entry __asm__("$17");
    register u32 slot;
    register u32 code;
    u32 index;
    register u32 sentinel __asm__("$2");
    register void **table;

    /* The helper populates the embedded block before the list is read. */
    func_800B4978(0, record + 0x3C);
    entry = *(Entry **)(record + 0x20);
    *(u8 *)(record + 0x38C) = 0;
    code = entry->code;
    index = (u8)code;
    KEEP(index);
    if (index != 0xFF) {
        slot = 0;
        table = D_80139E00;
        index = (u8)code;
        do {
            register u32 nextCount;
            void *source;
            register u8 *first __asm__("$4") = record;

            if (index >= 0x80) {
                source = table[index];
            } else {
                source = entry->address;
            }
            func_8001BCF4(first, (u8)slot, source);
            entry++;
            /* The callee can change the byte counter. */
            nextCount = *(u8 *)(record + 0x38C);
            KEEP(nextCount);
            nextCount++;
            *(u8 *)(record + 0x38C) = nextCount;
            code = entry->code;
            /* Keep the sentinel load after the byte read so it fills its load delay. */
            __asm__ volatile("" : : "r"(code) : "v0");
            sentinel = 0xFF;
            index = (u8)code;
            slot++;
        } while (index != sentinel);
    }
}
