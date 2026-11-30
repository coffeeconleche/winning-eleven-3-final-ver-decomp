nonmatching func_800BDE58, 0x3C

glabel func_800BDE58
    /* AE658 800BDE58 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AE65C 800BDE5C FFFF8230 */  andi       $v0, $a0, 0xFFFF
    /* AE660 800BDE60 1800422C */  sltiu      $v0, $v0, 0x18
    /* AE664 800BDE64 03004014 */  bnez       $v0, .L800BDE74
    /* AE668 800BDE68 1000BFAF */   sw        $ra, 0x10($sp)
    /* AE66C 800BDE6C A1F70208 */  j          .L800BDE84
    /* AE670 800BDE70 FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BDE74:
    /* AE674 800BDE74 00240400 */  sll        $a0, $a0, 16
    /* AE678 800BDE78 6613030C */  jal        func_800C4D98
    /* AE67C 800BDE7C 03240400 */   sra       $a0, $a0, 16
    /* AE680 800BDE80 21100000 */  addu       $v0, $zero, $zero
  .L800BDE84:
    /* AE684 800BDE84 1000BF8F */  lw         $ra, 0x10($sp)
    /* AE688 800BDE88 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AE68C 800BDE8C 0800E003 */  jr         $ra
    /* AE690 800BDE90 00000000 */   nop
endlabel func_800BDE58
