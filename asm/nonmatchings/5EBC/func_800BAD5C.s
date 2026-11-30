nonmatching func_800BAD5C, 0x78

glabel func_800BAD5C
    /* AB55C 800BAD5C E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB560 800BAD60 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB564 800BAD64 0D80103C */  lui        $s0, %hi(D_800D3DEC)
    /* AB568 800BAD68 EC3D1026 */  addiu      $s0, $s0, %lo(D_800D3DEC)
    /* AB56C 800BAD6C 1400BFAF */  sw         $ra, 0x14($sp)
    /* AB570 800BAD70 00000296 */  lhu        $v0, 0x0($s0)
    /* AB574 800BAD74 00000000 */  nop
    /* AB578 800BAD78 11004014 */  bnez       $v0, .L800BADC0
    /* AB57C 800BAD7C 00000000 */   nop
    /* AB580 800BAD80 8EEB020C */  jal        func_800BAE38
    /* AB584 800BAD84 38000426 */   addiu     $a0, $s0, 0x38
    /* AB588 800BAD88 0D80043C */  lui        $a0, %hi(D_800D4E7C)
    /* AB58C 800BAD8C 7C4E848C */  lw         $a0, %lo(D_800D4E7C)($a0)
    /* AB590 800BAD90 32000396 */  lhu        $v1, 0x32($s0)
    /* AB594 800BAD94 01000224 */  addiu      $v0, $zero, 0x1
    /* AB598 800BAD98 000002A6 */  sh         $v0, 0x0($s0)
    /* AB59C 800BAD9C 000083A4 */  sh         $v1, 0x0($a0)
    /* AB5A0 800BADA0 0D80033C */  lui        $v1, %hi(D_800D4E80)
    /* AB5A4 800BADA4 804E638C */  lw         $v1, %lo(D_800D4E80)($v1)
    /* AB5A8 800BADA8 3400028E */  lw         $v0, 0x34($s0)
    /* AB5AC 800BADAC 00000000 */  nop
    /* AB5B0 800BADB0 9AB3020C */  jal        func_800ACE68
    /* AB5B4 800BADB4 000062AC */   sw        $v0, 0x0($v1)
    /* AB5B8 800BADB8 71EB0208 */  j          .L800BADC4
    /* AB5BC 800BADBC 21100002 */   addu      $v0, $s0, $zero
  .L800BADC0:
    /* AB5C0 800BADC0 21100000 */  addu       $v0, $zero, $zero
  .L800BADC4:
    /* AB5C4 800BADC4 1400BF8F */  lw         $ra, 0x14($sp)
    /* AB5C8 800BADC8 1000B08F */  lw         $s0, 0x10($sp)
    /* AB5CC 800BADCC 0800E003 */  jr         $ra
    /* AB5D0 800BADD0 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800BAD5C
