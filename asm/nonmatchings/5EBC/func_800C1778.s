nonmatching func_800C1778, 0xbc

glabel func_800C1778
  alabel D_800C1778
    /* B1F78 800C1778 0D80023C */  lui        $v0, %hi(D_800D55DC)
    /* B1F7C 800C177C DC55428C */  lw         $v0, %lo(D_800D55DC)($v0)
    /* B1F80 800C1780 E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B1F84 800C1784 03004014 */  bnez       $v0, .L800C1794
    /* B1F88 800C1788 1000BFAF */   sw        $ra, 0x10($sp)
    /* B1F8C 800C178C 8407030C */  jal        func_800C1E10
    /* B1F90 800C1790 00000000 */   nop
  .L800C1794:
    /* B1F94 800C1794 0D80043C */  lui        $a0, %hi(D_800D558C)
    /* B1F98 800C1798 8C55848C */  lw         $a0, %lo(D_800D558C)($a0)
    /* B1F9C 800C179C 00000000 */  nop
    /* B1FA0 800C17A0 AA018294 */  lhu        $v0, 0x1AA($a0)
    /* B1FA4 800C17A4 00000000 */  nop
    /* B1FA8 800C17A8 CFFF4230 */  andi       $v0, $v0, 0xFFCF
    /* B1FAC 800C17AC AA0182A4 */  sh         $v0, 0x1AA($a0)
    /* B1FB0 800C17B0 AA018294 */  lhu        $v0, 0x1AA($a0)
    /* B1FB4 800C17B4 00000000 */  nop
    /* B1FB8 800C17B8 30004230 */  andi       $v0, $v0, 0x30
    /* B1FBC 800C17BC 0A004010 */  beqz       $v0, .L800C17E8
    /* B1FC0 800C17C0 21180000 */   addu      $v1, $zero, $zero
    /* B1FC4 800C17C4 01006324 */  addiu      $v1, $v1, 0x1
  .L800C17C8:
    /* B1FC8 800C17C8 010F622C */  sltiu      $v0, $v1, 0xF01
    /* B1FCC 800C17CC 06004010 */  beqz       $v0, .L800C17E8
    /* B1FD0 800C17D0 00000000 */   nop
    /* B1FD4 800C17D4 AA018294 */  lhu        $v0, 0x1AA($a0)
    /* B1FD8 800C17D8 00000000 */  nop
    /* B1FDC 800C17DC 30004230 */  andi       $v0, $v0, 0x30
    /* B1FE0 800C17E0 F9FF4014 */  bnez       $v0, .L800C17C8
    /* B1FE4 800C17E4 01006324 */   addiu     $v1, $v1, 0x1
  .L800C17E8:
    /* B1FE8 800C17E8 0D80023C */  lui        $v0, %hi(D_800D55C4)
    /* B1FEC 800C17EC C455428C */  lw         $v0, %lo(D_800D55C4)($v0)
    /* B1FF0 800C17F0 00000000 */  nop
    /* B1FF4 800C17F4 08004010 */  beqz       $v0, .L800C1818
    /* B1FF8 800C17F8 00F0043C */   lui       $a0, (0xF0000009 >> 16)
    /* B1FFC 800C17FC 0D80023C */  lui        $v0, %hi(D_800D55C4)
    /* B2000 800C1800 C455428C */  lw         $v0, %lo(D_800D55C4)($v0)
    /* B2004 800C1804 00000000 */  nop
    /* B2008 800C1808 09F84000 */  jalr       $v0
    /* B200C 800C180C 00000000 */   nop
    /* B2010 800C1810 09060308 */  j          .L800C1824
    /* B2014 800C1814 00000000 */   nop
  .L800C1818:
    /* B2018 800C1818 09008434 */  ori        $a0, $a0, (0xF0000009 & 0xFFFF)
    /* B201C 800C181C 9EDB020C */  jal        func_800B6E78
    /* B2020 800C1820 20000524 */   addiu     $a1, $zero, 0x20
  .L800C1824:
    /* B2024 800C1824 1000BF8F */  lw         $ra, 0x10($sp)
    /* B2028 800C1828 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B202C 800C182C 0800E003 */  jr         $ra
    /* B2030 800C1830 00000000 */   nop
endlabel func_800C1778
