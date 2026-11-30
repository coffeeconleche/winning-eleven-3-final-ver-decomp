nonmatching func_800C4E18, 0x14

glabel func_800C4E18
    /* B5618 800C4E18 1180033C */  lui        $v1, %hi(D_8010A408)
    /* B561C 800C4E1C 08A46324 */  addiu      $v1, $v1, %lo(D_8010A408)
    /* B5620 800C4E20 0000628C */  lw         $v0, 0x0($v1)
    /* B5624 800C4E24 0800E003 */  jr         $ra
    /* B5628 800C4E28 000064AC */   sw        $a0, 0x0($v1)
endlabel func_800C4E18
