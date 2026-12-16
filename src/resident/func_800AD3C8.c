/* BIOS 0xB0 service 0x15. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800AD3C8\n"
    ".ent func_800AD3C8\n"
    "func_800AD3C8:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xB0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x15\n"
    ".set reorder\n"
    ".end func_800AD3C8\n");
