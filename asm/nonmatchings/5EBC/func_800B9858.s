nonmatching func_800B9858, 0xAC

glabel func_800B9858
    /* AA058 800B9858 0882053C */  lui        $a1, (0x82082083 >> 16)
    /* AA05C 800B985C 8320A534 */  ori        $a1, $a1, (0x82082083 & 0xFFFF)
    /* AA060 800B9860 1180023C */  lui        $v0, %hi(D_8010CE68)
    /* AA064 800B9864 68CE428C */  lw         $v0, %lo(D_8010CE68)($v0)
    /* AA068 800B9868 1180033C */  lui        $v1, %hi(D_8010CD8C)
    /* AA06C 800B986C 8CCD638C */  lw         $v1, %lo(D_8010CD8C)($v1)
    /* AA070 800B9870 40110200 */  sll        $v0, $v0, 5
    /* AA074 800B9874 21106200 */  addu       $v0, $v1, $v0
    /* AA078 800B9878 23208200 */  subu       $a0, $a0, $v0
    /* AA07C 800B987C 83100400 */  sra        $v0, $a0, 2
    /* AA080 800B9880 18004500 */  mult       $v0, $a1
    /* AA084 800B9884 C3270400 */  sra        $a0, $a0, 31
    /* AA088 800B9888 10380000 */  mfhi       $a3
    /* AA08C 800B988C 2110E200 */  addu       $v0, $a3, $v0
    /* AA090 800B9890 03120200 */  sra        $v0, $v0, 8
    /* AA094 800B9894 23284400 */  subu       $a1, $v0, $a0
    /* AA098 800B9898 40110500 */  sll        $v0, $a1, 5
    /* AA09C 800B989C 21186200 */  addu       $v1, $v1, $v0
    /* AA0A0 800B98A0 04000424 */  addiu      $a0, $zero, 0x4
    /* AA0A4 800B98A4 00006284 */  lh         $v0, 0x0($v1)
    /* AA0A8 800B98A8 06006394 */  lhu        $v1, 0x6($v1)
    /* AA0AC 800B98AC 13004414 */  bne        $v0, $a0, .L800B98FC
    /* AA0B0 800B98B0 01000224 */   addiu     $v0, $zero, 0x1
    /* AA0B4 800B98B4 00140300 */  sll        $v0, $v1, 16
    /* AA0B8 800B98B8 03140200 */  sra        $v0, $v0, 16
    /* AA0BC 800B98BC 0B004018 */  blez       $v0, .L800B98EC
    /* AA0C0 800B98C0 21200000 */   addu      $a0, $zero, $zero
    /* AA0C4 800B98C4 21304000 */  addu       $a2, $v0, $zero
  .L800B98C8:
    /* AA0C8 800B98C8 21108500 */  addu       $v0, $a0, $a1
    /* AA0CC 800B98CC 01008424 */  addiu      $a0, $a0, 0x1
    /* AA0D0 800B98D0 1180033C */  lui        $v1, %hi(D_8010CD8C)
    /* AA0D4 800B98D4 8CCD638C */  lw         $v1, %lo(D_8010CD8C)($v1)
    /* AA0D8 800B98D8 40110200 */  sll        $v0, $v0, 5
    /* AA0DC 800B98DC 21186200 */  addu       $v1, $v1, $v0
    /* AA0E0 800B98E0 2A108600 */  slt        $v0, $a0, $a2
    /* AA0E4 800B98E4 F8FF4014 */  bnez       $v0, .L800B98C8
    /* AA0E8 800B98E8 000060A4 */   sh        $zero, 0x0($v1)
  .L800B98EC:
    /* AA0EC 800B98EC 21108500 */  addu       $v0, $a0, $a1
    /* AA0F0 800B98F0 1180013C */  lui        $at, %hi(D_8010C1CC)
    /* AA0F4 800B98F4 CCC122AC */  sw         $v0, %lo(D_8010C1CC)($at)
    /* AA0F8 800B98F8 21100000 */  addu       $v0, $zero, $zero
  .L800B98FC:
    /* AA0FC 800B98FC 0800E003 */  jr         $ra
    /* AA100 800B9900 00000000 */   nop
endlabel func_800B9858
    /* AA104 800B9904 00000000 */  nop
