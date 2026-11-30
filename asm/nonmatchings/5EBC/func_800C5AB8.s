nonmatching func_800C5AB8, 0x2C

glabel func_800C5AB8
    /* B62B8 800C5AB8 0A006F94 */  lhu        $t7, 0xA($v1)
    /* B62BC 800C5ABC 0000083C */  lui        $t0, (0x0 >> 16)
    /* B62C0 800C5AC0 25C0E201 */  or         $t8, $t7, $v0
    /* B62C4 800C5AC4 12001937 */  ori        $t9, $t8, 0x12
    /* B62C8 800C5AC8 0A0079A4 */  sh         $t9, 0xA($v1)
    /* B62CC 800C5ACC 28000824 */  addiu      $t0, $zero, 0x28
  .L800C5AD0:
    /* B62D0 800C5AD0 FFFF0825 */  addiu      $t0, $t0, -0x1
    /* B62D4 800C5AD4 FEFF0015 */  bnez       $t0, .L800C5AD0
    /* B62D8 800C5AD8 00000000 */   nop
    /* B62DC 800C5ADC 0800E003 */  jr         $ra
    /* B62E0 800C5AE0 00000000 */   nop
endlabel func_800C5AB8
