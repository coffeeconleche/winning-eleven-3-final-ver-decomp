nonmatching func_800BACBC, 0xa0

glabel func_800BACBC
    /* AB4BC 800BACBC E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AB4C0 800BACC0 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB4C4 800BACC4 0D80103C */  lui        $s0, %hi(D_800D3DEC)
    /* AB4C8 800BACC8 EC3D1026 */  addiu      $s0, $s0, %lo(D_800D3DEC)
    /* AB4CC 800BACCC 1400BFAF */  sw         $ra, 0x14($sp)
    /* AB4D0 800BACD0 00000296 */  lhu        $v0, 0x0($s0)
    /* AB4D4 800BACD4 00000000 */  nop
    /* AB4D8 800BACD8 1C004010 */  beqz       $v0, .L800BAD4C
    /* AB4DC 800BACDC 21100000 */   addu      $v0, $zero, $zero
    /* AB4E0 800BACE0 F6B4020C */  jal        func_800AD3D8
    /* AB4E4 800BACE4 00000000 */   nop
    /* AB4E8 800BACE8 0D80023C */  lui        $v0, %hi(D_800D4E7C)
    /* AB4EC 800BACEC 7C4E428C */  lw         $v0, %lo(D_800D4E7C)($v0)
    /* AB4F0 800BACF0 0D80043C */  lui        $a0, %hi(D_800D4E80)
    /* AB4F4 800BACF4 804E848C */  lw         $a0, %lo(D_800D4E80)($a0)
    /* AB4F8 800BACF8 00004394 */  lhu        $v1, 0x0($v0)
    /* AB4FC 800BACFC 00000000 */  nop
    /* AB500 800BAD00 320003A6 */  sh         $v1, 0x32($s0)
    /* AB504 800BAD04 0000838C */  lw         $v1, 0x0($a0)
    /* AB508 800BAD08 0D80043C */  lui        $a0, %hi(D_800D4E78)
    /* AB50C 800BAD0C 784E848C */  lw         $a0, %lo(D_800D4E78)($a0)
    /* AB510 800BAD10 340003AE */  sw         $v1, 0x34($s0)
    /* AB514 800BAD14 000040A4 */  sh         $zero, 0x0($v0)
    /* AB518 800BAD18 00004294 */  lhu        $v0, 0x0($v0)
    /* AB51C 800BAD1C 00000000 */  nop
    /* AB520 800BAD20 000082A4 */  sh         $v0, 0x0($a0)
    /* AB524 800BAD24 0D80043C */  lui        $a0, %hi(D_800D4E80)
    /* AB528 800BAD28 804E848C */  lw         $a0, %lo(D_800D4E80)($a0)
    /* AB52C 800BAD2C 7777033C */  lui        $v1, (0x77777777 >> 16)
    /* AB530 800BAD30 0000828C */  lw         $v0, 0x0($a0)
    /* AB534 800BAD34 77776334 */  ori        $v1, $v1, (0x77777777 & 0xFFFF)
    /* AB538 800BAD38 24104300 */  and        $v0, $v0, $v1
    /* AB53C 800BAD3C 8AEB020C */  jal        func_800BAE28
    /* AB540 800BAD40 000082AC */   sw        $v0, 0x0($a0)
    /* AB544 800BAD44 21100002 */  addu       $v0, $s0, $zero
    /* AB548 800BAD48 000040A4 */  sh         $zero, 0x0($v0)
  .L800BAD4C:
    /* AB54C 800BAD4C 1400BF8F */  lw         $ra, 0x14($sp)
    /* AB550 800BAD50 1000B08F */  lw         $s0, 0x10($sp)
    /* AB554 800BAD54 0800E003 */  jr         $ra
    /* AB558 800BAD58 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800BACBC
