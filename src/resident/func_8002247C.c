#include "types.h"

/* Partial byte views; record sizes and the random helper's original API are
 * provisional. Scratchpad bytes are intentionally re-read around helper calls.
 * Empty constraints and register names retain the observed allocation and
 * read scheduling with gcc272-dos; the handoff contains a defined guest
 * reference and omission measurements. The alternate names below are real
 * aliases of the indicated symbols, not additional storage. */
extern u8 D_800FF748[];
extern u8 D_800E7620[], D_800F0420[], D_800E78A8[];
extern u8 D_800EF788[], D_800EF789[], D_800EF78A[], D_800EF78B[];
extern u8 D_800C6AF0[], D_800C6AF1[];
extern u8 formation0[] __asm__("D_800C6AF0");
extern u8 formation1[] __asm__("D_800C6AF1");
extern s32 func_8001E6B8(s32);

void func_8002247C(void)
{
    register u8 *base = D_800FF748;
    register u8 *scratch __asm__("$23") = (u8 *)0x1F800000;
    register u32 side22;
    u32 side88;
    register u32 side8;
    u8 *side_scratch;
    register u8 side __asm__("$19");
    register u32 slot __asm__("$17");
    register u32 raw;
    register u32 result;
    register u32 player;
    register u32 count __asm__("$17");
    u32 roster;
    register u32 slot_index;
    register u32 map_index;
    register u32 raw_slot __asm__("$17");
    register u32 mapped_address;
    u32 selector_a, selector_b;
    register u32 limit __asm__("$5");
    u8 *address;
    register u32 scaled __asm__("$3");
    register s32 random;

    for (side = 0; (u8)side < 2; side++) {
        slot = 0;
        side8 = (u8)side;
        side_scratch = scratch + side8;
        side22 = side8 * 22;
        side88 = side8 * 88;
        do {
            raw = scratch[0x2E2];
            __asm__("" : "=r"(raw) : "0"(raw));
            switch ((u8)raw) {
            case 0:
            case 2:
            case 3:
                if (side8 != 0) goto identity;
                player = scratch[0x2DD];
                __asm__("" : "=r"(player) : "0"(player));
                player = (u8)player;
                goto mapped;
            case 1:
                player = side_scratch[0x2DD];
            mapped:
                roster = (player * 22 + (u32)base) + 0x8AEA;

                map_index = (u8)slot;
                mapped_address = roster + map_index;

                result = *(u8 *)mapped_address;
                raw_slot = slot;

                slot_index = (u8)raw_slot;
                break;
            case 4:
            default:
            identity:
                result = slot;
                slot_index = (u8)slot;

                break;
            }
            address = D_800E7620 + side22;
            __asm__("" : "=r"(address) : "0"(address));
            address[slot_index] = result;
            __asm__ __volatile__("" : : : "memory");
            {
                register u32 side_roster __asm__("$2") = side22 + (u32)base;

                side_roster += 0x8E9C;

                side_roster += slot_index;
                scaled = slot_index * 4;
                __asm__("" : "=r"(scaled) : "0"(scaled), "r"(side_roster));
                *(u8 *)side_roster = result;
            }
            __asm__ __volatile__("" : : : "memory");
            address = D_800F0420 + side22;
            __asm__("" : "=r"(address) : "0"(address));
            D_800EF788[scaled + side88] = address[slot_index];
            __asm__ __volatile__("" : : : "memory");
            address = D_800E78A8 + side22;
            __asm__("" : "=r"(address) : "0"(address));
            {
                register u32 source __asm__("$2") = (u32)address + slot_index;

                D_800EF789[scaled + side88] = *(u8 *)source;
            }
            raw = scratch[0x298];
            __asm__ __volatile__("" : : : "memory");
            {
                u32 four = 4;
                __asm__("" : "=r"(raw) : "0"(raw), "r"(four));
                if ((u8)raw == four) {
                    random = func_8001E6B8(5);
                    switch ((u8)random) {
                    case 0:
                    case 4:
                        if (func_8001E6B8(3) != 0) {
                            goto set_two;
                        }
                    case 1:
                    case 3:
                        D_800EF78A[side88 + (u8)slot * 4] = random;
                        break;
                    case 2:
                    default:
                    set_two:
                        {
                            register u32 offset __asm__("$2") = (u8)slot * 4 + side88;
                            register u32 two __asm__("$3") = 2;
                            D_800EF78A[offset] = two;
                        }
                        break;
                    }
                }
            }
            D_800EF78B[side88 + (u8)slot * 4] = 0;
            slot++;
        } while ((u8)slot < 22);
        {
            register u32 index __asm__("$5") = (u8)side;
            register u8 *hidden __asm__("$23") = scratch;
            register u8 *sp __asm__("$4");
            __asm__("" : "=r"(hidden) : "0"(hidden));
            sp = hidden + index;
            selector_a = *(volatile u8 *)(sp + 0x2DD);
            selector_b = *(volatile u8 *)(sp + 0x2DD);
            sp[0x2FD] = D_800C6AF0[selector_a * 2] >> 2;
            ((u8 *)((u32)base + index))[0xABDC] = formation0[selector_b * 2] & 3;
            selector_a = *(volatile u8 *)(sp + 0x2DD);
            selector_b = *(volatile u8 *)(sp + 0x2DD);
            sp[0x301] = D_800C6AF1[selector_a * 2] >> 4;
            sp[0x303] = formation1[selector_b * 2] & 15;
        }
    }
    raw = scratch[0x2E2];
    __asm__("" : "=r"(raw) : "0"(raw));
    switch ((u8)raw) {
    case 0:
    case 2:
    case 3:
        count = 1;
        break;
    case 1:
        count = 2;
        break;
    case 4:
    default:
        return;
    }
    limit = (u8)count;
    for (side = 0; (u8)side < limit; side++) {
        ((u8 *)((u32)scratch + (u8)side))[0x2FD] = ((u8 *)((u32)base + ((u8 *)((u32)scratch + (u8)side))[0x2DD]))[0x89BD] >> 2;
        ((u8 *)((u32)base + (u8)side))[0xABDC] = ((u8 *)((u32)base + ((u8 *)((u32)scratch + (u8)side))[0x2DD]))[0x89BD] & 3;
        {
            register u32 first __asm__("$2") = *(volatile u8 *)((u32)scratch + (u8)side + 0x2DD);
            register u32 second __asm__("$3") = *(volatile u8 *)((u32)scratch + (u8)side + 0x2DD);
            __asm__("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
            ((u8 *)((u32)scratch + (u8)side))[0x301] = ((u8 *)((u32)base + first))[0x89E8] >> 4;
            ((u8 *)((u32)scratch + (u8)side))[0x303] = ((u8 *)((u32)base + second))[0x89E8] & 15;
        }
    }
}
