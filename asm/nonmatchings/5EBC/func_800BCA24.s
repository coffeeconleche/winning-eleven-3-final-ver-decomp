nonmatching func_800BCA24, 0x48

glabel func_800BCA24
  alabel D_800BCA24
    /* AD224 800BCA24 0D80023C */  lui        $v0, %hi(D_800D4F60)
    /* AD228 800BCA28 604F428C */  lw         $v0, %lo(D_800D4F60)($v0)
    /* AD22C 800BCA2C E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* AD230 800BCA30 05004014 */  bnez       $v0, .L800BCA48
    /* AD234 800BCA34 1000BFAF */   sw        $ra, 0x10($sp)
    /* AD238 800BCA38 01000224 */  addiu      $v0, $zero, 0x1
    /* AD23C 800BCA3C 0D80013C */  lui        $at, %hi(D_800D4F60)
    /* AD240 800BCA40 97F20208 */  j          .L800BCA5C
    /* AD244 800BCA44 604F22AC */   sw        $v0, %lo(D_800D4F60)($at)
  .L800BCA48:
    /* AD248 800BCA48 0D80023C */  lui        $v0, %hi(D_800D4F54)
    /* AD24C 800BCA4C 544F428C */  lw         $v0, %lo(D_800D4F54)($v0)
    /* AD250 800BCA50 0D80013C */  lui        $at, %hi(D_800D4F60)
    /* AD254 800BCA54 09F84000 */  jalr       $v0
    /* AD258 800BCA58 604F20AC */   sw        $zero, %lo(D_800D4F60)($at)
  .L800BCA5C:
    /* AD25C 800BCA5C 1000BF8F */  lw         $ra, 0x10($sp)
    /* AD260 800BCA60 1800BD27 */  addiu      $sp, $sp, 0x18
    /* AD264 800BCA64 0800E003 */  jr         $ra
    /* AD268 800BCA68 00000000 */   nop
endlabel func_800BCA24
    /* AD26C 800BCA6C 00000000 */  nop
    /* AD270 800BCA70 00000000 */  nop
    /* AD274 800BCA74 00000000 */  nop
