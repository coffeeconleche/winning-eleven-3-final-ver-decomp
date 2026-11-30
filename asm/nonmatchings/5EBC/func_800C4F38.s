nonmatching func_800C4F38, 0x98

glabel func_800C4F38
    /* B5738 800C4F38 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B573C 800C4F3C 1000B0AF */  sw         $s0, 0x10($sp)
    /* B5740 800C4F40 21808000 */  addu       $s0, $a0, $zero
    /* B5744 800C4F44 0D80053C */  lui        $a1, %hi(D_800D5900)
    /* B5748 800C4F48 0059A524 */  addiu      $a1, $a1, %lo(D_800D5900)
    /* B574C 800C4F4C 0F000324 */  addiu      $v1, $zero, 0xF
    /* B5750 800C4F50 FFFF0624 */  addiu      $a2, $zero, -0x1
    /* B5754 800C4F54 1400BFAF */  sw         $ra, 0x14($sp)
  .L800C4F58:
    /* B5758 800C4F58 0000828C */  lw         $v0, 0x0($a0)
    /* B575C 800C4F5C 04008424 */  addiu      $a0, $a0, 0x4
    /* B5760 800C4F60 FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B5764 800C4F64 0000A2AC */  sw         $v0, 0x0($a1)
    /* B5768 800C4F68 FBFF6614 */  bne        $v1, $a2, .L800C4F58
    /* B576C 800C4F6C 0400A524 */   addiu     $a1, $a1, 0x4
    /* B5770 800C4F70 0D80053C */  lui        $a1, %hi(D_800D5940)
    /* B5774 800C4F74 4059A524 */  addiu      $a1, $a1, %lo(D_800D5940)
    /* B5778 800C4F78 40000426 */  addiu      $a0, $s0, 0x40
    /* B577C 800C4F7C 0F000324 */  addiu      $v1, $zero, 0xF
    /* B5780 800C4F80 FFFF0624 */  addiu      $a2, $zero, -0x1
  .L800C4F84:
    /* B5784 800C4F84 0000828C */  lw         $v0, 0x0($a0)
    /* B5788 800C4F88 04008424 */  addiu      $a0, $a0, 0x4
    /* B578C 800C4F8C FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B5790 800C4F90 0000A2AC */  sw         $v0, 0x0($a1)
    /* B5794 800C4F94 FBFF6614 */  bne        $v1, $a2, .L800C4F84
    /* B5798 800C4F98 0400A524 */   addiu     $a1, $a1, 0x4
    /* B579C 800C4F9C 0D80043C */  lui        $a0, %hi(D_800D58FC)
    /* B57A0 800C4FA0 FC588424 */  addiu      $a0, $a0, %lo(D_800D58FC)
    /* B57A4 800C4FA4 8A14030C */  jal        func_800C5228
    /* B57A8 800C4FA8 20000524 */   addiu     $a1, $zero, 0x20
    /* B57AC 800C4FAC 0D80043C */  lui        $a0, %hi(D_800D5980)
    /* B57B0 800C4FB0 80598424 */  addiu      $a0, $a0, %lo(D_800D5980)
    /* B57B4 800C4FB4 8A14030C */  jal        func_800C5228
    /* B57B8 800C4FB8 20000524 */   addiu     $a1, $zero, 0x20
    /* B57BC 800C4FBC 21100002 */  addu       $v0, $s0, $zero
    /* B57C0 800C4FC0 1400BF8F */  lw         $ra, 0x14($sp)
    /* B57C4 800C4FC4 1000B08F */  lw         $s0, 0x10($sp)
    /* B57C8 800C4FC8 0800E003 */  jr         $ra
    /* B57CC 800C4FCC 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800C4F38
