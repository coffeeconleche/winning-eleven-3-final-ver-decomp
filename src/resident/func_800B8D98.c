#include "common.h"

#ifdef __mips__
#define MATCH_REG(reg) __asm__(reg)
#else
#define MATCH_REG(reg)
#endif

typedef struct {
    s32 start;
    u8 *destination;
    u8 *volatile cursor;
    u32 mode, sectorSize;
    volatile s32 remaining, lastTick, timeout;
    volatile u32 completed;
    u32 callback24, callback28, callback2C, flags;
    u8 *volatile result;
} CdReadState;

extern CdReadState D_800D3C68;
extern void (*D_800D3C64)(u32, u8 *);
extern s32 func_800B8D80(const char *, ...);
extern void func_800B8FF8(void);
extern const char D_800153DC[];
extern u32 func_800B700C(u32);
extern u32 func_800B7020(u32);
/* These callback-control calls pass only the explicit argument register. */
extern u32 func_800B7450();
extern u32 func_800B7474();
extern s32 func_800B7430(void *, s32);
extern s32 func_800B7410(void *, s32);
extern s32 func_800B7598(const void *);
extern s32 func_800BA518(s32);
extern s32 func_800B90C4(s32);
extern s32 func_800B7170(u32, u8 *);

void func_800B8D98(u32 status, u8 *result)
{
    CdReadState *read = &D_800D3C68;
    u8 *countBase;
    u8 *flagsBase;
    CdReadState *final;
    u32 sector[3];
    s32 now;
    void (*complete)(u32, u8 *);

    __asm__("" : "=r"(read) : "0"(read));
    read->result = result;
    if ((u8)status != 1)
        goto bad_status;
    if (read->remaining <= 0)
        goto timestamp;
    {
        u32 sectorSize = read->sectorSize;
        /* Keep the sector-size load before materializing the comparison constant. */
        __asm__("" : : "r"(sectorSize));
        if (sectorSize == 0x200) {
            if (read->flags & 1) {
                func_800B7450(0);
                func_800B7430(sector, 3);
                func_800B7474(0);
                func_800B7450((u32)(unsigned long)func_800B8FF8);
            } else {
                func_800B7410(sector, 3);
            }
            now = func_800B7598(sector);
            countBase = (u8 *)&D_800D3C68.completed;
            if ((u32)now != *(u32 *)countBase) {
                func_800B8D80(D_800153DC);
                {
                    register CdReadState *errorState MATCH_REG("v1") =
                        (CdReadState *)(countBase - 0x20);
                    __asm__("" : "=r"(errorState) : "0"(errorState));
                    errorState->remaining = -1;
                }
            }
        }
        /* Anchor the reloads after helpers at the same offsets as retail. */
        flagsBase = (u8 *)&D_800D3C68.flags;
        __asm__("" : "=r"(flagsBase) : "0"(flagsBase));
        if (*(u32 *)flagsBase & 1) {
            func_800B7430(*(u8 **)(flagsBase - 40), *(u32 *)(flagsBase - 32));
        } else {
            CdReadState *record;
            u32 words;
            u8 *ptr;
            func_800B7410(*(u8 **)(flagsBase - 40), *(u32 *)(flagsBase - 32));
            record = (CdReadState *)(flagsBase - 0x30);
            __asm__("" : "=r"(record) : "0"(record));
            words = *(u32 *)(flagsBase - 32);
            ptr = *(u8 **)(flagsBase - 40);
            record->cursor = (u8 *)((unsigned long)ptr + 4U * words);
            record->remaining = (s32)((u32)record->remaining - 1U);
            record->completed = record->completed + 1;
        }
    }
    goto timestamp;
bad_status:
    read->remaining = -1;
timestamp:
    now = func_800BA518(-1);
    final = &D_800D3C68;
    __asm__("" : "=r"(final) : "0"(final));
    final->lastTick = now;
    if (final->remaining < 0)
        func_800B90C4(1);

    now = func_800BA518(-1);
    if (now > (s32)((u32)final->timeout + 1200U))
        final->remaining = -1;

    if (final->remaining != 0) {
        now = func_800BA518(-1);
        if (now <= (s32)((u32)final->timeout + 1200U))
            return;
    }

    func_800B700C(final->callback24);
    func_800B7020(final->callback28);
    if (final->flags & 1)
        func_800B7450(final->callback2C);
    func_800B7170(9, 0);
    complete = D_800D3C64;
    if (complete) {
        u32 response = 5;
        if (final->remaining == 0)
            response = 2;
        complete(response, result);
    }
}
