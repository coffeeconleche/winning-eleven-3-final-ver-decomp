#include "common.h"

extern const u32 patchStart[] __asm__("func_800AD570");
extern const u32 D_800AD580[];
extern volatile u32 D_800E702C;

u32 func_800AD4E4(void)
{
    register const u32 *table __asm__("$2");
    register const u32 *source __asm__("$10");
    register const u32 *end __asm__("$9");
    register u32 address __asm__("$2");
    u32 published;
    u32 word;

    /* The BIOS entry returns its table in v0. Save the incoming link
     * in the retail global so this routine keeps its frame-free layout. */
    __asm__ volatile(
        ".set noreorder\n"
        "lui $1,%%hi(D_800E7028)\n"
        "sw $31,%%lo(D_800E7028)($1)\n"
        "jal func_800AD3D8\n"
        "nop\n"
        "addiu $9,$0,0x57\n"
        "addiu $10,$0,0xB0\n"
        "jalr $10\n"
        "nop\n"
        ".set reorder"
        : "=r"(table)
        :
        : "$1", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
          "$24", "$25", "hi", "lo", "memory");

    source = patchStart;
    end = D_800AD580;
    address = table[0x16C / 4];
    /* Keep the BIOS pointer addition trapping on signed overflow. */
    __asm__("addi %0,%1,0x7A0" : "=r"(published) : "r"(address));
    D_800E702C = published;

    do {
        word = *source;
        *(volatile u32 *)(address + 0x3D8U) = word;
        *(volatile u32 *)(address + 0x4E0U) = word;
        address += 4;
        /* Advance both pointers before the loop test, with an empty delay slot. */
        __asm__ volatile("" : "=r"(address) : "0"(address));
        ++source;
    } while (source != end);

    __asm__ volatile(
        ".set noreorder\n"
        "jal func_800AD4A8\n"
        "nop\n"
        "jal func_800ACE68\n"
        "nop\n"
        "lui $31,%%hi(D_800E7028)\n"
        "lw $31,%%lo(D_800E7028)($31)\n"
        ".set reorder"
        :
        :
        : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
          "$24", "$25", "hi", "lo", "memory");
    return D_800E702C;
}
