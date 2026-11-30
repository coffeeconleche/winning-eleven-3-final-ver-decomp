nonmatching func_800C2EF8, 0x80

glabel func_800C2EF8
    /* B36F8 800C2EF8 0D80023C */  lui        $v0, %hi(D_800D55F4)
    /* B36FC 800C2EFC F455428C */  lw         $v0, %lo(D_800D55F4)($v0)
    /* B3700 800C2F00 00000000 */  nop
    /* B3704 800C2F04 03004014 */  bnez       $v0, .L800C2F14
    /* B3708 800C2F08 0080083C */   lui       $t0, (0x80000000 >> 16)
    /* B370C 800C2F0C DC0B0308 */  j          .L800C2F70
    /* B3710 800C2F10 21100000 */   addu      $v0, $zero, $zero
  .L800C2F14:
    /* B3714 800C2F14 0040073C */  lui        $a3, (0x40000000 >> 16)
    /* B3718 800C2F18 FF0F063C */  lui        $a2, (0xFFFFFFF >> 16)
    /* B371C 800C2F1C FFFFC634 */  ori        $a2, $a2, (0xFFFFFFF & 0xFFFF)
    /* B3720 800C2F20 21284000 */  addu       $a1, $v0, $zero
  .L800C2F24:
    /* B3724 800C2F24 0000A38C */  lw         $v1, 0x0($a1)
    /* B3728 800C2F28 00000000 */  nop
    /* B372C 800C2F2C 24106800 */  and        $v0, $v1, $t0
    /* B3730 800C2F30 0C004014 */  bnez       $v0, .L800C2F64
    /* B3734 800C2F34 24106700 */   and       $v0, $v1, $a3
    /* B3738 800C2F38 0C004014 */  bnez       $v0, .L800C2F6C
    /* B373C 800C2F3C 24186600 */   and       $v1, $v1, $a2
    /* B3740 800C2F40 2B106400 */  sltu       $v0, $v1, $a0
    /* B3744 800C2F44 0A004010 */  beqz       $v0, .L800C2F70
    /* B3748 800C2F48 01000224 */   addiu     $v0, $zero, 0x1
    /* B374C 800C2F4C 0400A28C */  lw         $v0, 0x4($a1)
    /* B3750 800C2F50 00000000 */  nop
    /* B3754 800C2F54 21106200 */  addu       $v0, $v1, $v0
    /* B3758 800C2F58 2B108200 */  sltu       $v0, $a0, $v0
    /* B375C 800C2F5C 04004014 */  bnez       $v0, .L800C2F70
    /* B3760 800C2F60 01000224 */   addiu     $v0, $zero, 0x1
  .L800C2F64:
    /* B3764 800C2F64 C90B0308 */  j          .L800C2F24
    /* B3768 800C2F68 0800A524 */   addiu     $a1, $a1, 0x8
  .L800C2F6C:
    /* B376C 800C2F6C 21100000 */  addu       $v0, $zero, $zero
  .L800C2F70:
    /* B3770 800C2F70 0800E003 */  jr         $ra
    /* B3774 800C2F74 00000000 */   nop
endlabel func_800C2EF8
