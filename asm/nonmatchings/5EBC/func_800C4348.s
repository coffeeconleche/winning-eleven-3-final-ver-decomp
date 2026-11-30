nonmatching func_800C4348, 0xD4

glabel func_800C4348
    /* B4B48 800C4348 03008104 */  bgez       $a0, .L800C4358
    /* B4B4C 800C434C 18008228 */   slti      $v0, $a0, 0x18
    /* B4B50 800C4350 21200000 */  addu       $a0, $zero, $zero
    /* B4B54 800C4354 18008228 */  slti       $v0, $a0, 0x18
  .L800C4358:
    /* B4B58 800C4358 09004010 */  beqz       $v0, .L800C4380
    /* B4B5C 800C435C 1800A228 */   slti      $v0, $a1, 0x18
    /* B4B60 800C4360 02004014 */  bnez       $v0, .L800C436C
    /* B4B64 800C4364 00000000 */   nop
    /* B4B68 800C4368 17000524 */  addiu      $a1, $zero, 0x17
  .L800C436C:
    /* B4B6C 800C436C 2900A004 */  bltz       $a1, .L800C4414
    /* B4B70 800C4370 FDFF0224 */   addiu     $v0, $zero, -0x3
    /* B4B74 800C4374 2A10A400 */  slt        $v0, $a1, $a0
    /* B4B78 800C4378 03004010 */  beqz       $v0, .L800C4388
    /* B4B7C 800C437C 21388000 */   addu      $a3, $a0, $zero
  .L800C4380:
    /* B4B80 800C4380 05110308 */  j          .L800C4414
    /* B4B84 800C4384 FDFF0224 */   addiu     $v0, $zero, -0x3
  .L800C4388:
    /* B4B88 800C4388 0100A524 */  addiu      $a1, $a1, 0x1
    /* B4B8C 800C438C 2A10E500 */  slt        $v0, $a3, $a1
    /* B4B90 800C4390 20004010 */  beqz       $v0, .L800C4414
    /* B4B94 800C4394 21100000 */   addu      $v0, $zero, $zero
    /* B4B98 800C4398 01000824 */  addiu      $t0, $zero, 0x1
    /* B4B9C 800C439C 03000A24 */  addiu      $t2, $zero, 0x3
    /* B4BA0 800C43A0 02000924 */  addiu      $t1, $zero, 0x2
    /* B4BA4 800C43A4 2130E600 */  addu       $a2, $a3, $a2
  .L800C43A8:
    /* B4BA8 800C43A8 00210700 */  sll        $a0, $a3, 4
    /* B4BAC 800C43AC 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B4BB0 800C43B0 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B4BB4 800C43B4 0D80033C */  lui        $v1, %hi(D_800D5118)
    /* B4BB8 800C43B8 1851638C */  lw         $v1, %lo(D_800D5118)($v1)
    /* B4BBC 800C43BC 21208200 */  addu       $a0, $a0, $v0
    /* B4BC0 800C43C0 0410E800 */  sllv       $v0, $t0, $a3
    /* B4BC4 800C43C4 24186200 */  and        $v1, $v1, $v0
    /* B4BC8 800C43C8 0C008294 */  lhu        $v0, 0xC($a0)
    /* B4BCC 800C43CC 07006010 */  beqz       $v1, .L800C43EC
    /* B4BD0 800C43D0 00000000 */   nop
    /* B4BD4 800C43D4 03004010 */  beqz       $v0, .L800C43E4
    /* B4BD8 800C43D8 00000000 */   nop
    /* B4BDC 800C43DC 00110308 */  j          .L800C4400
    /* B4BE0 800C43E0 0000C8A0 */   sb        $t0, 0x0($a2)
  .L800C43E4:
    /* B4BE4 800C43E4 00110308 */  j          .L800C4400
    /* B4BE8 800C43E8 0000CAA0 */   sb        $t2, 0x0($a2)
  .L800C43EC:
    /* B4BEC 800C43EC 03004010 */  beqz       $v0, .L800C43FC
    /* B4BF0 800C43F0 00000000 */   nop
    /* B4BF4 800C43F4 00110308 */  j          .L800C4400
    /* B4BF8 800C43F8 0000C9A0 */   sb        $t1, 0x0($a2)
  .L800C43FC:
    /* B4BFC 800C43FC 0000C0A0 */  sb         $zero, 0x0($a2)
  .L800C4400:
    /* B4C00 800C4400 0100E724 */  addiu      $a3, $a3, 0x1
    /* B4C04 800C4404 2A10E500 */  slt        $v0, $a3, $a1
    /* B4C08 800C4408 E7FF4014 */  bnez       $v0, .L800C43A8
    /* B4C0C 800C440C 0100C624 */   addiu     $a2, $a2, 0x1
    /* B4C10 800C4410 21100000 */  addu       $v0, $zero, $zero
  .L800C4414:
    /* B4C14 800C4414 0800E003 */  jr         $ra
    /* B4C18 800C4418 00000000 */   nop
endlabel func_800C4348
