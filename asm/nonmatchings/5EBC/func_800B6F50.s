nonmatching func_800B6F50, 0x14

glabel func_800B6F50
    /* A7750 800B6F50 0D80023C */  lui        $v0, %hi(D_800D3958)
    /* A7754 800B6F54 5839428C */  lw         $v0, %lo(D_800D3958)($v0)
    /* A7758 800B6F58 0D80013C */  lui        $at, %hi(D_800D3958)
    /* A775C 800B6F5C 0800E003 */  jr         $ra
    /* A7760 800B6F60 583924AC */   sw        $a0, %lo(D_800D3958)($at)
endlabel func_800B6F50
