nonmatching func_800BAEB0, 0x6C

glabel func_800BAEB0
  alabel D_800BAEB0
    /* AB6B0 800BAEB0 0D80023C */  lui        $v0, %hi(D_800D4EB4)
    /* AB6B4 800BAEB4 B44E428C */  lw         $v0, %lo(D_800D4EB4)($v0)
    /* AB6B8 800BAEB8 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* AB6BC 800BAEBC 1400B1AF */  sw         $s1, 0x14($sp)
    /* AB6C0 800BAEC0 21880000 */  addu       $s1, $zero, $zero
    /* AB6C4 800BAEC4 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB6C8 800BAEC8 0D80103C */  lui        $s0, %hi(D_800D4E94)
    /* AB6CC 800BAECC 944E1026 */  addiu      $s0, $s0, %lo(D_800D4E94)
    /* AB6D0 800BAED0 1800BFAF */  sw         $ra, 0x18($sp)
    /* AB6D4 800BAED4 01004224 */  addiu      $v0, $v0, 0x1
    /* AB6D8 800BAED8 0D80013C */  lui        $at, %hi(D_800D4EB4)
    /* AB6DC 800BAEDC B44E22AC */  sw         $v0, %lo(D_800D4EB4)($at)
  .L800BAEE0:
    /* AB6E0 800BAEE0 0000028E */  lw         $v0, 0x0($s0)
    /* AB6E4 800BAEE4 00000000 */  nop
    /* AB6E8 800BAEE8 03004010 */  beqz       $v0, .L800BAEF8
    /* AB6EC 800BAEEC 00000000 */   nop
    /* AB6F0 800BAEF0 09F84000 */  jalr       $v0
    /* AB6F4 800BAEF4 00000000 */   nop
  .L800BAEF8:
    /* AB6F8 800BAEF8 01003126 */  addiu      $s1, $s1, 0x1
    /* AB6FC 800BAEFC 0800222A */  slti       $v0, $s1, 0x8
    /* AB700 800BAF00 F7FF4014 */  bnez       $v0, .L800BAEE0
    /* AB704 800BAF04 04001026 */   addiu     $s0, $s0, 0x4
    /* AB708 800BAF08 1800BF8F */  lw         $ra, 0x18($sp)
    /* AB70C 800BAF0C 1400B18F */  lw         $s1, 0x14($sp)
    /* AB710 800BAF10 1000B08F */  lw         $s0, 0x10($sp)
    /* AB714 800BAF14 0800E003 */  jr         $ra
    /* AB718 800BAF18 2000BD27 */   addiu     $sp, $sp, 0x20
endlabel func_800BAEB0
