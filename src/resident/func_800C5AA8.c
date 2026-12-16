#include "common.h"

/* The BIOS B0 entry receives selector 0x4C in t1. A tail dispatch keeps
 * the incoming link in ra for the BIOS handler. */
void func_800C5AA8(void);

__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800C5AA8\n"
    ".ent func_800C5AA8\n"
    "func_800C5AA8:\n"
    ".frame $sp,0,$31\n"
    ".mask 0x00000000,0\n"
    ".fmask 0x00000000,0\n"
    ".set noreorder\n"
    "addiu $10,$0,0xB0\n"
    "jr $10\n"
    "addiu $9,$0,0x4C\n"
    ".set reorder\n"
    ".end func_800C5AA8");
