nonmatching func_800C08E8, 0x48

glabel func_800C08E8
    /* B10E8 800C08E8 FF008230 */  andi       $v0, $a0, 0xFF
    /* B10EC 800C08EC 80100200 */  sll        $v0, $v0, 2
    /* B10F0 800C08F0 1180033C */  lui        $v1, %hi(D_8010C2A8)
    /* B10F4 800C08F4 21186200 */  addu       $v1, $v1, $v0
    /* B10F8 800C08F8 A8C2638C */  lw         $v1, %lo(D_8010C2A8)($v1)
    /* B10FC 800C08FC 1180013C */  lui        $at, %hi(D_8010A3DE)
    /* B1100 800C0900 DEA324A4 */  sh         $a0, %lo(D_8010A3DE)($at)
    /* B1104 800C0904 00FF8430 */  andi       $a0, $a0, 0xFF00
    /* B1108 800C0908 03220400 */  sra        $a0, $a0, 8
    /* B110C 800C090C 40100400 */  sll        $v0, $a0, 1
    /* B1110 800C0910 21104400 */  addu       $v0, $v0, $a0
    /* B1114 800C0914 80100200 */  sll        $v0, $v0, 2
    /* B1118 800C0918 23104400 */  subu       $v0, $v0, $a0
    /* B111C 800C091C 00110200 */  sll        $v0, $v0, 4
    /* B1120 800C0920 21186200 */  addu       $v1, $v1, $v0
    /* B1124 800C0924 5A006284 */  lh         $v0, 0x5A($v1)
    /* B1128 800C0928 0800E003 */  jr         $ra
    /* B112C 800C092C 00000000 */   nop
endlabel func_800C08E8
