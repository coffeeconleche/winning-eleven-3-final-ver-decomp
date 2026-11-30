nonmatching func_800B9908, 0x34

glabel func_800B9908
    /* AA108 800B9908 0A00A010 */  beqz       $a1, .L800B9934
    /* AA10C 800B990C 21300000 */   addu      $a2, $zero, $zero
  .L800B9910:
    /* AA110 800B9910 2110C400 */  addu       $v0, $a2, $a0
    /* AA114 800B9914 0100C624 */  addiu      $a2, $a2, 0x1
    /* AA118 800B9918 1180033C */  lui        $v1, %hi(D_8010CD8C)
    /* AA11C 800B991C 8CCD638C */  lw         $v1, %lo(D_8010CD8C)($v1)
    /* AA120 800B9920 40110200 */  sll        $v0, $v0, 5
    /* AA124 800B9924 21186200 */  addu       $v1, $v1, $v0
    /* AA128 800B9928 2B10C500 */  sltu       $v0, $a2, $a1
    /* AA12C 800B992C F8FF4014 */  bnez       $v0, .L800B9910
    /* AA130 800B9930 000060AC */   sw        $zero, 0x0($v1)
  .L800B9934:
    /* AA134 800B9934 0800E003 */  jr         $ra
    /* AA138 800B9938 00000000 */   nop
endlabel func_800B9908
    /* AA13C 800B993C 00000000 */  nop
    /* AA140 800B9940 00000000 */  nop
    /* AA144 800B9944 00000000 */  nop
