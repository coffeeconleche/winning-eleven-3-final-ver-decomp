/* The EXE entry establishes its own machine state before calling C code. */
__asm__(
    ".text\n"
    ".globl func_800156C4\n"
    ".ent func_800156C4\n"
    "func_800156C4:\n"
    ".frame $sp,0,$31\n"
    ".set\tnoreorder\n"
    ".set\tnoat\n"

    /* Clear the BSS one word at a time before setting up the stack. */
    "lui $2,%hi(0x800E6AC0)\n"
    "addiu $2,$2,%lo(0x800E6AC0)\n"
    /* The signed low immediate makes the exclusive limit 0x8010CE70. */
    "lui $3,0x8011\n"
    "addiu $3,$3,-0x3190\n"
    "$Lclear_bss:\n"
    "sw $0,0($2)\n"
    "addiu $2,$2,4\n"
    "sltu $1,$2,$3\n"
    "bne $1,$0,$Lclear_bss\n"
    "nop\n"

    /* Read the selected stack-top word from the data following this entry. */
    "addiu $2,$0,4\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "nop\n"
    "lui $4,%hi(0x80015770)\n"
    "addiu $4,$4,%lo(0x80015770)\n"
    "addu $4,$4,$2\n"
    "lw $2,0($4)\n"
    "lui $8,0x8000\n"
    "or $29,$2,$8\n"

    /* Form the heap arguments from the physical BSS end and stack reserve. */
    "lui $4,0x8011\n"
    "addiu $4,$4,-0x3190\n"
    "sll $4,$4,3\n"
    "srl $4,$4,3\n"
    "lui $3,%hi(0x800D4F04)\n"
    "lw $3,%lo(0x800D4F04)($3)\n"
    "nop\n"
    "subu $5,$2,$3\n"
    "subu $5,$5,$4\n"
    "or $4,$4,$8\n"

    /* Save the entry link, initialize $gp/$fp, then set up the BIOS heap. */
    "lui $1,%hi(0x800E6AC0)\n"
    "sw $31,0x6AC0($1)\n"
    "lui $28,%hi(0x800E6A8C)\n"
    "addiu $28,$28,%lo(0x800E6A8C)\n"
    "addu $30,$29,$0\n"
    "jal func_800ACE18\n"
    "addi $4,$4,4\n"

    /* Reload the saved link before entering the game's permanent loop. */
    "lui $31,%hi(0x800E6AC0)\n"
    "lw $31,%lo(0x800E6AC0)($31)\n"
    "nop\n"
    "jal func_80015780\n"
    "nop\n"

    ".set\tat\n"
    ".set\treorder\n"
    ".end func_800156C4\n"
);
