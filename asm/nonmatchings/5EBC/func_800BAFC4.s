nonmatching func_800BAFC4, 0x180

glabel func_800BAFC4
  alabel D_800BAFC4
    /* AB7C4 800BAFC4 0D80023C */  lui        $v0, %hi(D_800D4EC4)
    /* AB7C8 800BAFC8 C44E428C */  lw         $v0, %lo(D_800D4EC4)($v0)
    /* AB7CC 800BAFCC D0FFBD27 */  addiu      $sp, $sp, -0x30
    /* AB7D0 800BAFD0 2800BFAF */  sw         $ra, 0x28($sp)
    /* AB7D4 800BAFD4 2400B5AF */  sw         $s5, 0x24($sp)
    /* AB7D8 800BAFD8 2000B4AF */  sw         $s4, 0x20($sp)
    /* AB7DC 800BAFDC 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* AB7E0 800BAFE0 1800B2AF */  sw         $s2, 0x18($sp)
    /* AB7E4 800BAFE4 1400B1AF */  sw         $s1, 0x14($sp)
    /* AB7E8 800BAFE8 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB7EC 800BAFEC 0000428C */  lw         $v0, 0x0($v0)
    /* AB7F0 800BAFF0 00000000 */  nop
    /* AB7F4 800BAFF4 02160200 */  srl        $v0, $v0, 24
    /* AB7F8 800BAFF8 7F005130 */  andi       $s1, $v0, 0x7F
    /* AB7FC 800BAFFC 28002012 */  beqz       $s1, .L800BB0A0
    /* AB800 800BB000 00000000 */   nop
    /* AB804 800BB004 01001424 */  addiu      $s4, $zero, 0x1
    /* AB808 800BB008 FF00133C */  lui        $s3, (0xFFFFFF >> 16)
    /* AB80C 800BB00C FFFF7336 */  ori        $s3, $s3, (0xFFFFFF & 0xFFFF)
    /* AB810 800BB010 0D80153C */  lui        $s5, %hi(D_800D4EC8)
    /* AB814 800BB014 C84EB526 */  addiu      $s5, $s5, %lo(D_800D4EC8)
  .L800BB018:
    /* AB818 800BB018 18002012 */  beqz       $s1, .L800BB07C
    /* AB81C 800BB01C 21800000 */   addu      $s0, $zero, $zero
    /* AB820 800BB020 2190A002 */  addu       $s2, $s5, $zero
  .L800BB024:
    /* AB824 800BB024 0700022A */  slti       $v0, $s0, 0x7
    /* AB828 800BB028 14004010 */  beqz       $v0, .L800BB07C
    /* AB82C 800BB02C 01002232 */   andi      $v0, $s1, 0x1
    /* AB830 800BB030 0E004010 */  beqz       $v0, .L800BB06C
    /* AB834 800BB034 18000226 */   addiu     $v0, $s0, 0x18
    /* AB838 800BB038 0D80043C */  lui        $a0, %hi(D_800D4EC4)
    /* AB83C 800BB03C C44E848C */  lw         $a0, %lo(D_800D4EC4)($a0)
    /* AB840 800BB040 04105400 */  sllv       $v0, $s4, $v0
    /* AB844 800BB044 0000838C */  lw         $v1, 0x0($a0)
    /* AB848 800BB048 25105300 */  or         $v0, $v0, $s3
    /* AB84C 800BB04C 24186200 */  and        $v1, $v1, $v0
    /* AB850 800BB050 000083AC */  sw         $v1, 0x0($a0)
    /* AB854 800BB054 0000428E */  lw         $v0, 0x0($s2)
    /* AB858 800BB058 00000000 */  nop
    /* AB85C 800BB05C 03004010 */  beqz       $v0, .L800BB06C
    /* AB860 800BB060 00000000 */   nop
    /* AB864 800BB064 09F84000 */  jalr       $v0
    /* AB868 800BB068 00000000 */   nop
  .L800BB06C:
    /* AB86C 800BB06C 04005226 */  addiu      $s2, $s2, 0x4
    /* AB870 800BB070 42881100 */  srl        $s1, $s1, 1
    /* AB874 800BB074 EBFF2016 */  bnez       $s1, .L800BB024
    /* AB878 800BB078 01001026 */   addiu     $s0, $s0, 0x1
  .L800BB07C:
    /* AB87C 800BB07C 0D80023C */  lui        $v0, %hi(D_800D4EC4)
    /* AB880 800BB080 C44E428C */  lw         $v0, %lo(D_800D4EC4)($v0)
    /* AB884 800BB084 00000000 */  nop
    /* AB888 800BB088 0000428C */  lw         $v0, 0x0($v0)
    /* AB88C 800BB08C 00000000 */  nop
    /* AB890 800BB090 02160200 */  srl        $v0, $v0, 24
    /* AB894 800BB094 7F005130 */  andi       $s1, $v0, 0x7F
    /* AB898 800BB098 DFFF2016 */  bnez       $s1, .L800BB018
    /* AB89C 800BB09C 00000000 */   nop
  .L800BB0A0:
    /* AB8A0 800BB0A0 0D80053C */  lui        $a1, %hi(D_800D4EC4)
    /* AB8A4 800BB0A4 C44EA58C */  lw         $a1, %lo(D_800D4EC4)($a1)
    /* AB8A8 800BB0A8 00000000 */  nop
    /* AB8AC 800BB0AC 0000A28C */  lw         $v0, 0x0($a1)
    /* AB8B0 800BB0B0 00FF033C */  lui        $v1, (0xFF000000 >> 16)
    /* AB8B4 800BB0B4 24104300 */  and        $v0, $v0, $v1
    /* AB8B8 800BB0B8 0080033C */  lui        $v1, (0x80000000 >> 16)
    /* AB8BC 800BB0BC 06004310 */  beq        $v0, $v1, .L800BB0D8
    /* AB8C0 800BB0C0 00000000 */   nop
    /* AB8C4 800BB0C4 0000A28C */  lw         $v0, 0x0($a1)
    /* AB8C8 800BB0C8 00000000 */  nop
    /* AB8CC 800BB0CC 00804230 */  andi       $v0, $v0, 0x8000
    /* AB8D0 800BB0D0 13004010 */  beqz       $v0, .L800BB120
    /* AB8D4 800BB0D4 00000000 */   nop
  .L800BB0D8:
    /* AB8D8 800BB0D8 0180043C */  lui        $a0, %hi(D_800154CC)
    /* AB8DC 800BB0DC CC548424 */  addiu      $a0, $a0, %lo(D_800154CC)
    /* AB8E0 800BB0E0 0000A58C */  lw         $a1, 0x0($a1)
    /* AB8E4 800BB0E4 A6B5020C */  jal        func_800AD698
    /* AB8E8 800BB0E8 21800000 */   addu      $s0, $zero, $zero
  .L800BB0EC:
    /* AB8EC 800BB0EC 0180043C */  lui        $a0, %hi(D_800154E8)
    /* AB8F0 800BB0F0 E8548424 */  addiu      $a0, $a0, %lo(D_800154E8)
    /* AB8F4 800BB0F4 21280002 */  addu       $a1, $s0, $zero
    /* AB8F8 800BB0F8 0D80023C */  lui        $v0, %hi(D_800D4EE8)
    /* AB8FC 800BB0FC E84E428C */  lw         $v0, %lo(D_800D4EE8)($v0)
    /* AB900 800BB100 00191000 */  sll        $v1, $s0, 4
    /* AB904 800BB104 21186200 */  addu       $v1, $v1, $v0
    /* AB908 800BB108 0000668C */  lw         $a2, 0x0($v1)
    /* AB90C 800BB10C A6B5020C */  jal        func_800AD698
    /* AB910 800BB110 01001026 */   addiu     $s0, $s0, 0x1
    /* AB914 800BB114 0700022A */  slti       $v0, $s0, 0x7
    /* AB918 800BB118 F4FF4014 */  bnez       $v0, .L800BB0EC
    /* AB91C 800BB11C 00000000 */   nop
  .L800BB120:
    /* AB920 800BB120 2800BF8F */  lw         $ra, 0x28($sp)
    /* AB924 800BB124 2400B58F */  lw         $s5, 0x24($sp)
    /* AB928 800BB128 2000B48F */  lw         $s4, 0x20($sp)
    /* AB92C 800BB12C 1C00B38F */  lw         $s3, 0x1C($sp)
    /* AB930 800BB130 1800B28F */  lw         $s2, 0x18($sp)
    /* AB934 800BB134 1400B18F */  lw         $s1, 0x14($sp)
    /* AB938 800BB138 1000B08F */  lw         $s0, 0x10($sp)
    /* AB93C 800BB13C 0800E003 */  jr         $ra
    /* AB940 800BB140 3000BD27 */   addiu     $sp, $sp, 0x30
endlabel func_800BAFC4
