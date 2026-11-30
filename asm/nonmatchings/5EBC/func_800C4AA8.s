nonmatching func_800C4AA8, 0x8C

glabel func_800C4AA8
    /* B52A8 800C4AA8 3B100324 */  addiu      $v1, $zero, 0x103B
    /* B52AC 800C4AAC 18008300 */  mult       $a0, $v1
    /* B52B0 800C4AB0 F8FFBD27 */  addiu      $sp, $sp, -0x8
    /* B52B4 800C4AB4 00430400 */  sll        $t0, $a0, 12
    /* B52B8 800C4AB8 21300000 */  addu       $a2, $zero, $zero
    /* B52BC 800C4ABC 42390500 */  srl        $a3, $a1, 5
    /* B52C0 800C4AC0 1F00A530 */  andi       $a1, $a1, 0x1F
    /* B52C4 800C4AC4 12480000 */  mflo       $t1
    /* B52C8 800C4AC8 1000E010 */  beqz       $a3, .L800C4B0C
    /* B52CC 800C4ACC 0000A9AF */   sw        $t1, 0x0($sp)
    /* B52D0 800C4AD0 18008300 */  mult       $a0, $v1
  .L800C4AD4:
    /* B52D4 800C4AD4 80110300 */  sll        $v0, $v1, 6
    /* B52D8 800C4AD8 21104300 */  addu       $v0, $v0, $v1
    /* B52DC 800C4ADC 00110200 */  sll        $v0, $v0, 4
    /* B52E0 800C4AE0 23104300 */  subu       $v0, $v0, $v1
    /* B52E4 800C4AE4 80100200 */  sll        $v0, $v0, 2
    /* B52E8 800C4AE8 12400000 */  mflo       $t0
    /* B52EC 800C4AEC 23184300 */  subu       $v1, $v0, $v1
    /* B52F0 800C4AF0 021B0300 */  srl        $v1, $v1, 12
    /* B52F4 800C4AF4 18008300 */  mult       $a0, $v1
    /* B52F8 800C4AF8 0100C624 */  addiu      $a2, $a2, 0x1
    /* B52FC 800C4AFC 2A10C700 */  slt        $v0, $a2, $a3
    /* B5300 800C4B00 12480000 */  mflo       $t1
    /* B5304 800C4B04 F3FF4014 */  bnez       $v0, .L800C4AD4
    /* B5308 800C4B08 0000A9AF */   sw        $t1, 0x0($sp)
  .L800C4B0C:
    /* B530C 800C4B0C 0000A98F */  lw         $t1, 0x0($sp)
    /* B5310 800C4B10 00000000 */  nop
    /* B5314 800C4B14 23102801 */  subu       $v0, $t1, $t0
    /* B5318 800C4B18 42110200 */  srl        $v0, $v0, 5
    /* B531C 800C4B1C 18004500 */  mult       $v0, $a1
    /* B5320 800C4B20 12480000 */  mflo       $t1
    /* B5324 800C4B24 21100901 */  addu       $v0, $t0, $t1
    /* B5328 800C4B28 02130200 */  srl        $v0, $v0, 12
    /* B532C 800C4B2C 0800E003 */  jr         $ra
    /* B5330 800C4B30 0800BD27 */   addiu     $sp, $sp, 0x8
endlabel func_800C4AA8
