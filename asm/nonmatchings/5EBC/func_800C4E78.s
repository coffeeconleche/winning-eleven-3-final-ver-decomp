nonmatching func_800C4E78, 0x34

glabel func_800C4E78
    /* B5678 800C4E78 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B567C 800C4E7C 1000B0AF */  sw         $s0, 0x10($sp)
    /* B5680 800C4E80 21808000 */  addu       $s0, $a0, $zero
    /* B5684 800C4E84 03000016 */  bnez       $s0, .L800C4E94
    /* B5688 800C4E88 1400BFAF */   sw        $ra, 0x14($sp)
    /* B568C 800C4E8C CEE9020C */  jal        func_800BA738
    /* B5690 800C4E90 00000000 */   nop
  .L800C4E94:
    /* B5694 800C4E94 4E14030C */  jal        func_800C5138
    /* B5698 800C4E98 21200002 */   addu      $a0, $s0, $zero
    /* B569C 800C4E9C 1400BF8F */  lw         $ra, 0x14($sp)
    /* B56A0 800C4EA0 1000B08F */  lw         $s0, 0x10($sp)
    /* B56A4 800C4EA4 0800E003 */  jr         $ra
    /* B56A8 800C4EA8 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800C4E78
