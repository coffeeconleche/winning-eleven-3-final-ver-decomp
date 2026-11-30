nonmatching func_800BC998, 0x20

glabel func_800BC998
    /* AD198 800BC998 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD19C 800BC99C 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD1A0 800BC9A0 DAF1020C */  jal        func_800BC768
    /* AD1A4 800BC9A4 01000424 */   addiu     $a0, $zero, 0x1
    /* AD1A8 800BC9A8 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD1AC 800BC9AC 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD1B0 800BC9B0 0800E003 */  jr         $ra
    /* AD1B4 800BC9B4 00000000 */   nop
endlabel func_800BC998
