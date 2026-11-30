nonmatching func_800C4EAC, 0x8C

glabel func_800C4EAC
    /* B56AC 800C4EAC 21308000 */  addu       $a2, $a0, $zero
    /* B56B0 800C4EB0 0D80053C */  lui        $a1, %hi(D_800D5900)
    /* B56B4 800C4EB4 0059A524 */  addiu      $a1, $a1, %lo(D_800D5900)
    /* B56B8 800C4EB8 0F000324 */  addiu      $v1, $zero, 0xF
    /* B56BC 800C4EBC FFFF0724 */  addiu      $a3, $zero, -0x1
  .L800C4EC0:
    /* B56C0 800C4EC0 0000A28C */  lw         $v0, 0x0($a1)
    /* B56C4 800C4EC4 0400A524 */  addiu      $a1, $a1, 0x4
    /* B56C8 800C4EC8 FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B56CC 800C4ECC 0000C2AC */  sw         $v0, 0x0($a2)
    /* B56D0 800C4ED0 FBFF6714 */  bne        $v1, $a3, .L800C4EC0
    /* B56D4 800C4ED4 0400C624 */   addiu     $a2, $a2, 0x4
    /* B56D8 800C4ED8 40008624 */  addiu      $a2, $a0, 0x40
    /* B56DC 800C4EDC 0D80053C */  lui        $a1, %hi(D_800D5940)
    /* B56E0 800C4EE0 4059A524 */  addiu      $a1, $a1, %lo(D_800D5940)
    /* B56E4 800C4EE4 0F000324 */  addiu      $v1, $zero, 0xF
    /* B56E8 800C4EE8 FFFF0724 */  addiu      $a3, $zero, -0x1
  .L800C4EEC:
    /* B56EC 800C4EEC 0000A28C */  lw         $v0, 0x0($a1)
    /* B56F0 800C4EF0 0400A524 */  addiu      $a1, $a1, 0x4
    /* B56F4 800C4EF4 FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B56F8 800C4EF8 0000C2AC */  sw         $v0, 0x0($a2)
    /* B56FC 800C4EFC FBFF6714 */  bne        $v1, $a3, .L800C4EEC
    /* B5700 800C4F00 0400C624 */   addiu     $a2, $a2, 0x4
    /* B5704 800C4F04 80008624 */  addiu      $a2, $a0, 0x80
    /* B5708 800C4F08 0D80053C */  lui        $a1, %hi(D_800D5984)
    /* B570C 800C4F0C 8459A524 */  addiu      $a1, $a1, %lo(D_800D5984)
    /* B5710 800C4F10 1F000324 */  addiu      $v1, $zero, 0x1F
    /* B5714 800C4F14 FFFF0724 */  addiu      $a3, $zero, -0x1
  .L800C4F18:
    /* B5718 800C4F18 0000A28C */  lw         $v0, 0x0($a1)
    /* B571C 800C4F1C 0400A524 */  addiu      $a1, $a1, 0x4
    /* B5720 800C4F20 FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B5724 800C4F24 0000C2AC */  sw         $v0, 0x0($a2)
    /* B5728 800C4F28 FBFF6714 */  bne        $v1, $a3, .L800C4F18
    /* B572C 800C4F2C 0400C624 */   addiu     $a2, $a2, 0x4
    /* B5730 800C4F30 0800E003 */  jr         $ra
    /* B5734 800C4F34 21108000 */   addu      $v0, $a0, $zero
endlabel func_800C4EAC
