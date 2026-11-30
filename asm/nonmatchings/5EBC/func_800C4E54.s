nonmatching func_800C4E54, 0x24

glabel func_800C4E54
    /* B5654 800C4E54 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B5658 800C4E58 1000BFAF */  sw         $ra, 0x10($sp)
    /* B565C 800C4E5C 21288000 */  addu       $a1, $a0, $zero
    /* B5660 800C4E60 E6E9020C */  jal        func_800BA798
    /* B5664 800C4E64 03000424 */   addiu     $a0, $zero, 0x3
    /* B5668 800C4E68 1000BF8F */  lw         $ra, 0x10($sp)
    /* B566C 800C4E6C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B5670 800C4E70 0800E003 */  jr         $ra
    /* B5674 800C4E74 00000000 */   nop
endlabel func_800C4E54
