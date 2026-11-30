nonmatching func_800BCBF8, 0x28

glabel func_800BCBF8
    /* AD3F8 800BCBF8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD3FC 800BCBFC 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD400 800BCC00 00240400 */  sll        $a0, $a0, 16
    /* AD404 800BCC04 03240400 */  sra        $a0, $a0, 16
    /* AD408 800BCC08 9EF2020C */  jal        func_800BCA78
    /* AD40C 800BCC0C 21280000 */   addu      $a1, $zero, $zero
    /* AD410 800BCC10 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD414 800BCC14 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD418 800BCC18 0800E003 */  jr         $ra
    /* AD41C 800BCC1C 00000000 */   nop
endlabel func_800BCBF8
