nonmatching func_800B95F8, 0x60

glabel func_800B95F8
    /* A9DF8 800B95F8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A9DFC 800B95FC 1180053C */  lui        $a1, %hi(D_8010CE68)
    /* A9E00 800B9600 68CEA58C */  lw         $a1, %lo(D_8010CE68)($a1)
    /* A9E04 800B9604 1000BFAF */  sw         $ra, 0x10($sp)
    /* A9E08 800B9608 1180013C */  lui        $at, %hi(D_8010C1CC)
    /* A9E0C 800B960C CCC120AC */  sw         $zero, %lo(D_8010C1CC)($at)
    /* A9E10 800B9610 1180013C */  lui        $at, %hi(D_8010C1C4)
    /* A9E14 800B9614 C4C120AC */  sw         $zero, %lo(D_8010C1C4)($at)
    /* A9E18 800B9618 1180013C */  lui        $at, %hi(D_8010C1C0)
    /* A9E1C 800B961C C0C120AC */  sw         $zero, %lo(D_8010C1C0)($at)
    /* A9E20 800B9620 1080013C */  lui        $at, %hi(D_800FF680)
    /* A9E24 800B9624 80F620AC */  sw         $zero, %lo(D_800FF680)($at)
    /* A9E28 800B9628 42E6020C */  jal        func_800B9908
    /* A9E2C 800B962C 21200000 */   addu      $a0, $zero, $zero
    /* A9E30 800B9630 0F80013C */  lui        $at, %hi(D_800EF91C)
    /* A9E34 800B9634 1CF920AC */  sw         $zero, %lo(D_800EF91C)($at)
    /* A9E38 800B9638 0F80013C */  lui        $at, %hi(D_800E81CC)
    /* A9E3C 800B963C CC8120A4 */  sh         $zero, %lo(D_800E81CC)($at)
    /* A9E40 800B9640 0E80013C */  lui        $at, %hi(D_800E7654)
    /* A9E44 800B9644 547620AC */  sw         $zero, %lo(D_800E7654)($at)
    /* A9E48 800B9648 1000BF8F */  lw         $ra, 0x10($sp)
    /* A9E4C 800B964C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A9E50 800B9650 0800E003 */  jr         $ra
    /* A9E54 800B9654 00000000 */   nop
endlabel func_800B95F8
