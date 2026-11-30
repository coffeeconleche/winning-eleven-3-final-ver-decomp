nonmatching func_800B6D48, 0x2C

glabel func_800B6D48
    /* A7548 800B6D48 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A754C 800B6D4C 1000BFAF */  sw         $ra, 0x10($sp)
    /* A7550 800B6D50 1180013C */  lui        $at, %hi(D_8010CD8C)
    /* A7554 800B6D54 8CCD24AC */  sw         $a0, %lo(D_8010CD8C)($at)
    /* A7558 800B6D58 1180013C */  lui        $at, %hi(D_8010CE68)
    /* A755C 800B6D5C 7EE5020C */  jal        func_800B95F8
    /* A7560 800B6D60 68CE25AC */   sw        $a1, %lo(D_8010CE68)($at)
    /* A7564 800B6D64 1000BF8F */  lw         $ra, 0x10($sp)
    /* A7568 800B6D68 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A756C 800B6D6C 0800E003 */  jr         $ra
    /* A7570 800B6D70 00000000 */   nop
endlabel func_800B6D48
    /* A7574 800B6D74 00000000 */  nop
