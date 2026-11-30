nonmatching func_800B97C8, 0x84

glabel func_800B97C8
    /* A9FC8 800B97C8 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* A9FCC 800B97CC 1000B0AF */  sw         $s0, 0x10($sp)
    /* A9FD0 800B97D0 21808000 */  addu       $s0, $a0, $zero
    /* A9FD4 800B97D4 1400B1AF */  sw         $s1, 0x14($sp)
    /* A9FD8 800B97D8 2188E000 */  addu       $s1, $a3, $zero
    /* A9FDC 800B97DC 1800B2AF */  sw         $s2, 0x18($sp)
    /* A9FE0 800B97E0 3000B28F */  lw         $s2, 0x30($sp)
    /* A9FE4 800B97E4 1C00BFAF */  sw         $ra, 0x1C($sp)
    /* A9FE8 800B97E8 82E6020C */  jal        func_800B9A08
    /* A9FEC 800B97EC 01000424 */   addiu     $a0, $zero, 0x1
    /* A9FF0 800B97F0 01001032 */  andi       $s0, $s0, 0x1
    /* A9FF4 800B97F4 1180013C */  lui        $at, %hi(D_8010CD4C)
    /* A9FF8 800B97F8 4CCD20AC */  sw         $zero, %lo(D_8010CD4C)($at)
    /* A9FFC 800B97FC 0F80013C */  lui        $at, %hi(D_800EF8AC)
    /* AA000 800B9800 ACF831AC */  sw         $s1, %lo(D_800EF8AC)($at)
    /* AA004 800B9804 0F80013C */  lui        $at, %hi(D_800E81D4)
    /* AA008 800B9808 D48130AC */  sw         $s0, %lo(D_800E81D4)($at)
    /* AA00C 800B980C 0F80013C */  lui        $at, %hi(D_800F3560)
    /* AA010 800B9810 603520AC */  sw         $zero, %lo(D_800F3560)($at)
    /* AA014 800B9814 0F80013C */  lui        $at, %hi(D_800F0F68)
    /* AA018 800B9818 680F20AC */  sw         $zero, %lo(D_800F0F68)($at)
    /* AA01C 800B981C 0F80013C */  lui        $at, %hi(D_800E81CC)
    /* AA020 800B9820 CC8120A4 */  sh         $zero, %lo(D_800E81CC)($at)
    /* AA024 800B9824 0E80013C */  lui        $at, %hi(D_800E7654)
    /* AA028 800B9828 547620AC */  sw         $zero, %lo(D_800E7654)($at)
    /* AA02C 800B982C 0F80013C */  lui        $at, %hi(D_800EF8B4)
    /* AA030 800B9830 B4F832AC */  sw         $s2, %lo(D_800EF8B4)($at)
    /* AA034 800B9834 1C00BF8F */  lw         $ra, 0x1C($sp)
    /* AA038 800B9838 1800B28F */  lw         $s2, 0x18($sp)
    /* AA03C 800B983C 1400B18F */  lw         $s1, 0x14($sp)
    /* AA040 800B9840 1000B08F */  lw         $s0, 0x10($sp)
    /* AA044 800B9844 0800E003 */  jr         $ra
    /* AA048 800B9848 2000BD27 */   addiu     $sp, $sp, 0x20
endlabel func_800B97C8
    /* AA04C 800B984C 00000000 */  nop
    /* AA050 800B9850 00000000 */  nop
    /* AA054 800B9854 00000000 */  nop
