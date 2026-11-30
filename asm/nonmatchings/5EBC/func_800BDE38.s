nonmatching func_800BDE38, 0x20

glabel func_800BDE38
    /* AE638 800BDE38 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AE63C 800BDE3C 1000BFAF */  sw         $ra, 0x10($sp)
    /* AE640 800BDE40 8A0B030C */  jal        func_800C2E28
    /* AE644 800BDE44 01000424 */   addiu     $a0, $zero, 0x1
    /* AE648 800BDE48 1000BF8F */  lw         $ra, 0x10($sp)
    /* AE64C 800BDE4C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AE650 800BDE50 0800E003 */  jr         $ra
    /* AE654 800BDE54 00000000 */   nop
endlabel func_800BDE38
