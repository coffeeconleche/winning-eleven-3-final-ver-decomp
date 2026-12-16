/* Invoke the PS1 syscall handler with operation 2, then return. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl func_800ACE68\n"
    ".ent func_800ACE68\n"
    "func_800ACE68:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "addiu $a0,$zero,0x02\n"
    "syscall 0\n"
    "jr $ra\n"
    "nop\n"
    ".set reorder\n"
    ".end func_800ACE68\n");
