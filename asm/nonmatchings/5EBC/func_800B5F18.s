nonmatching func_800B5F18, 0xC

glabel func_800B5F18
    /* A6718 800B5F18 0F80013C */  lui        $at, %hi(D_800EF8A8)
    /* A671C 800B5F1C 0800E003 */  jr         $ra
    /* A6720 800B5F20 A8F824AC */   sw        $a0, %lo(D_800EF8A8)($at)
endlabel func_800B5F18
    /* A6724 800B5F24 00000000 */  nop
