nonmatching func_800BAE58, 0x58

glabel func_800BAE58
    /* AB658 800BAE58 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB65C 800BAE5C 0D80043C */  lui        $a0, %hi(D_800D4E94)
    /* AB660 800BAE60 944E8424 */  addiu      $a0, $a0, %lo(D_800D4E94)
    /* AB664 800BAE64 0D80033C */  lui        $v1, %hi(D_800D4EB8)
    /* AB668 800BAE68 B84E638C */  lw         $v1, %lo(D_800D4EB8)($v1)
    /* AB66C 800BAE6C 07010224 */  addiu      $v0, $zero, 0x107
    /* AB670 800BAE70 1000BFAF */  sw         $ra, 0x10($sp)
    /* AB674 800BAE74 000062AC */  sw         $v0, 0x0($v1)
    /* AB678 800BAE78 0D80013C */  lui        $at, %hi(D_800D4EB4)
    /* AB67C 800BAE7C B44E20AC */  sw         $zero, %lo(D_800D4EB4)($at)
    /* AB680 800BAE80 D2EB020C */  jal        func_800BAF48
    /* AB684 800BAE84 08000524 */   addiu     $a1, $zero, 0x8
    /* AB688 800BAE88 0C80053C */  lui        $a1, %hi(D_800BAEB0)
    /* AB68C 800BAE8C B0AEA524 */  addiu      $a1, $a1, %lo(D_800BAEB0)
    /* AB690 800BAE90 DAE9020C */  jal        func_800BA768
    /* AB694 800BAE94 21200000 */   addu      $a0, $zero, $zero
    /* AB698 800BAE98 0C80023C */  lui        $v0, %hi(D_800BAF1C)
    /* AB69C 800BAE9C 1CAF4224 */  addiu      $v0, $v0, %lo(D_800BAF1C)
    /* AB6A0 800BAEA0 1000BF8F */  lw         $ra, 0x10($sp)
    /* AB6A4 800BAEA4 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AB6A8 800BAEA8 0800E003 */  jr         $ra
    /* AB6AC 800BAEAC 00000000 */   nop
endlabel func_800BAE58
