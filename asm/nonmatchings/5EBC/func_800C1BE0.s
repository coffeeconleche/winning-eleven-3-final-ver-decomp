nonmatching func_800C1BE0, 0x64

glabel func_800C1BE0
    /* B23E0 800C1BE0 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* B23E4 800C1BE4 1400B1AF */  sw         $s1, 0x14($sp)
    /* B23E8 800C1BE8 21888000 */  addu       $s1, $a0, $zero
    /* B23EC 800C1BEC 1000B0AF */  sw         $s0, 0x10($sp)
    /* B23F0 800C1BF0 2180A000 */  addu       $s0, $a1, $zero
    /* B23F4 800C1BF4 0D80023C */  lui        $v0, %hi(D_800D55A4)
    /* B23F8 800C1BF8 A4554294 */  lhu        $v0, %lo(D_800D55A4)($v0)
    /* B23FC 800C1BFC 0D80053C */  lui        $a1, %hi(D_800D55B4)
    /* B2400 800C1C00 B455A58C */  lw         $a1, %lo(D_800D55B4)($a1)
    /* B2404 800C1C04 02000424 */  addiu      $a0, $zero, 0x2
    /* B2408 800C1C08 1800BFAF */  sw         $ra, 0x18($sp)
    /* B240C 800C1C0C 3706030C */  jal        func_800C18DC
    /* B2410 800C1C10 0428A200 */   sllv      $a1, $v0, $a1
    /* B2414 800C1C14 3706030C */  jal        func_800C18DC
    /* B2418 800C1C18 21200000 */   addu      $a0, $zero, $zero
    /* B241C 800C1C1C 03000424 */  addiu      $a0, $zero, 0x3
    /* B2420 800C1C20 21282002 */  addu       $a1, $s1, $zero
    /* B2424 800C1C24 3706030C */  jal        func_800C18DC
    /* B2428 800C1C28 21300002 */   addu      $a2, $s0, $zero
    /* B242C 800C1C2C 21100002 */  addu       $v0, $s0, $zero
    /* B2430 800C1C30 1800BF8F */  lw         $ra, 0x18($sp)
    /* B2434 800C1C34 1400B18F */  lw         $s1, 0x14($sp)
    /* B2438 800C1C38 1000B08F */  lw         $s0, 0x10($sp)
    /* B243C 800C1C3C 0800E003 */  jr         $ra
    /* B2440 800C1C40 2000BD27 */   addiu     $sp, $sp, 0x20
endlabel func_800C1BE0
