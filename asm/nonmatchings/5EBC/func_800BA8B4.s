nonmatching func_800BA8B4, 0x18

glabel func_800BA8B4
    /* AB0B4 800BA8B4 0D80033C */  lui        $v1, %hi(D_800D4E7C)
    /* AB0B8 800BA8B8 7C4E638C */  lw         $v1, %lo(D_800D4E7C)($v1)
    /* AB0BC 800BA8BC 00000000 */  nop
    /* AB0C0 800BA8C0 00006294 */  lhu        $v0, 0x0($v1)
    /* AB0C4 800BA8C4 0800E003 */  jr         $ra
    /* AB0C8 800BA8C8 000064A4 */   sh        $a0, 0x0($v1)
endlabel func_800BA8B4
