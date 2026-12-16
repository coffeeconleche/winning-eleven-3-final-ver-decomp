#include "common.h"

/* The copy bounds are the original labels following this routine. */
extern const u32 D_800C5CF8[];
extern const u32 D_800C5D04[];

void func_800C5C88(void)
{
    register volatile u32 **table __asm__("$2");
    register volatile u32 *base __asm__("$2");
    register const u32 *source __asm__("$10");
    register const u32 *end __asm__("$9");
    register u32 word __asm__("$3");

    /* Preserve the caller's link while using the BIOS selector in t1. */
    __asm__ volatile(
        ".set noreorder\n.set noat\n"
        "lui $1,%%hi(D_800E7338)\n"
        "sw $31,%%lo(D_800E7338)($1)\n"
        "jal func_800AD3D8\nnop\n"
        "addiu $9,$0,0x56\n"
        "addiu $10,$0,0xB0\n"
        "jalr $10\nnop\n"
        ".set at\n.set reorder"
        : "=r"(table)
        :
        : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11",
          "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory");

    base = table[0x18 / sizeof(u32)];
    source = D_800C5CF8;
    end = D_800C5D04;
    do {
        word = *source;
        base[0x70 / sizeof(u32)] = word;
        /* Advance the source after publishing this word. */
        __asm__("" : "=r"(source) : "0"(source), "m"(base[0x70 / sizeof(u32)]));
        ++source;
        ++base;
    } while (source != end);

    /* Make the copied instructions visible, then restore the incoming link. */
    __asm__ volatile(
        ".set noreorder\n.set noat\n"
        "jal func_800AD4A8\nnop\n"
        "jal func_800ACE68\nnop\n"
        "lui $31,%%hi(D_800E7338)\n"
        "lw $31,%%lo(D_800E7338)($31)\nnop\n"
        ".set at\n.set reorder"
        : "=r"(base), "=r"(word)
        : "0"(base), "1"(word)
        : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
          "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory");
}
