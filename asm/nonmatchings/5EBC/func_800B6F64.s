nonmatching func_800B6F64, 0x34

glabel func_800B6F64
    /* A7764 800B6F64 FF008430 */  andi       $a0, $a0, 0xFF
    /* A7768 800B6F68 1C00822C */  sltiu      $v0, $a0, 0x1C
    /* A776C 800B6F6C 06004010 */  beqz       $v0, .L800B6F88
    /* A7770 800B6F70 80100400 */   sll       $v0, $a0, 2
    /* A7774 800B6F74 0D80013C */  lui        $at, %hi(D_800D3974)
    /* A7778 800B6F78 21082200 */  addu       $at, $at, $v0
    /* A777C 800B6F7C 7439228C */  lw         $v0, %lo(D_800D3974)($at)
    /* A7780 800B6F80 E4DB0208 */  j          .L800B6F90
    /* A7784 800B6F84 00000000 */   nop
  .L800B6F88:
    /* A7788 800B6F88 0180023C */  lui        $v0, %hi(D_8001517C)
    /* A778C 800B6F8C 7C514224 */  addiu      $v0, $v0, %lo(D_8001517C)
  .L800B6F90:
    /* A7790 800B6F90 0800E003 */  jr         $ra
    /* A7794 800B6F94 00000000 */   nop
endlabel func_800B6F64
