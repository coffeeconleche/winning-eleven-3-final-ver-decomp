nonmatching func_800C4E2C, 0x14

glabel func_800C4E2C
    /* B562C 800C4E2C 1180033C */  lui        $v1, %hi(D_8010A40C)
    /* B5630 800C4E30 0CA46324 */  addiu      $v1, $v1, %lo(D_8010A40C)
    /* B5634 800C4E34 0000628C */  lw         $v0, 0x0($v1)
    /* B5638 800C4E38 0800E003 */  jr         $ra
    /* B563C 800C4E3C 000064AC */   sw        $a0, 0x0($v1)
endlabel func_800C4E2C
