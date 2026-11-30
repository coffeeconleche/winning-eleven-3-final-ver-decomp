nonmatching func_800B6DFC, 0x28

glabel func_800B6DFC
  alabel D_800B6DFC
    /* A75FC 800B6DFC E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A7600 800B6E00 1000BFAF */  sw         $ra, 0x10($sp)
    /* A7604 800B6E04 00F0043C */  lui        $a0, (0xF0000003 >> 16)
    /* A7608 800B6E08 03008434 */  ori        $a0, $a0, (0xF0000003 & 0xFFFF)
    /* A760C 800B6E0C 9EDB020C */  jal        func_800B6E78
    /* A7610 800B6E10 20000524 */   addiu     $a1, $zero, 0x20
    /* A7614 800B6E14 1000BF8F */  lw         $ra, 0x10($sp)
    /* A7618 800B6E18 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A761C 800B6E1C 0800E003 */  jr         $ra
    /* A7620 800B6E20 00000000 */   nop
endlabel func_800B6DFC
