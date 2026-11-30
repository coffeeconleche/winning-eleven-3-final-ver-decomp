nonmatching func_800BC9B8, 0x20

glabel func_800BC9B8
    /* AD1B8 800BC9B8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD1BC 800BC9BC 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD1C0 800BC9C0 DAF1020C */  jal        func_800BC768
    /* AD1C4 800BC9C4 21200000 */   addu      $a0, $zero, $zero
    /* AD1C8 800BC9C8 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD1CC 800BC9CC 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD1D0 800BC9D0 0800E003 */  jr         $ra
    /* AD1D4 800BC9D4 00000000 */   nop
endlabel func_800BC9B8
