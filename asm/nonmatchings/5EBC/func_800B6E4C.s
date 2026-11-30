nonmatching func_800B6E4C, 0x28

glabel func_800B6E4C
  alabel D_800B6E4C
    /* A764C 800B6E4C E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A7650 800B6E50 1000BFAF */  sw         $ra, 0x10($sp)
    /* A7654 800B6E54 00F0043C */  lui        $a0, (0xF0000003 >> 16)
    /* A7658 800B6E58 03008434 */  ori        $a0, $a0, (0xF0000003 & 0xFFFF)
    /* A765C 800B6E5C 9EDB020C */  jal        func_800B6E78
    /* A7660 800B6E60 40000524 */   addiu     $a1, $zero, 0x40
    /* A7664 800B6E64 1000BF8F */  lw         $ra, 0x10($sp)
    /* A7668 800B6E68 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A766C 800B6E6C 0800E003 */  jr         $ra
    /* A7670 800B6E70 00000000 */   nop
endlabel func_800B6E4C
    /* A7674 800B6E74 00000000 */  nop
