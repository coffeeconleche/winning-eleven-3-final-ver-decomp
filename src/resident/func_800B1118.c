/* BIOS 0xA0 service 0x2A. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800B1118\n"
    ".ent func_800B1118\n"
    "func_800B1118:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xA0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x2A\n"
    ".set reorder\n"
    ".end func_800B1118\n");
