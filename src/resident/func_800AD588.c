#include "common.h"

/* The firmware receives selector 0x57 in t1 and returns the table in v0.
 * The caller's return link lives in the original global slot. The two
 * blocks describe the firmware's caller-saved register and memory effects.
 * The saved link is restored explicitly before the compiler's leaf return. */
#define GET_BIOS_TABLE(table) __asm__ volatile( \
    ".set\tnoreorder\n" \
    "lui $1,%%hi(D_800E7038)\n" \
    "sw $31,%%lo(D_800E7038)($1)\n" \
    "jal func_800AD3D8\n" "nop\n" \
    "addiu $9,$0,0x57\n" \
    "addiu $10,$0,0xB0\n" \
    "jalr $10\n" "nop\n" \
    ".set\treorder" \
    : "=r"(table) : : "$1", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
      "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

#define RESTORE_FIRMWARE_LINK() __asm__ volatile( \
    ".set\tnoreorder\n" \
    "jal func_800AD4A8\n" "nop\n" \
    "jal func_800ACE68\n" "nop\n" \
    "lui $31,%%hi(D_800E7038)\n" \
    "lw $31,%%lo(D_800E7038)($31)\n" "nop\n" \
    ".set\treorder" \
    : : : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
      "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

void func_800AD588(void)
{
    register const u32 *table __asm__("$2");
    u32 entry;
    register s32 remaining __asm__("$10");

    GET_BIOS_TABLE(table);

    /* t2 counts stores, and the destination cursor lives in v1. */
    remaining = 9;
    entry = table[0x16C / 4];
    {
        register u32 cursor __asm__("$3");
        /* Keep the original load delay before the trapping addition. */
        __asm__ volatile("nop\naddi %0,%1,0x62C"
                         : "=r"(cursor) : "r"(entry) : "memory");
        /* Keep the advance ahead of the countdown branch. */
        do {
            *(volatile u32 *)cursor = 0;
            cursor += 4;
            __asm__("" : "=r"(cursor) : "0"(cursor));
            --remaining;
        } while (remaining != 0);
    }

    RESTORE_FIRMWARE_LINK();
}
