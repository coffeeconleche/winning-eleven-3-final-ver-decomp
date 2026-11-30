nonmatching func_800BA7FC, 0x30

glabel func_800BA7FC
    /* AAFFC 800BA7FC 0D80023C */  lui        $v0, %hi(D_800D4E74)
    /* AB000 800BA800 744E428C */  lw         $v0, %lo(D_800D4E74)($v0)
    /* AB004 800BA804 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB008 800BA808 1000BFAF */  sw         $ra, 0x10($sp)
    /* AB00C 800BA80C 1400428C */  lw         $v0, 0x14($v0)
    /* AB010 800BA810 00000000 */  nop
    /* AB014 800BA814 09F84000 */  jalr       $v0
    /* AB018 800BA818 00000000 */   nop
    /* AB01C 800BA81C 1000BF8F */  lw         $ra, 0x10($sp)
    /* AB020 800BA820 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AB024 800BA824 0800E003 */  jr         $ra
    /* AB028 800BA828 00000000 */   nop
endlabel func_800BA7FC
