nonmatching func_800BD468, 0x360

glabel func_800BD468
    /* ADC68 800BD468 C8FFBD27 */  addiu      $sp, $sp, -0x38
    /* ADC6C 800BD46C 1000B0AF */  sw         $s0, 0x10($sp)
    /* ADC70 800BD470 4C00B08F */  lw         $s0, 0x4C($sp)
    /* ADC74 800BD474 1400B1AF */  sw         $s1, 0x14($sp)
    /* ADC78 800BD478 5000B18F */  lw         $s1, 0x50($sp)
    /* ADC7C 800BD47C 0F80023C */  lui        $v0, %hi(D_800F1014)
    /* ADC80 800BD480 1410428C */  lw         $v0, %lo(D_800F1014)($v0)
    /* ADC84 800BD484 3000BEAF */  sw         $fp, 0x30($sp)
    /* ADC88 800BD488 21F08000 */  addu       $fp, $a0, $zero
    /* ADC8C 800BD48C 2800B6AF */  sw         $s6, 0x28($sp)
    /* ADC90 800BD490 21B0A000 */  addu       $s6, $a1, $zero
    /* ADC94 800BD494 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* ADC98 800BD498 2198C000 */  addu       $s3, $a2, $zero
    /* ADC9C 800BD49C 2400B5AF */  sw         $s5, 0x24($sp)
    /* ADCA0 800BD4A0 21A8E000 */  addu       $s5, $a3, $zero
    /* ADCA4 800BD4A4 2C00B7AF */  sw         $s7, 0x2C($sp)
    /* ADCA8 800BD4A8 4800B797 */  lhu        $s7, 0x48($sp)
    /* ADCAC 800BD4AC 01000324 */  addiu      $v1, $zero, 0x1
    /* ADCB0 800BD4B0 3400BFAF */  sw         $ra, 0x34($sp)
    /* ADCB4 800BD4B4 2000B4AF */  sw         $s4, 0x20($sp)
    /* ADCB8 800BD4B8 1800B2AF */  sw         $s2, 0x18($sp)
    /* ADCBC 800BD4BC 21900002 */  addu       $s2, $s0, $zero
    /* ADCC0 800BD4C0 03004314 */  bne        $v0, $v1, .L800BD4D0
    /* ADCC4 800BD4C4 21A02002 */   addu      $s4, $s1, $zero
    /* ADCC8 800BD4C8 E6F50208 */  j          .L800BD798
    /* ADCCC 800BD4CC FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BD4D0:
    /* ADCD0 800BD4D0 0F80013C */  lui        $at, %hi(D_800F1014)
    /* ADCD4 800BD4D4 141023AC */  sw         $v1, %lo(D_800F1014)($at)
    /* ADCD8 800BD4D8 00240400 */  sll        $a0, $a0, 16
    /* ADCDC 800BD4DC 03240400 */  sra        $a0, $a0, 16
    /* ADCE0 800BD4E0 002C0500 */  sll        $a1, $a1, 16
    /* ADCE4 800BD4E4 AE02030C */  jal        func_800C0AB8
    /* ADCE8 800BD4E8 032C0500 */   sra       $a1, $a1, 16
    /* ADCEC 800BD4EC 6C004014 */  bnez       $v0, .L800BD6A0
    /* ADCF0 800BD4F0 21000224 */   addiu     $v0, $zero, 0x21
    /* ADCF4 800BD4F4 1180053C */  lui        $a1, %hi(D_8010A3DE)
    /* ADCF8 800BD4F8 DEA3A524 */  addiu      $a1, $a1, %lo(D_8010A3DE)
    /* ADCFC 800BD4FC 0000A2A4 */  sh         $v0, 0x0($a1)
    /* ADD00 800BD500 00141000 */  sll        $v0, $s0, 16
    /* ADD04 800BD504 031C0200 */  sra        $v1, $v0, 16
    /* ADD08 800BD508 00141100 */  sll        $v0, $s1, 16
    /* ADD0C 800BD50C 03240200 */  sra        $a0, $v0, 16
    /* ADD10 800BD510 ECFFB5A0 */  sb         $s5, -0x14($a1)
    /* ADD14 800BD514 EDFFB7A0 */  sb         $s7, -0x13($a1)
    /* ADD18 800BD518 05006414 */  bne        $v1, $a0, .L800BD530
    /* ADD1C 800BD51C F6FFB3A0 */   sb        $s3, -0xA($a1)
    /* ADD20 800BD520 40000224 */  addiu      $v0, $zero, 0x40
    /* ADD24 800BD524 EFFFA2A0 */  sb         $v0, -0x11($a1)
    /* ADD28 800BD528 6CF50208 */  j          .L800BD5B0
    /* ADD2C 800BD52C EEFFB2A0 */   sb        $s2, -0x12($a1)
  .L800BD530:
    /* ADD30 800BD530 2A108300 */  slt        $v0, $a0, $v1
    /* ADD34 800BD534 0E004010 */  beqz       $v0, .L800BD570
    /* ADD38 800BD538 80110400 */   sll       $v0, $a0, 6
    /* ADD3C 800BD53C 1A004300 */  div        $zero, $v0, $v1
    /* ADD40 800BD540 02006014 */  bnez       $v1, .L800BD54C
    /* ADD44 800BD544 00000000 */   nop
    /* ADD48 800BD548 0D000700 */  break      7
  .L800BD54C:
    /* ADD4C 800BD54C FFFF0124 */  addiu      $at, $zero, -0x1
    /* ADD50 800BD550 04006114 */  bne        $v1, $at, .L800BD564
    /* ADD54 800BD554 0080013C */   lui       $at, (0x80000000 >> 16)
    /* ADD58 800BD558 02004114 */  bne        $v0, $at, .L800BD564
    /* ADD5C 800BD55C 00000000 */   nop
    /* ADD60 800BD560 0D000600 */  break      6
  .L800BD564:
    /* ADD64 800BD564 12100000 */  mflo       $v0
    /* ADD68 800BD568 6BF50208 */  j          .L800BD5AC
    /* ADD6C 800BD56C EEFFB2A0 */   sb        $s2, -0x12($a1)
  .L800BD570:
    /* ADD70 800BD570 80190300 */  sll        $v1, $v1, 6
    /* ADD74 800BD574 1A006400 */  div        $zero, $v1, $a0
    /* ADD78 800BD578 02008014 */  bnez       $a0, .L800BD584
    /* ADD7C 800BD57C 00000000 */   nop
    /* ADD80 800BD580 0D000700 */  break      7
  .L800BD584:
    /* ADD84 800BD584 FFFF0124 */  addiu      $at, $zero, -0x1
    /* ADD88 800BD588 04008114 */  bne        $a0, $at, .L800BD59C
    /* ADD8C 800BD58C 0080013C */   lui       $at, (0x80000000 >> 16)
    /* ADD90 800BD590 02006114 */  bne        $v1, $at, .L800BD59C
    /* ADD94 800BD594 00000000 */   nop
    /* ADD98 800BD598 0D000600 */  break      6
  .L800BD59C:
    /* ADD9C 800BD59C 12180000 */  mflo       $v1
    /* ADDA0 800BD5A0 7F000224 */  addiu      $v0, $zero, 0x7F
    /* ADDA4 800BD5A4 EEFFB4A0 */  sb         $s4, -0x12($a1)
    /* ADDA8 800BD5A8 23104300 */  subu       $v0, $v0, $v1
  .L800BD5AC:
    /* ADDAC 800BD5AC EFFFA2A0 */  sb         $v0, -0x11($a1)
  .L800BD5B0:
    /* ADDB0 800BD5B0 001C1600 */  sll        $v1, $s6, 16
    /* ADDB4 800BD5B4 0F80023C */  lui        $v0, %hi(D_800F1098)
    /* ADDB8 800BD5B8 9810428C */  lw         $v0, %lo(D_800F1098)($v0)
    /* ADDBC 800BD5BC 031B0300 */  sra        $v1, $v1, 12
    /* ADDC0 800BD5C0 21186200 */  addu       $v1, $v1, $v0
    /* ADDC4 800BD5C4 01006290 */  lbu        $v0, 0x1($v1)
    /* ADDC8 800BD5C8 1180103C */  lui        $s0, %hi(D_8010A3D2)
    /* ADDCC 800BD5CC D2A31026 */  addiu      $s0, $s0, %lo(D_8010A3D2)
    /* ADDD0 800BD5D0 000002A2 */  sb         $v0, 0x0($s0)
    /* ADDD4 800BD5D4 02000292 */  lbu        $v0, 0x2($s0)
    /* ADDD8 800BD5D8 04006490 */  lbu        $a0, 0x4($v1)
    /* ADDDC 800BD5DC 00160200 */  sll        $v0, $v0, 24
    /* ADDE0 800BD5E0 010004A2 */  sb         $a0, 0x1($s0)
    /* ADDE4 800BD5E4 00006490 */  lbu        $a0, 0x0($v1)
    /* ADDE8 800BD5E8 FDFF0382 */  lb         $v1, -0x3($s0)
    /* ADDEC 800BD5EC 03160200 */  sra        $v0, $v0, 24
    /* ADDF0 800BD5F0 00190300 */  sll        $v1, $v1, 4
    /* ADDF4 800BD5F4 21104300 */  addu       $v0, $v0, $v1
    /* ADDF8 800BD5F8 00140200 */  sll        $v0, $v0, 16
    /* ADDFC 800BD5FC F6FF04A2 */  sb         $a0, -0xA($s0)
    /* ADE00 800BD600 0F80033C */  lui        $v1, %hi(D_800F20B0)
    /* ADE04 800BD604 B020638C */  lw         $v1, %lo(D_800F20B0)($v1)
    /* ADE08 800BD608 C3120200 */  sra        $v0, $v0, 11
    /* ADE0C 800BD60C 21104300 */  addu       $v0, $v0, $v1
    /* ADE10 800BD610 00004390 */  lbu        $v1, 0x0($v0)
    /* ADE14 800BD614 00000000 */  nop
    /* ADE18 800BD618 050003A2 */  sb         $v1, 0x5($s0)
    /* ADE1C 800BD61C 16004494 */  lhu        $a0, 0x16($v0)
    /* ADE20 800BD620 00000000 */  nop
    /* ADE24 800BD624 0E0004A6 */  sh         $a0, 0xE($s0)
    /* ADE28 800BD628 02004390 */  lbu        $v1, 0x2($v0)
    /* ADE2C 800BD62C 00000000 */  nop
    /* ADE30 800BD630 030003A2 */  sb         $v1, 0x3($s0)
    /* ADE34 800BD634 03004390 */  lbu        $v1, 0x3($v0)
    /* ADE38 800BD638 00000000 */  nop
    /* ADE3C 800BD63C 040003A2 */  sb         $v1, 0x4($s0)
    /* ADE40 800BD640 04004390 */  lbu        $v1, 0x4($v0)
    /* ADE44 800BD644 00000000 */  nop
    /* ADE48 800BD648 060003A2 */  sb         $v1, 0x6($s0)
    /* ADE4C 800BD64C 05004390 */  lbu        $v1, 0x5($v0)
    /* ADE50 800BD650 00000000 */  nop
    /* ADE54 800BD654 070003A2 */  sb         $v1, 0x7($s0)
    /* ADE58 800BD658 01004390 */  lbu        $v1, 0x1($v0)
    /* ADE5C 800BD65C 00000000 */  nop
    /* ADE60 800BD660 0A0003A2 */  sb         $v1, 0xA($s0)
    /* ADE64 800BD664 06004390 */  lbu        $v1, 0x6($v0)
    /* ADE68 800BD668 00240400 */  sll        $a0, $a0, 16
    /* ADE6C 800BD66C 080003A2 */  sb         $v1, 0x8($s0)
    /* ADE70 800BD670 07004290 */  lbu        $v0, 0x7($v0)
    /* ADE74 800BD674 03240400 */  sra        $a0, $a0, 16
    /* ADE78 800BD678 09008010 */  beqz       $a0, .L800BD6A0
    /* ADE7C 800BD67C 090002A2 */   sb        $v0, 0x9($s0)
    /* ADE80 800BD680 0AF8020C */  jal        func_800BE028
    /* ADE84 800BD684 00000000 */   nop
    /* ADE88 800BD688 FF005130 */  andi       $s1, $v0, 0xFF
    /* ADE8C 800BD68C 1080023C */  lui        $v0, %hi(D_800FB578)
    /* ADE90 800BD690 78B54280 */  lb         $v0, %lo(D_800FB578)($v0)
    /* ADE94 800BD694 21182002 */  addu       $v1, $s1, $zero
    /* ADE98 800BD698 05006214 */  bne        $v1, $v0, .L800BD6B0
    /* ADE9C 800BD69C C0100300 */   sll       $v0, $v1, 3
  .L800BD6A0:
    /* ADEA0 800BD6A0 0F80013C */  lui        $at, %hi(D_800F1014)
    /* ADEA4 800BD6A4 141020AC */  sw         $zero, %lo(D_800F1014)($at)
    /* ADEA8 800BD6A8 E6F50208 */  j          .L800BD798
    /* ADEAC 800BD6AC FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BD6B0:
    /* ADEB0 800BD6B0 23104300 */  subu       $v0, $v0, $v1
    /* ADEB4 800BD6B4 80100200 */  sll        $v0, $v0, 2
    /* ADEB8 800BD6B8 23104300 */  subu       $v0, $v0, $v1
    /* ADEBC 800BD6BC 40100200 */  sll        $v0, $v0, 1
    /* ADEC0 800BD6C0 21000324 */  addiu      $v1, $zero, 0x21
    /* ADEC4 800BD6C4 100011A6 */  sh         $s1, 0x10($s0)
    /* ADEC8 800BD6C8 0E80013C */  lui        $at, %hi(D_800E78E8)
    /* ADECC 800BD6CC 21082200 */  addu       $at, $at, $v0
    /* ADED0 800BD6D0 E87823A4 */  sh         $v1, %lo(D_800E78E8)($at)
    /* ADED4 800BD6D4 0E80013C */  lui        $at, %hi(D_800E78F0)
    /* ADED8 800BD6D8 21082200 */  addu       $at, $at, $v0
    /* ADEDC 800BD6DC F0783EA4 */  sh         $fp, %lo(D_800E78F0)($at)
    /* ADEE0 800BD6E0 FDFF0392 */  lbu        $v1, -0x3($s0)
    /* ADEE4 800BD6E4 0E80013C */  lui        $at, %hi(D_800E78EC)
    /* ADEE8 800BD6E8 21082200 */  addu       $at, $at, $v0
    /* ADEEC 800BD6EC EC7836A4 */  sh         $s6, %lo(D_800E78EC)($at)
    /* ADEF0 800BD6F0 001E0300 */  sll        $v1, $v1, 24
    /* ADEF4 800BD6F4 031E0300 */  sra        $v1, $v1, 24
    /* ADEF8 800BD6F8 0E80013C */  lui        $at, %hi(D_800E78EA)
    /* ADEFC 800BD6FC 21082200 */  addu       $at, $at, $v0
    /* ADF00 800BD700 EA7823A4 */  sh         $v1, %lo(D_800E78EA)($at)
    /* ADF04 800BD704 0E000396 */  lhu        $v1, 0xE($s0)
    /* ADF08 800BD708 0E80013C */  lui        $at, %hi(D_800E78D8)
    /* ADF0C 800BD70C 21082200 */  addu       $at, $at, $v0
    /* ADF10 800BD710 D87823A4 */  sh         $v1, %lo(D_800E78D8)($at)
    /* ADF14 800BD714 02000492 */  lbu        $a0, 0x2($s0)
    /* ADF18 800BD718 01000324 */  addiu      $v1, $zero, 0x1
    /* ADF1C 800BD71C 0E80013C */  lui        $at, %hi(D_800E78E6)
    /* ADF20 800BD720 21082200 */  addu       $at, $at, $v0
    /* ADF24 800BD724 E67835A4 */  sh         $s5, %lo(D_800E78E6)($at)
    /* ADF28 800BD728 0E80013C */  lui        $at, %hi(D_800E78F5)
    /* ADF2C 800BD72C 21082200 */  addu       $at, $at, $v0
    /* ADF30 800BD730 F57823A0 */  sb         $v1, %lo(D_800E78F5)($at)
    /* ADF34 800BD734 0E80013C */  lui        $at, %hi(D_800E78DA)
    /* ADF38 800BD738 21082200 */  addu       $at, $at, $v0
    /* ADF3C 800BD73C DA7820A4 */  sh         $zero, %lo(D_800E78DA)($at)
    /* ADF40 800BD740 00260400 */  sll        $a0, $a0, 24
    /* ADF44 800BD744 03260400 */  sra        $a0, $a0, 24
    /* ADF48 800BD748 0E80013C */  lui        $at, %hi(D_800E78EE)
    /* ADF4C 800BD74C 21082200 */  addu       $at, $at, $v0
    /* ADF50 800BD750 AEF8020C */  jal        func_800BE2B8
    /* ADF54 800BD754 EE7824A4 */   sh        $a0, %lo(D_800E78EE)($at)
    /* ADF58 800BD758 0E000386 */  lh         $v1, 0xE($s0)
    /* ADF5C 800BD75C FF000224 */  addiu      $v0, $zero, 0xFF
    /* ADF60 800BD760 05006214 */  bne        $v1, $v0, .L800BD778
    /* ADF64 800BD764 FFFFA432 */   andi      $a0, $s5, 0xFFFF
    /* ADF68 800BD768 D6FD020C */  jal        func_800BF758
    /* ADF6C 800BD76C 21202002 */   addu      $a0, $s1, $zero
    /* ADF70 800BD770 E3F50208 */  j          .L800BD78C
    /* ADF74 800BD774 00000000 */   nop
  .L800BD778:
    /* ADF78 800BD778 5BFD020C */  jal        func_800BF56C
    /* ADF7C 800BD77C 2128E002 */   addu      $a1, $s7, $zero
    /* ADF80 800BD780 01000424 */  addiu      $a0, $zero, 0x1
    /* ADF84 800BD784 7AFF020C */  jal        func_800BFDE8
    /* ADF88 800BD788 FFFF4530 */   andi      $a1, $v0, 0xFFFF
  .L800BD78C:
    /* ADF8C 800BD78C 0F80013C */  lui        $at, %hi(D_800F1014)
    /* ADF90 800BD790 141020AC */  sw         $zero, %lo(D_800F1014)($at)
    /* ADF94 800BD794 21102002 */  addu       $v0, $s1, $zero
  .L800BD798:
    /* ADF98 800BD798 3400BF8F */  lw         $ra, 0x34($sp)
    /* ADF9C 800BD79C 3000BE8F */  lw         $fp, 0x30($sp)
    /* ADFA0 800BD7A0 2C00B78F */  lw         $s7, 0x2C($sp)
    /* ADFA4 800BD7A4 2800B68F */  lw         $s6, 0x28($sp)
    /* ADFA8 800BD7A8 2400B58F */  lw         $s5, 0x24($sp)
    /* ADFAC 800BD7AC 2000B48F */  lw         $s4, 0x20($sp)
    /* ADFB0 800BD7B0 1C00B38F */  lw         $s3, 0x1C($sp)
    /* ADFB4 800BD7B4 1800B28F */  lw         $s2, 0x18($sp)
    /* ADFB8 800BD7B8 1400B18F */  lw         $s1, 0x14($sp)
    /* ADFBC 800BD7BC 1000B08F */  lw         $s0, 0x10($sp)
    /* ADFC0 800BD7C0 0800E003 */  jr         $ra
    /* ADFC4 800BD7C4 3800BD27 */   addiu     $sp, $sp, 0x38
endlabel func_800BD468
