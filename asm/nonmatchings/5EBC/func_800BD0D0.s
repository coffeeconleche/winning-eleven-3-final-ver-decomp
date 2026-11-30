nonmatching func_800BD0D0, 0x34

glabel func_800BD0D0
    /* AD8D0 800BD0D0 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD8D4 800BD0D4 1000BFAF */  sw         $ra, 0x10($sp)
    /* AD8D8 800BD0D8 002A0500 */  sll        $a1, $a1, 8
    /* AD8DC 800BD0DC 25208500 */  or         $a0, $a0, $a1
    /* AD8E0 800BD0E0 00240400 */  sll        $a0, $a0, 16
    /* AD8E4 800BD0E4 03240400 */  sra        $a0, $a0, 16
    /* AD8E8 800BD0E8 2128C000 */  addu       $a1, $a2, $zero
    /* AD8EC 800BD0EC 0F02030C */  jal        func_800C083C
    /* AD8F0 800BD0F0 2130E000 */   addu      $a2, $a3, $zero
    /* AD8F4 800BD0F4 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD8F8 800BD0F8 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD8FC 800BD0FC 0800E003 */  jr         $ra
    /* AD900 800BD100 00000000 */   nop
endlabel func_800BD0D0
    /* AD904 800BD104 00000000 */  nop
