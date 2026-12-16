/* BIOS 0xB0 service 0x3F. The tail jump keeps the caller's link. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800B8D80\n"
    ".ent func_800B8D80\n"
    "func_800B8D80:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $t2,$zero,0xB0\n"
    "jr $t2\n"
    "addiu $t1,$zero,0x3F\n"
    ".set reorder\n"
    ".end func_800B8D80\n");
