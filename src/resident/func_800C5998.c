/* BIOS 0xB0 service 0x4E. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800C5998\n"
    ".ent func_800C5998\n"
    "func_800C5998:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xB0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x4E\n"
    ".set reorder\n"
    ".end func_800C5998\n");
