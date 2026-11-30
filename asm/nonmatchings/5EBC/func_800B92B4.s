nonmatching func_800B92B4, 0x94

glabel func_800B92B4
    /* A9AB4 800B92B4 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* A9AB8 800B92B8 1000B0AF */  sw         $s0, 0x10($sp)
    /* A9ABC 800B92BC 0D80103C */  lui        $s0, %hi(D_800D3C98)
    /* A9AC0 800B92C0 983C1026 */  addiu      $s0, $s0, %lo(D_800D3C98)
    /* A9AC4 800B92C4 1800BFAF */  sw         $ra, 0x18($sp)
    /* A9AC8 800B92C8 1400B1AF */  sw         $s1, 0x14($sp)
    /* A9ACC 800B92CC 0000028E */  lw         $v0, 0x0($s0)
    /* A9AD0 800B92D0 00000000 */  nop
    /* A9AD4 800B92D4 01004230 */  andi       $v0, $v0, 0x1
    /* A9AD8 800B92D8 04004010 */  beqz       $v0, .L800B92EC
    /* A9ADC 800B92DC D0FF1126 */   addiu     $s1, $s0, -0x30
    /* A9AE0 800B92E0 1DDD020C */  jal        func_800B7474
    /* A9AE4 800B92E4 21200000 */   addu      $a0, $zero, $zero
    /* A9AE8 800B92E8 D0FF1126 */  addiu      $s1, $s0, -0x30
  .L800B92EC:
    /* A9AEC 800B92EC 140020AE */  sw         $zero, 0x14($s1)
    /* A9AF0 800B92F0 F4FF048E */  lw         $a0, -0xC($s0)
    /* A9AF4 800B92F4 03DC020C */  jal        func_800B700C
    /* A9AF8 800B92F8 00000000 */   nop
    /* A9AFC 800B92FC F8FF048E */  lw         $a0, -0x8($s0)
    /* A9B00 800B9300 08DC020C */  jal        func_800B7020
    /* A9B04 800B9304 00000000 */   nop
    /* A9B08 800B9308 0000028E */  lw         $v0, 0x0($s0)
    /* A9B0C 800B930C 00000000 */  nop
    /* A9B10 800B9310 01004230 */  andi       $v0, $v0, 0x1
    /* A9B14 800B9314 05004010 */  beqz       $v0, .L800B932C
    /* A9B18 800B9318 09000424 */   addiu     $a0, $zero, 0x9
    /* A9B1C 800B931C 2C00248E */  lw         $a0, 0x2C($s1)
    /* A9B20 800B9320 14DD020C */  jal        func_800B7450
    /* A9B24 800B9324 00000000 */   nop
    /* A9B28 800B9328 09000424 */  addiu      $a0, $zero, 0x9
  .L800B932C:
    /* A9B2C 800B932C 5CDC020C */  jal        func_800B7170
    /* A9B30 800B9330 21280000 */   addu      $a1, $zero, $zero
    /* A9B34 800B9334 1800BF8F */  lw         $ra, 0x18($sp)
    /* A9B38 800B9338 1400B18F */  lw         $s1, 0x14($sp)
    /* A9B3C 800B933C 1000B08F */  lw         $s0, 0x10($sp)
    /* A9B40 800B9340 0800E003 */  jr         $ra
    /* A9B44 800B9344 2000BD27 */   addiu     $sp, $sp, 0x20
endlabel func_800B92B4
