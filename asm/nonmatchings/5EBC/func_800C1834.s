nonmatching func_800C1834, 0xa8

glabel func_800C1834
    /* B2034 800C1834 0D80023C */  lui        $v0, %hi(D_800D558C)
    /* B2038 800C1838 8C55428C */  lw         $v0, %lo(D_800D558C)($v0)
    /* B203C 800C183C E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* B2040 800C1840 1400B1AF */  sw         $s1, 0x14($sp)
    /* B2044 800C1844 21888000 */  addu       $s1, $a0, $zero
    /* B2048 800C1848 1000B0AF */  sw         $s0, 0x10($sp)
    /* B204C 800C184C 1800BFAF */  sw         $ra, 0x18($sp)
    /* B2050 800C1850 A60145A4 */  sh         $a1, 0x1A6($v0)
    /* B2054 800C1854 8407030C */  jal        func_800C1E10
    /* B2058 800C1858 2180C000 */   addu      $s0, $a2, $zero
    /* B205C 800C185C 0D80033C */  lui        $v1, %hi(D_800D558C)
    /* B2060 800C1860 8C55638C */  lw         $v1, %lo(D_800D558C)($v1)
    /* B2064 800C1864 00000000 */  nop
    /* B2068 800C1868 AA016294 */  lhu        $v0, 0x1AA($v1)
    /* B206C 800C186C 00000000 */  nop
    /* B2070 800C1870 30004234 */  ori        $v0, $v0, 0x30
    /* B2074 800C1874 AA0162A4 */  sh         $v0, 0x1AA($v1)
    /* B2078 800C1878 8407030C */  jal        func_800C1E10
    /* B207C 800C187C 00841000 */   sll       $s0, $s0, 16
    /* B2080 800C1880 7A07030C */  jal        func_800C1DE8
    /* B2084 800C1884 00000000 */   nop
    /* B2088 800C1888 0001043C */  lui        $a0, (0x1000200 >> 16)
    /* B208C 800C188C 00028434 */  ori        $a0, $a0, (0x1000200 & 0xFFFF)
    /* B2090 800C1890 0D80023C */  lui        $v0, %hi(D_800D5590)
    /* B2094 800C1894 9055428C */  lw         $v0, %lo(D_800D5590)($v0)
    /* B2098 800C1898 00000000 */  nop
    /* B209C 800C189C 000051AC */  sw         $s1, 0x0($v0)
    /* B20A0 800C18A0 0D80023C */  lui        $v0, %hi(D_800D5594)
    /* B20A4 800C18A4 9455428C */  lw         $v0, %lo(D_800D5594)($v0)
    /* B20A8 800C18A8 10001036 */  ori        $s0, $s0, 0x10
    /* B20AC 800C18AC 000050AC */  sw         $s0, 0x0($v0)
    /* B20B0 800C18B0 0D80033C */  lui        $v1, %hi(D_800D5598)
    /* B20B4 800C18B4 9855638C */  lw         $v1, %lo(D_800D5598)($v1)
    /* B20B8 800C18B8 01000224 */  addiu      $v0, $zero, 0x1
    /* B20BC 800C18BC 0D80013C */  lui        $at, %hi(D_800D55DC)
    /* B20C0 800C18C0 DC5522AC */  sw         $v0, %lo(D_800D55DC)($at)
    /* B20C4 800C18C4 000064AC */  sw         $a0, 0x0($v1)
    /* B20C8 800C18C8 1800BF8F */  lw         $ra, 0x18($sp)
    /* B20CC 800C18CC 1400B18F */  lw         $s1, 0x14($sp)
    /* B20D0 800C18D0 1000B08F */  lw         $s0, 0x10($sp)
    /* B20D4 800C18D4 0800E003 */  jr         $ra
    /* B20D8 800C18D8 2000BD27 */   addiu     $sp, $sp, 0x20
endlabel func_800C1834
