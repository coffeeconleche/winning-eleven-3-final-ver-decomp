/* Invoke the PS1 syscall handler with operation 1, then return. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800AD3D8\n"
    ".ent func_800AD3D8\n"
    "func_800AD3D8:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $a0,$zero,0x01\n"
    "syscall 0\n"
    "jr $ra\n"
    "nop\n"
    ".set reorder\n"
    ".end func_800AD3D8\n");
