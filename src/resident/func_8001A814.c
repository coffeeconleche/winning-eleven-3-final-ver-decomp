#include "common.h"

extern volatile u8 scratchIndex __asm__("0x1F80029D");
extern u8 initialIndex __asm__("0x1F80029D");
extern u8 D_80106B6C[];
extern u8 D_800E8208[];
extern u8 D_800F3560[];
extern void func_80019E90(const u8 *vertices, u8 *packet);

/* On R3000 the shift consumes the low five count bits and writes one GPR.
 * The compiler memory clobber keeps both scratch reads before the shift. */
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_SHIFTS)
#define PACKET_SLOT_SHIFT(dest, value, count) __asm__("sllv %0,%1,%2" : "=r"(dest) : "r"(value), "r"(count) : "memory")
#else
#define PACKET_SLOT_SHIFT(dest, value, count) ((dest) = (value) << ((count) & 31U))
#endif

void func_8001A814(u8 *record)
{
    register s32 index __asm__("$5") = record[0x38D];
    s32 field2;
    s32 field6;
    u32 offset;
    u8 *bank;
    u8 *packet;
    u8 *first;
    u8 frameSpace[8];

    /* Reserve the retail frame's unused sp+0x10 through sp+0x17. The
     * original purpose is unknown. The output constraint emits no access. */
    __asm__("" : "=m"(frameSpace));
    /* Initialize the scratch transform used by the projection helper. */
    *(s16 *)0x1F800124 = 0;
    *(s16 *)0x1F800126 = 0;
    *(s16 *)0x1F800128 = 0;
    field2 = *(s16 *)(record + 2);
    *(s32 *)0x1F800140 = 0;
    index -= 1;
    *(s32 *)0x1F80013C = field2;
    field6 = *(s16 *)(record + 6);
    first = D_80106B6C;
    offset = index * 160;
    {
        register u32 selector __asm__("$2") = initialIndex;
        u32 packetOffset = offset + 0x50;
        bank = D_800E8208 + selector * 15040;
        {
            register s32 firstOffset __asm__("$2") = index * 128;
            packet = (u8 *)((u32)bank + packetOffset);
            first = (u8 *)((u32)firstOffset + (u32)first);
        }
    }
    *(s32 *)0x1F800144 = field6;
    func_80019E90(first, packet);
    {
        register u32 mask __asm__("$6") = 0xFFFFFF;
        offset += (u32)bank;
        {
            volatile u32 *scratch = (volatile u32 *)0x1F800000;
            u32 four = 4;
            u32 high = 0xFF000000;
            u32 previous;
            register u32 count __asm__("$3");
            register u32 selector __asm__("$2");
            u32 value;
            u32 *entry;

            /* Splice the packet into the ordering list, reloading both selectors after the first store. */
            previous = *(u32 *)(offset + 0x50);
            count = *scratch;
            selector = scratchIndex;
            PACKET_SLOT_SHIFT(count, four, count);
            selector <<= 14;
            selector += count;
            value = *(u32 *)((u32)D_800F3560 + selector);
            *(u32 *)(offset + 0x50) = (previous & high) | (value & mask);
            {
                u8 *table = D_800F3560;
                count = *scratch;
                selector = scratchIndex;
                PACKET_SLOT_SHIFT(four, four, count);
                selector <<= 14;
                selector += four;
                entry = (u32 *)(selector + (u32)table);
                *entry = (*entry & high) | ((u32)packet & mask);
            }
        }
    }
}
