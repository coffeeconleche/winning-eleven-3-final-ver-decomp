#include "common.h"

extern volatile u32 jtbl_800E7020, jtbl_800E7024;

/* The firmware receives selector 0x57 in t1 and returns the table in v0.
 * The caller's return link lives in the original global slot. The two
 * blocks describe the firmware's caller-saved register and memory effects.
 * The saved link is restored explicitly before the compiler's leaf return. */
#define GET_BIOS_TABLE(table) __asm__ volatile( \
    ".set\tnoreorder\n" \
    "lui $1,%%hi(D_800E7018)\n" \
    "sw $31,%%lo(D_800E7018)($1)\n" \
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
    "lui $31,%%hi(D_800E7018)\n" \
    "lw $31,%%lo(D_800E7018)($31)\n" "nop\n" \
    ".set\treorder" \
    : : : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
      "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

void func_800AD430(void)
{
    register const u32 *table __asm__("$2");
    u32 entry;
    register s32 remaining __asm__("$9");

    GET_BIOS_TABLE(table);

    /* Slot 91 supplies the base for two published entry addresses. */
    entry = table[0x16C / 4];
    /* Load the slot before initializing the countdown. */
    __asm__("" : "=r"(entry) : "0"(entry));
    remaining = 11;
    {
        /* The native additions trap on signed overflow. Publish each
         * address before calculating the next one. */
        u32 address;
        __asm__ volatile("addi %0,%1,0x884" : "=r"(address) : "r"(entry), "r"(remaining) : "memory");
        jtbl_800E7020 = address;
        __asm__ volatile("addi %0,%1,0x894" : "=r"(address) : "r"(entry) : "memory");
        jtbl_800E7024 = address;
    }
    /* Keep the cursor advance before the countdown branch. */
    do {
        *(volatile u32 *)(entry + 0x594U) = 0;
        entry += 4;
        __asm__("" : "=r"(entry) : "0"(entry));
        --remaining;
    } while (remaining != 0);

    RESTORE_FIRMWARE_LINK();
}
