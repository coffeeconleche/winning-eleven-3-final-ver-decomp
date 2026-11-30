nonmatching func_800BAF1C, 0x2C

glabel func_800BAF1C
  alabel D_800BAF1C
    /* AB71C 800BAF1C 0D80023C */  lui        $v0, %hi(D_800D4E94)
    /* AB720 800BAF20 944E4224 */  addiu      $v0, $v0, %lo(D_800D4E94)
    /* AB724 800BAF24 80200400 */  sll        $a0, $a0, 2
    /* AB728 800BAF28 21208200 */  addu       $a0, $a0, $v0
    /* AB72C 800BAF2C 0000828C */  lw         $v0, 0x0($a0)
    /* AB730 800BAF30 00000000 */  nop
    /* AB734 800BAF34 0200A210 */  beq        $a1, $v0, .L800BAF40
    /* AB738 800BAF38 00000000 */   nop
    /* AB73C 800BAF3C 000085AC */  sw         $a1, 0x0($a0)
  .L800BAF40:
    /* AB740 800BAF40 0800E003 */  jr         $ra
    /* AB744 800BAF44 00000000 */   nop
endlabel func_800BAF1C
