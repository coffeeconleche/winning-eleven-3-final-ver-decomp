nonmatching func_800BA9A4, 0x1D0

glabel func_800BA9A4
    /* AB1A4 800BA9A4 D8FFBD27 */  addiu      $sp, $sp, -0x28
    /* AB1A8 800BA9A8 1400B1AF */  sw         $s1, 0x14($sp)
    /* AB1AC 800BA9AC 0D80113C */  lui        $s1, %hi(D_800D3DEC)
    /* AB1B0 800BA9B0 EC3D3126 */  addiu      $s1, $s1, %lo(D_800D3DEC)
    /* AB1B4 800BA9B4 2400BFAF */  sw         $ra, 0x24($sp)
    /* AB1B8 800BA9B8 2000B4AF */  sw         $s4, 0x20($sp)
    /* AB1BC 800BA9BC 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* AB1C0 800BA9C0 1800B2AF */  sw         $s2, 0x18($sp)
    /* AB1C4 800BA9C4 1000B0AF */  sw         $s0, 0x10($sp)
    /* AB1C8 800BA9C8 00002296 */  lhu        $v0, 0x0($s1)
    /* AB1CC 800BA9CC 00000000 */  nop
    /* AB1D0 800BA9D0 0A004014 */  bnez       $v0, .L800BA9FC
    /* AB1D4 800BA9D4 00000000 */   nop
    /* AB1D8 800BA9D8 0D80023C */  lui        $v0, %hi(D_800D4E78)
    /* AB1DC 800BA9DC 784E428C */  lw         $v0, %lo(D_800D4E78)($v0)
    /* AB1E0 800BA9E0 00000000 */  nop
    /* AB1E4 800BA9E4 00004594 */  lhu        $a1, 0x0($v0)
    /* AB1E8 800BA9E8 0180043C */  lui        $a0, %hi(D_80015490)
    /* AB1EC 800BA9EC A6B5020C */  jal        func_800AD698
    /* AB1F0 800BA9F0 90548424 */   addiu     $a0, $a0, %lo(D_80015490)
    /* AB1F4 800BA9F4 86EB020C */  jal        func_800BAE18
    /* AB1F8 800BA9F8 00000000 */   nop
  .L800BA9FC:
    /* AB1FC 800BA9FC 0D80043C */  lui        $a0, %hi(D_800D4E78)
    /* AB200 800BAA00 784E848C */  lw         $a0, %lo(D_800D4E78)($a0)
    /* AB204 800BAA04 30002396 */  lhu        $v1, 0x30($s1)
    /* AB208 800BAA08 01000224 */  addiu      $v0, $zero, 0x1
    /* AB20C 800BAA0C 020022A6 */  sh         $v0, 0x2($s1)
    /* AB210 800BAA10 0D80023C */  lui        $v0, %hi(D_800D4E7C)
    /* AB214 800BAA14 7C4E428C */  lw         $v0, %lo(D_800D4E7C)($v0)
    /* AB218 800BAA18 00008494 */  lhu        $a0, 0x0($a0)
    /* AB21C 800BAA1C 00004294 */  lhu        $v0, 0x0($v0)
    /* AB220 800BAA20 24186400 */  and        $v1, $v1, $a0
    /* AB224 800BAA24 24104300 */  and        $v0, $v0, $v1
    /* AB228 800BAA28 26004010 */  beqz       $v0, .L800BAAC4
    /* AB22C 800BAA2C 21804000 */   addu      $s0, $v0, $zero
    /* AB230 800BAA30 01001324 */  addiu      $s3, $zero, 0x1
    /* AB234 800BAA34 04003426 */  addiu      $s4, $s1, 0x4
  .L800BAA38:
    /* AB238 800BAA38 16000012 */  beqz       $s0, .L800BAA94
    /* AB23C 800BAA3C 21880000 */   addu      $s1, $zero, $zero
    /* AB240 800BAA40 21908002 */  addu       $s2, $s4, $zero
  .L800BAA44:
    /* AB244 800BAA44 0B00222A */  slti       $v0, $s1, 0xB
    /* AB248 800BAA48 12004010 */  beqz       $v0, .L800BAA94
    /* AB24C 800BAA4C 01000232 */   andi      $v0, $s0, 0x1
    /* AB250 800BAA50 0B004010 */  beqz       $v0, .L800BAA80
    /* AB254 800BAA54 04103302 */   sllv      $v0, $s3, $s1
    /* AB258 800BAA58 0D80033C */  lui        $v1, %hi(D_800D4E78)
    /* AB25C 800BAA5C 784E638C */  lw         $v1, %lo(D_800D4E78)($v1)
    /* AB260 800BAA60 27100200 */  nor        $v0, $zero, $v0
    /* AB264 800BAA64 000062A4 */  sh         $v0, 0x0($v1)
    /* AB268 800BAA68 0000428E */  lw         $v0, 0x0($s2)
    /* AB26C 800BAA6C 00000000 */  nop
    /* AB270 800BAA70 03004010 */  beqz       $v0, .L800BAA80
    /* AB274 800BAA74 00000000 */   nop
    /* AB278 800BAA78 09F84000 */  jalr       $v0
    /* AB27C 800BAA7C 00000000 */   nop
  .L800BAA80:
    /* AB280 800BAA80 04005226 */  addiu      $s2, $s2, 0x4
    /* AB284 800BAA84 42801000 */  srl        $s0, $s0, 1
    /* AB288 800BAA88 FFFF0232 */  andi       $v0, $s0, 0xFFFF
    /* AB28C 800BAA8C EDFF4014 */  bnez       $v0, .L800BAA44
    /* AB290 800BAA90 01003126 */   addiu     $s1, $s1, 0x1
  .L800BAA94:
    /* AB294 800BAA94 0D80043C */  lui        $a0, %hi(D_800D4E78)
    /* AB298 800BAA98 784E848C */  lw         $a0, %lo(D_800D4E78)($a0)
    /* AB29C 800BAA9C 0D80033C */  lui        $v1, %hi(D_800D3E1C)
    /* AB2A0 800BAAA0 1C3E6394 */  lhu        $v1, %lo(D_800D3E1C)($v1)
    /* AB2A4 800BAAA4 0D80023C */  lui        $v0, %hi(D_800D4E7C)
    /* AB2A8 800BAAA8 7C4E428C */  lw         $v0, %lo(D_800D4E7C)($v0)
    /* AB2AC 800BAAAC 00008494 */  lhu        $a0, 0x0($a0)
    /* AB2B0 800BAAB0 00004294 */  lhu        $v0, 0x0($v0)
    /* AB2B4 800BAAB4 24186400 */  and        $v1, $v1, $a0
    /* AB2B8 800BAAB8 24104300 */  and        $v0, $v0, $v1
    /* AB2BC 800BAABC DEFF4014 */  bnez       $v0, .L800BAA38
    /* AB2C0 800BAAC0 21804000 */   addu      $s0, $v0, $zero
  .L800BAAC4:
    /* AB2C4 800BAAC4 0D80053C */  lui        $a1, %hi(D_800D4E78)
    /* AB2C8 800BAAC8 784EA58C */  lw         $a1, %lo(D_800D4E78)($a1)
    /* AB2CC 800BAACC 0D80063C */  lui        $a2, %hi(D_800D4E7C)
    /* AB2D0 800BAAD0 7C4EC68C */  lw         $a2, %lo(D_800D4E7C)($a2)
    /* AB2D4 800BAAD4 0000A294 */  lhu        $v0, 0x0($a1)
    /* AB2D8 800BAAD8 0000C394 */  lhu        $v1, 0x0($a2)
    /* AB2DC 800BAADC 00000000 */  nop
    /* AB2E0 800BAAE0 24104300 */  and        $v0, $v0, $v1
    /* AB2E4 800BAAE4 16004010 */  beqz       $v0, .L800BAB40
    /* AB2E8 800BAAE8 00000000 */   nop
    /* AB2EC 800BAAEC 0D80023C */  lui        $v0, %hi(D_800D4E84)
    /* AB2F0 800BAAF0 844E4224 */  addiu      $v0, $v0, %lo(D_800D4E84)
    /* AB2F4 800BAAF4 0000438C */  lw         $v1, 0x0($v0)
    /* AB2F8 800BAAF8 00000000 */  nop
    /* AB2FC 800BAAFC 21206000 */  addu       $a0, $v1, $zero
    /* AB300 800BAB00 01006324 */  addiu      $v1, $v1, 0x1
    /* AB304 800BAB04 01088428 */  slti       $a0, $a0, 0x801
    /* AB308 800BAB08 0F008014 */  bnez       $a0, .L800BAB48
    /* AB30C 800BAB0C 000043AC */   sw        $v1, 0x0($v0)
    /* AB310 800BAB10 0180043C */  lui        $a0, %hi(D_800154AC)
    /* AB314 800BAB14 AC548424 */  addiu      $a0, $a0, %lo(D_800154AC)
    /* AB318 800BAB18 0000A594 */  lhu        $a1, 0x0($a1)
    /* AB31C 800BAB1C 0000C694 */  lhu        $a2, 0x0($a2)
    /* AB320 800BAB20 A6B5020C */  jal        func_800AD698
    /* AB324 800BAB24 00000000 */   nop
    /* AB328 800BAB28 0D80023C */  lui        $v0, %hi(D_800D4E78)
    /* AB32C 800BAB2C 784E428C */  lw         $v0, %lo(D_800D4E78)($v0)
    /* AB330 800BAB30 0D80013C */  lui        $at, %hi(D_800D4E84)
    /* AB334 800BAB34 844E20AC */  sw         $zero, %lo(D_800D4E84)($at)
    /* AB338 800BAB38 D2EA0208 */  j          .L800BAB48
    /* AB33C 800BAB3C 000040A4 */   sh        $zero, 0x0($v0)
  .L800BAB40:
    /* AB340 800BAB40 0D80013C */  lui        $at, %hi(D_800D4E84)
    /* AB344 800BAB44 844E20AC */  sw         $zero, %lo(D_800D4E84)($at)
  .L800BAB48:
    /* AB348 800BAB48 0D80013C */  lui        $at, %hi(D_800D3DEE)
    /* AB34C 800BAB4C 86EB020C */  jal        func_800BAE18
    /* AB350 800BAB50 EE3D20A4 */   sh        $zero, %lo(D_800D3DEE)($at)
    /* AB354 800BAB54 2400BF8F */  lw         $ra, 0x24($sp)
    /* AB358 800BAB58 2000B48F */  lw         $s4, 0x20($sp)
    /* AB35C 800BAB5C 1C00B38F */  lw         $s3, 0x1C($sp)
    /* AB360 800BAB60 1800B28F */  lw         $s2, 0x18($sp)
    /* AB364 800BAB64 1400B18F */  lw         $s1, 0x14($sp)
    /* AB368 800BAB68 1000B08F */  lw         $s0, 0x10($sp)
    /* AB36C 800BAB6C 0800E003 */  jr         $ra
    /* AB370 800BAB70 2800BD27 */   addiu     $sp, $sp, 0x28
endlabel func_800BA9A4
