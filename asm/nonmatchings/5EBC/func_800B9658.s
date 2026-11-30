nonmatching func_800B9658, 0x80

glabel func_800B9658
    /* A9E58 800B9658 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A9E5C 800B965C 1000BFAF */  sw         $ra, 0x10($sp)
    /* A9E60 800B9660 F6B4020C */  jal        func_800AD3D8
    /* A9E64 800B9664 00000000 */   nop
    /* A9E68 800B9668 0D80033C */  lui        $v1, %hi(D_800D3970)
    /* A9E6C 800B966C 7039638C */  lw         $v1, %lo(D_800D3970)($v1)
    /* A9E70 800B9670 01000224 */  addiu      $v0, $zero, 0x1
    /* A9E74 800B9674 07006214 */  bne        $v1, $v0, .L800B9694
    /* A9E78 800B9678 00000000 */   nop
    /* A9E7C 800B967C 9513030C */  jal        func_800C4E54
    /* A9E80 800B9680 21200000 */   addu      $a0, $zero, $zero
    /* A9E84 800B9684 8B13030C */  jal        func_800C4E2C
    /* A9E88 800B9688 21200000 */   addu      $a0, $zero, $zero
    /* A9E8C 800B968C A9E50208 */  j          .L800B96A4
    /* A9E90 800B9690 00000000 */   nop
  .L800B9694:
    /* A9E94 800B9694 14DD020C */  jal        func_800B7450
    /* A9E98 800B9698 21200000 */   addu      $a0, $zero, $zero
    /* A9E9C 800B969C 08DC020C */  jal        func_800B7020
    /* A9EA0 800B96A0 21200000 */   addu      $a0, $zero, $zero
  .L800B96A4:
    /* A9EA4 800B96A4 0D80023C */  lui        $v0, %hi(D_800D3CB4)
    /* A9EA8 800B96A8 B43C428C */  lw         $v0, %lo(D_800D3CB4)($v0)
    /* A9EAC 800B96AC 00000000 */  nop
    /* A9EB0 800B96B0 000040A0 */  sb         $zero, 0x0($v0)
    /* A9EB4 800B96B4 0D80023C */  lui        $v0, %hi(D_800D3CC0)
    /* A9EB8 800B96B8 C03C428C */  lw         $v0, %lo(D_800D3CC0)($v0)
    /* A9EBC 800B96BC 00000000 */  nop
    /* A9EC0 800B96C0 9AB3020C */  jal        func_800ACE68
    /* A9EC4 800B96C4 000040A0 */   sb        $zero, 0x0($v0)
    /* A9EC8 800B96C8 1000BF8F */  lw         $ra, 0x10($sp)
    /* A9ECC 800B96CC 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A9ED0 800B96D0 0800E003 */  jr         $ra
    /* A9ED4 800B96D4 00000000 */   nop
endlabel func_800B9658
