nonmatching func_800BCF48, 0x90

glabel func_800BCF48
    /* AD748 800BCF48 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD74C 800BCF4C 21408000 */  addu       $t0, $a0, $zero
    /* AD750 800BCF50 2148C000 */  addu       $t1, $a2, $zero
    /* AD754 800BCF54 00240800 */  sll        $a0, $t0, 16
    /* AD758 800BCF58 83230400 */  sra        $a0, $a0, 14
    /* AD75C 800BCF5C 001C0500 */  sll        $v1, $a1, 16
    /* AD760 800BCF60 031C0300 */  sra        $v1, $v1, 16
    /* AD764 800BCF64 40100300 */  sll        $v0, $v1, 1
    /* AD768 800BCF68 21104300 */  addu       $v0, $v0, $v1
    /* AD76C 800BCF6C 80100200 */  sll        $v0, $v0, 2
    /* AD770 800BCF70 23104300 */  subu       $v0, $v0, $v1
    /* AD774 800BCF74 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD778 800BCF78 1180033C */  lui        $v1, %hi(D_8010C2A8)
    /* AD77C 800BCF7C 21186400 */  addu       $v1, $v1, $a0
    /* AD780 800BCF80 A8C2638C */  lw         $v1, %lo(D_8010C2A8)($v1)
    /* AD784 800BCF84 00110200 */  sll        $v0, $v0, 4
    /* AD788 800BCF88 21206200 */  addu       $a0, $v1, $v0
    /* AD78C 800BCF8C 9800838C */  lw         $v1, 0x98($a0)
    /* AD790 800BCF90 01000224 */  addiu      $v0, $zero, 0x1
    /* AD794 800BCF94 04006210 */  beq        $v1, $v0, .L800BCFA8
    /* AD798 800BCF98 2150E000 */   addu      $t2, $a3, $zero
    /* AD79C 800BCF9C 580086A4 */  sh         $a2, 0x58($a0)
    /* AD7A0 800BCFA0 F2F30208 */  j          .L800BCFC8
    /* AD7A4 800BCFA4 5A0087A4 */   sh        $a3, 0x5A($a0)
  .L800BCFA8:
    /* AD7A8 800BCFA8 00220500 */  sll        $a0, $a1, 8
    /* AD7AC 800BCFAC 25200401 */  or         $a0, $t0, $a0
    /* AD7B0 800BCFB0 00240400 */  sll        $a0, $a0, 16
    /* AD7B4 800BCFB4 03240400 */  sra        $a0, $a0, 16
    /* AD7B8 800BCFB8 FFFF2531 */  andi       $a1, $t1, 0xFFFF
    /* AD7BC 800BCFBC FFFF4631 */  andi       $a2, $t2, 0xFFFF
    /* AD7C0 800BCFC0 AE00030C */  jal        func_800C02B8
    /* AD7C4 800BCFC4 01000724 */   addiu     $a3, $zero, 0x1
  .L800BCFC8:
    /* AD7C8 800BCFC8 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD7CC 800BCFCC 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD7D0 800BCFD0 0800E003 */  jr         $ra
    /* AD7D4 800BCFD4 00000000 */   nop
endlabel func_800BCF48
