/* Tail-transfer through the mutable dispatch slot at 0x800E7024. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800AD41C\n"
    ".ent func_800AD41C\n"
    "func_800AD41C:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "lui $t1,%hi(jtbl_800E7024)\n"
    "lw $t1,%lo(jtbl_800E7024)($t1)\n"
    "nop\n"
    "jr $t1\n"
    "nop\n"
    ".set reorder\n"
    ".end func_800AD41C\n");
