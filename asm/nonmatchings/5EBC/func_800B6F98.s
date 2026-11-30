nonmatching func_800B6F98, 0x34

glabel func_800B6F98
    /* A7798 800B6F98 FF008430 */  andi       $a0, $a0, 0xFF
    /* A779C 800B6F9C 0700822C */  sltiu      $v0, $a0, 0x7
    /* A77A0 800B6FA0 06004010 */  beqz       $v0, .L800B6FBC
    /* A77A4 800B6FA4 80100400 */   sll       $v0, $a0, 2
    /* A77A8 800B6FA8 0D80013C */  lui        $at, %hi(D_800D39F4)
    /* A77AC 800B6FAC 21082200 */  addu       $at, $at, $v0
    /* A77B0 800B6FB0 F439228C */  lw         $v0, %lo(D_800D39F4)($at)
    /* A77B4 800B6FB4 F1DB0208 */  j          .L800B6FC4
    /* A77B8 800B6FB8 00000000 */   nop
  .L800B6FBC:
    /* A77BC 800B6FBC 0180023C */  lui        $v0, %hi(D_8001517C)
    /* A77C0 800B6FC0 7C514224 */  addiu      $v0, $v0, %lo(D_8001517C)
  .L800B6FC4:
    /* A77C4 800B6FC4 0800E003 */  jr         $ra
    /* A77C8 800B6FC8 00000000 */   nop
endlabel func_800B6F98
