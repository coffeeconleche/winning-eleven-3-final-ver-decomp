nonmatching func_800BDEF8, 0xAC

glabel func_800BDEF8
    /* AE6F8 800BDEF8 D8FFBD27 */  addiu      $sp, $sp, -0x28
    /* AE6FC 800BDEFC 1800B0AF */  sw         $s0, 0x18($sp)
    /* AE700 800BDF00 2180A000 */  addu       $s0, $a1, $zero
    /* AE704 800BDF04 1C00B1AF */  sw         $s1, 0x1C($sp)
    /* AE708 800BDF08 2188C000 */  addu       $s1, $a2, $zero
    /* AE70C 800BDF0C FFFF8230 */  andi       $v0, $a0, 0xFFFF
    /* AE710 800BDF10 1800422C */  sltiu      $v0, $v0, 0x18
    /* AE714 800BDF14 03004014 */  bnez       $v0, .L800BDF24
    /* AE718 800BDF18 2000BFAF */   sw        $ra, 0x20($sp)
    /* AE71C 800BDF1C E4F70208 */  j          .L800BDF90
    /* AE720 800BDF20 FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BDF24:
    /* AE724 800BDF24 00240400 */  sll        $a0, $a0, 16
    /* AE728 800BDF28 03240400 */  sra        $a0, $a0, 16
    /* AE72C 800BDF2C 1000A527 */  addiu      $a1, $sp, 0x10
    /* AE730 800BDF30 6613030C */  jal        func_800C4D98
    /* AE734 800BDF34 1200A627 */   addiu     $a2, $sp, 0x12
    /* AE738 800BDF38 E00F053C */  lui        $a1, (0xFE03F81 >> 16)
    /* AE73C 800BDF3C 1000A397 */  lhu        $v1, 0x10($sp)
    /* AE740 800BDF40 813FA534 */  ori        $a1, $a1, (0xFE03F81 & 0xFFFF)
    /* AE744 800BDF44 001C0300 */  sll        $v1, $v1, 16
    /* AE748 800BDF48 03140300 */  sra        $v0, $v1, 16
    /* AE74C 800BDF4C 18004500 */  mult       $v0, $a1
    /* AE750 800BDF50 C31F0300 */  sra        $v1, $v1, 31
    /* AE754 800BDF54 10380000 */  mfhi       $a3
    /* AE758 800BDF58 C3100700 */  sra        $v0, $a3, 3
    /* AE75C 800BDF5C 23104300 */  subu       $v0, $v0, $v1
    /* AE760 800BDF60 000002A6 */  sh         $v0, 0x0($s0)
    /* AE764 800BDF64 1200A497 */  lhu        $a0, 0x12($sp)
    /* AE768 800BDF68 00000000 */  nop
    /* AE76C 800BDF6C 00240400 */  sll        $a0, $a0, 16
    /* AE770 800BDF70 03140400 */  sra        $v0, $a0, 16
    /* AE774 800BDF74 18004500 */  mult       $v0, $a1
    /* AE778 800BDF78 21100000 */  addu       $v0, $zero, $zero
    /* AE77C 800BDF7C C3270400 */  sra        $a0, $a0, 31
    /* AE780 800BDF80 10380000 */  mfhi       $a3
    /* AE784 800BDF84 C3180700 */  sra        $v1, $a3, 3
    /* AE788 800BDF88 23186400 */  subu       $v1, $v1, $a0
    /* AE78C 800BDF8C 000023A6 */  sh         $v1, 0x0($s1)
  .L800BDF90:
    /* AE790 800BDF90 2000BF8F */  lw         $ra, 0x20($sp)
    /* AE794 800BDF94 1C00B18F */  lw         $s1, 0x1C($sp)
    /* AE798 800BDF98 1800B08F */  lw         $s0, 0x18($sp)
    /* AE79C 800BDF9C 0800E003 */  jr         $ra
    /* AE7A0 800BDFA0 2800BD27 */   addiu     $sp, $sp, 0x28
endlabel func_800BDEF8
