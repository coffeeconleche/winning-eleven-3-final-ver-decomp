nonmatching func_800C1D2C, 0x3C

glabel func_800C1D2C
    /* B252C 800C1D2C 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B2530 800C1D30 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B2534 800C1D34 40200400 */  sll        $a0, $a0, 1
    /* B2538 800C1D38 21208200 */  addu       $a0, $a0, $v0
    /* B253C 800C1D3C FFFF0224 */  addiu      $v0, $zero, -0x1
    /* B2540 800C1D40 00008494 */  lhu        $a0, 0x0($a0)
    /* B2544 800C1D44 0500A210 */  beq        $a1, $v0, .L800C1D5C
    /* B2548 800C1D48 00000000 */   nop
    /* B254C 800C1D4C 0D80023C */  lui        $v0, %hi(D_800D55B4)
    /* B2550 800C1D50 B455428C */  lw         $v0, %lo(D_800D55B4)($v0)
    /* B2554 800C1D54 58070308 */  j          .L800C1D60
    /* B2558 800C1D58 04104400 */   sllv      $v0, $a0, $v0
  .L800C1D5C:
    /* B255C 800C1D5C 21108000 */  addu       $v0, $a0, $zero
  .L800C1D60:
    /* B2560 800C1D60 0800E003 */  jr         $ra
    /* B2564 800C1D64 00000000 */   nop
endlabel func_800C1D2C
