#include "common.h"

extern s16 width_limit __asm__("D_800CEAC8");
extern s16 height_limit __asm__("D_800CEACA");
extern u16 D_800CEAC8, D_800CEACA;
extern volatile u32 *D_800CEB9C;
extern u32 D_800E7048[], D_800E7070[];
extern u32 func_800B0290(u32);
extern void func_800B0248(u32);

#define UHALF(p, i) (*(u16 *)((u8 *)(p) + (i)))
#define SHALF(p, i) (*(s16 *)((u8 *)(p) + (i)))

/* The tied operands preserve register allocation and scheduling. These
 * constraints emit no instructions. The memory clobber keeps packet stores
 * in the original order, including when the input aliases a packet. */
#define CAP(x) __asm__("" : "=r"(x) : "0"(x))
#define AFTER(value, dependency) __asm__("" : "=r"(value) : "0"(value), "r"(dependency))
#define FENCE() __asm__ volatile("" : : : "memory")

s32 func_800AFAE4(u32 *record_arg, u32 packed_arg)
{
    register u32 *record __asm__("$8") = record_arg;
    register u32 packed __asm__("$9");
    register s32 extent __asm__("$3") = SHALF(record, 4);
    register u32 raw __asm__("$4") = UHALF(record, 4);
    register u32 width __asm__("$2");
    register u32 height __asm__("$3");
    register s32 above __asm__("$2");
    register u32 cap __asm__("$3");
    u32 left;

    /* Test these fields as signed halfwords and keep their raw bits for
     * writeback when the field is within the limit. */
    packed = packed_arg;
    if (extent < 0)
        goto zero_width;
    above = (width_limit - 1) < extent;
    cap = D_800CEAC8;
    if (above) {
        width = cap - 1;
    } else {
        width = raw;
    }
    goto width_ready;
zero_width:
    width = 0;
width_ready:
    extent = SHALF(record, 6);
    raw = UHALF(record, 6);
    UHALF(record, 4) = width;
    if (extent < 0)
        goto zero_height;
    above = (height_limit - 1) < extent;
    cap = D_800CEACA;
    if (above) {
        height = cap - 1;
    } else {
        height = raw;
    }
    goto height_ready;
zero_height:
    height = 0;
height_ready:
    left = UHALF(record, 0) & 63;
    UHALF(record, 6) = height;
    if (left || (UHALF(record, 4) & 63)) {
        register u32 mask __asm__("$6") = 0xFFFFFFU;
        register u32 area_end __asm__("$4") = 0xE4FFFFFFU;
        register u32 state_tag __asm__("$7") = 0x03FF0000U;
        register u32 *packet __asm__("$5") = D_800E7048;
        register u32 *state __asm__("$16") = D_800E7070;
        register u32 area_start __asm__("$17");
        register u32 area_offset __asm__("$18");
        register u32 link __asm__("$2");
        register u32 clear __asm__("$2");
        register u32 command __asm__("$6");
        register volatile u32 *status __asm__("$2");
        register u32 mode __asm__("$4");
        register u32 mode_opcode __asm__("$3");
        register u32 carry __asm__("$2");
        register u32 tail __asm__("$2");
        register s32 query __asm__("$4");

        /* The long packet links to the four-word GPU state packet. */
        __asm__("" : "=r"(mask), "=r"(area_end), "=r"(state_tag), "=r"(packet), "=r"(state)
                   : "0"(mask), "1"(area_end), "2"(state_tag), "3"(packet), "4"(state));
        link = (u32)state & mask;
        link |= 0x08000000U;
        area_start = 0xE3000000U;
        area_offset = 0xE5000000U;
        __asm__("" : "=r"(link), "=r"(area_start), "=r"(area_offset)
                   : "0"(link), "1"(area_start), "2"(area_offset));
        packet[0] = link;
        clear = 0xE6000000U;
        command = packed & mask;
        command |= 0x60000000U;
        packet[4] = clear;
        status = D_800CEB9C;
        CAP(status);
        mode_opcode = 0xE1000000U;
        packet[1] = area_start;
        packet[2] = area_end;
        packet[3] = area_offset;
        mode = *status;
        CAP(mode);
        carry = (packed >> 31) << 10;
        carry |= mode_opcode;
        packet[6] = command;
        FENCE();
        packet[5] = (mode & 0x7FF) | carry;
        tail = record[0];
        CAP(tail);
        state_tag |= 0xFFFFU;
        AFTER(state_tag, tail);
        packet[7] = tail;
        tail = record[1];
        CAP(tail);
        query = 3;
        AFTER(query, tail);
        state[0] = state_tag;
        packet[8] = tail;
        /* Restore the draw area start, draw area end and drawing offset. */
        state[1] = func_800B0290(query) | area_start;
        state[2] = func_800B0290(4) | 0xE4000000U;
        state[3] = func_800B0290(5) | area_offset;
    } else {
        register u32 tag __asm__("$2") = 0x05FFFFFFU;
        register u32 mask __asm__("$3") = 0xFFFFFFU;
        register u32 *packet __asm__("$6") = D_800E7048;
        register u32 clear __asm__("$2");
        register u32 command __asm__("$3");
        register u32 prefix __asm__("$5");
        register u32 mode_opcode __asm__("$3");
        register volatile u32 *status __asm__("$2");
        register u32 mode __asm__("$4");
        register u32 carry __asm__("$2");

        __asm__("" : "=r"(tag), "=r"(mask), "=r"(packet)
                   : "0"(tag), "1"(mask), "2"(packet));
        packet[0] = tag;
        clear = 0xE6000000U;
        command = packed & mask;
        prefix = 0x02000000U;
        __asm__("" : "=r"(clear), "=r"(command), "=r"(prefix)
                   : "0"(clear), "1"(command), "2"(prefix));
        packet[1] = clear;
        status = D_800CEB9C;
        CAP(status);
        command |= prefix;
        mode = *status;
        CAP(mode);
        carry = (packed >> 31) << 10;
        packet[3] = command;
        FENCE();
        mode_opcode = 0xE1000000U;
        carry |= mode_opcode;
        packet[2] = (mode & 0x7FF) | carry;
        packet[4] = record[0];
        packet[5] = record[1];
    }

    func_800B0248((u32)D_800E7048);
    {
        register s32 zero __asm__("$2") = 0;
        CAP(zero);
        return zero;
    }
}
