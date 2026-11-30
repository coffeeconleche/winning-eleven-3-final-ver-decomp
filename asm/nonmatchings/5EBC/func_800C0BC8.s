nonmatching func_800C0BC8, 0x30

glabel func_800C0BC8
    /* B13C8 800C0BC8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B13CC 800C0BCC 1000BFAF */  sw         $ra, 0x10($sp)
    /* B13D0 800C0BD0 002C0500 */  sll        $a1, $a1, 16
    /* B13D4 800C0BD4 032C0500 */  sra        $a1, $a1, 16
    /* B13D8 800C0BD8 21300000 */  addu       $a2, $zero, $zero
    /* B13DC 800C0BDC 1603030C */  jal        func_800C0C58
    /* B13E0 800C0BE0 21380000 */   addu      $a3, $zero, $zero
    /* B13E4 800C0BE4 00140200 */  sll        $v0, $v0, 16
    /* B13E8 800C0BE8 1000BF8F */  lw         $ra, 0x10($sp)
    /* B13EC 800C0BEC 03140200 */  sra        $v0, $v0, 16
    /* B13F0 800C0BF0 0800E003 */  jr         $ra
    /* B13F4 800C0BF4 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800C0BC8
