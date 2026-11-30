nonmatching func_800B6F30, 0x20

glabel func_800B6F30
    /* A7730 800B6F30 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A7734 800B6F34 1000BFAF */  sw         $ra, 0x10($sp)
    /* A7738 800B6F38 54E1020C */  jal        func_800B8550
    /* A773C 800B6F3C 00000000 */   nop
    /* A7740 800B6F40 1000BF8F */  lw         $ra, 0x10($sp)
    /* A7744 800B6F44 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A7748 800B6F48 0800E003 */  jr         $ra
    /* A774C 800B6F4C 00000000 */   nop
endlabel func_800B6F30
