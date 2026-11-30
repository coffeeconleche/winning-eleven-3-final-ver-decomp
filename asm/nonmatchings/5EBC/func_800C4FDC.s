nonmatching func_800C4FDC, 0x7C

glabel func_800C4FDC
    /* B57DC 800C4FDC E8FFBD27 */  addiu      $sp, $sp, -0x18
    /* B57E0 800C4FE0 0100A230 */  andi       $v0, $a1, 0x1
    /* B57E4 800C4FE4 06004010 */  beqz       $v0, .L800C5000
    /* B57E8 800C4FE8 1000BFAF */   sw        $ra, 0x10($sp)
    /* B57EC 800C4FEC FFF7033C */  lui        $v1, (0xF7FFFFFF >> 16)
    /* B57F0 800C4FF0 0000828C */  lw         $v0, 0x0($a0)
    /* B57F4 800C4FF4 FFFF6334 */  ori        $v1, $v1, (0xF7FFFFFF & 0xFFFF)
    /* B57F8 800C4FF8 03140308 */  j          .L800C500C
    /* B57FC 800C4FFC 24104300 */   and       $v0, $v0, $v1
  .L800C5000:
    /* B5800 800C5000 0000828C */  lw         $v0, 0x0($a0)
    /* B5804 800C5004 0008033C */  lui        $v1, (0x8000000 >> 16)
    /* B5808 800C5008 25104300 */  or         $v0, $v0, $v1
  .L800C500C:
    /* B580C 800C500C 000082AC */  sw         $v0, 0x0($a0)
    /* B5810 800C5010 0200A230 */  andi       $v0, $a1, 0x2
    /* B5814 800C5014 04004010 */  beqz       $v0, .L800C5028
    /* B5818 800C5018 0002033C */   lui       $v1, (0x2000000 >> 16)
    /* B581C 800C501C 0000828C */  lw         $v0, 0x0($a0)
    /* B5820 800C5020 0E140308 */  j          .L800C5038
    /* B5824 800C5024 25104300 */   or        $v0, $v0, $v1
  .L800C5028:
    /* B5828 800C5028 FFFD033C */  lui        $v1, (0xFDFFFFFF >> 16)
    /* B582C 800C502C 0000828C */  lw         $v0, 0x0($a0)
    /* B5830 800C5030 FFFF6334 */  ori        $v1, $v1, (0xFDFFFFFF & 0xFFFF)
    /* B5834 800C5034 24104300 */  and        $v0, $v0, $v1
  .L800C5038:
    /* B5838 800C5038 000082AC */  sw         $v0, 0x0($a0)
    /* B583C 800C503C 00008594 */  lhu        $a1, 0x0($a0)
    /* B5840 800C5040 8A14030C */  jal        func_800C5228
    /* B5844 800C5044 00000000 */   nop
    /* B5848 800C5048 1000BF8F */  lw         $ra, 0x10($sp)
    /* B584C 800C504C 1800BD27 */  addiu      $sp, $sp, 0x18
    /* B5850 800C5050 0800E003 */  jr         $ra
    /* B5854 800C5054 00000000 */   nop
endlabel func_800C4FDC
