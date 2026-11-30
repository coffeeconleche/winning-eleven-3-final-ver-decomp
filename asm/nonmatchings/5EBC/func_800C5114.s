nonmatching func_800C5114, 0x24

glabel func_800C5114
    /* B5914 800C5114 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B5918 800C5118 1000BFAF */  sw         $ra, 0x10($sp)
    /* B591C 800C511C 21288000 */  addu       $a1, $a0, $zero
    /* B5920 800C5120 E6E9020C */  jal        func_800BA798
    /* B5924 800C5124 01000424 */   addiu     $a0, $zero, 0x1
    /* B5928 800C5128 1000BF8F */  lw         $ra, 0x10($sp)
    /* B592C 800C512C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B5930 800C5130 0800E003 */  jr         $ra
    /* B5934 800C5134 00000000 */   nop
endlabel func_800C5114
