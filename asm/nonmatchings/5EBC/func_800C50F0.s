nonmatching func_800C50F0, 0x24

glabel func_800C50F0
    /* B58F0 800C50F0 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B58F4 800C50F4 1000BFAF */  sw         $ra, 0x10($sp)
    /* B58F8 800C50F8 21288000 */  addu       $a1, $a0, $zero
    /* B58FC 800C50FC E6E9020C */  jal        func_800BA798
    /* B5900 800C5100 21200000 */   addu      $a0, $zero, $zero
    /* B5904 800C5104 1000BF8F */  lw         $ra, 0x10($sp)
    /* B5908 800C5108 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B590C 800C510C 0800E003 */  jr         $ra
    /* B5910 800C5110 00000000 */   nop
endlabel func_800C50F0
