nonmatching func_800C5AE4, 0x44

glabel func_800C5AE4
    /* B62E4 800C5AE4 7410628C */  lw         $v0, 0x1074($v1)
    /* B62E8 800C5AE8 00000000 */  nop
    /* B62EC 800C5AEC 80004230 */  andi       $v0, $v0, 0x80
    /* B62F0 800C5AF0 0B004010 */  beqz       $v0, .L800C5B20
    /* B62F4 800C5AF4 00000000 */   nop
  .L800C5AF8:
    /* B62F8 800C5AF8 4410628C */  lw         $v0, 0x1044($v1)
    /* B62FC 800C5AFC 00000000 */  nop
    /* B6300 800C5B00 80004230 */  andi       $v0, $v0, 0x80
    /* B6304 800C5B04 FCFF4014 */  bnez       $v0, .L800C5AF8
    /* B6308 800C5B08 00000000 */   nop
    /* B630C 800C5B0C 0100023C */  lui        $v0, (0x10000 >> 16)
    /* B6310 800C5B10 FCDF428C */  lw         $v0, -0x2004($v0)
    /* B6314 800C5B14 00000000 */  nop
    /* B6318 800C5B18 08004000 */  jr         $v0
    /* B631C 800C5B1C 00000000 */   nop
  .L800C5B20:
    /* B6320 800C5B20 0800E003 */  jr         $ra
    /* B6324 800C5B24 00000000 */   nop
endlabel func_800C5AE4
