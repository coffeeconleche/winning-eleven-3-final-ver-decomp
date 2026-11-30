nonmatching func_800BA85C, 0x30

glabel func_800BA85C
    /* AB05C 800BA85C 0D80023C */  lui        $v0, %hi(D_800D4E74)
    /* AB060 800BA860 744E428C */  lw         $v0, %lo(D_800D4E74)($v0)
    /* AB064 800BA864 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB068 800BA868 1000BFAF */  sw         $ra, 0x10($sp)
    /* AB06C 800BA86C 1800428C */  lw         $v0, 0x18($v0)
    /* AB070 800BA870 00000000 */  nop
    /* AB074 800BA874 09F84000 */  jalr       $v0
    /* AB078 800BA878 00000000 */   nop
    /* AB07C 800BA87C 1000BF8F */  lw         $ra, 0x10($sp)
    /* AB080 800BA880 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AB084 800BA884 0800E003 */  jr         $ra
    /* AB088 800BA888 00000000 */   nop
endlabel func_800BA85C
