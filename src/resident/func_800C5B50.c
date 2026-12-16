#include "common.h"

extern const u32 D_800C5B28[];
extern const u32 D_800C5B3C[];

void func_800C5B50(void)
{
    register volatile u32 **biosTable __asm__("$2");
    volatile u32 *table;
    u32 word;
    register u32 high __asm__("$9");
    register u32 low __asm__("$10");
    volatile u32 *destination;
    register const u32 *source __asm__("$10");
    register const u32 *end __asm__("$9");

    /* Save the incoming link outside the stack and obtain the BIOS table.
     * The final call sequence restores the link before the C return. */
    __asm__ volatile(
        ".set noreorder\n"
        "lui $1,%%hi(D_800E7328)\n"
        "sw $31,%%lo(D_800E7328)($1)\n"
        "jal func_800AD3D8\n"
        "nop\n"
        "addiu $9,$0,0x56\n"
        "addiu $10,$0,0xB0\n"
        "jalr $10\n"
        "nop\n"
        ".set reorder"
        : "=r"(biosTable)
        :
        : "$1", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
          "$24", "$25", "hi", "lo", "memory");

    table = biosTable[6];
    word = table[28];
    /* Retain the two word reads and the mask before shifting the high half. */
    high = (u16)word;
    __asm__("" : "=r"(high) : "0"(high));
    high <<= 16;
    __asm__("" : "=r"(high) : "0"(high));
    word = table[29];
    low = (u16)word;
    word = high + low;
    destination = (volatile u32 *)(word + 0x28U);
    source = D_800C5B28;
    end = D_800C5B3C;

    do {
        word = *source;
        *destination = word;
        /* Keep the source increment after the copied word is stored. */
        __asm__("" : "=r"(source) : "0"(source), "m"(*destination));
        ++source;
        ++destination;
    } while (source != end);

    /* Publish the copy end in the helper's delay slot, then reload the link. */
    __asm__ volatile(
        ".set noreorder\n"
        "lui $1,0x1\n"
        "jal func_800AD4A8\n"
        "sw %0,-0x2004($1)\n"
        "lui $31,%%hi(D_800E7328)\n"
        "lw $31,%%lo(D_800E7328)($31)\n"
        "nop\n"
        ".set reorder"
        :
        : "r"(destination)
        : "$1", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
          "$24", "$25", "hi", "lo", "memory");
}
