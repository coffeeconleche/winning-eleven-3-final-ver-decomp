nonmatching func_800BD918, 0x360

glabel func_800BD918
    /* AE118 800BD918 C0FFBD27 */  addiu      $sp, $sp, -0x40
    /* AE11C 800BD91C 1800B0AF */  sw         $s0, 0x18($sp)
    /* AE120 800BD920 5800B08F */  lw         $s0, 0x58($sp)
    /* AE124 800BD924 1C00B1AF */  sw         $s1, 0x1C($sp)
    /* AE128 800BD928 5C00B18F */  lw         $s1, 0x5C($sp)
    /* AE12C 800BD92C 2C00B5AF */  sw         $s5, 0x2C($sp)
    /* AE130 800BD930 5000B597 */  lhu        $s5, 0x50($sp)
    /* AE134 800BD934 0F80023C */  lui        $v0, %hi(D_800F1014)
    /* AE138 800BD938 1410428C */  lw         $v0, %lo(D_800F1014)($v0)
    /* AE13C 800BD93C 2000B2AF */  sw         $s2, 0x20($sp)
    /* AE140 800BD940 21908000 */  addu       $s2, $a0, $zero
    /* AE144 800BD944 3400B7AF */  sw         $s7, 0x34($sp)
    /* AE148 800BD948 21B8C000 */  addu       $s7, $a2, $zero
    /* AE14C 800BD94C 2800B4AF */  sw         $s4, 0x28($sp)
    /* AE150 800BD950 21A0E000 */  addu       $s4, $a3, $zero
    /* AE154 800BD954 3800BEAF */  sw         $fp, 0x38($sp)
    /* AE158 800BD958 5400BE97 */  lhu        $fp, 0x54($sp)
    /* AE15C 800BD95C 01000324 */  addiu      $v1, $zero, 0x1
    /* AE160 800BD960 3C00BFAF */  sw         $ra, 0x3C($sp)
    /* AE164 800BD964 3000B6AF */  sw         $s6, 0x30($sp)
    /* AE168 800BD968 2400B3AF */  sw         $s3, 0x24($sp)
    /* AE16C 800BD96C 1000A5A7 */  sh         $a1, 0x10($sp)
    /* AE170 800BD970 21980002 */  addu       $s3, $s0, $zero
    /* AE174 800BD974 03004314 */  bne        $v0, $v1, .L800BD984
    /* AE178 800BD978 21B02002 */   addu      $s6, $s1, $zero
    /* AE17C 800BD97C 12F70208 */  j          .L800BDC48
    /* AE180 800BD980 FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BD984:
    /* AE184 800BD984 0F80013C */  lui        $at, %hi(D_800F1014)
    /* AE188 800BD988 141023AC */  sw         $v1, %lo(D_800F1014)($at)
    /* AE18C 800BD98C FFFF4232 */  andi       $v0, $s2, 0xFFFF
    /* AE190 800BD990 1800422C */  sltiu      $v0, $v0, 0x18
    /* AE194 800BD994 69004010 */  beqz       $v0, .L800BDB3C
    /* AE198 800BD998 00240500 */   sll       $a0, $a1, 16
    /* AE19C 800BD99C 03240400 */  sra        $a0, $a0, 16
    /* AE1A0 800BD9A0 002C0600 */  sll        $a1, $a2, 16
    /* AE1A4 800BD9A4 AE02030C */  jal        func_800C0AB8
    /* AE1A8 800BD9A8 032C0500 */   sra       $a1, $a1, 16
    /* AE1AC 800BD9AC 63004014 */  bnez       $v0, .L800BDB3C
    /* AE1B0 800BD9B0 21000224 */   addiu     $v0, $zero, 0x21
    /* AE1B4 800BD9B4 1180053C */  lui        $a1, %hi(D_8010A3DE)
    /* AE1B8 800BD9B8 DEA3A524 */  addiu      $a1, $a1, %lo(D_8010A3DE)
    /* AE1BC 800BD9BC 0000A2A4 */  sh         $v0, 0x0($a1)
    /* AE1C0 800BD9C0 00141000 */  sll        $v0, $s0, 16
    /* AE1C4 800BD9C4 031C0200 */  sra        $v1, $v0, 16
    /* AE1C8 800BD9C8 00141100 */  sll        $v0, $s1, 16
    /* AE1CC 800BD9CC 03240200 */  sra        $a0, $v0, 16
    /* AE1D0 800BD9D0 ECFFB5A0 */  sb         $s5, -0x14($a1)
    /* AE1D4 800BD9D4 EDFFBEA0 */  sb         $fp, -0x13($a1)
    /* AE1D8 800BD9D8 05006414 */  bne        $v1, $a0, .L800BD9F0
    /* AE1DC 800BD9DC F6FFB4A0 */   sb        $s4, -0xA($a1)
    /* AE1E0 800BD9E0 40000224 */  addiu      $v0, $zero, 0x40
    /* AE1E4 800BD9E4 EFFFA2A0 */  sb         $v0, -0x11($a1)
    /* AE1E8 800BD9E8 9CF60208 */  j          .L800BDA70
    /* AE1EC 800BD9EC EEFFB3A0 */   sb        $s3, -0x12($a1)
  .L800BD9F0:
    /* AE1F0 800BD9F0 2A108300 */  slt        $v0, $a0, $v1
    /* AE1F4 800BD9F4 0E004010 */  beqz       $v0, .L800BDA30
    /* AE1F8 800BD9F8 80110400 */   sll       $v0, $a0, 6
    /* AE1FC 800BD9FC 1A004300 */  div        $zero, $v0, $v1
    /* AE200 800BDA00 02006014 */  bnez       $v1, .L800BDA0C
    /* AE204 800BDA04 00000000 */   nop
    /* AE208 800BDA08 0D000700 */  break      7
  .L800BDA0C:
    /* AE20C 800BDA0C FFFF0124 */  addiu      $at, $zero, -0x1
    /* AE210 800BDA10 04006114 */  bne        $v1, $at, .L800BDA24
    /* AE214 800BDA14 0080013C */   lui       $at, (0x80000000 >> 16)
    /* AE218 800BDA18 02004114 */  bne        $v0, $at, .L800BDA24
    /* AE21C 800BDA1C 00000000 */   nop
    /* AE220 800BDA20 0D000600 */  break      6
  .L800BDA24:
    /* AE224 800BDA24 12100000 */  mflo       $v0
    /* AE228 800BDA28 9BF60208 */  j          .L800BDA6C
    /* AE22C 800BDA2C EEFFB3A0 */   sb        $s3, -0x12($a1)
  .L800BDA30:
    /* AE230 800BDA30 80190300 */  sll        $v1, $v1, 6
    /* AE234 800BDA34 1A006400 */  div        $zero, $v1, $a0
    /* AE238 800BDA38 02008014 */  bnez       $a0, .L800BDA44
    /* AE23C 800BDA3C 00000000 */   nop
    /* AE240 800BDA40 0D000700 */  break      7
  .L800BDA44:
    /* AE244 800BDA44 FFFF0124 */  addiu      $at, $zero, -0x1
    /* AE248 800BDA48 04008114 */  bne        $a0, $at, .L800BDA5C
    /* AE24C 800BDA4C 0080013C */   lui       $at, (0x80000000 >> 16)
    /* AE250 800BDA50 02006114 */  bne        $v1, $at, .L800BDA5C
    /* AE254 800BDA54 00000000 */   nop
    /* AE258 800BDA58 0D000600 */  break      6
  .L800BDA5C:
    /* AE25C 800BDA5C 12180000 */  mflo       $v1
    /* AE260 800BDA60 7F000224 */  addiu      $v0, $zero, 0x7F
    /* AE264 800BDA64 EEFFB6A0 */  sb         $s6, -0x12($a1)
    /* AE268 800BDA68 23104300 */  subu       $v0, $v0, $v1
  .L800BDA6C:
    /* AE26C 800BDA6C EFFFA2A0 */  sb         $v0, -0x11($a1)
  .L800BDA70:
    /* AE270 800BDA70 001C1700 */  sll        $v1, $s7, 16
    /* AE274 800BDA74 0F80023C */  lui        $v0, %hi(D_800F1098)
    /* AE278 800BDA78 9810428C */  lw         $v0, %lo(D_800F1098)($v0)
    /* AE27C 800BDA7C 031B0300 */  sra        $v1, $v1, 12
    /* AE280 800BDA80 21186200 */  addu       $v1, $v1, $v0
    /* AE284 800BDA84 01006290 */  lbu        $v0, 0x1($v1)
    /* AE288 800BDA88 1180103C */  lui        $s0, %hi(D_8010A3D2)
    /* AE28C 800BDA8C D2A31026 */  addiu      $s0, $s0, %lo(D_8010A3D2)
    /* AE290 800BDA90 000002A2 */  sb         $v0, 0x0($s0)
    /* AE294 800BDA94 02000292 */  lbu        $v0, 0x2($s0)
    /* AE298 800BDA98 04006490 */  lbu        $a0, 0x4($v1)
    /* AE29C 800BDA9C 00160200 */  sll        $v0, $v0, 24
    /* AE2A0 800BDAA0 010004A2 */  sb         $a0, 0x1($s0)
    /* AE2A4 800BDAA4 00006490 */  lbu        $a0, 0x0($v1)
    /* AE2A8 800BDAA8 FDFF0382 */  lb         $v1, -0x3($s0)
    /* AE2AC 800BDAAC 03160200 */  sra        $v0, $v0, 24
    /* AE2B0 800BDAB0 00190300 */  sll        $v1, $v1, 4
    /* AE2B4 800BDAB4 21104300 */  addu       $v0, $v0, $v1
    /* AE2B8 800BDAB8 00140200 */  sll        $v0, $v0, 16
    /* AE2BC 800BDABC F6FF04A2 */  sb         $a0, -0xA($s0)
    /* AE2C0 800BDAC0 0F80033C */  lui        $v1, %hi(D_800F20B0)
    /* AE2C4 800BDAC4 B020638C */  lw         $v1, %lo(D_800F20B0)($v1)
    /* AE2C8 800BDAC8 C3120200 */  sra        $v0, $v0, 11
    /* AE2CC 800BDACC 21104300 */  addu       $v0, $v0, $v1
    /* AE2D0 800BDAD0 00004390 */  lbu        $v1, 0x0($v0)
    /* AE2D4 800BDAD4 00000000 */  nop
    /* AE2D8 800BDAD8 050003A2 */  sb         $v1, 0x5($s0)
    /* AE2DC 800BDADC 16004494 */  lhu        $a0, 0x16($v0)
    /* AE2E0 800BDAE0 00000000 */  nop
    /* AE2E4 800BDAE4 0E0004A6 */  sh         $a0, 0xE($s0)
    /* AE2E8 800BDAE8 02004390 */  lbu        $v1, 0x2($v0)
    /* AE2EC 800BDAEC 00000000 */  nop
    /* AE2F0 800BDAF0 030003A2 */  sb         $v1, 0x3($s0)
    /* AE2F4 800BDAF4 03004390 */  lbu        $v1, 0x3($v0)
    /* AE2F8 800BDAF8 00000000 */  nop
    /* AE2FC 800BDAFC 040003A2 */  sb         $v1, 0x4($s0)
    /* AE300 800BDB00 04004390 */  lbu        $v1, 0x4($v0)
    /* AE304 800BDB04 00000000 */  nop
    /* AE308 800BDB08 060003A2 */  sb         $v1, 0x6($s0)
    /* AE30C 800BDB0C 05004390 */  lbu        $v1, 0x5($v0)
    /* AE310 800BDB10 00000000 */  nop
    /* AE314 800BDB14 070003A2 */  sb         $v1, 0x7($s0)
    /* AE318 800BDB18 01004390 */  lbu        $v1, 0x1($v0)
    /* AE31C 800BDB1C 00000000 */  nop
    /* AE320 800BDB20 0A0003A2 */  sb         $v1, 0xA($s0)
    /* AE324 800BDB24 06004390 */  lbu        $v1, 0x6($v0)
    /* AE328 800BDB28 00000000 */  nop
    /* AE32C 800BDB2C 080003A2 */  sb         $v1, 0x8($s0)
    /* AE330 800BDB30 07004290 */  lbu        $v0, 0x7($v0)
    /* AE334 800BDB34 05008014 */  bnez       $a0, .L800BDB4C
    /* AE338 800BDB38 090002A2 */   sb        $v0, 0x9($s0)
  .L800BDB3C:
    /* AE33C 800BDB3C 0F80013C */  lui        $at, %hi(D_800F1014)
    /* AE340 800BDB40 141020AC */  sw         $zero, %lo(D_800F1014)($at)
    /* AE344 800BDB44 12F70208 */  j          .L800BDC48
    /* AE348 800BDB48 FFFF0224 */   addiu     $v0, $zero, -0x1
  .L800BDB4C:
    /* AE34C 800BDB4C 001C1200 */  sll        $v1, $s2, 16
    /* AE350 800BDB50 031C0300 */  sra        $v1, $v1, 16
    /* AE354 800BDB54 C0100300 */  sll        $v0, $v1, 3
    /* AE358 800BDB58 23104300 */  subu       $v0, $v0, $v1
    /* AE35C 800BDB5C 80100200 */  sll        $v0, $v0, 2
    /* AE360 800BDB60 23104300 */  subu       $v0, $v0, $v1
    /* AE364 800BDB64 40100200 */  sll        $v0, $v0, 1
    /* AE368 800BDB68 100012A6 */  sh         $s2, 0x10($s0)
    /* AE36C 800BDB6C 1000A897 */  lhu        $t0, 0x10($sp)
    /* AE370 800BDB70 21000324 */  addiu      $v1, $zero, 0x21
    /* AE374 800BDB74 0E80013C */  lui        $at, %hi(D_800E78E8)
    /* AE378 800BDB78 21082200 */  addu       $at, $at, $v0
    /* AE37C 800BDB7C E87823A4 */  sh         $v1, %lo(D_800E78E8)($at)
    /* AE380 800BDB80 0E80013C */  lui        $at, %hi(D_800E78F0)
    /* AE384 800BDB84 21082200 */  addu       $at, $at, $v0
    /* AE388 800BDB88 F07828A4 */  sh         $t0, %lo(D_800E78F0)($at)
    /* AE38C 800BDB8C FDFF0392 */  lbu        $v1, -0x3($s0)
    /* AE390 800BDB90 0E80013C */  lui        $at, %hi(D_800E78EC)
    /* AE394 800BDB94 21082200 */  addu       $at, $at, $v0
    /* AE398 800BDB98 EC7837A4 */  sh         $s7, %lo(D_800E78EC)($at)
    /* AE39C 800BDB9C 001E0300 */  sll        $v1, $v1, 24
    /* AE3A0 800BDBA0 031E0300 */  sra        $v1, $v1, 24
    /* AE3A4 800BDBA4 0E80013C */  lui        $at, %hi(D_800E78EA)
    /* AE3A8 800BDBA8 21082200 */  addu       $at, $at, $v0
    /* AE3AC 800BDBAC EA7823A4 */  sh         $v1, %lo(D_800E78EA)($at)
    /* AE3B0 800BDBB0 0E000396 */  lhu        $v1, 0xE($s0)
    /* AE3B4 800BDBB4 0E80013C */  lui        $at, %hi(D_800E78D8)
    /* AE3B8 800BDBB8 21082200 */  addu       $at, $at, $v0
    /* AE3BC 800BDBBC D87823A4 */  sh         $v1, %lo(D_800E78D8)($at)
    /* AE3C0 800BDBC0 02000492 */  lbu        $a0, 0x2($s0)
    /* AE3C4 800BDBC4 01000324 */  addiu      $v1, $zero, 0x1
    /* AE3C8 800BDBC8 0E80013C */  lui        $at, %hi(D_800E78E6)
    /* AE3CC 800BDBCC 21082200 */  addu       $at, $at, $v0
    /* AE3D0 800BDBD0 E67835A4 */  sh         $s5, %lo(D_800E78E6)($at)
    /* AE3D4 800BDBD4 0E80013C */  lui        $at, %hi(D_800E78F5)
    /* AE3D8 800BDBD8 21082200 */  addu       $at, $at, $v0
    /* AE3DC 800BDBDC F57823A0 */  sb         $v1, %lo(D_800E78F5)($at)
    /* AE3E0 800BDBE0 0E80013C */  lui        $at, %hi(D_800E78DA)
    /* AE3E4 800BDBE4 21082200 */  addu       $at, $at, $v0
    /* AE3E8 800BDBE8 DA7820A4 */  sh         $zero, %lo(D_800E78DA)($at)
    /* AE3EC 800BDBEC 00260400 */  sll        $a0, $a0, 24
    /* AE3F0 800BDBF0 03260400 */  sra        $a0, $a0, 24
    /* AE3F4 800BDBF4 0E80013C */  lui        $at, %hi(D_800E78EE)
    /* AE3F8 800BDBF8 21082200 */  addu       $at, $at, $v0
    /* AE3FC 800BDBFC AEF8020C */  jal        func_800BE2B8
    /* AE400 800BDC00 EE7824A4 */   sh        $a0, %lo(D_800E78EE)($at)
    /* AE404 800BDC04 0E000386 */  lh         $v1, 0xE($s0)
    /* AE408 800BDC08 FF000224 */  addiu      $v0, $zero, 0xFF
    /* AE40C 800BDC0C 05006214 */  bne        $v1, $v0, .L800BDC24
    /* AE410 800BDC10 2120A002 */   addu      $a0, $s5, $zero
    /* AE414 800BDC14 D6FD020C */  jal        func_800BF758
    /* AE418 800BDC18 FF004432 */   andi      $a0, $s2, 0xFF
    /* AE41C 800BDC1C 0EF70208 */  j          .L800BDC38
    /* AE420 800BDC20 00000000 */   nop
  .L800BDC24:
    /* AE424 800BDC24 5BFD020C */  jal        func_800BF56C
    /* AE428 800BDC28 2128C003 */   addu      $a1, $fp, $zero
    /* AE42C 800BDC2C 01000424 */  addiu      $a0, $zero, 0x1
    /* AE430 800BDC30 7AFF020C */  jal        func_800BFDE8
    /* AE434 800BDC34 FFFF4530 */   andi      $a1, $v0, 0xFFFF
  .L800BDC38:
    /* AE438 800BDC38 0F80013C */  lui        $at, %hi(D_800F1014)
    /* AE43C 800BDC3C 141020AC */  sw         $zero, %lo(D_800F1014)($at)
    /* AE440 800BDC40 00141200 */  sll        $v0, $s2, 16
    /* AE444 800BDC44 03140200 */  sra        $v0, $v0, 16
  .L800BDC48:
    /* AE448 800BDC48 3C00BF8F */  lw         $ra, 0x3C($sp)
    /* AE44C 800BDC4C 3800BE8F */  lw         $fp, 0x38($sp)
    /* AE450 800BDC50 3400B78F */  lw         $s7, 0x34($sp)
    /* AE454 800BDC54 3000B68F */  lw         $s6, 0x30($sp)
    /* AE458 800BDC58 2C00B58F */  lw         $s5, 0x2C($sp)
    /* AE45C 800BDC5C 2800B48F */  lw         $s4, 0x28($sp)
    /* AE460 800BDC60 2400B38F */  lw         $s3, 0x24($sp)
    /* AE464 800BDC64 2000B28F */  lw         $s2, 0x20($sp)
    /* AE468 800BDC68 1C00B18F */  lw         $s1, 0x1C($sp)
    /* AE46C 800BDC6C 1800B08F */  lw         $s0, 0x18($sp)
    /* AE470 800BDC70 0800E003 */  jr         $ra
    /* AE474 800BDC74 4000BD27 */   addiu     $sp, $sp, 0x40
endlabel func_800BD918
