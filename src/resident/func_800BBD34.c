#include "common.h"

extern u8 *D_8010C2A8[];
extern void func_800BC3D8(s16, s16);
extern void func_800C0930(s16);

#define REG(name) __asm__(name)
#define FIELD(type, base, offset) (*(type *)((base) + (offset)))
#define READ(type, base, offset) FIELD(volatile type, base, offset)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
/* The bank pointer is reloaded for each access through the flags view. */
#define RELOAD_ENTRY(dst) do { \
    (dst) = *rowSlot; \
    (dst) = (u8 *)(offset + (u32)(dst)); \
} while (0)

void func_800BBD34(s32 group, s32 index)
{
    register s32 savedGroup REG("$18") = group;
    register s32 savedIndex REG("$17") = index;
    register u8 *entry;
    register u8 *volatile *rowSlot;
    register u32 offset;
    register u8 *base REG("$3");
    register u32 age;
    register s32 threshold;
    register u8 *flagsEntry REG("$3");
    register u8 *testEntry REG("$2");
    register u32 mask;
    register s32 next;

    {
        register u32 highGroup = (u32)group << 16;
        register u8 **table REG("$3") = D_8010C2A8;
        __asm__("" : "=r"(highGroup), "=r"(table) : "0"(highGroup), "1"(table));
        rowSlot = (u8 *volatile *)((u32)((s32)highGroup >> 14) + (u32)table);
    }
    {
        register s32 recordIndex REG("$3") = (s16)index;
        register u32 scaled REG("$2") = (u32)recordIndex * 11U;
        offset = scaled << 4;
    }
    base = *rowSlot;
    entry = (u8 *)((u32)base + offset);
    KEEP(entry);
    age = FIELD(u8, entry, 0x21);
    threshold = FIELD(s8, entry, 0x20);
    age++;
    FIELD(u8, entry, 0x21) = age;
    if (threshold == 0) {
        __asm__ volatile("" : : : "$3");
        FIELD(u32, entry, 0x88) = 0;
        FIELD(u8, entry, 0x1C) = 0;
        FIELD(u32, entry, 0x90) = 0;
        RELOAD_ENTRY(testEntry);
        if (FIELD(u32, testEntry, 0x98) & 0x400U)
            FIELD(u32, entry, 0) = FIELD(u32, entry, 0xC);
        else
            FIELD(u32, entry, 0) = FIELD(u32, entry, 4);
        return;
    }
    /* The increment wraps at byte width before this signed comparison. */
    if ((s8)age < threshold) {
        register u32 value;
        register u32 pending;
        FIELD(u32, entry, 0x88) = 0;
        FIELD(u8, entry, 0x1C) = 0;
        FIELD(u32, entry, 0x90) = 0;
        RELOAD_ENTRY(testEntry);
        if (FIELD(u32, testEntry, 0x98) & 0x400U) {
            value = READ(u32, entry, 0xC);
            pending = READ(u32, entry, 0xC);
            FIELD(u32, entry, 0) = value;
        } else {
            value = READ(u32, entry, 4);
            pending = FIELD(u32, entry, 4);
            FIELD(u32, entry, 0) = value;
        }
        FIELD(u32, entry, 8) = pending;
        return;
    }

    mask = ~1U;
    RELOAD_ENTRY(flagsEntry);
    FIELD(u32, flagsEntry, 0x98) &= mask;
    {
        register u32 flags REG("$2");
        RELOAD_ENTRY(flagsEntry);
        flags = FIELD(u32, flagsEntry, 0x98);
        mask = ~8U;
        FIELD(u32, flagsEntry, 0x98) = flags & mask;
        RELOAD_ENTRY(flagsEntry);
        flags = FIELD(u32, flagsEntry, 0x98);
        mask = ~2U;
        FIELD(u32, flagsEntry, 0x98) = flags & mask;
    }
    RELOAD_ENTRY(flagsEntry);
    FIELD(u32, flagsEntry, 0x98) |= 0x200U;
    RELOAD_ENTRY(flagsEntry);
    FIELD(u32, flagsEntry, 0x98) |= 4U;
    FIELD(u8, entry, 0x14) = 0;
    RELOAD_ENTRY(testEntry);
    if (FIELD(u32, testEntry, 0x98) & 0x400U)
        FIELD(u32, entry, 8) = FIELD(u32, entry, 0xC);
    else
        FIELD(u32, entry, 8) = FIELD(u32, entry, 4);

    /* The chained record uses signed bytes. Both following scans use the
     * original arguments packed into the same signed halfword. */
    next = FIELD(s8, entry, 0x22);
    if (next != -1) {
        s32 nextGroup;
        s32 nextIndex;
        register u32 tag REG("$4");

        __asm__ volatile("" : : : "memory");
        nextGroup = FIELD(s8, entry, 0x22);
        nextIndex = FIELD(s8, entry, 0x23);
        FIELD(u8, entry, 0x14) = 0;
        func_800BC3D8(nextGroup, nextIndex);
        tag = (u32)savedIndex << 8;
        func_800C0930((s16)((u32)savedGroup | tag));
    }
    {
        register u32 tag REG("$4") = (u32)savedIndex << 8;
        func_800C0930((s16)((u32)savedGroup | tag));
    }
    FIELD(s32, entry, 0x90) = FIELD(s16, entry, 0x54);
}
