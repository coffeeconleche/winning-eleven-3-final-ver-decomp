nonmatching func_800C5A24, 0x38

glabel func_800C5A24
    /* B6224 800C5A24 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B6228 800C5A28 1000BFAF */  sw         $ra, 0x10($sp)
    /* B622C 800C5A2C F6B4020C */  jal        func_800AD3D8
    /* B6230 800C5A30 00000000 */   nop
    /* B6234 800C5A34 A616030C */  jal        func_800C5A98
    /* B6238 800C5A38 00000000 */   nop
    /* B623C 800C5A3C C2B3020C */  jal        func_800ACF08
    /* B6240 800C5A40 21200000 */   addu      $a0, $zero, $zero
    /* B6244 800C5A44 9AB3020C */  jal        func_800ACE68
    /* B6248 800C5A48 00000000 */   nop
    /* B624C 800C5A4C 1000BF8F */  lw         $ra, 0x10($sp)
    /* B6250 800C5A50 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B6254 800C5A54 0800E003 */  jr         $ra
    /* B6258 800C5A58 00000000 */   nop
endlabel func_800C5A24
