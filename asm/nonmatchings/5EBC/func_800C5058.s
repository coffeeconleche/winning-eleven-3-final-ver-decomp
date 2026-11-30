nonmatching func_800C5058, 0x20

glabel func_800C5058
    /* B5858 800C5058 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B585C 800C505C 1000BFAF */  sw         $ra, 0x10($sp)
    /* B5860 800C5060 AE14030C */  jal        func_800C52B8
    /* B5864 800C5064 00000000 */   nop
    /* B5868 800C5068 1000BF8F */  lw         $ra, 0x10($sp)
    /* B586C 800C506C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B5870 800C5070 0800E003 */  jr         $ra
    /* B5874 800C5074 00000000 */   nop
endlabel func_800C5058
