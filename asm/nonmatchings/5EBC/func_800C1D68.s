nonmatching func_800C1D68, 0x58

glabel func_800C1D68
    /* B2568 800C1D68 0D80053C */  lui        $a1, %hi(D_800D559C)
    /* B256C 800C1D6C 9C55A58C */  lw         $a1, %lo(D_800D559C)($a1)
    /* B2570 800C1D70 F8FF033C */  lui        $v1, (0xFFF8FFFF >> 16)
    /* B2574 800C1D74 0000A28C */  lw         $v0, 0x0($a1)
    /* B2578 800C1D78 FFFF6334 */  ori        $v1, $v1, (0xFFF8FFFF & 0xFFFF)
    /* B257C 800C1D7C 24104300 */  and        $v0, $v0, $v1
    /* B2580 800C1D80 07008010 */  beqz       $a0, .L800C1DA0
    /* B2584 800C1D84 0000A2AC */   sw        $v0, 0x0($a1)
    /* B2588 800C1D88 0D80023C */  lui        $v0, %hi(D_800D559C)
    /* B258C 800C1D8C 9C55428C */  lw         $v0, %lo(D_800D559C)($v0)
    /* B2590 800C1D90 00000000 */  nop
    /* B2594 800C1D94 0000438C */  lw         $v1, 0x0($v0)
    /* B2598 800C1D98 6D070308 */  j          .L800C1DB4
    /* B259C 800C1D9C 0300043C */   lui       $a0, (0x30000 >> 16)
  .L800C1DA0:
    /* B25A0 800C1DA0 0D80023C */  lui        $v0, %hi(D_800D559C)
    /* B25A4 800C1DA4 9C55428C */  lw         $v0, %lo(D_800D559C)($v0)
    /* B25A8 800C1DA8 00000000 */  nop
    /* B25AC 800C1DAC 0000438C */  lw         $v1, 0x0($v0)
    /* B25B0 800C1DB0 0500043C */  lui        $a0, (0x50000 >> 16)
  .L800C1DB4:
    /* B25B4 800C1DB4 25186400 */  or         $v1, $v1, $a0
    /* B25B8 800C1DB8 0800E003 */  jr         $ra
    /* B25BC 800C1DBC 000043AC */   sw        $v1, 0x0($v0)
endlabel func_800C1D68
