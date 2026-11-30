#ifndef WE3_BIOS_A0_H
#define WE3_BIOS_A0_H

/*
 * The PS1 A0 and B0 BIOS vectors take the service selector in $t1.
 * Jump through $t2 so the BIOS receives the caller's arguments and return
 * address directly. The selector is loaded in the jump's delay slot.
 */
#define PSX_BIOS_STUB(name, vector, selector) \
    __asm__( \
        ".text\n" \
        ".globl " #name "\n" \
        ".ent " #name "\n" \
        #name ":\n" \
        ".frame $sp,0,$31\n" \
        ".set noreorder\n" \
        "addiu $10,$0," #vector "\n" \
        "jr $10\n" \
        "addiu $9,$0," #selector "\n" \
        ".set reorder\n" \
        ".end " #name "\n" \
    )

#define PSX_BIOS_A0_STUB(name, selector) PSX_BIOS_STUB(name, 0xA0, selector)

#endif
