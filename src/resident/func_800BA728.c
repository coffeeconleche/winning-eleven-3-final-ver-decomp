/* BIOS 0xC0 service 0x0A. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800BA728\n"
    ".ent func_800BA728\n"
    "func_800BA728:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xC0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x0A\n"
    ".set reorder\n"
    ".end func_800BA728\n");
