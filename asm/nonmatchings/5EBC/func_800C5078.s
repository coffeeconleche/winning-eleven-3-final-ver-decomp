nonmatching func_800C5078, 0x3C

glabel func_800C5078
    /* B5878 800C5078 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B587C 800C507C 05008014 */  bnez       $a0, .L800C5094
    /* B5880 800C5080 1000BFAF */   sw        $ra, 0x10($sp)
    /* B5884 800C5084 D114030C */  jal        func_800C5344
    /* B5888 800C5088 00000000 */   nop
    /* B588C 800C508C 29140308 */  j          .L800C50A4
    /* B5890 800C5090 00000000 */   nop
  .L800C5094:
    /* B5894 800C5094 1B15030C */  jal        func_800C546C
    /* B5898 800C5098 00000000 */   nop
    /* B589C 800C509C 42170200 */  srl        $v0, $v0, 29
    /* B58A0 800C50A0 01004230 */  andi       $v0, $v0, 0x1
  .L800C50A4:
    /* B58A4 800C50A4 1000BF8F */  lw         $ra, 0x10($sp)
    /* B58A8 800C50A8 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B58AC 800C50AC 0800E003 */  jr         $ra
    /* B58B0 800C50B0 00000000 */   nop
endlabel func_800C5078
