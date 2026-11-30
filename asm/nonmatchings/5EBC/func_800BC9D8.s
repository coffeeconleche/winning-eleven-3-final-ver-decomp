nonmatching func_800BC9D8, 0x4C

glabel func_800BC9D8
  alabel D_800BC9D8
    /* AD1D8 800BC9D8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD1DC 800BC9DC 1000B0AF */  sw         $s0, 0x10($sp)
    /* AD1E0 800BC9E0 0D80103C */  lui        $s0, %hi(D_800D4F58)
    /* AD1E4 800BC9E4 584F1026 */  addiu      $s0, $s0, %lo(D_800D4F58)
    /* AD1E8 800BC9E8 1400BFAF */  sw         $ra, 0x14($sp)
    /* AD1EC 800BC9EC 0000028E */  lw         $v0, 0x0($s0)
    /* AD1F0 800BC9F0 00000000 */  nop
    /* AD1F4 800BC9F4 03004010 */  beqz       $v0, .L800BCA04
    /* AD1F8 800BC9F8 00000000 */   nop
    /* AD1FC 800BC9FC 09F84000 */  jalr       $v0
    /* AD200 800BCA00 00000000 */   nop
  .L800BCA04:
    /* AD204 800BCA04 FCFF028E */  lw         $v0, -0x4($s0)
    /* AD208 800BCA08 00000000 */  nop
    /* AD20C 800BCA0C 09F84000 */  jalr       $v0
    /* AD210 800BCA10 00000000 */   nop
    /* AD214 800BCA14 1400BF8F */  lw         $ra, 0x14($sp)
    /* AD218 800BCA18 1000B08F */  lw         $s0, 0x10($sp)
    /* AD21C 800BCA1C 0800E003 */  jr         $ra
    /* AD220 800BCA20 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800BC9D8
