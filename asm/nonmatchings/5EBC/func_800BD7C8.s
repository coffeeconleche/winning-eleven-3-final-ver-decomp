nonmatching func_800BD7C8, 0x150

glabel func_800BD7C8
    /* ADFC8 800BD7C8 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* ADFCC 800BD7CC 1000B0AF */  sw         $s0, 0x10($sp)
    /* ADFD0 800BD7D0 21808000 */  addu       $s0, $a0, $zero
    /* ADFD4 800BD7D4 0F80023C */  lui        $v0, %hi(D_800F1014)
    /* ADFD8 800BD7D8 1410428C */  lw         $v0, %lo(D_800F1014)($v0)
    /* ADFDC 800BD7DC 2800A88F */  lw         $t0, 0x28($sp)
    /* ADFE0 800BD7E0 01000324 */  addiu      $v1, $zero, 0x1
    /* ADFE4 800BD7E4 47004310 */  beq        $v0, $v1, .L800BD904
    /* ADFE8 800BD7E8 1400BFAF */   sw        $ra, 0x14($sp)
    /* ADFEC 800BD7EC 0F80013C */  lui        $at, %hi(D_800F1014)
    /* ADFF0 800BD7F0 141023AC */  sw         $v1, %lo(D_800F1014)($at)
    /* ADFF4 800BD7F4 FFFF0232 */  andi       $v0, $s0, 0xFFFF
    /* ADFF8 800BD7F8 1800422C */  sltiu      $v0, $v0, 0x18
    /* ADFFC 800BD7FC 3F004010 */  beqz       $v0, .L800BD8FC
    /* AE000 800BD800 001C0400 */   sll       $v1, $a0, 16
    /* AE004 800BD804 031C0300 */  sra        $v1, $v1, 16
    /* AE008 800BD808 C0100300 */  sll        $v0, $v1, 3
    /* AE00C 800BD80C 23104300 */  subu       $v0, $v0, $v1
    /* AE010 800BD810 80100200 */  sll        $v0, $v0, 2
    /* AE014 800BD814 23104300 */  subu       $v0, $v0, $v1
    /* AE018 800BD818 40200200 */  sll        $a0, $v0, 1
    /* AE01C 800BD81C 0E80033C */  lui        $v1, %hi(D_800E78F0)
    /* AE020 800BD820 21186400 */  addu       $v1, $v1, $a0
    /* AE024 800BD824 F0786384 */  lh         $v1, %lo(D_800E78F0)($v1)
    /* AE028 800BD828 00140500 */  sll        $v0, $a1, 16
    /* AE02C 800BD82C 03140200 */  sra        $v0, $v0, 16
    /* AE030 800BD830 1D006214 */  bne        $v1, $v0, .L800BD8A8
    /* AE034 800BD834 00140600 */   sll       $v0, $a2, 16
    /* AE038 800BD838 0E80033C */  lui        $v1, %hi(D_800E78EC)
    /* AE03C 800BD83C 21186400 */  addu       $v1, $v1, $a0
    /* AE040 800BD840 EC786384 */  lh         $v1, %lo(D_800E78EC)($v1)
    /* AE044 800BD844 03140200 */  sra        $v0, $v0, 16
    /* AE048 800BD848 17006214 */  bne        $v1, $v0, .L800BD8A8
    /* AE04C 800BD84C 00140700 */   sll       $v0, $a3, 16
    /* AE050 800BD850 0E80033C */  lui        $v1, %hi(D_800E78EE)
    /* AE054 800BD854 21186400 */  addu       $v1, $v1, $a0
    /* AE058 800BD858 EE786384 */  lh         $v1, %lo(D_800E78EE)($v1)
    /* AE05C 800BD85C 03140200 */  sra        $v0, $v0, 16
    /* AE060 800BD860 11006214 */  bne        $v1, $v0, .L800BD8A8
    /* AE064 800BD864 00140800 */   sll       $v0, $t0, 16
    /* AE068 800BD868 0E80033C */  lui        $v1, %hi(D_800E78E6)
    /* AE06C 800BD86C 21186400 */  addu       $v1, $v1, $a0
    /* AE070 800BD870 E6786384 */  lh         $v1, %lo(D_800E78E6)($v1)
    /* AE074 800BD874 03140200 */  sra        $v0, $v0, 16
    /* AE078 800BD878 0B006214 */  bne        $v1, $v0, .L800BD8A8
    /* AE07C 800BD87C FF000224 */   addiu     $v0, $zero, 0xFF
    /* AE080 800BD880 0E80033C */  lui        $v1, %hi(D_800E78D8)
    /* AE084 800BD884 21186400 */  addu       $v1, $v1, $a0
    /* AE088 800BD888 D8786384 */  lh         $v1, %lo(D_800E78D8)($v1)
    /* AE08C 800BD88C 00000000 */  nop
    /* AE090 800BD890 05006214 */  bne        $v1, $v0, .L800BD8A8
    /* AE094 800BD894 00000000 */   nop
    /* AE098 800BD898 36FF020C */  jal        func_800BFCD8
    /* AE09C 800BD89C FF000432 */   andi      $a0, $s0, 0xFF
    /* AE0A0 800BD8A0 2FF60208 */  j          .L800BD8BC
    /* AE0A4 800BD8A4 21100000 */   addu      $v0, $zero, $zero
  .L800BD8A8:
    /* AE0A8 800BD8A8 1180013C */  lui        $at, %hi(D_8010A3E2)
    /* AE0AC 800BD8AC E2A330A4 */  sh         $s0, %lo(D_8010A3E2)($at)
    /* AE0B0 800BD8B0 46FF020C */  jal        func_800BFD18
    /* AE0B4 800BD8B4 21200000 */   addu      $a0, $zero, $zero
    /* AE0B8 800BD8B8 21100000 */  addu       $v0, $zero, $zero
  .L800BD8BC:
    /* AE0BC 800BD8BC 00241000 */  sll        $a0, $s0, 16
    /* AE0C0 800BD8C0 03240400 */  sra        $a0, $a0, 16
    /* AE0C4 800BD8C4 C0180400 */  sll        $v1, $a0, 3
    /* AE0C8 800BD8C8 23186400 */  subu       $v1, $v1, $a0
    /* AE0CC 800BD8CC 80180300 */  sll        $v1, $v1, 2
    /* AE0D0 800BD8D0 23186400 */  subu       $v1, $v1, $a0
    /* AE0D4 800BD8D4 40180300 */  sll        $v1, $v1, 1
    /* AE0D8 800BD8D8 0E80013C */  lui        $at, %hi(D_800E7902)
    /* AE0DC 800BD8DC 21082300 */  addu       $at, $at, $v1
    /* AE0E0 800BD8E0 027920A4 */  sh         $zero, %lo(D_800E7902)($at)
    /* AE0E4 800BD8E4 0E80013C */  lui        $at, %hi(D_800E78F6)
    /* AE0E8 800BD8E8 21082300 */  addu       $at, $at, $v1
    /* AE0EC 800BD8EC F67820A4 */  sh         $zero, %lo(D_800E78F6)($at)
    /* AE0F0 800BD8F0 0F80013C */  lui        $at, %hi(D_800F1014)
    /* AE0F4 800BD8F4 42F60208 */  j          .L800BD908
    /* AE0F8 800BD8F8 141020AC */   sw        $zero, %lo(D_800F1014)($at)
  .L800BD8FC:
    /* AE0FC 800BD8FC 0F80013C */  lui        $at, %hi(D_800F1014)
    /* AE100 800BD900 141020AC */  sw         $zero, %lo(D_800F1014)($at)
  .L800BD904:
    /* AE104 800BD904 FFFF0224 */  addiu      $v0, $zero, -0x1
  .L800BD908:
    /* AE108 800BD908 1400BF8F */  lw         $ra, 0x14($sp)
    /* AE10C 800BD90C 1000B08F */  lw         $s0, 0x10($sp)
    /* AE110 800BD910 0800E003 */  jr         $ra
    /* AE114 800BD914 1800BD27 */   addiu     $sp, $sp, 0x18
endlabel func_800BD7C8
