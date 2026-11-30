nonmatching func_800BB144, 0xAC

glabel func_800BB144
  alabel D_800BB144
    /* AB944 800BB144 21308000 */  addu       $a2, $a0, $zero
    /* AB948 800BB148 0D80033C */  lui        $v1, %hi(D_800D4EC8)
    /* AB94C 800BB14C C84E6324 */  addiu      $v1, $v1, %lo(D_800D4EC8)
    /* AB950 800BB150 80100600 */  sll        $v0, $a2, 2
    /* AB954 800BB154 21184300 */  addu       $v1, $v0, $v1
    /* AB958 800BB158 0000678C */  lw         $a3, 0x0($v1)
    /* AB95C 800BB15C 2120A000 */  addu       $a0, $a1, $zero
    /* AB960 800BB160 21008710 */  beq        $a0, $a3, .L800BB1E8
    /* AB964 800BB164 2110E000 */   addu      $v0, $a3, $zero
    /* AB968 800BB168 10008010 */  beqz       $a0, .L800BB1AC
    /* AB96C 800BB16C FF00023C */   lui       $v0, (0xFFFFFF >> 16)
    /* AB970 800BB170 0D80053C */  lui        $a1, %hi(D_800D4EC4)
    /* AB974 800BB174 C44EA58C */  lw         $a1, %lo(D_800D4EC4)($a1)
    /* AB978 800BB178 FFFF4234 */  ori        $v0, $v0, (0xFFFFFF & 0xFFFF)
    /* AB97C 800BB17C 000064AC */  sw         $a0, 0x0($v1)
    /* AB980 800BB180 0000A48C */  lw         $a0, 0x0($a1)
    /* AB984 800BB184 1000C324 */  addiu      $v1, $a2, 0x10
    /* AB988 800BB188 24208200 */  and        $a0, $a0, $v0
    /* AB98C 800BB18C 01000224 */  addiu      $v0, $zero, 0x1
    /* AB990 800BB190 04106200 */  sllv       $v0, $v0, $v1
    /* AB994 800BB194 8000033C */  lui        $v1, (0x800000 >> 16)
    /* AB998 800BB198 25104300 */  or         $v0, $v0, $v1
    /* AB99C 800BB19C 25208200 */  or         $a0, $a0, $v0
    /* AB9A0 800BB1A0 0000A4AC */  sw         $a0, 0x0($a1)
    /* AB9A4 800BB1A4 7AEC0208 */  j          .L800BB1E8
    /* AB9A8 800BB1A8 2110E000 */   addu      $v0, $a3, $zero
  .L800BB1AC:
    /* AB9AC 800BB1AC 0D80053C */  lui        $a1, %hi(D_800D4EC4)
    /* AB9B0 800BB1B0 C44EA58C */  lw         $a1, %lo(D_800D4EC4)($a1)
    /* AB9B4 800BB1B4 FFFF4234 */  ori        $v0, $v0, (0xFFFFFF & 0xFFFF)
    /* AB9B8 800BB1B8 000060AC */  sw         $zero, 0x0($v1)
    /* AB9BC 800BB1BC 0000A38C */  lw         $v1, 0x0($a1)
    /* AB9C0 800BB1C0 1000C424 */  addiu      $a0, $a2, 0x10
    /* AB9C4 800BB1C4 24186200 */  and        $v1, $v1, $v0
    /* AB9C8 800BB1C8 8000023C */  lui        $v0, (0x800000 >> 16)
    /* AB9CC 800BB1CC 25186200 */  or         $v1, $v1, $v0
    /* AB9D0 800BB1D0 01000224 */  addiu      $v0, $zero, 0x1
    /* AB9D4 800BB1D4 04108200 */  sllv       $v0, $v0, $a0
    /* AB9D8 800BB1D8 27100200 */  nor        $v0, $zero, $v0
    /* AB9DC 800BB1DC 24186200 */  and        $v1, $v1, $v0
    /* AB9E0 800BB1E0 0000A3AC */  sw         $v1, 0x0($a1)
    /* AB9E4 800BB1E4 2110E000 */  addu       $v0, $a3, $zero
  .L800BB1E8:
    /* AB9E8 800BB1E8 0800E003 */  jr         $ra
    /* AB9EC 800BB1EC 00000000 */   nop
endlabel func_800BB144
