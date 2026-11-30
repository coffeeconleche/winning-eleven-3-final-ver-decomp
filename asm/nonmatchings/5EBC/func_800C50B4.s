nonmatching func_800C50B4, 0x3C

glabel func_800C50B4
    /* B58B4 800C50B4 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B58B8 800C50B8 05008014 */  bnez       $a0, .L800C50D0
    /* B58BC 800C50BC 1000BFAF */   sw        $ra, 0x10($sp)
    /* B58C0 800C50C0 F614030C */  jal        func_800C53D8
    /* B58C4 800C50C4 00000000 */   nop
    /* B58C8 800C50C8 38140308 */  j          .L800C50E0
    /* B58CC 800C50CC 00000000 */   nop
  .L800C50D0:
    /* B58D0 800C50D0 1B15030C */  jal        func_800C546C
    /* B58D4 800C50D4 00000000 */   nop
    /* B58D8 800C50D8 02160200 */  srl        $v0, $v0, 24
    /* B58DC 800C50DC 01004230 */  andi       $v0, $v0, 0x1
  .L800C50E0:
    /* B58E0 800C50E0 1000BF8F */  lw         $ra, 0x10($sp)
    /* B58E4 800C50E4 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B58E8 800C50E8 0800E003 */  jr         $ra
    /* B58EC 800C50EC 00000000 */   nop
endlabel func_800C50B4
