nonmatching func_800C5A5C, 0x28

glabel func_800C5A5C
    /* B625C 800C5A5C E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B6260 800C5A60 1000BFAF */  sw         $ra, 0x10($sp)
    /* B6264 800C5A64 AA16030C */  jal        func_800C5AA8
    /* B6268 800C5A68 00000000 */   nop
    /* B626C 800C5A6C 2217030C */  jal        func_800C5C88
    /* B6270 800C5A70 00000000 */   nop
    /* B6274 800C5A74 1000BF8F */  lw         $ra, 0x10($sp)
    /* B6278 800C5A78 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B627C 800C5A7C 0800E003 */  jr         $ra
    /* B6280 800C5A80 00000000 */   nop
endlabel func_800C5A5C
    /* B6284 800C5A84 00000000 */  nop
