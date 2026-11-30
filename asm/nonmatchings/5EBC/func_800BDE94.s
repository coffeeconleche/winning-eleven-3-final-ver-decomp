nonmatching func_800BDE94, 0x64

glabel func_800BDE94
    /* AE694 800BDE94 FFFF8230 */  andi       $v0, $a0, 0xFFFF
    /* AE698 800BDE98 1800422C */  sltiu      $v0, $v0, 0x18
    /* AE69C 800BDE9C 03004014 */  bnez       $v0, .L800BDEAC
    /* AE6A0 800BDEA0 2138A000 */   addu      $a3, $a1, $zero
    /* AE6A4 800BDEA4 BCF70208 */  j          .L800BDEF0
    /* AE6A8 800BDEA8 FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BDEAC:
    /* AE6AC 800BDEAC 001C0400 */  sll        $v1, $a0, 16
    /* AE6B0 800BDEB0 031C0300 */  sra        $v1, $v1, 16
    /* AE6B4 800BDEB4 00290300 */  sll        $a1, $v1, 4
    /* AE6B8 800BDEB8 1180013C */  lui        $at, %hi(D_8010A41A)
    /* AE6BC 800BDEBC 21082500 */  addu       $at, $at, $a1
    /* AE6C0 800BDEC0 1AA426A4 */  sh         $a2, %lo(D_8010A41A)($at)
    /* AE6C4 800BDEC4 0F80043C */  lui        $a0, %hi(D_800E81E0)
    /* AE6C8 800BDEC8 21208300 */  addu       $a0, $a0, $v1
    /* AE6CC 800BDECC E0818490 */  lbu        $a0, %lo(D_800E81E0)($a0)
    /* AE6D0 800BDED0 21100000 */  addu       $v0, $zero, $zero
    /* AE6D4 800BDED4 1180013C */  lui        $at, %hi(D_8010A418)
    /* AE6D8 800BDED8 21082500 */  addu       $at, $at, $a1
    /* AE6DC 800BDEDC 18A427A4 */  sh         $a3, %lo(D_8010A418)($at)
    /* AE6E0 800BDEE0 03008434 */  ori        $a0, $a0, 0x3
    /* AE6E4 800BDEE4 0F80013C */  lui        $at, %hi(D_800E81E0)
    /* AE6E8 800BDEE8 21082300 */  addu       $at, $at, $v1
    /* AE6EC 800BDEEC E08124A0 */  sb         $a0, %lo(D_800E81E0)($at)
  .L800BDEF0:
    /* AE6F0 800BDEF0 0800E003 */  jr         $ra
    /* AE6F4 800BDEF4 00000000 */   nop
endlabel func_800BDE94
