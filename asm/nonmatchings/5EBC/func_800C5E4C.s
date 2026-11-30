nonmatching func_800C5E4C, 0x20C

glabel func_800C5E4C
    /* B664C 800C5E4C C8FFBD27 */  addiu      $sp, $sp, -0x38
    /* B6650 800C5E50 2000B4AF */  sw         $s4, 0x20($sp)
    /* B6654 800C5E54 21A08000 */  addu       $s4, $a0, $zero
    /* B6658 800C5E58 1800B2AF */  sw         $s2, 0x18($sp)
    /* B665C 800C5E5C 21900000 */  addu       $s2, $zero, $zero
    /* B6660 800C5E60 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* B6664 800C5E64 0E80133C */  lui        $s3, %hi(D_800E7578)
    /* B6668 800C5E68 78757326 */  addiu      $s3, $s3, %lo(D_800E7578)
    /* B666C 800C5E6C 3000BEAF */  sw         $fp, 0x30($sp)
    /* B6670 800C5E70 0E801E3C */  lui        $fp, %hi(D_800E7348)
    /* B6674 800C5E74 4873DE27 */  addiu      $fp, $fp, %lo(D_800E7348)
    /* B6678 800C5E78 2C00B7AF */  sw         $s7, 0x2C($sp)
    /* B667C 800C5E7C A0001724 */  addiu      $s7, $zero, 0xA0
    /* B6680 800C5E80 2800B6AF */  sw         $s6, 0x28($sp)
    /* B6684 800C5E84 FFFF1634 */  ori        $s6, $zero, 0xFFFF
    /* B6688 800C5E88 2400B5AF */  sw         $s5, 0x24($sp)
    /* B668C 800C5E8C 01001524 */  addiu      $s5, $zero, 0x1
    /* B6690 800C5E90 3400BFAF */  sw         $ra, 0x34($sp)
    /* B6694 800C5E94 1400B1AF */  sw         $s1, 0x14($sp)
    /* B6698 800C5E98 1000B0AF */  sw         $s0, 0x10($sp)
    /* B669C 800C5E9C 21206002 */  addu       $a0, $s3, $zero
  .L800C5EA0:
    /* B66A0 800C5EA0 96B5020C */  jal        func_800AD658
    /* B66A4 800C5EA4 80000524 */   addiu     $a1, $zero, 0x80
    /* B66A8 800C5EA8 40811200 */  sll        $s0, $s2, 5
    /* B66AC 800C5EAC 21881E02 */  addu       $s1, $s0, $fp
    /* B66B0 800C5EB0 21202002 */  addu       $a0, $s1, $zero
    /* B66B4 800C5EB4 96B5020C */  jal        func_800AD658
    /* B66B8 800C5EB8 20000524 */   addiu     $a1, $zero, 0x20
    /* B66BC 800C5EBC 0E80013C */  lui        $at, %hi(D_800E7348)
    /* B66C0 800C5EC0 21083000 */  addu       $at, $at, $s0
    /* B66C4 800C5EC4 487337AC */  sw         $s7, %lo(D_800E7348)($at)
    /* B66C8 800C5EC8 0E80013C */  lui        $at, %hi(D_800E734C)
    /* B66CC 800C5ECC 21083000 */  addu       $at, $at, $s0
    /* B66D0 800C5ED0 4C7320AC */  sw         $zero, %lo(D_800E734C)($at)
    /* B66D4 800C5ED4 0E80013C */  lui        $at, %hi(D_800E7350)
    /* B66D8 800C5ED8 21083000 */  addu       $at, $at, $s0
    /* B66DC 800C5EDC 507336A4 */  sh         $s6, %lo(D_800E7350)($at)
    /* B66E0 800C5EE0 0300228A */  lwl        $v0, 0x3($s1)
    /* B66E4 800C5EE4 0000229A */  lwr        $v0, 0x0($s1)
    /* B66E8 800C5EE8 0700238A */  lwl        $v1, 0x7($s1)
    /* B66EC 800C5EEC 0400239A */  lwr        $v1, 0x4($s1)
    /* B66F0 800C5EF0 0B00248A */  lwl        $a0, 0xB($s1)
    /* B66F4 800C5EF4 0800249A */  lwr        $a0, 0x8($s1)
    /* B66F8 800C5EF8 0F00258A */  lwl        $a1, 0xF($s1)
    /* B66FC 800C5EFC 0C00259A */  lwr        $a1, 0xC($s1)
    /* B6700 800C5F00 030062AA */  swl        $v0, 0x3($s3)
    /* B6704 800C5F04 000062BA */  swr        $v0, 0x0($s3)
    /* B6708 800C5F08 070063AA */  swl        $v1, 0x7($s3)
    /* B670C 800C5F0C 040063BA */  swr        $v1, 0x4($s3)
    /* B6710 800C5F10 0B0064AA */  swl        $a0, 0xB($s3)
    /* B6714 800C5F14 080064BA */  swr        $a0, 0x8($s3)
    /* B6718 800C5F18 0F0065AA */  swl        $a1, 0xF($s3)
    /* B671C 800C5F1C 0C0065BA */  swr        $a1, 0xC($s3)
    /* B6720 800C5F20 1300228A */  lwl        $v0, 0x13($s1)
    /* B6724 800C5F24 1000229A */  lwr        $v0, 0x10($s1)
    /* B6728 800C5F28 1700238A */  lwl        $v1, 0x17($s1)
    /* B672C 800C5F2C 1400239A */  lwr        $v1, 0x14($s1)
    /* B6730 800C5F30 1B00248A */  lwl        $a0, 0x1B($s1)
    /* B6734 800C5F34 1800249A */  lwr        $a0, 0x18($s1)
    /* B6738 800C5F38 1F00258A */  lwl        $a1, 0x1F($s1)
    /* B673C 800C5F3C 1C00259A */  lwr        $a1, 0x1C($s1)
    /* B6740 800C5F40 130062AA */  swl        $v0, 0x13($s3)
    /* B6744 800C5F44 100062BA */  swr        $v0, 0x10($s3)
    /* B6748 800C5F48 170063AA */  swl        $v1, 0x17($s3)
    /* B674C 800C5F4C 140063BA */  swr        $v1, 0x14($s3)
    /* B6750 800C5F50 1B0064AA */  swl        $a0, 0x1B($s3)
    /* B6754 800C5F54 180064BA */  swr        $a0, 0x18($s3)
    /* B6758 800C5F58 1F0065AA */  swl        $a1, 0x1F($s3)
    /* B675C 800C5F5C 1C0065BA */  swr        $a1, 0x1C($s3)
    /* B6760 800C5F60 21208002 */  addu       $a0, $s4, $zero
    /* B6764 800C5F64 01005026 */  addiu      $s0, $s2, 0x1
    /* B6768 800C5F68 21280002 */  addu       $a1, $s0, $zero
    /* B676C 800C5F6C 4217030C */  jal        func_800C5D08
    /* B6770 800C5F70 21306002 */   addu      $a2, $s3, $zero
    /* B6774 800C5F74 2C005514 */  bne        $v0, $s5, .L800C6028
    /* B6778 800C5F78 21100000 */   addu      $v0, $zero, $zero
    /* B677C 800C5F7C 21900002 */  addu       $s2, $s0, $zero
    /* B6780 800C5F80 0F00422A */  slti       $v0, $s2, 0xF
    /* B6784 800C5F84 C6FF4014 */  bnez       $v0, .L800C5EA0
    /* B6788 800C5F88 21206002 */   addu      $a0, $s3, $zero
    /* B678C 800C5F8C 21900000 */  addu       $s2, $zero, $zero
    /* B6790 800C5F90 FFFF1524 */  addiu      $s5, $zero, -0x1
    /* B6794 800C5F94 21886002 */  addu       $s1, $s3, $zero
    /* B6798 800C5F98 01001324 */  addiu      $s3, $zero, 0x1
    /* B679C 800C5F9C 0E80103C */  lui        $s0, %hi(D_800E7528)
    /* B67A0 800C5FA0 28751026 */  addiu      $s0, $s0, %lo(D_800E7528)
  .L800C5FA4:
    /* B67A4 800C5FA4 000015AE */  sw         $s5, 0x0($s0)
    /* B67A8 800C5FA8 21202002 */  addu       $a0, $s1, $zero
    /* B67AC 800C5FAC 96B5020C */  jal        func_800AD658
    /* B67B0 800C5FB0 80000524 */   addiu     $a1, $zero, 0x80
    /* B67B4 800C5FB4 0300028A */  lwl        $v0, 0x3($s0)
    /* B67B8 800C5FB8 0000029A */  lwr        $v0, 0x0($s0)
    /* B67BC 800C5FBC 00000000 */  nop
    /* B67C0 800C5FC0 030022AA */  swl        $v0, 0x3($s1)
    /* B67C4 800C5FC4 000022BA */  swr        $v0, 0x0($s1)
    /* B67C8 800C5FC8 21208002 */  addu       $a0, $s4, $zero
    /* B67CC 800C5FCC 10004526 */  addiu      $a1, $s2, 0x10
    /* B67D0 800C5FD0 4217030C */  jal        func_800C5D08
    /* B67D4 800C5FD4 21302002 */   addu      $a2, $s1, $zero
    /* B67D8 800C5FD8 03005310 */  beq        $v0, $s3, .L800C5FE8
    /* B67DC 800C5FDC 01005226 */   addiu     $s2, $s2, 0x1
    /* B67E0 800C5FE0 0A180308 */  j          .L800C6028
    /* B67E4 800C5FE4 21100000 */   addu      $v0, $zero, $zero
  .L800C5FE8:
    /* B67E8 800C5FE8 1400422A */  slti       $v0, $s2, 0x14
    /* B67EC 800C5FEC EDFF4014 */  bnez       $v0, .L800C5FA4
    /* B67F0 800C5FF0 04001026 */   addiu     $s0, $s0, 0x4
    /* B67F4 800C5FF4 21202002 */  addu       $a0, $s1, $zero
    /* B67F8 800C5FF8 96B5020C */  jal        func_800AD658
    /* B67FC 800C5FFC 80000524 */   addiu     $a1, $zero, 0x80
    /* B6800 800C6000 21208002 */  addu       $a0, $s4, $zero
    /* B6804 800C6004 21280000 */  addu       $a1, $zero, $zero
    /* B6808 800C6008 21302002 */  addu       $a2, $s1, $zero
    /* B680C 800C600C 4D000224 */  addiu      $v0, $zero, 0x4D
    /* B6810 800C6010 0000C2A0 */  sb         $v0, 0x0($a2)
    /* B6814 800C6014 43000224 */  addiu      $v0, $zero, 0x43
    /* B6818 800C6018 4217030C */  jal        func_800C5D08
    /* B681C 800C601C 0100C2A0 */   sb        $v0, 0x1($a2)
    /* B6820 800C6020 01004238 */  xori       $v0, $v0, 0x1
    /* B6824 800C6024 0100422C */  sltiu      $v0, $v0, 0x1
  .L800C6028:
    /* B6828 800C6028 3400BF8F */  lw         $ra, 0x34($sp)
    /* B682C 800C602C 3000BE8F */  lw         $fp, 0x30($sp)
    /* B6830 800C6030 2C00B78F */  lw         $s7, 0x2C($sp)
    /* B6834 800C6034 2800B68F */  lw         $s6, 0x28($sp)
    /* B6838 800C6038 2400B58F */  lw         $s5, 0x24($sp)
    /* B683C 800C603C 2000B48F */  lw         $s4, 0x20($sp)
    /* B6840 800C6040 1C00B38F */  lw         $s3, 0x1C($sp)
    /* B6844 800C6044 1800B28F */  lw         $s2, 0x18($sp)
    /* B6848 800C6048 1400B18F */  lw         $s1, 0x14($sp)
    /* B684C 800C604C 1000B08F */  lw         $s0, 0x10($sp)
    /* B6850 800C6050 0800E003 */  jr         $ra
    /* B6854 800C6054 3800BD27 */   addiu     $sp, $sp, 0x38
endlabel func_800C5E4C
