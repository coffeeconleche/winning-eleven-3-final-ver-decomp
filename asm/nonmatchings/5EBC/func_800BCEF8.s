nonmatching func_800BCEF8, 0x4C

glabel func_800BCEF8
    /* AD6F8 800BCEF8 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* AD6FC 800BCEFC 21108000 */  addu       $v0, $a0, $zero
    /* AD700 800BCF00 2118A000 */  addu       $v1, $a1, $zero
    /* AD704 800BCF04 02420300 */  srl        $t0, $v1, 8
    /* AD708 800BCF08 FFFFC630 */  andi       $a2, $a2, 0xFFFF
    /* AD70C 800BCF0C FFFFE730 */  andi       $a3, $a3, 0xFFFF
    /* AD710 800BCF10 00220200 */  sll        $a0, $v0, 8
    /* AD714 800BCF14 03240400 */  sra        $a0, $a0, 16
    /* AD718 800BCF18 FF004530 */  andi       $a1, $v0, 0xFF
    /* AD71C 800BCF1C 1000A6AF */  sw         $a2, 0x10($sp)
    /* AD720 800BCF20 FFFF0631 */  andi       $a2, $t0, 0xFFFF
    /* AD724 800BCF24 1400A7AF */  sw         $a3, 0x14($sp)
    /* AD728 800BCF28 1800BFAF */  sw         $ra, 0x18($sp)
    /* AD72C 800BCF2C D9FC020C */  jal        func_800BF364
    /* AD730 800BCF30 FF006730 */   andi      $a3, $v1, 0xFF
    /* AD734 800BCF34 1800BF8F */  lw         $ra, 0x18($sp)
    /* AD738 800BCF38 2000BD27 */  addiu      $sp, $sp, 0x20
    /* AD73C 800BCF3C 0800E003 */  jr         $ra
    /* AD740 800BCF40 00000000 */   nop
endlabel func_800BCEF8
    /* AD744 800BCF44 00000000 */  nop
