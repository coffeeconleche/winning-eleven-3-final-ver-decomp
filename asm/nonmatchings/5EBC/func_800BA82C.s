nonmatching func_800BA82C, 0x30

glabel func_800BA82C
    /* AB02C 800BA82C 0D80023C */  lui        $v0, %hi(D_800D4E74)
    /* AB030 800BA830 744E428C */  lw         $v0, %lo(D_800D4E74)($v0)
    /* AB034 800BA834 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB038 800BA838 1000BFAF */  sw         $ra, 0x10($sp)
    /* AB03C 800BA83C 1000428C */  lw         $v0, 0x10($v0)
    /* AB040 800BA840 00000000 */  nop
    /* AB044 800BA844 09F84000 */  jalr       $v0
    /* AB048 800BA848 00000000 */   nop
    /* AB04C 800BA84C 1000BF8F */  lw         $ra, 0x10($sp)
    /* AB050 800BA850 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AB054 800BA854 0800E003 */  jr         $ra
    /* AB058 800BA858 00000000 */   nop
endlabel func_800BA82C
