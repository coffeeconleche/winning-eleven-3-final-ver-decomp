/* Tail-transfer through the mutable dispatch slot at 0x800E7020. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800AD408\n"
    ".ent func_800AD408\n"
    "func_800AD408:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "lui $t1,%hi(jtbl_800E7020)\n"
    "lw $t1,%lo(jtbl_800E7020)($t1)\n"
    "nop\n"
    "jr $t1\n"
    "nop\n"
    ".set reorder\n"
    ".end func_800AD408\n");
