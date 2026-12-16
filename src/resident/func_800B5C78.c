#include "common.h"

extern const u32 D_800B5D24[6];
extern const u32 D_800B5D3C[6];
extern const u32 D_800B5D54[];

/* The caller's link lives in D_800E71B8 across the firmware calls. The
 * first block returns the BIOS result in v0. The last block restores ra
 * before the compiler's leaf return. The compiler models both memory and
 * caller-saved register effects. The BIOS selector is passed in t1. */
#define ENTER_BIOS(result) __asm__ volatile( \
    ".set\tnoreorder\n" \
    "lui $1,%%hi(D_800E71B8)\n" \
    "sw $31,%%lo(D_800E71B8)($1)\n" \
    "jal func_800AD3D8\n" "nop\n" \
    "addiu $9,$0,0x56\n" \
    "addiu $10,$0,0xB0\n" \
    "jalr $10\n" \
    "nop\n" ".set\treorder" \
    : "=r"(result) : : "$1", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
      "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

#define LEAVE_BIOS() __asm__ volatile( \
    ".set\tnoreorder\n" \
    "jal func_800AD4A8\n" "nop\n" \
    "jal func_800ACE68\n" "nop\n" \
    "lui $31,%%hi(D_800E71B8)\n" \
    "lw $31,%%lo(D_800E71B8)($31)\n" "nop\n" ".set\treorder" \
    : : : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
      "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

void func_800B5C78(void)
{
    register volatile u32 *handler __asm__("$15");
    volatile u32 *cursor;
    register const u32 *pattern __asm__("$10");
    u8 *biosTable;
    register const u32 *end __asm__("$9");
    u32 address;

    ENTER_BIOS(biosTable);
    /* The returned table's slot six supplies the routine to inspect. */
    address = *(u32 *)(biosTable + 0x18);
    __asm__("" : "=r"(address) : "0"(address));
    address += 0x28;
    cursor = (volatile u32 *)address;
    handler = cursor;

    pattern = D_800B5D24;
    end = D_800B5D3C;
    do {
        register u32 expected __asm__("$3") = *pattern;
        register u32 actual __asm__("$11") = *cursor;
        __asm__("" : : "r"(expected), "r"(actual) : "memory");
        pattern++;
        cursor++;
        if (expected != actual) {
            goto done;
        }
    } while ((u32)pattern != (u32)end);
    /* Replace the six words only after the complete signature matches. */
    cursor = handler;
    pattern = D_800B5D3C;
    end = D_800B5D54;
    do {
        {
            register u32 word __asm__("$3") = *pattern;
            *cursor = word;
        }
        __asm__("" : : : "memory");
        pattern++;
        cursor++;
    } while ((u32)pattern != (u32)end);

done:
    LEAVE_BIOS();
}
