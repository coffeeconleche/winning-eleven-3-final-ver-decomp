#include "common.h"

extern const u32 D_800C5B3C[];
/* The end of the copied instruction words is the next entry point. */
extern const u32 copyEnd[] __asm__("func_800C5B50");

void func_800C5BE4(void)
{
    register volatile u32 **table __asm__("$2");
    register volatile u32 *base __asm__("$2");
    register const u32 *source __asm__("$10");
    register const u32 *end __asm__("$9");
    register u32 word __asm__("$8");
    register u32 previous __asm__("$3");

    /* Preserve the caller's link while using the BIOS selector in t1. */
    __asm__ volatile(
        ".set noreorder\n.set noat\n"
        "lui $1,%%hi(D_800E7328)\n"
        "sw $31,%%lo(D_800E7328)($1)\n"
        "jal func_800AD3D8\nnop\n"
        "addiu $9,$0,0x57\n"
        "addiu $10,$0,0xB0\n"
        "jalr $10\nnop\n"
        ".set at\n.set reorder"
        : "=r"(table)
        :
        : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11",
          "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory");

    base = table[0x16C / sizeof(u32)];
    /* The original reads the first destination word before replacing it. */
    previous = base[0x9C8 / sizeof(u32)];
    /* Materialize the copy bounds after the original destination read. */
    __asm__("" : : "r"(previous) : "$9", "$10");
    source = D_800C5B3C;
    end = copyEnd;
    do {
        word = *source;
        base[0x9C8 / sizeof(u32)] = word;
        /* Advance the source after publishing this word. */
        __asm__("" : "=r"(source) : "0"(source), "m"(base[0x9C8 / sizeof(u32)]));
        ++source;
        ++base;
    } while (source != end);

    /* Make the copied instructions visible, then restore the incoming link. */
    __asm__ volatile(
        ".set noreorder\n.set noat\n"
        "jal func_800AD4A8\nnop\n"
        "lui $31,%%hi(D_800E7328)\n"
        "lw $31,%%lo(D_800E7328)($31)\nnop\n"
        ".set at\n.set reorder"
        : "=r"(base), "=r"(previous)
        : "0"(base), "1"(previous)
        : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
          "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory");
}
