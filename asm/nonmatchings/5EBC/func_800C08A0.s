nonmatching func_800C08A0, 0x48

glabel func_800C08A0
    /* B10A0 800C08A0 FF008230 */  andi       $v0, $a0, 0xFF
    /* B10A4 800C08A4 80100200 */  sll        $v0, $v0, 2
    /* B10A8 800C08A8 1180033C */  lui        $v1, %hi(D_8010C2A8)
    /* B10AC 800C08AC 21186200 */  addu       $v1, $v1, $v0
    /* B10B0 800C08B0 A8C2638C */  lw         $v1, %lo(D_8010C2A8)($v1)
    /* B10B4 800C08B4 1180013C */  lui        $at, %hi(D_8010A3DE)
    /* B10B8 800C08B8 DEA324A4 */  sh         $a0, %lo(D_8010A3DE)($at)
    /* B10BC 800C08BC 00FF8430 */  andi       $a0, $a0, 0xFF00
    /* B10C0 800C08C0 03220400 */  sra        $a0, $a0, 8
    /* B10C4 800C08C4 40100400 */  sll        $v0, $a0, 1
    /* B10C8 800C08C8 21104400 */  addu       $v0, $v0, $a0
    /* B10CC 800C08CC 80100200 */  sll        $v0, $v0, 2
    /* B10D0 800C08D0 23104400 */  subu       $v0, $v0, $a0
    /* B10D4 800C08D4 00110200 */  sll        $v0, $v0, 4
    /* B10D8 800C08D8 21186200 */  addu       $v1, $v1, $v0
    /* B10DC 800C08DC 58006284 */  lh         $v0, 0x58($v1)
    /* B10E0 800C08E0 0800E003 */  jr         $ra
    /* B10E4 800C08E4 00000000 */   nop
endlabel func_800C08A0
