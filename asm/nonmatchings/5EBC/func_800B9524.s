nonmatching func_800B9524, 0x18

glabel func_800B9524
    /* A9D24 800B9524 0D80033C */  lui        $v1, %hi(D_800D3C98)
    /* A9D28 800B9528 983C6324 */  addiu      $v1, $v1, %lo(D_800D3C98)
    /* A9D2C 800B952C 0000628C */  lw         $v0, 0x0($v1)
    /* A9D30 800B9530 D0FF6324 */  addiu      $v1, $v1, -0x30
    /* A9D34 800B9534 0800E003 */  jr         $ra
    /* A9D38 800B9538 300064AC */   sw        $a0, 0x30($v1)
endlabel func_800B9524
    /* A9D3C 800B953C 00000000 */  nop
    /* A9D40 800B9540 00000000 */  nop
    /* A9D44 800B9544 00000000 */  nop
