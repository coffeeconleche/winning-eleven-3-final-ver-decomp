nonmatching func_800B6E24, 0x28

glabel func_800B6E24
  alabel D_800B6E24
    /* A7624 800B6E24 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A7628 800B6E28 1000BFAF */  sw         $ra, 0x10($sp)
    /* A762C 800B6E2C 00F0043C */  lui        $a0, (0xF0000003 >> 16)
    /* A7630 800B6E30 03008434 */  ori        $a0, $a0, (0xF0000003 & 0xFFFF)
    /* A7634 800B6E34 9EDB020C */  jal        func_800B6E78
    /* A7638 800B6E38 40000524 */   addiu     $a1, $zero, 0x40
    /* A763C 800B6E3C 1000BF8F */  lw         $ra, 0x10($sp)
    /* A7640 800B6E40 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A7644 800B6E44 0800E003 */  jr         $ra
    /* A7648 800B6E48 00000000 */   nop
endlabel func_800B6E24
