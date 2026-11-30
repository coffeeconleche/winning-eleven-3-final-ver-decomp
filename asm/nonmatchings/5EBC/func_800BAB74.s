nonmatching func_800BAB74, 0x148

glabel func_800BAB74
    /* AB374 800BAB74 D8FFBD27 */  addiu      $sp, $sp, -0x28
    /* AB378 800BAB78 1400B1AF */  sw         $s1, 0x14($sp)
    /* AB37C 800BAB7C 21888000 */  addu       $s1, $a0, $zero
    /* AB380 800BAB80 1800B2AF */  sw         $s2, 0x18($sp)
    /* AB384 800BAB84 2190A000 */  addu       $s2, $a1, $zero
    /* AB388 800BAB88 0D80053C */  lui        $a1, %hi(D_800D3DF0)
    /* AB38C 800BAB8C F03DA524 */  addiu      $a1, $a1, %lo(D_800D3DF0)
    /* AB390 800BAB90 80101100 */  sll        $v0, $s1, 2
    /* AB394 800BAB94 21204500 */  addu       $a0, $v0, $a1
    /* AB398 800BAB98 2400BFAF */  sw         $ra, 0x24($sp)
    /* AB39C 800BAB9C 2000B4AF */  sw         $s4, 0x20($sp)
    /* AB3A0 800BABA0 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* AB3A4 800BABA4 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB3A8 800BABA8 0000948C */  lw         $s4, 0x0($a0)
    /* AB3AC 800BABAC 00000000 */  nop
    /* AB3B0 800BABB0 3A005412 */  beq        $s2, $s4, .L800BAC9C
    /* AB3B4 800BABB4 21108002 */   addu      $v0, $s4, $zero
    /* AB3B8 800BABB8 FCFFA294 */  lhu        $v0, -0x4($a1)
    /* AB3BC 800BABBC 00000000 */  nop
    /* AB3C0 800BABC0 35004010 */  beqz       $v0, .L800BAC98
    /* AB3C4 800BABC4 FCFFA624 */   addiu     $a2, $a1, -0x4
    /* AB3C8 800BABC8 0D80023C */  lui        $v0, %hi(D_800D4E7C)
    /* AB3CC 800BABCC 7C4E428C */  lw         $v0, %lo(D_800D4E7C)($v0)
    /* AB3D0 800BABD0 00000000 */  nop
    /* AB3D4 800BABD4 00004394 */  lhu        $v1, 0x0($v0)
    /* AB3D8 800BABD8 000040A4 */  sh         $zero, 0x0($v0)
    /* AB3DC 800BABDC 09004012 */  beqz       $s2, .L800BAC04
    /* AB3E0 800BABE0 FFFF7330 */   andi      $s3, $v1, 0xFFFF
    /* AB3E4 800BABE4 01000324 */  addiu      $v1, $zero, 0x1
    /* AB3E8 800BABE8 04182302 */  sllv       $v1, $v1, $s1
    /* AB3EC 800BABEC 000092AC */  sw         $s2, 0x0($a0)
    /* AB3F0 800BABF0 3000C294 */  lhu        $v0, 0x30($a2)
    /* AB3F4 800BABF4 25986302 */  or         $s3, $s3, $v1
    /* AB3F8 800BABF8 25104300 */  or         $v0, $v0, $v1
    /* AB3FC 800BABFC 09EB0208 */  j          .L800BAC24
    /* AB400 800BAC00 3000C2A4 */   sh        $v0, 0x30($a2)
  .L800BAC04:
    /* AB404 800BAC04 01000224 */  addiu      $v0, $zero, 0x1
    /* AB408 800BAC08 04102202 */  sllv       $v0, $v0, $s1
    /* AB40C 800BAC0C 27100200 */  nor        $v0, $zero, $v0
    /* AB410 800BAC10 000080AC */  sw         $zero, 0x0($a0)
    /* AB414 800BAC14 2C00A394 */  lhu        $v1, 0x2C($a1)
    /* AB418 800BAC18 24986202 */  and        $s3, $s3, $v0
    /* AB41C 800BAC1C 24186200 */  and        $v1, $v1, $v0
    /* AB420 800BAC20 2C00A3A4 */  sh         $v1, 0x2C($a1)
  .L800BAC24:
    /* AB424 800BAC24 08002016 */  bnez       $s1, .L800BAC48
    /* AB428 800BAC28 04000224 */   addiu     $v0, $zero, 0x4
    /* AB42C 800BAC2C 0100502E */  sltiu      $s0, $s2, 0x1
    /* AB430 800BAC30 C2B3020C */  jal        func_800ACF08
    /* AB434 800BAC34 21200002 */   addu      $a0, $s0, $zero
    /* AB438 800BAC38 03000424 */  addiu      $a0, $zero, 0x3
    /* AB43C 800BAC3C CAE9020C */  jal        func_800BA728
    /* AB440 800BAC40 21280002 */   addu      $a1, $s0, $zero
    /* AB444 800BAC44 04000224 */  addiu      $v0, $zero, 0x4
  .L800BAC48:
    /* AB448 800BAC48 05002216 */  bne        $s1, $v0, .L800BAC60
    /* AB44C 800BAC4C 05000224 */   addiu     $v0, $zero, 0x5
    /* AB450 800BAC50 21200000 */  addu       $a0, $zero, $zero
    /* AB454 800BAC54 CAE9020C */  jal        func_800BA728
    /* AB458 800BAC58 0100452E */   sltiu     $a1, $s2, 0x1
    /* AB45C 800BAC5C 05000224 */  addiu      $v0, $zero, 0x5
  .L800BAC60:
    /* AB460 800BAC60 05002216 */  bne        $s1, $v0, .L800BAC78
    /* AB464 800BAC64 06000224 */   addiu     $v0, $zero, 0x6
    /* AB468 800BAC68 01000424 */  addiu      $a0, $zero, 0x1
    /* AB46C 800BAC6C CAE9020C */  jal        func_800BA728
    /* AB470 800BAC70 0100452E */   sltiu     $a1, $s2, 0x1
    /* AB474 800BAC74 06000224 */  addiu      $v0, $zero, 0x6
  .L800BAC78:
    /* AB478 800BAC78 03002216 */  bne        $s1, $v0, .L800BAC88
    /* AB47C 800BAC7C 02000424 */   addiu     $a0, $zero, 0x2
    /* AB480 800BAC80 CAE9020C */  jal        func_800BA728
    /* AB484 800BAC84 0100452E */   sltiu     $a1, $s2, 0x1
  .L800BAC88:
    /* AB488 800BAC88 0D80023C */  lui        $v0, %hi(D_800D4E7C)
    /* AB48C 800BAC8C 7C4E428C */  lw         $v0, %lo(D_800D4E7C)($v0)
    /* AB490 800BAC90 00000000 */  nop
    /* AB494 800BAC94 000053A4 */  sh         $s3, 0x0($v0)
  .L800BAC98:
    /* AB498 800BAC98 21108002 */  addu       $v0, $s4, $zero
  .L800BAC9C:
    /* AB49C 800BAC9C 2400BF8F */  lw         $ra, 0x24($sp)
    /* AB4A0 800BACA0 2000B48F */  lw         $s4, 0x20($sp)
    /* AB4A4 800BACA4 1C00B38F */  lw         $s3, 0x1C($sp)
    /* AB4A8 800BACA8 1800B28F */  lw         $s2, 0x18($sp)
    /* AB4AC 800BACAC 1400B18F */  lw         $s1, 0x14($sp)
    /* AB4B0 800BACB0 1000B08F */  lw         $s0, 0x10($sp)
    /* AB4B4 800BACB4 0800E003 */  jr         $ra
    /* AB4B8 800BACB8 2800BD27 */   addiu     $sp, $sp, 0x28
endlabel func_800BAB74
