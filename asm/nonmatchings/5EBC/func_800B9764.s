nonmatching func_800B9764, 0x58

glabel func_800B9764
    /* A9F64 800B9764 0F80023C */  lui        $v0, %hi(D_800E81D8)
    /* A9F68 800B9768 D881428C */  lw         $v0, %lo(D_800E81D8)($v0)
    /* A9F6C 800B976C E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A9F70 800B9770 1000B0AF */  sw         $s0, 0x10($sp)
    /* A9F74 800B9774 21808000 */  addu       $s0, $a0, $zero
    /* A9F78 800B9778 0B004014 */  bnez       $v0, .L800B97A8
    /* A9F7C 800B977C 1400BFAF */   sw        $ra, 0x14($sp)
    /* A9F80 800B9780 0E80043C */  lui        $a0, %hi(D_800E71F8)
    /* A9F84 800B9784 66DD020C */  jal        func_800B7598
    /* A9F88 800B9788 F8718424 */   addiu     $a0, $a0, %lo(D_800E71F8)
    /* A9F8C 800B978C 01004424 */  addiu      $a0, $v0, 0x1
    /* A9F90 800B9790 25DD020C */  jal        func_800B7494
    /* A9F94 800B9794 21280002 */   addu      $a1, $s0, $zero
    /* A9F98 800B9798 0E80023C */  lui        $v0, %hi(D_800E71FC)
    /* A9F9C 800B979C FC71428C */  lw         $v0, %lo(D_800E71FC)($v0)
    /* A9FA0 800B97A0 EBE50208 */  j          .L800B97AC
    /* A9FA4 800B97A4 00000000 */   nop
  .L800B97A8:
    /* A9FA8 800B97A8 FFFF0224 */  addiu      $v0, $zero, -0x1
  .L800B97AC:
    /* A9FAC 800B97AC 1400BF8F */  lw         $ra, 0x14($sp)
    /* A9FB0 800B97B0 1000B08F */  lw         $s0, 0x10($sp)
    /* A9FB4 800B97B4 0800E003 */  jr         $ra
    /* A9FB8 800B97B8 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800B9764
    /* A9FBC 800B97BC 00000000 */  nop
    /* A9FC0 800B97C0 00000000 */  nop
    /* A9FC4 800B97C4 00000000 */  nop
