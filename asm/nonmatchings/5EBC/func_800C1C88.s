nonmatching func_800C1C88, 0xA4

glabel func_800C1C88
    /* B2488 800C1C88 0D80023C */  lui        $v0, %hi(D_800D55B0)
    /* B248C 800C1C8C B055428C */  lw         $v0, %lo(D_800D55B0)($v0)
    /* B2490 800C1C90 00000000 */  nop
    /* B2494 800C1C94 10004010 */  beqz       $v0, .L800C1CD8
    /* B2498 800C1C98 21308000 */   addu      $a2, $a0, $zero
    /* B249C 800C1C9C 0D80043C */  lui        $a0, %hi(D_800D55B8)
    /* B24A0 800C1CA0 B855848C */  lw         $a0, %lo(D_800D55B8)($a0)
    /* B24A4 800C1CA4 00000000 */  nop
    /* B24A8 800C1CA8 1B00A400 */  divu       $zero, $a1, $a0
    /* B24AC 800C1CAC 02008014 */  bnez       $a0, .L800C1CB8
    /* B24B0 800C1CB0 00000000 */   nop
    /* B24B4 800C1CB4 0D000700 */  break      7
  .L800C1CB8:
    /* B24B8 800C1CB8 10100000 */  mfhi       $v0
    /* B24BC 800C1CBC 06004010 */  beqz       $v0, .L800C1CD8
    /* B24C0 800C1CC0 00000000 */   nop
    /* B24C4 800C1CC4 0D80023C */  lui        $v0, %hi(D_800D55BC)
    /* B24C8 800C1CC8 BC55428C */  lw         $v0, %lo(D_800D55BC)($v0)
    /* B24CC 800C1CCC 2128A400 */  addu       $a1, $a1, $a0
    /* B24D0 800C1CD0 27100200 */  nor        $v0, $zero, $v0
    /* B24D4 800C1CD4 2428A200 */  and        $a1, $a1, $v0
  .L800C1CD8:
    /* B24D8 800C1CD8 0D80023C */  lui        $v0, %hi(D_800D55B4)
    /* B24DC 800C1CDC B455428C */  lw         $v0, %lo(D_800D55B4)($v0)
    /* B24E0 800C1CE0 00000000 */  nop
    /* B24E4 800C1CE4 06384500 */  srlv       $a3, $a1, $v0
    /* B24E8 800C1CE8 FEFF0224 */  addiu      $v0, $zero, -0x2
    /* B24EC 800C1CEC 0600C210 */  beq        $a2, $v0, .L800C1D08
    /* B24F0 800C1CF0 2118E000 */   addu      $v1, $a3, $zero
    /* B24F4 800C1CF4 FFFF0224 */  addiu      $v0, $zero, -0x1
    /* B24F8 800C1CF8 0500C214 */  bne        $a2, $v0, .L800C1D10
    /* B24FC 800C1CFC 2110A000 */   addu      $v0, $a1, $zero
    /* B2500 800C1D00 49070308 */  j          .L800C1D24
    /* B2504 800C1D04 FFFF6230 */   andi      $v0, $v1, 0xFFFF
  .L800C1D08:
    /* B2508 800C1D08 49070308 */  j          .L800C1D24
    /* B250C 800C1D0C 2110A000 */   addu      $v0, $a1, $zero
  .L800C1D10:
    /* B2510 800C1D10 0D80043C */  lui        $a0, %hi(D_800D558C)
    /* B2514 800C1D14 8C55848C */  lw         $a0, %lo(D_800D558C)($a0)
    /* B2518 800C1D18 40180600 */  sll        $v1, $a2, 1
    /* B251C 800C1D1C 21186400 */  addu       $v1, $v1, $a0
    /* B2520 800C1D20 000067A4 */  sh         $a3, 0x0($v1)
  .L800C1D24:
    /* B2524 800C1D24 0800E003 */  jr         $ra
    /* B2528 800C1D28 00000000 */   nop
endlabel func_800C1C88
