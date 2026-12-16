#include "common.h"

typedef struct {
    u8 bytes[32];
} CardSectorPrefix;

typedef struct {
    u8 bytes[4];
} CardWord;

extern CardSectorPrefix D_800E7348[15];
extern u32 D_800E734C[], D_800E7528[20];
extern u16 D_800E7350[];
extern u8 D_800E7578[0x80];

extern void func_800AD658(void *destination, u32 size);
extern s32 func_800C5D08(u32 channel, s32 sector, void *source);

s32 func_800C5E4C(u32 input)
{
    u32 channel = input;
    s32 i = 0;
    u8 *sector = D_800E7578;
    CardSectorPrefix *directory = D_800E7348;
    /* Keep the directory constants in the retail callee-saved slots. */
    register u32 unused_block __asm__("$23") = 0xA0U;
    register u32 end_link __asm__("$22") = 0xFFFFU;
    register s32 success __asm__("$21") = 1;

    do {
        CardSectorPrefix *entry;
        s32 offset;
        func_800AD658(sector, 0x80);
        offset = i * 32;
        entry = (CardSectorPrefix *)((u32)offset + (u32)directory);
        func_800AD658(entry, 0x20);
        *(u32 *)((u32)D_800E7348 + (u32)offset) = unused_block;
        *(u32 *)((u32)D_800E734C + (u32)offset) = 0;
        *(u16 *)((u32)D_800E7350 + (u32)offset) = end_link;
        /* Byte-aligned aggregates retain the native unaligned block-copy sequence. */
        *(CardSectorPrefix *)sector = *entry;
        {
            register u32 slot __asm__("$4") = channel;
            s32 next;
            next = i + 1;
            if (func_800C5D08(slot, next, sector) != success) {
                return 0;
            }
            i = next;
        }
    } while (i < 15);

    {
        u32 *entry;
        u8 *buffer;
        register s32 written __asm__("$19");
        u32 unused_link;

        /* Write the twenty unused replacement-sector links after the directory. */
        i = 0;
        unused_link = 0xFFFFFFFFU;
        buffer = sector;
        written = 1;
        entry = D_800E7528;
        do {
            *entry = unused_link;
            func_800AD658(buffer, 0x80);
            *(CardWord *)buffer = *(CardWord *)entry;
            {
                s32 result = func_800C5D08(channel, i + 16, buffer);
                ++i;
                if (result == written) {
                    ++entry;
                    continue;
                }
                return 0;
            }
        } while (i < 20);
        func_800AD658(buffer, 0x80);
        {
            register u32 slot __asm__("$4") = channel;
            register s32 header __asm__("$5") = 0;
            u8 *out;
            out = buffer;
            out[0] = 'M';
            out[1] = 'C';
            return func_800C5D08(slot, header, out) == 1;
        }
    }
}
