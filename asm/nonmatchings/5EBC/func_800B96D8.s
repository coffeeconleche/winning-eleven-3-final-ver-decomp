nonmatching func_800B96D8, 0x8C

glabel func_800B96D8
    /* A9ED8 800B96D8 1180023C */  lui        $v0, %hi(D_8010C1C4)
    /* A9EDC 800B96DC C4C1428C */  lw         $v0, %lo(D_8010C1C4)($v0)
    /* A9EE0 800B96E0 1180033C */  lui        $v1, %hi(D_8010CD8C)
    /* A9EE4 800B96E4 8CCD638C */  lw         $v1, %lo(D_8010CD8C)($v1)
    /* A9EE8 800B96E8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* A9EEC 800B96EC 1000BFAF */  sw         $ra, 0x10($sp)
    /* A9EF0 800B96F0 40110200 */  sll        $v0, $v0, 5
    /* A9EF4 800B96F4 21186200 */  addu       $v1, $v1, $v0
    /* A9EF8 800B96F8 02000224 */  addiu      $v0, $zero, 0x2
    /* A9EFC 800B96FC 000062A4 */  sh         $v0, 0x0($v1)
    /* A9F00 800B9700 0E80063C */  lui        $a2, %hi(D_800E71F8)
    /* A9F04 800B9704 F871C624 */  addiu      $a2, $a2, %lo(D_800E71F8)
    /* A9F08 800B9708 1F006288 */  lwl        $v0, 0x1F($v1)
    /* A9F0C 800B970C 1C006298 */  lwr        $v0, 0x1C($v1)
    /* A9F10 800B9710 00000000 */  nop
    /* A9F14 800B9714 0300C2A8 */  swl        $v0, 0x3($a2)
    /* A9F18 800B9718 0000C2B8 */  swr        $v0, 0x0($a2)
    /* A9F1C 800B971C 0800628C */  lw         $v0, 0x8($v1)
    /* A9F20 800B9720 1180033C */  lui        $v1, %hi(D_8010C1C0)
    /* A9F24 800B9724 C0C1638C */  lw         $v1, %lo(D_8010C1C0)($v1)
    /* A9F28 800B9728 0F80043C */  lui        $a0, %hi(D_800EF8AC)
    /* A9F2C 800B972C ACF8848C */  lw         $a0, %lo(D_800EF8AC)($a0)
    /* A9F30 800B9730 0E80013C */  lui        $at, %hi(D_800E71FC)
    /* A9F34 800B9734 FC7122AC */  sw         $v0, %lo(D_800E71FC)($at)
    /* A9F38 800B9738 1180013C */  lui        $at, %hi(D_8010C1C4)
    /* A9F3C 800B973C 03008010 */  beqz       $a0, .L800B974C
    /* A9F40 800B9740 C4C123AC */   sw        $v1, %lo(D_8010C1C4)($at)
    /* A9F44 800B9744 09F88000 */  jalr       $a0
    /* A9F48 800B9748 00000000 */   nop
  .L800B974C:
    /* A9F4C 800B974C 1080013C */  lui        $at, %hi(D_800FF680)
    /* A9F50 800B9750 80F620AC */  sw         $zero, %lo(D_800FF680)($at)
    /* A9F54 800B9754 1000BF8F */  lw         $ra, 0x10($sp)
    /* A9F58 800B9758 1800BD27 */  addiu      $sp, $sp, 0x18
    /* A9F5C 800B975C 0800E003 */  jr         $ra
    /* A9F60 800B9760 00000000 */   nop
endlabel func_800B96D8
