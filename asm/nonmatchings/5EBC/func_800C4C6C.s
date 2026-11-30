nonmatching func_800C4C6C, 0x128

glabel func_800C4C6C
    /* B546C 800C4C6C 21C08000 */  addu       $t8, $a0, $zero
    /* B5470 800C4C70 2120C000 */  addu       $a0, $a2, $zero
    /* B5474 800C4C74 27300600 */  nor        $a2, $zero, $a2
    /* B5478 800C4C78 21180000 */  addu       $v1, $zero, $zero
    /* B547C 800C4C7C 0F000A24 */  addiu      $t2, $zero, 0xF
    /* B5480 800C4C80 FFFFC630 */  andi       $a2, $a2, 0xFFFF
    /* B5484 800C4C84 07104601 */  srav       $v0, $a2, $t2
  .L800C4C88:
    /* B5488 800C4C88 01004230 */  andi       $v0, $v0, 0x1
    /* B548C 800C4C8C 03004014 */  bnez       $v0, .L800C4C9C
    /* B5490 800C4C90 00000000 */   nop
    /* B5494 800C4C94 2A130308 */  j          .L800C4CA8
    /* B5498 800C4C98 21184001 */   addu      $v1, $t2, $zero
  .L800C4C9C:
    /* B549C 800C4C9C FFFF4A25 */  addiu      $t2, $t2, -0x1
    /* B54A0 800C4CA0 F9FF4105 */  bgez       $t2, .L800C4C88
    /* B54A4 800C4CA4 07104601 */   srav      $v0, $a2, $t2
  .L800C4CA8:
    /* B54A8 800C4CA8 F4FF6F24 */  addiu      $t7, $v1, -0xC
    /* B54AC 800C4CAC 01000224 */  addiu      $v0, $zero, 0x1
    /* B54B0 800C4CB0 04706200 */  sllv       $t6, $v0, $v1
    /* B54B4 800C4CB4 00100824 */  addiu      $t0, $zero, 0x1000
    /* B54B8 800C4CB8 21500000 */  addu       $t2, $zero, $zero
    /* B54BC 800C4CBC FFFF8630 */  andi       $a2, $a0, 0xFFFF
    /* B54C0 800C4CC0 1800C801 */  mult       $t6, $t0
  .L800C4CC4:
    /* B54C4 800C4CC4 80110800 */  sll        $v0, $t0, 6
    /* B54C8 800C4CC8 21104800 */  addu       $v0, $v0, $t0
    /* B54CC 800C4CCC 00110200 */  sll        $v0, $v0, 4
    /* B54D0 800C4CD0 23104800 */  subu       $v0, $v0, $t0
    /* B54D4 800C4CD4 80100200 */  sll        $v0, $v0, 2
    /* B54D8 800C4CD8 12600000 */  mflo       $t4
    /* B54DC 800C4CDC 23404800 */  subu       $t0, $v0, $t0
    /* B54E0 800C4CE0 02430800 */  srl        $t0, $t0, 12
    /* B54E4 800C4CE4 1800C801 */  mult       $t6, $t0
    /* B54E8 800C4CE8 21200000 */  addu       $a0, $zero, $zero
    /* B54EC 800C4CEC 40690A00 */  sll        $t5, $t2, 5
    /* B54F0 800C4CF0 21580000 */  addu       $t3, $zero, $zero
    /* B54F4 800C4CF4 12180000 */  mflo       $v1
    /* B54F8 800C4CF8 23106C00 */  subu       $v0, $v1, $t4
    /* B54FC 800C4CFC 42490200 */  srl        $t1, $v0, 5
    /* B5500 800C4D00 21382001 */  addu       $a3, $t1, $zero
  .L800C4D04:
    /* B5504 800C4D04 21108B01 */  addu       $v0, $t4, $t3
    /* B5508 800C4D08 21188701 */  addu       $v1, $t4, $a3
    /* B550C 800C4D0C 02130200 */  srl        $v0, $v0, 12
    /* B5510 800C4D10 2B10C200 */  sltu       $v0, $a2, $v0
    /* B5514 800C4D14 04004014 */  bnez       $v0, .L800C4D28
    /* B5518 800C4D18 021B0300 */   srl       $v1, $v1, 12
    /* B551C 800C4D1C 2B10C300 */  sltu       $v0, $a2, $v1
    /* B5520 800C4D20 0B004014 */  bnez       $v0, .L800C4D50
    /* B5524 800C4D24 2110A401 */   addu      $v0, $t5, $a0
  .L800C4D28:
    /* B5528 800C4D28 2138E900 */  addu       $a3, $a3, $t1
    /* B552C 800C4D2C 01008424 */  addiu      $a0, $a0, 0x1
    /* B5530 800C4D30 20008228 */  slti       $v0, $a0, 0x20
    /* B5534 800C4D34 F3FF4014 */  bnez       $v0, .L800C4D04
    /* B5538 800C4D38 21586901 */   addu      $t3, $t3, $t1
    /* B553C 800C4D3C 01004A25 */  addiu      $t2, $t2, 0x1
    /* B5540 800C4D40 30004229 */  slti       $v0, $t2, 0x30
    /* B5544 800C4D44 DFFF4014 */  bnez       $v0, .L800C4CC4
    /* B5548 800C4D48 1800C801 */   mult      $t6, $t0
    /* B554C 800C4D4C 00060224 */  addiu      $v0, $zero, 0x600
  .L800C4D50:
    /* B5550 800C4D50 02004104 */  bgez       $v0, .L800C4D5C
    /* B5554 800C4D54 21184000 */   addu      $v1, $v0, $zero
    /* B5558 800C4D58 7F004324 */  addiu      $v1, $v0, 0x7F
  .L800C4D5C:
    /* B555C 800C4D5C C3190300 */  sra        $v1, $v1, 7
    /* B5560 800C4D60 C0210300 */  sll        $a0, $v1, 7
    /* B5564 800C4D64 23204400 */  subu       $a0, $v0, $a0
    /* B5568 800C4D68 FFFF0233 */  andi       $v0, $t8, 0xFFFF
    /* B556C 800C4D6C 21104300 */  addu       $v0, $v0, $v1
    /* B5570 800C4D70 40180F00 */  sll        $v1, $t7, 1
    /* B5574 800C4D74 21186F00 */  addu       $v1, $v1, $t7
    /* B5578 800C4D78 80180300 */  sll        $v1, $v1, 2
    /* B557C 800C4D7C 21104300 */  addu       $v0, $v0, $v1
    /* B5580 800C4D80 FFFFA330 */  andi       $v1, $a1, 0xFFFF
    /* B5584 800C4D84 21186400 */  addu       $v1, $v1, $a0
    /* B5588 800C4D88 00120200 */  sll        $v0, $v0, 8
    /* B558C 800C4D8C 0800E003 */  jr         $ra
    /* B5590 800C4D90 25104300 */   or        $v0, $v0, $v1
endlabel func_800C4C6C
    /* B5594 800C4D94 00000000 */  nop
