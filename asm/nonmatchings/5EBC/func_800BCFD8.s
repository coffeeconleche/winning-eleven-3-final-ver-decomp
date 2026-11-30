nonmatching func_800BCFD8, 0x68

glabel func_800BCFD8
    /* AD7D8 800BCFD8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD7DC 800BCFDC 2140C000 */  addu       $t0, $a2, $zero
    /* AD7E0 800BCFE0 2148A000 */  addu       $t1, $a1, $zero
    /* AD7E4 800BCFE4 00240400 */  sll        $a0, $a0, 16
    /* AD7E8 800BCFE8 03240400 */  sra        $a0, $a0, 16
    /* AD7EC 800BCFEC 80100400 */  sll        $v0, $a0, 2
    /* AD7F0 800BCFF0 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD7F4 800BCFF4 1180073C */  lui        $a3, %hi(D_8010C2A8)
    /* AD7F8 800BCFF8 2138E200 */  addu       $a3, $a3, $v0
    /* AD7FC 800BCFFC A8C2E78C */  lw         $a3, %lo(D_8010C2A8)($a3)
    /* AD800 800BD000 00000000 */  nop
    /* AD804 800BD004 9800E38C */  lw         $v1, 0x98($a3)
    /* AD808 800BD008 01000224 */  addiu      $v0, $zero, 0x1
    /* AD80C 800BD00C 04006210 */  beq        $v1, $v0, .L800BD020
    /* AD810 800BD010 21300001 */   addu      $a2, $t0, $zero
    /* AD814 800BD014 5800E5A4 */  sh         $a1, 0x58($a3)
    /* AD818 800BD018 0CF40208 */  j          .L800BD030
    /* AD81C 800BD01C 5A00E8A4 */   sh        $t0, 0x5A($a3)
  .L800BD020:
    /* AD820 800BD020 FFFF2531 */  andi       $a1, $t1, 0xFFFF
    /* AD824 800BD024 FFFFC630 */  andi       $a2, $a2, 0xFFFF
    /* AD828 800BD028 AE00030C */  jal        func_800C02B8
    /* AD82C 800BD02C 01000724 */   addiu     $a3, $zero, 0x1
  .L800BD030:
    /* AD830 800BD030 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD834 800BD034 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD838 800BD038 0800E003 */  jr         $ra
    /* AD83C 800BD03C 00000000 */   nop
endlabel func_800BCFD8
