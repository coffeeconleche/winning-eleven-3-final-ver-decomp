/* BIOS 0xB0 service 0x4F. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800C6058\n"
    ".ent func_800C6058\n"
    "func_800C6058:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xB0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x4F\n"
    ".set reorder\n"
    ".end func_800C6058\n");
