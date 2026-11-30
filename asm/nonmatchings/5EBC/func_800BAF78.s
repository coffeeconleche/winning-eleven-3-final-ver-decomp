nonmatching func_800BAF78, 0x4C

glabel func_800BAF78
    /* AB778 800BAF78 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB77C 800BAF7C 0D80043C */  lui        $a0, %hi(D_800D4EC8)
    /* AB780 800BAF80 C84E8424 */  addiu      $a0, $a0, %lo(D_800D4EC8)
    /* AB784 800BAF84 1000BFAF */  sw         $ra, 0x10($sp)
    /* AB788 800BAF88 7CEC020C */  jal        func_800BB1F0
    /* AB78C 800BAF8C 08000524 */   addiu     $a1, $zero, 0x8
    /* AB790 800BAF90 03000424 */  addiu      $a0, $zero, 0x3
    /* AB794 800BAF94 0D80023C */  lui        $v0, %hi(D_800D4EC4)
    /* AB798 800BAF98 C44E428C */  lw         $v0, %lo(D_800D4EC4)($v0)
    /* AB79C 800BAF9C 0C80053C */  lui        $a1, %hi(D_800BAFC4)
    /* AB7A0 800BAFA0 C4AFA524 */  addiu      $a1, $a1, %lo(D_800BAFC4)
    /* AB7A4 800BAFA4 DAE9020C */  jal        func_800BA768
    /* AB7A8 800BAFA8 000040AC */   sw        $zero, 0x0($v0)
    /* AB7AC 800BAFAC 0C80023C */  lui        $v0, %hi(D_800BB144)
    /* AB7B0 800BAFB0 44B14224 */  addiu      $v0, $v0, %lo(D_800BB144)
    /* AB7B4 800BAFB4 1000BF8F */  lw         $ra, 0x10($sp)
    /* AB7B8 800BAFB8 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AB7BC 800BAFBC 0800E003 */  jr         $ra
    /* AB7C0 800BAFC0 00000000 */   nop
endlabel func_800BAF78
