nonmatching func_800C15B8, 0x1c0

glabel func_800C15B8
    /* B1DB8 800C15B8 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B1DBC 800C15BC 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B1DC0 800C15C0 0D80033C */  lui        $v1, %hi(D_800D55A4)
    /* B1DC4 800C15C4 A4556394 */  lhu        $v1, %lo(D_800D55A4)($v1)
    /* B1DC8 800C15C8 D8FFBD27 */  addiu      $sp, $sp, -0x28
    /* B1DCC 800C15CC 1400B1AF */  sw         $s1, 0x14($sp)
    /* B1DD0 800C15D0 2188A000 */  addu       $s1, $a1, $zero
    /* B1DD4 800C15D4 2000BFAF */  sw         $ra, 0x20($sp)
    /* B1DD8 800C15D8 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* B1DDC 800C15DC 1800B2AF */  sw         $s2, 0x18($sp)
    /* B1DE0 800C15E0 1000B0AF */  sw         $s0, 0x10($sp)
    /* B1DE4 800C15E4 AE014594 */  lhu        $a1, 0x1AE($v0)
    /* B1DE8 800C15E8 21908000 */  addu       $s2, $a0, $zero
    /* B1DEC 800C15EC A60143A4 */  sh         $v1, 0x1A6($v0)
    /* B1DF0 800C15F0 8407030C */  jal        func_800C1E10
    /* B1DF4 800C15F4 FF07B330 */   andi      $s3, $a1, 0x7FF
    /* B1DF8 800C15F8 39002012 */  beqz       $s1, .L800C16E0
    /* B1DFC 800C15FC 4100222E */   sltiu     $v0, $s1, 0x41
  .L800C1600:
    /* B1E00 800C1600 02004010 */  beqz       $v0, .L800C160C
    /* B1E04 800C1604 40001024 */   addiu     $s0, $zero, 0x40
    /* B1E08 800C1608 21802002 */  addu       $s0, $s1, $zero
  .L800C160C:
    /* B1E0C 800C160C 0A00001A */  blez       $s0, .L800C1638
    /* B1E10 800C1610 21180000 */   addu      $v1, $zero, $zero
    /* B1E14 800C1614 0D80043C */  lui        $a0, %hi(D_800D558C)
    /* B1E18 800C1618 8C55848C */  lw         $a0, %lo(D_800D558C)($a0)
  .L800C161C:
    /* B1E1C 800C161C 00004296 */  lhu        $v0, 0x0($s2)
    /* B1E20 800C1620 02005226 */  addiu      $s2, $s2, 0x2
    /* B1E24 800C1624 02006324 */  addiu      $v1, $v1, 0x2
    /* B1E28 800C1628 A80182A4 */  sh         $v0, 0x1A8($a0)
    /* B1E2C 800C162C 2A107000 */  slt        $v0, $v1, $s0
    /* B1E30 800C1630 FAFF4014 */  bnez       $v0, .L800C161C
    /* B1E34 800C1634 00000000 */   nop
  .L800C1638:
    /* B1E38 800C1638 0D80033C */  lui        $v1, %hi(D_800D558C)
    /* B1E3C 800C163C 8C55638C */  lw         $v1, %lo(D_800D558C)($v1)
    /* B1E40 800C1640 00000000 */  nop
    /* B1E44 800C1644 AA016494 */  lhu        $a0, 0x1AA($v1)
    /* B1E48 800C1648 00000000 */  nop
    /* B1E4C 800C164C CFFF8230 */  andi       $v0, $a0, 0xFFCF
    /* B1E50 800C1650 10004234 */  ori        $v0, $v0, 0x10
    /* B1E54 800C1654 8407030C */  jal        func_800C1E10
    /* B1E58 800C1658 AA0162A4 */   sh        $v0, 0x1AA($v1)
    /* B1E5C 800C165C 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B1E60 800C1660 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B1E64 800C1664 00000000 */  nop
    /* B1E68 800C1668 AE014294 */  lhu        $v0, 0x1AE($v0)
    /* B1E6C 800C166C 00000000 */  nop
    /* B1E70 800C1670 00044230 */  andi       $v0, $v0, 0x400
    /* B1E74 800C1674 14004010 */  beqz       $v0, .L800C16C8
    /* B1E78 800C1678 21180000 */   addu      $v1, $zero, $zero
    /* B1E7C 800C167C 01006324 */  addiu      $v1, $v1, 0x1
  .L800C1680:
    /* B1E80 800C1680 010F622C */  sltiu      $v0, $v1, 0xF01
    /* B1E84 800C1684 08004014 */  bnez       $v0, .L800C16A8
    /* B1E88 800C1688 00000000 */   nop
    /* B1E8C 800C168C 0180043C */  lui        $a0, %hi(D_8001551C)
    /* B1E90 800C1690 1C558424 */  addiu      $a0, $a0, %lo(D_8001551C)
    /* B1E94 800C1694 0180053C */  lui        $a1, %hi(D_8001553C)
    /* B1E98 800C1698 A6B5020C */  jal        func_800AD698
    /* B1E9C 800C169C 3C55A524 */   addiu     $a1, $a1, %lo(D_8001553C)
    /* B1EA0 800C16A0 B2050308 */  j          .L800C16C8
    /* B1EA4 800C16A4 00000000 */   nop
  .L800C16A8:
    /* B1EA8 800C16A8 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B1EAC 800C16AC 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B1EB0 800C16B0 00000000 */  nop
    /* B1EB4 800C16B4 AE014294 */  lhu        $v0, 0x1AE($v0)
    /* B1EB8 800C16B8 00000000 */  nop
    /* B1EBC 800C16BC 00044230 */  andi       $v0, $v0, 0x400
    /* B1EC0 800C16C0 EFFF4014 */  bnez       $v0, .L800C1680
    /* B1EC4 800C16C4 01006324 */   addiu     $v1, $v1, 0x1
  .L800C16C8:
    /* B1EC8 800C16C8 8407030C */  jal        func_800C1E10
    /* B1ECC 800C16CC 23883002 */   subu      $s1, $s1, $s0
    /* B1ED0 800C16D0 8407030C */  jal        func_800C1E10
    /* B1ED4 800C16D4 00000000 */   nop
    /* B1ED8 800C16D8 C9FF2016 */  bnez       $s1, .L800C1600
    /* B1EDC 800C16DC 4100222E */   sltiu     $v0, $s1, 0x41
  .L800C16E0:
    /* B1EE0 800C16E0 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B1EE4 800C16E4 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B1EE8 800C16E8 00000000 */  nop
    /* B1EEC 800C16EC AA014494 */  lhu        $a0, 0x1AA($v0)
    /* B1EF0 800C16F0 FFFF6532 */  andi       $a1, $s3, 0xFFFF
    /* B1EF4 800C16F4 CFFF8330 */  andi       $v1, $a0, 0xFFCF
    /* B1EF8 800C16F8 AA0143A4 */  sh         $v1, 0x1AA($v0)
    /* B1EFC 800C16FC AE014294 */  lhu        $v0, 0x1AE($v0)
    /* B1F00 800C1700 00000000 */  nop
    /* B1F04 800C1704 FF074230 */  andi       $v0, $v0, 0x7FF
    /* B1F08 800C1708 14004510 */  beq        $v0, $a1, .L800C175C
    /* B1F0C 800C170C 21180000 */   addu      $v1, $zero, $zero
    /* B1F10 800C1710 01006324 */  addiu      $v1, $v1, 0x1
  .L800C1714:
    /* B1F14 800C1714 010F622C */  sltiu      $v0, $v1, 0xF01
    /* B1F18 800C1718 08004014 */  bnez       $v0, .L800C173C
    /* B1F1C 800C171C 00000000 */   nop
    /* B1F20 800C1720 0180043C */  lui        $a0, %hi(D_8001551C)
    /* B1F24 800C1724 1C558424 */  addiu      $a0, $a0, %lo(D_8001551C)
    /* B1F28 800C1728 0180053C */  lui        $a1, %hi(D_80015550)
    /* B1F2C 800C172C A6B5020C */  jal        func_800AD698
    /* B1F30 800C1730 5055A524 */   addiu     $a1, $a1, %lo(D_80015550)
    /* B1F34 800C1734 D7050308 */  j          .L800C175C
    /* B1F38 800C1738 00000000 */   nop
  .L800C173C:
    /* B1F3C 800C173C 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B1F40 800C1740 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B1F44 800C1744 00000000 */  nop
    /* B1F48 800C1748 AE014294 */  lhu        $v0, 0x1AE($v0)
    /* B1F4C 800C174C 00000000 */  nop
    /* B1F50 800C1750 FF074230 */  andi       $v0, $v0, 0x7FF
    /* B1F54 800C1754 EFFF4514 */  bne        $v0, $a1, .L800C1714
    /* B1F58 800C1758 01006324 */   addiu     $v1, $v1, 0x1
  .L800C175C:
    /* B1F5C 800C175C 2000BF8F */  lw         $ra, 0x20($sp)
    /* B1F60 800C1760 1C00B38F */  lw         $s3, 0x1C($sp)
    /* B1F64 800C1764 1800B28F */  lw         $s2, 0x18($sp)
    /* B1F68 800C1768 1400B18F */  lw         $s1, 0x14($sp)
    /* B1F6C 800C176C 1000B08F */  lw         $s0, 0x10($sp)
    /* B1F70 800C1770 0800E003 */  jr         $ra
    /* B1F74 800C1774 2800BD27 */   addiu     $sp, $sp, 0x28
endlabel func_800C15B8
