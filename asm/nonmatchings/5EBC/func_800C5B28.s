nonmatching func_800C5B28, 0x10

glabel func_800C5B28
    /* B6328 800C5B28 01A0023C */  lui        $v0, %hi(D_A000DFAC)
    /* B632C 800C5B2C ACDF4224 */  addiu      $v0, $v0, %lo(D_A000DFAC)
    /* B6330 800C5B30 08004000 */  jr         $v0
    /* B6334 800C5B34 00000000 */   nop
endlabel func_800C5B28
.globl D_800C5B28
.set D_800C5B28,func_800C5B28
    /* B6338 800C5B38 00000000 */  nop
glabel D_800C5B3C
    /* B633C 800C5B3C 01A0083C */  lui        $t0, %hi(D_A000DF80)
    /* B6340 800C5B40 80DF0825 */  addiu      $t0, $t0, %lo(D_A000DF80)
    /* B6344 800C5B44 09F80001 */  jalr       $t0
    /* B6348 800C5B48 00000000 */   nop
endlabel D_800C5B3C
    /* B634C 800C5B4C 00000000 */  nop
