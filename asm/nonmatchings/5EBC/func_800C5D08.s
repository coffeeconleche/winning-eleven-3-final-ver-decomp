nonmatching func_800C5D08, 0x144

glabel func_800C5D08
    /* B6508 800C5D08 50FFBD27 */  addiu      $sp, $sp, -0xB0
    /* B650C 800C5D0C 9000B0AF */  sw         $s0, 0x90($sp)
    /* B6510 800C5D10 21808000 */  addu       $s0, $a0, $zero
    /* B6514 800C5D14 A000B4AF */  sw         $s4, 0xA0($sp)
    /* B6518 800C5D18 21A0A000 */  addu       $s4, $a1, $zero
    /* B651C 800C5D1C 9C00B3AF */  sw         $s3, 0x9C($sp)
    /* B6520 800C5D20 2198C000 */  addu       $s3, $a2, $zero
    /* B6524 800C5D24 9400B1AF */  sw         $s1, 0x94($sp)
    /* B6528 800C5D28 21880000 */  addu       $s1, $zero, $zero
    /* B652C 800C5D2C 21186002 */  addu       $v1, $s3, $zero
    /* B6530 800C5D30 21280000 */  addu       $a1, $zero, $zero
    /* B6534 800C5D34 7E000424 */  addiu      $a0, $zero, 0x7E
    /* B6538 800C5D38 A800BFAF */  sw         $ra, 0xA8($sp)
    /* B653C 800C5D3C A400B5AF */  sw         $s5, 0xA4($sp)
    /* B6540 800C5D40 9800B2AF */  sw         $s2, 0x98($sp)
  .L800C5D44:
    /* B6544 800C5D44 00006290 */  lbu        $v0, 0x0($v1)
    /* B6548 800C5D48 01006324 */  addiu      $v1, $v1, 0x1
    /* B654C 800C5D4C FFFF8424 */  addiu      $a0, $a0, -0x1
    /* B6550 800C5D50 2610A200 */  xor        $v0, $a1, $v0
    /* B6554 800C5D54 FBFF8104 */  bgez       $a0, .L800C5D44
    /* B6558 800C5D58 21284000 */   addu      $a1, $v0, $zero
    /* B655C 800C5D5C 000062A0 */  sb         $v0, 0x0($v1)
    /* B6560 800C5D60 01001524 */  addiu      $s5, $zero, 0x1
    /* B6564 800C5D64 1000B227 */  addiu      $s2, $sp, 0x10
  .L800C5D68:
    /* B6568 800C5D68 0800222A */  slti       $v0, $s1, 0x8
    /* B656C 800C5D6C 2E004010 */  beqz       $v0, .L800C5E28
    /* B6570 800C5D70 21100000 */   addu      $v0, $zero, $zero
    /* B6574 800C5D74 6A16030C */  jal        func_800C59A8
    /* B6578 800C5D78 00000000 */   nop
    /* B657C 800C5D7C 21200002 */  addu       $a0, $s0, $zero
    /* B6580 800C5D80 21288002 */  addu       $a1, $s4, $zero
    /* B6584 800C5D84 6616030C */  jal        func_800C5998
    /* B6588 800C5D88 21306002 */   addu      $a2, $s3, $zero
    /* B658C 800C5D8C 26005514 */  bne        $v0, $s5, .L800C5E28
    /* B6590 800C5D90 21100000 */   addu      $v0, $zero, $zero
  .L800C5D94:
    /* B6594 800C5D94 1A18030C */  jal        func_800C6068
    /* B6598 800C5D98 03211000 */   sra       $a0, $s0, 4
    /* B659C 800C5D9C 01004230 */  andi       $v0, $v0, 0x1
    /* B65A0 800C5DA0 FCFF4010 */  beqz       $v0, .L800C5D94
    /* B65A4 800C5DA4 21204002 */   addu      $a0, $s2, $zero
    /* B65A8 800C5DA8 96B5020C */  jal        func_800AD658
    /* B65AC 800C5DAC 80000524 */   addiu     $a1, $zero, 0x80
    /* B65B0 800C5DB0 6A16030C */  jal        func_800C59A8
    /* B65B4 800C5DB4 00000000 */   nop
    /* B65B8 800C5DB8 21200002 */  addu       $a0, $s0, $zero
    /* B65BC 800C5DBC 21288002 */  addu       $a1, $s4, $zero
    /* B65C0 800C5DC0 1618030C */  jal        func_800C6058
    /* B65C4 800C5DC4 21304002 */   addu      $a2, $s2, $zero
    /* B65C8 800C5DC8 06005510 */  beq        $v0, $s5, .L800C5DE4
    /* B65CC 800C5DCC 00000000 */   nop
    /* B65D0 800C5DD0 0180043C */  lui        $a0, %hi(D_8001569C)
    /* B65D4 800C5DD4 A6B5020C */  jal        func_800AD698
    /* B65D8 800C5DD8 9C568424 */   addiu     $a0, $a0, %lo(D_8001569C)
    /* B65DC 800C5DDC 7E170308 */  j          .L800C5DF8
    /* B65E0 800C5DE0 1000A427 */   addiu     $a0, $sp, 0x10
  .L800C5DE4:
    /* B65E4 800C5DE4 1A18030C */  jal        func_800C6068
    /* B65E8 800C5DE8 03211000 */   sra       $a0, $s0, 4
    /* B65EC 800C5DEC 01004230 */  andi       $v0, $v0, 0x1
    /* B65F0 800C5DF0 FCFF4010 */  beqz       $v0, .L800C5DE4
    /* B65F4 800C5DF4 1000A427 */   addiu     $a0, $sp, 0x10
  .L800C5DF8:
    /* B65F8 800C5DF8 21280000 */  addu       $a1, $zero, $zero
    /* B65FC 800C5DFC 7E000324 */  addiu      $v1, $zero, 0x7E
  .L800C5E00:
    /* B6600 800C5E00 00008290 */  lbu        $v0, 0x0($a0)
    /* B6604 800C5E04 01008424 */  addiu      $a0, $a0, 0x1
    /* B6608 800C5E08 FFFF6324 */  addiu      $v1, $v1, -0x1
    /* B660C 800C5E0C FCFF6104 */  bgez       $v1, .L800C5E00
    /* B6610 800C5E10 2628A200 */   xor       $a1, $a1, $v0
    /* B6614 800C5E14 7F006392 */  lbu        $v1, 0x7F($s3)
    /* B6618 800C5E18 FF00A230 */  andi       $v0, $a1, 0xFF
    /* B661C 800C5E1C D2FF6214 */  bne        $v1, $v0, .L800C5D68
    /* B6620 800C5E20 01003126 */   addiu     $s1, $s1, 0x1
    /* B6624 800C5E24 01000224 */  addiu      $v0, $zero, 0x1
  .L800C5E28:
    /* B6628 800C5E28 A800BF8F */  lw         $ra, 0xA8($sp)
    /* B662C 800C5E2C A400B58F */  lw         $s5, 0xA4($sp)
    /* B6630 800C5E30 A000B48F */  lw         $s4, 0xA0($sp)
    /* B6634 800C5E34 9C00B38F */  lw         $s3, 0x9C($sp)
    /* B6638 800C5E38 9800B28F */  lw         $s2, 0x98($sp)
    /* B663C 800C5E3C 9400B18F */  lw         $s1, 0x94($sp)
    /* B6640 800C5E40 9000B08F */  lw         $s0, 0x90($sp)
    /* B6644 800C5E44 0800E003 */  jr         $ra
    /* B6648 800C5E48 B000BD27 */   addiu     $sp, $sp, 0xB0
endlabel func_800C5D08
