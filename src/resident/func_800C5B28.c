/*
 * The installer copies this veneer and the following assembly padding.
 * Preserve the caller's link while jumping to the copied handler.
 */
__asm__(
    ".text\n"
    ".globl func_800C5B28\n"
    ".ent func_800C5B28\n"
    "func_800C5B28:\n"
    ".frame $sp,0,$31\n"
    ".set noreorder\n"
    "lui $2,%hi(D_A000DFAC)\n"
    "addiu $2,$2,%lo(D_A000DFAC)\n"
    "jr $2\n"
    "nop\n"
    ".set reorder\n"
    ".end func_800C5B28\n"
);
