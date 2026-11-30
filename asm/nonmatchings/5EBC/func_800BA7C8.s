nonmatching func_800BA7C8, 0x34

glabel func_800BA7C8
    /* AAFC8 800BA7C8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AAFCC 800BA7CC 0D80023C */  lui        $v0, %hi(D_800D4E74)
    /* AAFD0 800BA7D0 744E428C */  lw         $v0, %lo(D_800D4E74)($v0)
    /* AAFD4 800BA7D4 21288000 */  addu       $a1, $a0, $zero
    /* AAFD8 800BA7D8 1000BFAF */  sw         $ra, 0x10($sp)
    /* AAFDC 800BA7DC 1400428C */  lw         $v0, 0x14($v0)
    /* AAFE0 800BA7E0 00000000 */  nop
    /* AAFE4 800BA7E4 09F84000 */  jalr       $v0
    /* AAFE8 800BA7E8 04000424 */   addiu     $a0, $zero, 0x4
    /* AAFEC 800BA7EC 1000BF8F */  lw         $ra, 0x10($sp)
    /* AAFF0 800BA7F0 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AAFF4 800BA7F4 0800E003 */  jr         $ra
    /* AAFF8 800BA7F8 00000000 */   nop
endlabel func_800BA7C8
