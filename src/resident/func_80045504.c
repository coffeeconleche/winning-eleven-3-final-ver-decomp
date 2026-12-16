#include "common.h"
/* Native 80045504: full code and sixteen dispatch tables, GCC 2.7.2 PSY-Q. */
#define S16R(p) ({ u32 bits = *(u16 *)(p); __asm__("" : "=r"(bits) : "0"(bits)); (s32)(s16)bits; })
#define B8R(p) ({ u32 bits = *(u8 *)(p); __asm__("" : "=r"(bits) : "0"(bits)); bits; })
#define B8V0(p) ({ register u32 bits __asm__("$2") = *(u8 *)(p); __asm__("" : "=r"(bits) : "0"(bits)); bits; })
#define SQ(v) ((u32)((long long)(v) * (v)))
#define DELTA8(a,b) ((s32)(((u32)(a) - (u32)(b)) & 0xFFU))
typedef struct Record {
    u8 pad_0[0x2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad_8[0x4];
    s32 unkC;
    u8 pad_10[0x16];
    s16 unk26;
    u8 pad_28[0x365];
    u8 unk38D;
    u16 unk38E;
    u8 unk390;
    u8 pad_391[0x1];
    u8 unk392;
    u8 pad_393[0x3];
    u8 unk396;
    u8 unk397;
    u8 unk398;
    u8 unk399;
    u8 unk39A;
    u8 pad_39B[0x5];
    u32 unk3A0;
    u8 unk3A4;
    u8 pad_3A5[0x5];
    u8 unk3AA;
    u8 unk3AB;
    u8 unk3AC;
    u8 pad_3AD[0x3];
    u8 unk3B0;
    u8 unk3B1;
    u8 unk3B2;
    u8 unk3B3;
    u8 pad_3B4[0xA];
    s16 unk3BE;
    u8 pad_3C0[0x2];
    s16 unk3C2;
    s16 unk3C4;
    s16 unk3C6;
    s16 unk3C8;
    u8 pad_3CA[0x2];
    s16 unk3CC;
    u8 pad_3CE[0x2];
    u8 unk3D0;
    u8 unk3D1;
    u8 pad_3D2[0x2];
    u16 unk3D4;
} Record;
extern void func_80031024(Record *), func_80031268(Record *), func_80046F8C(Record *), func_80054A1C(Record *);
extern s32 func_800434D4(Record *, u32), func_80045064(Record *, u32), func_80049398(Record *, u32, u32), func_80052E68(Record *), func_80053EB8(Record *), func_80054D2C(Record *), func_800551C8(Record *), func_80055700(Record *);
extern u32 func_800494C0(Record *), func_8004A114(Record *), func_8005B36C(s32,s32,s32,s32);
extern void func_800484F8(s32,s32,s32,s32), func_8005BA30(Record *,u32,u32), func_8005BA78(Record *,u32,u32);
extern u8 D_800C6B74[], D_8010C330[];
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
typedef union { u32 bits; s32 signed_word __attribute__((aligned(8))); } FieldWordView;
typedef char field_word_payload_is_four_bytes[(sizeof(((FieldWordView *)0)->bits) == 4) ? 1 : -1];
static __inline__ s32 read_field_word_view(const FieldWordView *view) {
    return view->signed_word;
}
#endif
s32 func_80045504(Record *arg0, u32 arg1) {
    register Record *actor __asm__("$17") = arg0;
    register u8 *scratch __asm__("$19");
    s32 temp_v0_24;
    register s32 temp_v1_17 __asm__("$3");
    s16 temp_v1_18;
    register s32 temp_v1_20 __asm__("$3");
    register s32 var_a0 __asm__("$4");
    register u32 var_v0_11 __asm__("$2");
    register u32 fraction_input __asm__("$3");
    register Record *first_arg __asm__("$4");
    register s32 first_return __asm__("$2");
    s32 branch208, branch234, branch335;
    s32 angle493_2;
    register u32 helper_direction __asm__("$2");
    s32 reverse42;
    register s32 reverse218 __asm__("$2");
    s32 reverse63, pass63, reverse74, pass74;
    register u32 x_sq59 __asm__("$5");
    register u32 z_sq59 __asm__("$3");
    register s32 x_actor59 __asm__("$2");
    register s32 x_other59 __asm__("$3");
    register s32 z_actor59 __asm__("$2");
    register s32 z_other59 __asm__("$3");
    register u32 x_sq63 __asm__("$5");
    register u32 z_sq63 __asm__("$3");
    register s32 x_actor63 __asm__("$2");
    register s32 x_other63 __asm__("$3");
    register s32 z_actor63 __asm__("$2");
    register s32 z_other63 __asm__("$3");
    register u32 scratch_coord __asm__("$3");
    register s32 actor_coord __asm__("$2");
    register s32 distance_delta __asm__("$2");
    register u32 distance_x_sq __asm__("$4");
    register u32 distance_z_sq __asm__("$3");
    register u32 final_distance __asm__("$2");
    register u32 owner __asm__("$3");
    register u32 side __asm__("$2");
    register u8 *indexed_scratch __asm__("$2");
    register s32 scratch_index __asm__("$2");
    register s32 ball_x __asm__("$4");
    register s32 ball_z __asm__("$5");
    register u32 pitch_x __asm__("$6");
    register u32 pitch_z __asm__("$7");
    s32 temp_a0;
    register s32 temp_a0_10 __asm__("$4");
    s32 temp_a0_12;
    s32 temp_a0_18;
    register u32 temp_s0_3 __asm__("$16");
    register s32 temp_s2 __asm__("$18");
    register s32 temp_s2_2 __asm__("$18");
    register s32 temp_s2_3 __asm__("$18");
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_12;
    s32 temp_v0_17;
    s32 temp_v0_18;
    s32 temp_v0_19;
    s32 temp_v0_21;
    s32 temp_v0_22;
    s32 temp_v0_23;
    s32 temp_v0_25;
    register u32 temp_v0_26 __asm__("$16");
    s32 temp_v0_27;
    s32 temp_v0_28;
    s32 temp_v0_29;
    s32 temp_v0_2;
    s32 temp_v0_30;
    s32 temp_v0_32;
    s32 temp_v0_33;
    s32 temp_v0_35;
    s32 temp_v0_37;
    s32 temp_v0_38;
    s32 temp_v0_4;
    register s32 temp_v0_5 __asm__("$2");
    register s32 temp_v0_6 __asm__("$2");
    register s32 temp_v0_7 __asm__("$2");
    register s32 temp_v0_8 __asm__("$2");
    s32 temp_v1_10;
    register u32 temp_v1_12 __asm__("$3");
    s32 temp_v1_14;
    register s32 temp_v1_15 __asm__("$3");
    register s32 temp_v1_16 __asm__("$3");
    s32 temp_v1_21;
    s32 temp_v1_23;
    s32 temp_v1_8;
    register u32 var_s0 __asm__("$16");
    s32 var_v0;
    register s32 var_v0_10 __asm__("$2");
    s32 var_v0_12;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    u32 temp_a1;
    register u32 temp_v0_31 __asm__("$2");
    u32 temp_v1;
    u32 temp_v1_19;
    u32 temp_v1_22;
    u32 temp_v1_2;
    u32 temp_v1_3;
    u32 temp_v1_4;
    u32 temp_v1_5;
    u32 temp_v1_6;
    u32 temp_v1_9;
    register u32 var_v0_8 __asm__("$2");
    register u32 var_v0_9 __asm__("$2");
    register s32 temp_a0_11 __asm__("$4");
    register s32 temp_a0_13 __asm__("$4");
    u8 temp_a0_16;
    register u32 temp_a0_17 __asm__("$4");
    u8 temp_a0_19;
    register u32 temp_a0_20 __asm__("$4");
    u8 temp_a0_2;
    u8 temp_a0_3;
    u8 temp_a0_4;
    register s32 temp_a0_5 __asm__("$4");
    register s32 temp_a0_8 __asm__("$4");
    register s32 temp_a0_9 __asm__("$4");
    u8 temp_a1_2;
    u8 temp_a1_3;
    register s32 temp_a1_4 __asm__("$5");
    register s32 temp_a1_5 __asm__("$5");
    register s32 temp_a1_6 __asm__("$5");
    register s32 temp_s0 __asm__("$16");
    register s32 temp_s0_2 __asm__("$16");
    register s32 temp_s0_4 __asm__("$16");
    register u8 temp_v0_11 __asm__("$18");
    register u8 temp_v0_13 __asm__("$18");
    u8 temp_v0_34;
    register u8 temp_v0_36 __asm__("$18");
    register u8 temp_v0_3 __asm__("$18");
    u8 temp_v0_9;
    u8 temp_v1_11;
    u8 temp_v1_24;
    register u8 temp_v1_7 __asm__("$3");
    register u32 var_s2 __asm__("$18");
    register u32 var_s2_2 __asm__("$18");
    register u32 var_s2_3 __asm__("$18");
    register u32 var_v0_13 __asm__("$2");
    register u32 var_v0_14 __asm__("$2");
    register u32 var_v0_4 __asm__("$2");
    register u8 var_v0_7 __asm__("$2");
    register u32 var_v1 __asm__("$3");
    register u32 var_v1_2 __asm__("$3");
    register Record *temp_a0_14 __asm__("$4");
    register Record *temp_a0_21 __asm__("$4");
    register Record *temp_a0_6 __asm__("$4");
    register Record *temp_a0_7 __asm__("$4");
    Record *temp_v0_14;
    Record *temp_v0_15;
    Record *temp_v0_16;
    Record *temp_v0_20;
    Record *temp_v1_13;

    __asm__("" : "=r"(actor) : "0"(actor));
    scratch = (u8 *)0x1F800000;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    temp_a1 = arg1 & 0xFF;
    first_return = temp_a1 < 0x15U;
    if (first_return == 0) {
        goto initialized_return_edge;
    }

    switch (temp_a1) {
    case 0: goto dispatch_block_148;
    case 1: goto dispatch_block_241;
    case 16: goto dispatch_block_355;
    case 15: goto dispatch_block_493;
    case 9: goto dispatch_block_553;
    case 2: goto dispatch_block_646;
    case 3: goto dispatch_block_679;
    case 4: goto dispatch_block_745;
    case 8: goto dispatch_block_752;
    case 20: goto dispatch_block_759;
    case 11: goto dispatch_block_823;
    case 7: goto dispatch_block_954;
    case 12: goto dispatch_block_1097;
    case 5: goto dispatch_block_1199;
    case 6: goto dispatch_block_1307;
    case 10: goto dispatch_block_1428;
    case 17: goto dispatch_block_1474;
    case 18: goto dispatch_block_1565;
    case 19: goto dispatch_block_1641;
    case 13:
    case 14: goto dispatch_block_1870;
    } /* jtbl_8001128C */
dispatch_block_148:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0 = var_s2 & 0xFF;
    if ((u32) (temp_v0 - 3) >= 0x28U) {
        goto block_4;
    }
    switch (temp_v0) {
    case 7: goto dispatch_block_155;
    case 11: goto dispatch_block_155;
    case 14: goto dispatch_block_155;
    case 16: goto dispatch_block_155;
    case 17: goto dispatch_block_155;
    case 18: goto dispatch_block_155;
    case 19: goto dispatch_block_155;
    case 20: goto dispatch_block_155;
    case 21: goto dispatch_block_155;
    case 22: goto dispatch_block_155;
    case 23: goto dispatch_block_155;
    case 24: goto dispatch_block_155;
    case 25: goto dispatch_block_155;
    case 26: goto dispatch_block_155;
    case 27: goto dispatch_block_155;
    case 28: goto dispatch_block_155;
    case 29: goto dispatch_block_155;
    case 40: goto dispatch_block_155;
    case 3: goto dispatch_block_1648;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 12: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 15: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_800112E4 */
dispatch_block_155:

block_4:
    if (actor->unk39A == 0) {
        goto block_6;
    }
    var_v0 = 0;
    if (actor->unk3D0 != 0) {
        return var_v0;
    }
block_6:
    scratch_index = *(u8 *)(scratch + 0x28C);
    __asm__("" : "=r"(scratch_index) : "0"(scratch_index));
    temp_a0 = scratch_index & 0xFF;
    var_v0 = 0;
    if (temp_a0 == 0) {
        return var_v0;
    }
    owner = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    temp_s0 = *(D_800C6B74 + temp_a0);
    __asm__("" : "=r"(temp_s0) : "0"(temp_s0));
    if (side != owner) {
        goto block_18;
    }
    temp_a0_2 = actor->unk3AA;
    temp_v1 = (temp_s0 - temp_a0_2) & 0xFF;
    if (temp_v1 < 0x81U) {
        goto block_11;
    }
    if (((temp_a0_2 - temp_s0) & 0xFF) >= 0x21) {
        goto block_12;
    }
    goto block_18;
block_11:
    if ((s32) temp_v1 < 0x21) {
        goto block_18;
    }
block_12:
    if (actor->unk39A == 0) {
        goto block_259;
    }
    first_arg = actor;
    __asm__("" : "=r"(first_arg) : "0"(first_arg));
    temp_s2 = temp_s0 & 0xFF;
    if ((u32) DELTA8(func_80049398(first_arg, temp_s2, 0x64000), temp_s0) < 0x81U) {
        goto block_16;
    }
    if (DELTA8(temp_s0, func_80049398(actor, temp_s2, 0x64000)) < 0x71) {
        goto block_259;
    }
    first_return = 1;
    __asm__("" : "=r"(first_return) : "0"(first_return));
    return first_return;
block_16:
    if (DELTA8(func_80049398(actor, temp_s2, 0x64000), temp_s0) >= 0x71) {
        goto return_one_edge;
    }
    goto block_259;
block_18:
    if (actor->unk39A != 0) {
        goto block_22;
    }
    if (*(u8 *)(scratch + 0x2A9) == 0) {
        goto block_22;
    }
    side = actor->unk398;
    __asm__("" : "=r"(side) : "0"(side));
    indexed_scratch = scratch + side;
    __asm__("" : "=r"(indexed_scratch) : "0"(indexed_scratch));
    if (*(indexed_scratch + 0x2CF) != 1) {
        goto block_22;
    }
    actor->unk3A4 = temp_s0;
    goto block_23;
block_22:
    actor->unk3A4 = (u8) actor->unk3AA;
block_23:
    func_8005BA30(actor, 0x26, 0xF);
    first_return = 1;
    __asm__("" : "=r"(first_return) : "0"(first_return));
    actor->unk396 = first_return;
    __asm__ volatile("" : : : "$3");
    actor->unk397 = 0U;
    goto block_143;
dispatch_block_241:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_2 = var_s2 & 0xFF;
    if ((u32) (temp_v0_2 - 3) >= 0x28U) {
        goto block_36;
    }
    switch (temp_v0_2) {
    case 3: goto dispatch_block_248;
    case 7: goto dispatch_block_284;
    case 11: goto dispatch_block_284;
    case 14: goto dispatch_block_284;
    case 16: goto dispatch_block_284;
    case 17: goto dispatch_block_284;
    case 18: goto dispatch_block_284;
    case 19: goto dispatch_block_284;
    case 20: goto dispatch_block_284;
    case 21: goto dispatch_block_284;
    case 22: goto dispatch_block_284;
    case 23: goto dispatch_block_284;
    case 24: goto dispatch_block_284;
    case 25: goto dispatch_block_284;
    case 26: goto dispatch_block_284;
    case 27: goto dispatch_block_284;
    case 28: goto dispatch_block_284;
    case 29: goto dispatch_block_284;
    case 40: goto dispatch_block_284;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 12: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 15: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011384 */
dispatch_block_248:
    temp_a1_2 = actor->unk3AB;
    temp_a0_3 = actor->unk3AA;
    temp_v1_2 = (temp_a1_2 - temp_a0_3) & 0xFF;
    if (temp_v1_2 < 0x81U) {
        goto block_28;
    }
    var_v0_2 = ((temp_a0_3 - temp_a1_2) & 0xFF) < 0x20;
    goto block_29;
block_28:
    var_v0_2 = (s32) temp_v1_2 < 0x20;
block_29:
    var_v0 = 0;
    if (var_v0_2 == 0) {
        return var_v0;
    }
    temp_a1_3 = actor->unk3AB;
    temp_a0_4 = actor->unk3A4;
    temp_v1_3 = (temp_a1_3 - temp_a0_4) & 0xFF;
    if (temp_v1_3 < 0x81U) {
        goto block_32;
    }
    var_v0_3 = ((temp_a0_4 - temp_a1_3) & 0xFF) < 0x20;
    goto block_33;
block_32:
    var_v0_3 = (s32) temp_v1_3 < 0x20;
block_33:
    var_v0 = 0;
    if (var_v0_3 == 0) {
        return var_v0;
    }
    if (actor->unk3A0 < 0x28U) {
        return 0;
    }
    actor->unk396 = var_s2;
    actor->unk397 = 0;
    return 1;
dispatch_block_284:

block_36:
    if (*(u8 *)(scratch + 0x28C) == 0) {
        goto block_48;
    }
    if (*(u8 *)(scratch + 0x2A9) != 0) {
        goto block_42;
    }
    if (S16R(scratch + 0x04E) < -0x120) {
        var_v0_4 = 4;
        goto block_288;
    }
    var_v0_5 = (*(Record **)(scratch + 0x2F4))->unkC;
    if (var_v0_5 >= 0) {
        goto block_41;
    }
    var_v0_5 = (s32)(0U - (u32)var_v0_5);
block_41:
    if (var_v0_5 >= 0x2E00) {
        var_v0_4 = 4;
        goto block_288;
    }
block_42:
    owner = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        return 0;
    }
    scratch_index = *(u8 *)(scratch + 0x28C);
    __asm__ volatile("" : "=r"(scratch_index) : "0"(scratch_index) : "memory");
    temp_a0_5 = actor->unk3AA;
    __asm__ volatile("" : "=r"(temp_a0_5) : "0"(temp_a0_5) : "memory");
    temp_a1_4 = *(D_800C6B74 + (scratch_index & 0xFF));
    temp_v1_4 = (temp_a1_4 - temp_a0_5) & 0xFF;
    if (temp_v1_4 < 0x81U) {
        goto block_46;
    }
    reverse42 = (temp_a0_5 - temp_a1_4) & 0xFF;
    __asm__("" : "=&r"(reverse42) : "0"(reverse42), "r"(temp_a0_5), "r"(temp_a1_4));
    if (reverse42 >= 0x10) {
        goto block_259;
    }
    first_return = 0;
    __asm__("" : "=r"(first_return) : "0"(first_return));
    return first_return;
block_46:
    if ((s32) temp_v1_4 < 0x10) {
        goto return_zero_edge;
    }
    goto block_259;
block_48:
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        goto state_three_constructor;
    }
    if (*(u8 *)(scratch + 0x2A8) != 0) {
        goto state_three_constructor;
    }
    goto state_two_constructor;
dispatch_block_355:
    temp_v0_3 = func_80045064(actor, 1);
    temp_v0_4 = temp_v0_3 & 0xFF;
    if ((u32) (temp_v0_4 - 3) >= 8U) {
        goto block_56;
    }
    switch (temp_v0_4) {
    case 3: goto dispatch_block_362;
    case 4: goto dispatch_block_369;
    case 5: goto dispatch_block_369;
    case 6: goto dispatch_block_369;
    case 8: goto dispatch_block_369;
    case 9: goto dispatch_block_369;
    case 10: goto dispatch_block_369;
    case 7: goto dispatch_block_380;
    } /* jtbl_80011424 */
dispatch_block_362:
    if (*(u8 *)(scratch + 0x2A9) != 0) {
        goto block_55;
    }
    actor->unk396 = 3U;
    __asm__ volatile("" : : "r"(actor) : "memory");
    var_v0_4 = 2;
    __asm__("" : "=r"(var_v0_4) : "0"(var_v0_4));
    actor->unk397 = var_v0_4;
    goto block_182;
dispatch_block_369:

block_55:
    (*(Record **)(scratch + 0x2F4))->unk3B0 = 0;
    actor->unk396 = temp_v0_3;
    __asm__ volatile("" : : "r"(actor) : "memory");
    actor->unk397 = 0U;
    goto block_182;
dispatch_block_380:
block_56:
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    if ((side & 0xFF) != owner) {
        goto block_58;
    }
    if (*(u8 *)(scratch + 0x2FC) == 0) {
        goto block_59;
    }
block_58:
    var_v0_4 = 1;
    __asm__("" : "=r"(var_v0_4) : "0"(var_v0_4));
    actor->unk397 = var_v0_4;
    goto block_182;
block_59:
    if (*(u8 *)(scratch + 0x28C) != 0) {
        goto block_63;
    }
    temp_a0_6 = *(Record **)(scratch + 0x2F4);
    __asm__ volatile("" : "=r"(temp_a0_6) : "0"(temp_a0_6) : "memory");
    x_actor59 = actor->unk2;
    __asm__ volatile("" : "=r"(x_actor59) : "0"(x_actor59) : "memory");
    x_other59 = temp_a0_6->unk2;
    __asm__ volatile("" : "=r"(x_other59) : "0"(x_other59) : "memory");
    temp_v0_5 = x_actor59 - x_other59;
    __asm__("" : "=r"(temp_v0_5) : "0"(temp_v0_5));
    x_sq59 = SQ(temp_v0_5);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : "=l"(x_sq59) : "0"(x_sq59));
#endif
    z_actor59 = actor->unk6;
    __asm__("" : "=r"(z_actor59) : "0"(z_actor59));
    z_other59 = temp_a0_6->unk6;
    __asm__ volatile("" : "=r"(z_other59) : "0"(z_other59) : "memory");
    temp_v0_6 = z_actor59 - z_other59;
    __asm__("" : "=r"(temp_v0_6) : "0"(temp_v0_6));
    z_sq59 = SQ(temp_v0_6);
    __asm__("" : : "r"(x_sq59), "r"(z_sq59));
    var_v0 = 0;
    if ((s32)(x_sq59 + z_sq59) > 0xC3FF) {
        return var_v0;
    }
    var_v0 = 0;
    if (temp_a0_6->unk4 < -0x73) {
        return var_v0;
    }
    {
        register Record *zero_peer __asm__("$3");
        helper_direction = actor->unk38D;
        zero_peer = *(Record **)(scratch + 0x2F4);
        *(u8 *)(scratch + 0x2A8) = helper_direction;
        helper_direction = 3;
        __asm__("" : "=r"(zero_peer), "=r"(helper_direction) : "0"(zero_peer), "1"(helper_direction));
        zero_peer->unk396 = helper_direction;
        actor->unk397 = helper_direction;
    }
    goto block_182;
block_63:
    if (actor->unk3D0 != 0) {
        goto block_79;
    }
    temp_a0_7 = *(Record **)(scratch + 0x2F4);
    __asm__ volatile("" : "=r"(temp_a0_7) : "0"(temp_a0_7) : "memory");
    x_actor63 = actor->unk2;
    __asm__ volatile("" : "=r"(x_actor63) : "0"(x_actor63) : "memory");
    x_other63 = temp_a0_7->unk2;
    __asm__ volatile("" : "=r"(x_other63) : "0"(x_other63) : "memory");
    temp_v0_7 = x_actor63 - x_other63;
    __asm__("" : "=r"(temp_v0_7) : "0"(temp_v0_7));
    x_sq63 = SQ(temp_v0_7);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : "=l"(x_sq63) : "0"(x_sq63));
#endif
    z_actor63 = actor->unk6;
    __asm__("" : "=r"(z_actor63) : "0"(z_actor63));
    z_other63 = temp_a0_7->unk6;
    __asm__ volatile("" : "=r"(z_other63) : "0"(z_other63) : "memory");
    temp_v0_8 = z_actor63 - z_other63;
    __asm__("" : "=r"(temp_v0_8) : "0"(temp_v0_8));
    z_sq63 = SQ(temp_v0_8);
    __asm__("" : : "r"(x_sq63), "r"(z_sq63));
    if ((s32)(x_sq63 + z_sq63) > 0xC3FF) {
        goto block_79;
    }
    temp_a1_5 = temp_a0_7->unk3A4;
    __asm__ volatile("" : "=r"(temp_a1_5) : "0"(temp_a1_5) : "memory");
    temp_a0_8 = actor->unk3AB;
    __asm__ volatile("" : "=r"(temp_a0_8) : "0"(temp_a0_8) : "memory");
    temp_v1_5 = (temp_a1_5 - temp_a0_8) & 0xFF;
    if (temp_v1_5 < 0x81U) {
        goto block_68;
    }
    reverse63 = (temp_a0_8 - temp_a1_5) & 0xFF;
    __asm__("" : "=&r"(reverse63) : "0"(reverse63), "r"(temp_a0_8), "r"(temp_a1_5));
    pass63 = reverse63 < 8;
    __asm__("" : "=r"(pass63) : "0"(pass63));
    if (!pass63) {
        goto block_79;
    }
    goto block_69;
block_68:
    if ((s32)temp_v1_5 >= 8) {
        goto block_79;
    }
block_69:
    if ((*(Record **)(scratch + 0x2F4))->unk4 < -0x73) {
        goto block_79;
    }
    scratch_index = *(u8 *)(scratch + 0x28C);
    __asm__ volatile("" : "=r"(scratch_index) : "0"(scratch_index) : "memory");
    temp_a0_9 = actor->unk3AA;
    __asm__ volatile("" : "=r"(temp_a0_9) : "0"(temp_a0_9) : "memory");
    temp_s0_2 = *(D_800C6B74 + (scratch_index & 0xFF));
    __asm__("" : "=r"(temp_s0_2) : "0"(temp_s0_2));
    temp_v1_6 = (temp_s0_2 - temp_a0_9) & 0xFF;
    if (temp_v1_6 < 0x81U) {
        goto block_73;
    }
    reverse74 = (temp_a0_9 - temp_s0_2) & 0xFF;
    __asm__("" : "=&r"(reverse74) : "0"(reverse74), "r"(temp_a0_9), "r"(temp_s0_2));
    pass74 = reverse74 < 0x10;
    __asm__("" : "=r"(pass74) : "0"(pass74));
    if (!pass74) {
        goto block_74;
    }
    goto block_79;
block_73:
    if ((s32) temp_v1_6 < 0x10) {
        goto block_79;
    }
block_74:
    first_arg = actor;
    __asm__("" : "=r"(first_arg) : "0"(first_arg));
    temp_s2_2 = temp_s0_2 & 0xFF;
    if ((u32) DELTA8(func_80049398(first_arg, temp_s2_2, 0x40000), temp_s0_2) < 0x81U) {
        goto block_77;
    }
    angle493_2 = func_80049398(actor, temp_s2_2, 0x40000);
    __asm__("" : "=r"(angle493_2) : "0"(angle493_2));
    angle493_2 = DELTA8(temp_s0_2, angle493_2);
    __asm__("" : : "r"(temp_s0_2));
    pass74 = angle493_2 < 0x61;
    __asm__("" : "=r"(pass74) : "0"(pass74));
    if (!pass74) {
        goto block_79;
    }
    goto block_78;
block_77:
    if (DELTA8(func_80049398(actor, temp_s2_2, 0x40000), temp_s0_2) >= 0x61) {
        goto block_79;
    }
block_78:
    temp_v0_9 = actor->unk38D;
    *(u8 *)(scratch + 0x2A9) = temp_v0_9;
    *(u8 *)(scratch + 0x2A8) = temp_v0_9;
    (*(Record **)(scratch + 0x2F4))->unk396 = 3;
    func_80046F8C(actor);
    return 0;
block_79:
    side = *(u8 *)(scratch + 0x2A9);
    __asm__("" : "=r"(side) : "0"(side));
    temp_a0_10 = side & 0xFF;
    var_v0 = 0;
    if (temp_a0_10 == 0) {
        return var_v0;
    }
    side = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    temp_v1_7 = actor->unk38D;
    if (temp_v1_7 == side) {
        goto block_83;
    }
    if (temp_v1_7 != temp_a0_10) {
        goto block_83;
    }
    var_v0 = 0;
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    if ((side & 0xFF) == owner) {
        return var_v0;
    }
block_83:
    actor->unk397 = 1U;
    actor->unk3AA = (u8) ((actor->unk3AA + 0x10) & 0x1E0);
    goto block_182;
dispatch_block_493:
    var_s2 = func_80045064(actor, 0);
    temp_v0_10 = var_s2 & 0xFF;
    if ((u32) (temp_v0_10 - 3) >= 0x28U) {
        goto block_88;
    }
    switch (temp_v0_10) {
    case 3: goto dispatch_block_500;
    case 5: goto dispatch_block_506;
    case 6: goto dispatch_block_506;
    case 7: goto dispatch_block_506;
    case 8: goto dispatch_block_506;
    case 9: goto dispatch_block_506;
    case 10: goto dispatch_block_506;
    case 11: goto dispatch_block_506;
    case 12: goto dispatch_block_506;
    case 14: goto dispatch_block_506;
    case 15: goto dispatch_block_506;
    case 16: goto dispatch_block_506;
    case 17: goto dispatch_block_506;
    case 18: goto dispatch_block_506;
    case 19: goto dispatch_block_506;
    case 20: goto dispatch_block_506;
    case 21: goto dispatch_block_506;
    case 22: goto dispatch_block_506;
    case 23: goto dispatch_block_506;
    case 24: goto dispatch_block_506;
    case 25: goto dispatch_block_506;
    case 26: goto dispatch_block_506;
    case 27: goto dispatch_block_506;
    case 28: goto dispatch_block_506;
    case 29: goto dispatch_block_506;
    case 40: goto dispatch_block_506;
    case 4: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011444 */
dispatch_block_500:
    side = *(u16 *)(scratch + 0x2B8);
    owner = 0x7FFF;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    var_v0 = 0;
    if ((s32)(s16)side != owner) {
        goto return_zero_edge;
    }
    goto block_334;
dispatch_block_506:

block_88:
    if (S16R(scratch + 0x04E) < -0x120) {
        goto block_92;
    }
    var_v0_6 = (*(Record **)(scratch + 0x2F4))->unkC;
    if (var_v0_6 >= 0) {
        goto block_91;
    }
    var_v0_6 = (s32)(0U - (u32)var_v0_6);
block_91:
    if (var_v0_6 < 0x2E00) {
        goto block_93;
    }
block_92:
    if (*(u8 *)(scratch + 0x2A9) == 0) {
        goto block_182;
    }
block_93:
    func_8005BA78(actor, 0x26, actor->unk390);
    actor->unk396 = 1U;
    actor->unk397 = 1U;
    return 1;
dispatch_block_553:
    if (actor->unk3D0 != 0) {
        goto block_96;
    }
    func_8004A114(actor);
block_96:
    temp_v0_11 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_12 = temp_v0_11 & 0xFF;
    if ((u32) (temp_v0_12 - 3) >= 0x28U) {
        goto block_101;
    }
    switch (temp_v0_12) {
    case 3: goto dispatch_block_565;
    case 4: goto dispatch_block_570;
    case 5: goto dispatch_block_570;
    case 6: goto dispatch_block_570;
    case 8: goto dispatch_block_570;
    case 9: goto dispatch_block_570;
    case 10: goto dispatch_block_570;
    case 12: goto dispatch_block_570;
    case 13: goto dispatch_block_570;
    case 15: goto dispatch_block_570;
    case 30: goto dispatch_block_570;
    case 31: goto dispatch_block_570;
    case 32: goto dispatch_block_570;
    case 33: goto dispatch_block_570;
    case 34: goto dispatch_block_570;
    case 35: goto dispatch_block_570;
    case 36: goto dispatch_block_570;
    case 37: goto dispatch_block_570;
    case 38: goto dispatch_block_570;
    case 39: goto dispatch_block_570;
    case 41: goto dispatch_block_570;
    case 42: goto dispatch_block_570;
    case 7: goto dispatch_block_595;
    case 11: goto dispatch_block_595;
    case 14: goto dispatch_block_595;
    case 16: goto dispatch_block_595;
    case 17: goto dispatch_block_595;
    case 18: goto dispatch_block_595;
    case 19: goto dispatch_block_595;
    case 20: goto dispatch_block_595;
    case 21: goto dispatch_block_595;
    case 22: goto dispatch_block_595;
    case 23: goto dispatch_block_595;
    case 24: goto dispatch_block_595;
    case 25: goto dispatch_block_595;
    case 26: goto dispatch_block_595;
    case 27: goto dispatch_block_595;
    case 28: goto dispatch_block_595;
    case 29: goto dispatch_block_595;
    case 40: goto dispatch_block_595;
    } /* jtbl_800114E4 */
dispatch_block_565:
    if (actor->unk38E != 0xD) {
        goto block_100;
    }
    actor->unk3A0 = 0U;
dispatch_block_570:

block_100:
    actor->unk396 = temp_v0_11;
    __asm__ volatile("" : : "r"(actor) : "memory");
    actor->unk397 = 0U;
    goto block_182;
dispatch_block_595:

block_101:
    if (func_80055700(actor) == 0) {
        goto block_106;
    }
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    if ((side & 0xFF) != owner) {
        var_v0_7 = 3;
        goto block_107;
    }
    if (*(u8 *)(scratch + 0x2FC) != 0) {
        var_v0_7 = 3;
        goto block_107;
    }
    if (actor->unk3D0 != 0) {
        goto block_108;
    }
    if (*(u8 *)(scratch + 0x28C) != 0) {
        goto block_108;
    }
block_106:
    var_v0_7 = 3;
block_107:
    actor->unk3B0 = 0U;
    goto block_110;
block_108:
    var_v0 = 0;
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__("" : "=r"(side) : "0"(side));
    if (side != owner) {
        return var_v0;
    }
    func_80054A1C(actor);
    var_v0_7 = 1;
block_110:
    __asm__("" : "=r"(var_v0_7) : "0"(var_v0_7));
    actor->unk397 = var_v0_7;
    goto block_182;
dispatch_block_646:
    temp_v0_13 = func_80045064(actor, 1);
    temp_v1_8 = temp_v0_13 & 0xFF;
    if (temp_v1_8 < 4) {
        goto block_116;
    }
    if (temp_v1_8 < 7) {
        goto block_115;
    }
    if (temp_v1_8 >= 0xB) {
        goto block_116;
    }
    if (temp_v1_8 < 8) {
        goto block_116;
    }
block_115:
    actor->unk3D1 = 2;
    actor->unk396 = temp_v0_13;
    actor->unk397 = 0U;
    actor->unk3A4 = (u8) actor->unk3AA;
    return 1;
block_116:
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    var_v0 = 1;
    if ((side & 0xFF) != owner) {
        goto block_118;
    }
    var_v0 = 1;
    if (*(u8 *)(scratch + 0x2FC) == 0) {
        goto block_182;
    }
block_118:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;
    goto block_339;
dispatch_block_679:
    first_return = func_80045064(actor, 1);
    temp_a1_6 = actor->unk3AB;
    __asm__("" : "=r"(temp_a1_6) : "0"(temp_a1_6));
    temp_a0_11 = actor->unk3AA;
    __asm__("" : "=r"(temp_a0_11) : "0"(temp_a0_11));
    __asm__("" : "=r"(first_return) : "0"(first_return), "r"(temp_a1_6), "r"(temp_a0_11));
    var_s2 = first_return;
    temp_v1_9 = (temp_a1_6 - temp_a0_11) & 0xFF;
    if (temp_v1_9 < 0x81U) {
        goto block_122;
    }
    reverse63 = (temp_a0_11 - temp_a1_6) & 0xFF;
    __asm__("" : "=&r"(reverse63) : "0"(reverse63), "r"(temp_a0_11), "r"(temp_a1_6));
    pass63 = reverse63 < 0x60;
    __asm__("" : "=r"(pass63) : "0"(pass63));
    var_s0 = 0xFF;
    if (!pass63) {
        goto block_126;
    }
    goto block_123;
block_122:
    var_s0 = 0xFF;
    if ((s32) temp_v1_9 >= 0x60) {
        goto block_126;
    }
block_123:
    temp_v0_14 = *(Record **)(scratch + 0x2F4);
    if ((u32) ((func_8005B36C(actor->unk2, actor->unk6, temp_v0_14->unk2, temp_v0_14->unk6) - actor->unk3AA) & 0xFF) < 0x81U) {
        goto block_125;
    }
    temp_v0_15 = *(Record **)(scratch + 0x2F4);
    helper_direction = func_8005B36C(actor->unk2, actor->unk6, temp_v0_15->unk2, temp_v0_15->unk6);
    owner = actor->unk3AA;
    __asm__("" : "=r"(owner), "=r"(helper_direction) : "0"(owner), "1"(helper_direction));
    var_s0 = owner - helper_direction;
    goto block_126;
block_125:
    temp_v0_16 = *(Record **)(scratch + 0x2F4);
    helper_direction = func_8005B36C(actor->unk2, actor->unk6, temp_v0_16->unk2, temp_v0_16->unk6);
    owner = actor->unk3AA;
    __asm__("" : "=r"(owner), "=r"(helper_direction) : "0"(owner), "1"(helper_direction));
    var_s0 = helper_direction - owner;
block_126:
    if (actor->unk3C6 != 0xFF) {
        var_v0_8 = var_s0 & 0xFF;
        goto block_134;
    }
    temp_v1_10 = var_s2 & 0xFF;
    if (temp_v1_10 < 3) {
        goto block_133;
    }
    if (temp_v1_10 < 7) {
        var_v0_9 = var_s0 & 0xFF;
        goto block_131;
    }
    if (temp_v1_10 >= 0xB) {
        goto block_133;
    }
    if (temp_v1_10 < 8) {
        goto block_133;
    }
    var_v0_9 = var_s0 & 0xFF;
block_131:
    __asm__("" : "=r"(var_v0_9) : "0"(var_v0_9));
    if (var_v0_9 < 9U) {
        goto block_334;
    }
    helper_direction = var_s2 & 0xFF;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    actor->unk3C6 = helper_direction;
block_133:
    if (actor->unk3C6 == 0xFF) {
        goto block_182;
    }
    var_v0_8 = var_s0 & 0xFF;
block_134:
    __asm__("" : "=r"(var_v0_8) : "0"(var_v0_8));
    if (var_v0_8 >= 9U) {
        goto block_182;
    }
    actor->unk397 = 0U;
    actor->unk396 = (u8) (u16) actor->unk3C6;
    return 1;
dispatch_block_745:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_17 = var_s2 & 0xFF;
    if ((u32) (temp_v0_17 - 4) >= 0x27U) {
        goto block_182;
    }
    switch (temp_v0_17) {
    case 7: goto dispatch_block_958;
    case 11: goto dispatch_block_958;
    case 14: goto dispatch_block_958;
    case 16: goto dispatch_block_958;
    case 17: goto dispatch_block_958;
    case 18: goto dispatch_block_958;
    case 19: goto dispatch_block_958;
    case 20: goto dispatch_block_958;
    case 21: goto dispatch_block_958;
    case 22: goto dispatch_block_958;
    case 23: goto dispatch_block_958;
    case 24: goto dispatch_block_958;
    case 25: goto dispatch_block_958;
    case 26: goto dispatch_block_958;
    case 27: goto dispatch_block_958;
    case 28: goto dispatch_block_958;
    case 29: goto dispatch_block_958;
    case 40: goto dispatch_block_958;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 12: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 15: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011584 */
dispatch_block_752:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_18 = var_s2 & 0xFF;
    if ((u32) (temp_v0_18 - 3) >= 0x28U) {
        goto block_182;
    }
    switch (temp_v0_18) {
    case 7: goto dispatch_block_958;
    case 11: goto dispatch_block_958;
    case 12: goto dispatch_block_958;
    case 14: goto dispatch_block_958;
    case 15: goto dispatch_block_958;
    case 16: goto dispatch_block_958;
    case 17: goto dispatch_block_958;
    case 18: goto dispatch_block_958;
    case 19: goto dispatch_block_958;
    case 20: goto dispatch_block_958;
    case 21: goto dispatch_block_958;
    case 22: goto dispatch_block_958;
    case 23: goto dispatch_block_958;
    case 24: goto dispatch_block_958;
    case 25: goto dispatch_block_958;
    case 26: goto dispatch_block_958;
    case 27: goto dispatch_block_958;
    case 28: goto dispatch_block_958;
    case 29: goto dispatch_block_958;
    case 40: goto dispatch_block_958;
    case 3: goto dispatch_block_1648;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011624 */
dispatch_block_759:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_19 = var_s2 & 0xFF;
    if ((u32) (temp_v0_19 - 3) >= 0x28U) {
        goto block_142;
    }
    switch (temp_v0_19) {
    case 7: goto dispatch_block_766;
    case 11: goto dispatch_block_766;
    case 12: goto dispatch_block_766;
    case 14: goto dispatch_block_766;
    case 15: goto dispatch_block_766;
    case 16: goto dispatch_block_766;
    case 17: goto dispatch_block_766;
    case 18: goto dispatch_block_766;
    case 19: goto dispatch_block_766;
    case 20: goto dispatch_block_766;
    case 21: goto dispatch_block_766;
    case 22: goto dispatch_block_766;
    case 23: goto dispatch_block_766;
    case 24: goto dispatch_block_766;
    case 25: goto dispatch_block_766;
    case 26: goto dispatch_block_766;
    case 27: goto dispatch_block_766;
    case 28: goto dispatch_block_766;
    case 29: goto dispatch_block_766;
    case 40: goto dispatch_block_766;
    case 3: goto dispatch_block_1648;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_800116C4 */
dispatch_block_766:

block_142:
    temp_v0_20 = *(Record **)(scratch + 0x2F4);
    first_return = func_800434D4(actor, func_8005B36C(actor->unk2, actor->unk6, temp_v0_20->unk2, temp_v0_20->unk6) & 0xFF);
    __asm__("" : "=r"(first_return) : "0"(first_return));
    if (first_return == 0) {
        goto block_144;
    }
block_143:
    __asm__ volatile("" : : : "$4");
    return 1;
block_144:
    owner = 1;
    __asm__("" : "=r"(owner) : "0"(owner));
    var_v0 = 1;
    if ((B8R(scratch + 0x29A) & 0xFF) != owner) {
        goto block_146;
    }
    var_v0 = 1;
    if (*(u8 *)(scratch + 0x2FC) == 0) {
        goto block_147;
    }
block_146:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_147:
    temp_a0_12 = B8R(scratch + 0x2A9) & 0xFF;
    var_v0 = 0;
    if (temp_a0_12 == 0) {
        return var_v0;
    }
    scratch_index = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(scratch_index) : "0"(scratch_index) : "memory");
    temp_v1_11 = actor->unk38D;
    if (temp_v1_11 == scratch_index) {
        goto block_150;
    }
    var_v0 = 0;
    if (temp_v1_11 == temp_a0_12) {
        return var_v0;
    }
block_150:
    var_v0 = 1;
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
dispatch_block_823:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_21 = var_s2 & 0xFF;
    if ((u32) (temp_v0_21 - 4) >= 0x27U) {
        goto block_153;
    }
    switch (temp_v0_21) {
    case 7: goto dispatch_block_830;
    case 11: goto dispatch_block_830;
    case 12: goto dispatch_block_830;
    case 14: goto dispatch_block_830;
    case 15: goto dispatch_block_830;
    case 16: goto dispatch_block_830;
    case 17: goto dispatch_block_830;
    case 18: goto dispatch_block_830;
    case 19: goto dispatch_block_830;
    case 20: goto dispatch_block_830;
    case 21: goto dispatch_block_830;
    case 22: goto dispatch_block_830;
    case 23: goto dispatch_block_830;
    case 24: goto dispatch_block_830;
    case 25: goto dispatch_block_830;
    case 26: goto dispatch_block_830;
    case 27: goto dispatch_block_830;
    case 28: goto dispatch_block_830;
    case 29: goto dispatch_block_830;
    case 40: goto dispatch_block_830;
    case 4: goto dispatch_block_1648;
    case 5: goto dispatch_block_1648;
    case 6: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 10: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011764 */
dispatch_block_830:

block_153:
    scratch_index = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(scratch_index) : "0"(scratch_index) : "memory");
    temp_a0_13 = actor->unk38D;
    var_v0 = 1;
    if (temp_a0_13 != scratch_index) {
        goto block_155;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_155:
    temp_v1_12 = B8V0(scratch + 0x2A9) & 0xFF;
    if (temp_a0_13 == temp_v1_12) {
        first_return = 1;
        goto block_301;
    }
    side = actor->unk398;
    __asm__("" : "=r"(side) : "0"(side));
    indexed_scratch = scratch + side;
    __asm__("" : "=r"(indexed_scratch) : "0"(indexed_scratch));
    if (*(indexed_scratch + 0x2CF) != 0) {
        goto block_158;
    }
    var_v0 = 1;
    if (temp_v1_12 != 0) {
        goto block_162;
    }
block_158:
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    var_v0 = 1;
    if ((side & 0xFF) != owner) {
        goto block_162;
    }
    var_v0 = 1;
    if (*(u8 *)(scratch + 0x2FC) != 0) {
        goto block_162;
    }
    temp_v1_13 = (Record *)(scratch + actor->unk399 * 2);
    if (temp_a0_13 == *((u8 *)temp_v1_13 + 0x31E)) {
        goto block_163;
    }
    var_v0 = 1;
    if (temp_a0_13 == *((u8 *)temp_v1_13 + 0x31F)) {
        goto block_163;
    }
block_162:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_163:
    if (actor->unk39A == 2) {
        goto block_173;
    }
    if (func_80055700(actor) != 0) {
        goto block_168;
    }
    var_v0 = 0;
    if (func_800551C8(actor) != 0) {
        return var_v0;
    }
    temp_a0_14 = *(Record **)(scratch + 0x2F4);
    __asm__ volatile("" : "=r"(temp_a0_14) : "0"(temp_a0_14) : "memory");
    x_actor59 = actor->unk2;
    __asm__ volatile("" : "=r"(x_actor59) : "0"(x_actor59) : "memory");
    x_other59 = temp_a0_14->unk2;
    __asm__ volatile("" : "=r"(x_other59) : "0"(x_other59) : "memory");
    temp_v0_5 = x_actor59 - x_other59;
    __asm__("" : "=r"(temp_v0_5) : "0"(temp_v0_5));
    x_sq59 = SQ(temp_v0_5);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : "=l"(x_sq59) : "0"(x_sq59));
#endif
    z_actor59 = actor->unk6;
    __asm__("" : "=r"(z_actor59) : "0"(z_actor59));
    z_other59 = temp_a0_14->unk6;
    __asm__ volatile("" : "=r"(z_other59) : "0"(z_other59) : "memory");
    temp_v0_6 = z_actor59 - z_other59;
    __asm__("" : "=r"(temp_v0_6) : "0"(temp_v0_6));
    z_sq59 = SQ(temp_v0_6);
    __asm__("" : : "r"(x_sq59), "r"(z_sq59));
    var_v0 = 1;
    if ((s32)(x_sq59 + z_sq59) <= 0x100000) {
        goto block_171;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_168:
    if (actor->unk39A != 0) {
        goto block_171;
    }
    var_v0 = 1;
    if (actor->unk3B0 != 0) {
        goto block_171;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_171:
    var_v0 = 1;
    if (func_80053EB8(actor) & 0xFF) {
        goto block_173;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_173:
    temp_v0_24 = (*(Record **)(scratch + 0x2F4))->unk2;
    if (actor->unk399 == 0) {
        goto block_176;
    }
    if (-temp_v0_24 >= -0x1BE1) {
        goto block_177;
    }
    return 0;
block_176:
    var_v0 = 0;
    if (temp_v0_24 < -0x1BE1) {
        return var_v0;
    }
block_177:
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk3B1;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    var_v0 = 1;
    if (side != owner) {
        goto block_180;
    }
    var_v0 = 0;
    if (actor->unk3B0 != 0) {
        return var_v0;
    }
    var_v0 = 1;
block_180:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
dispatch_block_954:
    if (actor->unk396 == 0xB) {
        goto block_183;
    }
dispatch_block_958:

block_182:
    __asm__ volatile("" : : "r"(scratch));
    goto return_zero_edge;
block_183:
    if (*(u32 *)(scratch + 0x2B0) == 1) {
        goto block_186;
    }
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    var_v0 = 1;
    if (side == owner) {
        goto block_186;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;
    __asm__ volatile("" : : : "$4");
    actor->unk3D1 = 0;

    goto block_339;
    {
    register u32 temp_a0_15 __asm__("$4");
    register u32 temp_a1_7 __asm__("$5");
    s32 reverse186, pass186;
block_186:
    if (actor->unk3CC == 0xFF) {
        goto block_199;
    }
    ball_x = actor->unk2;
    __asm__ volatile("" : "=r"(ball_x) : "0"(ball_x) : "memory");
    pitch_x = *(u16 *)(scratch + 0x036);
    __asm__ volatile("" : "=r"(pitch_x) : "0"(pitch_x) : "memory");
    ball_z = actor->unk6;
    __asm__ volatile("" : "=r"(ball_z) : "0"(ball_z) : "memory");
    pitch_z = *(u16 *)(scratch + 0x066);
    __asm__("" : "=r"(pitch_z) : "0"(pitch_z));
    temp_s0_3 = func_8005B36C(ball_x, ball_z, (s32)(s16)pitch_x, (s32)(s16)pitch_z);
    __asm__("" : "=r"(temp_s0_3) : "0"(temp_s0_3));
    temp_a1_7 = (*(Record **)(scratch + 0x2F4))->unk3A4;
    temp_v1_14 = actor->unk399 << 7;
    helper_direction = (u32)temp_v1_14 - temp_a1_7;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    temp_a0_15 = helper_direction & 0xFF;
    __asm__("" : : "r"(temp_a0_15), "r"(temp_a1_7));
    if (temp_a0_15 < 0x81U) {
        goto block_190;
    }
    reverse186 = (temp_a1_7 - temp_v1_14) & 0xFF;
    __asm__("" : "=&r"(reverse186) : "0"(reverse186), "r"(temp_a1_7), "r"(temp_v1_14));
    pass186 = reverse186 < 0x31;
    __asm__("" : "=r"(pass186) : "0"(pass186));
    if (!pass186) {
        goto block_193;
    }
    goto block_191;
block_190:
    if ((s32) temp_a0_15 >= 0x31) {
        goto block_193;
    }
    __asm__("" : : "r"(temp_a0_15));
block_191:
    temp_a0_16 = actor->unk3AA;
    temp_v1_15 = temp_s0_3 - temp_a0_16;
    __asm__("" : "=r"(temp_v1_15) : "0"(temp_v1_15));
    if ((u32) (temp_v1_15 & 0xFF) < 0x81U) {
        var_v0_10 = temp_v1_15;
        goto block_195;
    }
    var_v0_10 = temp_a0_16 - temp_s0_3;
    goto block_195;
block_193:
    helper_direction = temp_s0_3 - (*(Record **)(scratch + 0x2F4))->unk3A4;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    temp_v1_16 = (u32)helper_direction - 0x80U;
    __asm__("" : "=r"(temp_v1_16) : "0"(temp_v1_16));
    if ((u32) (temp_v1_16 & 0xFF) < 0x81U) {
        var_v0_10 = temp_v1_16;
        goto block_195;
    }
    var_v0_10 = (s32)(0U - (u32)temp_v1_16);
block_195:
    __asm__("" : "=r"(var_v0_10) : "0"(var_v0_10));
    temp_s0_3 = var_v0_10;
    __asm__("" : "=r"(temp_s0_3) : "0"(temp_s0_3));
    if ((u32) (temp_s0_3 & 0xFF) >= 0x21U) {
        goto block_198;
    }
    helper_direction = 4;
    __asm__("" : : "r"(helper_direction), "r"(temp_s0_3));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        FieldWordView field_view_17 __attribute__((aligned(8)));
        field_view_17.signed_word = actor->unk3CC;
        temp_v1_17 = read_field_word_view(&field_view_17);
        __asm__ volatile("" : "=m"(field_view_17.bits));
    }
#else
    temp_v1_17 = actor->unk3CC;
#endif
    __asm__ volatile("" : : "r"((s32)temp_v1_17) : "memory");
    if (temp_v1_17 == helper_direction) {
        goto block_225;
    }
    var_a0 = temp_v1_17;
    __asm__("" : "=r"(var_a0) : "0"(var_a0));
    goto block_276;
    }
block_198:
    var_s2_2 = 0xFF;
    goto block_200;
block_199:
    var_s2_2 = func_80045064(actor, 1);
block_200:
    __asm__("" : "=r"(var_s2_2) : "0"(var_s2_2));
    temp_v0_25 = var_s2_2 & 0xFF;
    if ((u32) (temp_v0_25 - 4) >= 7U) {
        goto block_206;
    }
    switch (temp_v0_25) {
    case 4: goto dispatch_block_1065;
    case 5: goto dispatch_block_1067;
    case 6: goto dispatch_block_1067;
    case 8: goto dispatch_block_1067;
    case 9: goto dispatch_block_1067;
    case 10: goto dispatch_block_1067;
    case 7: goto dispatch_block_1082;
    } /* jtbl_80011804 */
dispatch_block_1065:
    actor->unk3C6 = 4;
dispatch_block_1067:

    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side == owner) {
        var_v0_11 = var_s2_2 & 0xFF;
        goto block_231;
    }
    var_v0 = 0;
    if (S16R(scratch + 0x31C) < 8) {
        return var_v0;
    }
    var_v0_11 = var_s2_2 & 0xFF;
    goto block_231;
dispatch_block_1082:
block_206:
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        goto block_208;
    }
    func_80031024(actor);
    return 1;
block_208:
    branch208 = func_80052E68(actor);
    var_v0 = 1;
    __asm__("" : "=r"(branch208) : "0"(branch208));
    if (!(branch208 & 0xFF)) {
        goto block_182;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;
    __asm__ volatile("" : : : "$5");
    actor->unk3D1 = 0;

    goto block_339;
dispatch_block_1097:
    if (*(u32 *)(scratch + 0x2B0) == 1) {
        goto block_213;
    }
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    var_v0 = 1;
    if (side == owner) {
        goto block_213;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;
    __asm__ volatile("" : : : "$6");
    actor->unk3D1 = 0;

    goto block_339;
block_213:
    side = actor->unk399;
    temp_v1_18 = actor->unk2;
    __asm__("" : : "r"((s32)temp_v1_18), "r"(side));
    if (side == 0) {
        goto block_216;
    }
    var_v0 = 1;
    if (-temp_v1_18 >= 0x32A0) {
        goto block_217;
    }
    goto block_218;
block_216:
    var_v0 = 1;
    if (temp_v1_18 < 0x32A0) {
        goto block_218;
    }
block_217:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_218:
    if (actor->unk3CC == 0xFF) {
        goto block_226;
    }
    ball_x = actor->unk2;
    __asm__ volatile("" : "=r"(ball_x) : "0"(ball_x) : "memory");
    pitch_x = *(u16 *)(scratch + 0x036);
    __asm__ volatile("" : "=r"(pitch_x) : "0"(pitch_x) : "memory");
    ball_z = actor->unk6;
    __asm__ volatile("" : "=r"(ball_z) : "0"(ball_z) : "memory");
    pitch_z = *(u16 *)(scratch + 0x066);
    __asm__ volatile("" : "=r"(pitch_z) : "0"(pitch_z) : "memory");
    temp_v0_26 = func_8005B36C(ball_x, ball_z, (s16)pitch_x, (s16)pitch_z);
    temp_a0_17 = actor->unk3AA;
    temp_v1_19 = (temp_v0_26 - temp_a0_17) & 0xFF;
    if (temp_v1_19 < 0x81U) {
        goto block_222;
    }
    reverse218 = (temp_a0_17 - temp_v0_26) & 0xFF;
    __asm__("" : "=&r"(reverse218) : "0"(reverse218), "r"(temp_a0_17), "r"(temp_v0_26));
    helper_direction = reverse218 < 0x10;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    var_s2_3 = 0xFF;
    if (helper_direction) {
        goto block_223;
    }
    goto block_227;
block_222:
    var_s2_3 = 0xFF;
    if ((s32) temp_v1_19 >= 0x10) {
        goto block_227;
    }
    __asm__("" : : "r"(temp_v1_19));
block_223:
    var_s2_3 = 0xFF;
    if (actor->unk3D0 != 0) {
        goto block_227;
    }
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        FieldWordView field_view_20 __attribute__((aligned(8)));
        field_view_20.signed_word = actor->unk3CC;
        temp_v1_20 = read_field_word_view(&field_view_20);
        __asm__ volatile("" : "=m"(field_view_20.bits));
    }
#else
    temp_v1_20 = actor->unk3CC;
#endif
    helper_direction = 4;
    __asm__ volatile("" : : "r"((s32)temp_v1_20), "r"(helper_direction) : "memory");
    if (temp_v1_20 != helper_direction) {
        var_a0 = temp_v1_20;
        goto block_275;
    }
block_225:
    actor->unk3D1 = 2;
    actor->unk396 = 4U;
    actor->unk3C2 = 0;
    actor->unk3B0 = 0U;
    actor->unk3B1 = 0U;
    actor->unk3B0 = 0U;
    actor->unk397 = 1U;
    return 1;
block_226:
    var_s2_3 = func_80045064(actor, 1);
block_227:
    __asm__ volatile("" : : "r"(var_s2_3));
    temp_v0_27 = var_s2_3 & 0xFF;
    if ((u32) (temp_v0_27 - 4) >= 7U) {
        goto block_232;
    }
    switch (temp_v0_27) {
    case 4: goto dispatch_block_1173;
    case 5: goto dispatch_block_1175;
    case 6: goto dispatch_block_1175;
    case 8: goto dispatch_block_1175;
    case 9: goto dispatch_block_1175;
    case 10: goto dispatch_block_1175;
    case 7: goto dispatch_block_1184;
    } /* jtbl_80011824 */
dispatch_block_1173:
    actor->unk3C6 = 4;
dispatch_block_1175:

    var_v0_11 = var_s2_3 & 0xFF;
block_231:
    __asm__("" : "=r"(var_v0_11) : "0"(var_v0_11));
    actor->unk3CC = var_v0_11;
    goto block_143;
dispatch_block_1184:
block_232:
    owner = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        goto block_234;
    }
    func_80031268(actor);
    return 1;
block_234:
    branch234 = func_80052E68(actor);
    var_v0 = 1;
    if (!(branch234 & 0xFF)) {
        goto block_182;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;
    actor->unk3D1 = 0;

    goto block_339;
dispatch_block_1199:
    var_s2 = func_80045064(actor, 1);
    temp_v1_21 = var_s2 & 0xFF;
    if (temp_v1_21 < 4) {
        goto block_240;
    }
    if (temp_v1_21 < 7) {
        goto block_334;
    }
    if (temp_v1_21 >= 0xB) {
        goto block_240;
    }
    if (temp_v1_21 >= 8) {
        goto block_334;
    }
block_240:
    var_v0 = 0;
    if (actor->unk3D0 != 0) {
        return var_v0;
    }
    func_800484F8(actor->unk2, actor->unk6, 0x30, 0);
    var_v0 = 0;
    if ((*(Record **)(scratch + 0x2F4))->unk3BE < -0x74) {
        return var_v0;
    }
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        goto block_245;
    }
    if (*(u8 *)(scratch + 0x2A8) != 0) {
        goto block_245;
    }
    helper_direction = 0x50;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    actor->unk397 = helper_direction;
    goto block_182;
block_245:
    if (actor->unk39A == 0) {
        goto block_247;
    }
    func_8005BA30(actor, 0x34, 0xF);
    var_v0 = 1;
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_247:
    scratch_index = *(u8 *)(scratch + 0x28C);
    __asm__("" : "=r"(scratch_index) : "0"(scratch_index));
    temp_a0_18 = scratch_index & 0xFF;
    if (temp_a0_18 == 0) {
        goto block_261;
    }
    owner = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    temp_s0_4 = *(D_800C6B74 + temp_a0_18);
    __asm__("" : "=r"(temp_s0_4) : "0"(temp_s0_4));
    if (side != owner) {
        goto block_260;
    }
    temp_a0_19 = actor->unk3AA;
    temp_v1_22 = (temp_s0_4 - temp_a0_19) & 0xFF;
    if (temp_v1_22 < 0x81U) {
        goto block_252;
    }
    if (((temp_a0_19 - temp_s0_4) & 0xFF) >= 0x21) {
        goto block_253;
    }
    goto block_260;
block_252:
    if ((s32) temp_v1_22 < 0x21) {
        goto block_260;
    }
block_253:
    if (actor->unk39A == 0) {
        goto block_258;
    }
    first_arg = actor;
    __asm__("" : "=r"(first_arg) : "0"(first_arg));
    temp_s2_3 = temp_s0_4 & 0xFF;
    if ((u32) DELTA8(func_80049398(first_arg, temp_s2_3, 0x64000), temp_s0_4) < 0x81U) {
        goto block_257;
    }
    if (DELTA8(temp_s0_4, func_80049398(actor, temp_s2_3, 0x64000)) < 0x71) {
        goto block_258;
    }
    goto block_260;
block_257:
    if (DELTA8(func_80049398(actor, temp_s2_3, 0x64000), temp_s0_4) >= 0x71) {
        goto block_260;
    }
block_258:
    actor->unk3A0 = 0U;
block_259:
    func_80046F8C(actor);
    return 1;
block_260:
    *(u8 *)(scratch + 0x332) = 1;
    func_8005BA30(actor, 0x34, 0xF);
    actor->unk396 = 1U;
    actor->unk397 = 0U;
    return 1;
block_261:
    var_v0 = 0;
    if (actor->unk390 != 8) {
        return var_v0;
    }
    var_v0_12 = (*(Record **)(scratch + 0x2F4))->unkC;
    if (var_v0_12 >= 0) {
        goto block_264;
    }
    var_v0_12 = (s32)(0U - (u32)var_v0_12);
block_264:
    if (var_v0_12 >= 0x8A0) {
        goto block_182;
    }
    *(u8 *)(scratch + 0x332) = 1;
    actor->unk396 = 0U;
    actor->unk397 = 0U;
    return 1;
dispatch_block_1307:
    var_s2 = func_80045064(actor, 1);
    temp_v0_28 = var_s2 & 0xFF;
    if ((u32) (temp_v0_28 - 4) >= 0x27U) {
        goto block_270;
    }
    switch (temp_v0_28) {
    case 10: goto dispatch_block_1314;
    case 4: goto dispatch_block_1316;
    case 5: goto dispatch_block_1316;
    case 6: goto dispatch_block_1316;
    case 8: goto dispatch_block_1316;
    case 9: goto dispatch_block_1316;
    case 7: goto dispatch_block_1322;
    case 11: goto dispatch_block_1322;
    case 12: goto dispatch_block_1322;
    case 14: goto dispatch_block_1322;
    case 15: goto dispatch_block_1322;
    case 16: goto dispatch_block_1322;
    case 17: goto dispatch_block_1322;
    case 18: goto dispatch_block_1322;
    case 19: goto dispatch_block_1322;
    case 20: goto dispatch_block_1322;
    case 21: goto dispatch_block_1322;
    case 22: goto dispatch_block_1322;
    case 23: goto dispatch_block_1322;
    case 24: goto dispatch_block_1322;
    case 25: goto dispatch_block_1322;
    case 26: goto dispatch_block_1322;
    case 27: goto dispatch_block_1322;
    case 28: goto dispatch_block_1322;
    case 29: goto dispatch_block_1322;
    case 40: goto dispatch_block_1322;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_80011844 */
dispatch_block_1314:
    actor->unk3B1 = 1U;
dispatch_block_1316:

    actor->unk3B2 = var_s2;
dispatch_block_1322:

block_270:
    scratch_coord = *(u16 *)(scratch + 0x036);
    __asm__ volatile("" : "=r"(scratch_coord) : "0"(scratch_coord) : "memory");
    actor_coord = actor->unk2;
    __asm__("" : "=r"(actor_coord) : "0"(actor_coord));
    distance_delta = actor_coord - (s16)scratch_coord;
    __asm__("" : "=r"(distance_delta) : "0"(distance_delta));
    distance_x_sq = SQ(distance_delta);
    scratch_coord = *(u16 *)(scratch + 0x066);
    __asm__ volatile("" : "=r"(scratch_coord) : "0"(scratch_coord) : "memory");
    actor_coord = actor->unk6;
    __asm__("" : "=r"(actor_coord) : "0"(actor_coord));
    scratch_coord <<= 16;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : "=l"(distance_x_sq) : "0"(distance_x_sq), "r"(scratch_coord), "r"(actor_coord));
    __asm__("" : "=r"(scratch_coord) : "0"(scratch_coord), "r"(distance_x_sq));
#endif
    distance_delta = actor_coord - ((s32)scratch_coord >> 16);
    __asm__("" : "=r"(distance_delta) : "0"(distance_delta));
    distance_z_sq = SQ(distance_delta);
    __asm__("" : : "r"(distance_x_sq), "r"(distance_z_sq));
    if ((s32)(distance_x_sq + distance_z_sq) > 0xC3FF) {
        goto block_273;
    }
    if (func_800494C0(actor) > 0xFFFFU) {
        goto block_273;
    }
    actor->unk3D0 = 4U;
    actor->unk3A0 = 0U;
    actor->unk3C6 = (s16) (u16) actor->unk2;
    actor->unk3C8 = (u16) actor->unk6;
    func_8005BA30(actor, 0x58, 0);
    actor->unk396 = 0U;
    actor->unk397 = 4U;
    return 1;
block_273:
    var_v0 = 0;
    if (actor->unk3D0 != 0) {
        return var_v0;
    }
    var_a0 = (s16) actor->unk3B2;
    helper_direction = 0xFF;
    __asm__("" : "=r"(var_a0) : "0"(var_a0), "r"(helper_direction));
    if ((var_a0 & 0xFF) == helper_direction) {
        goto block_277;
    }
block_275:
block_276:
    actor->unk396 = (u8) var_a0;
    actor->unk397 = 0U;
    return 1;
block_277:
    if (actor->unk39A != 0) {
        goto block_279;
    }
    if (*(u8 *)(scratch + 0x28C) == 0) {
        goto block_282;
    }
block_279:
    func_8005BA30(actor, 0x34, 0xF);
    fraction_input = actor->unk3B3;
    __asm__ volatile("" : "=r"(fraction_input) : "0"(fraction_input) : "memory");
    fraction_input = (fraction_input / 6) & 0xFF;
    {
        register u8 fraction_byte __asm__("$4") = *(volatile u8 *)&actor->unk3B3;
        temp_v0_31 = *(volatile u32 *)&actor->unk3A0;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
        __asm__("" : "=r"(fraction_input), "=r"(temp_v0_31), "=r"(temp_a0_20)
                   : "0"(fraction_input), "1"(temp_v0_31), "2"(fraction_byte));
#else
        temp_a0_20 = (u32)fraction_byte;
#endif
    }
    temp_v0_31 += fraction_input;
    actor->unk3A0 = temp_v0_31;
    if (temp_a0_20 >= temp_v0_31) {
        goto block_281;
    }
    actor->unk3A0 = (u32) temp_a0_20;
block_281:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1_2 = 1;
    goto block_302;
block_282:
    var_v0 = 0;
    if (S16R(scratch + 0x050) < -0x73) {
        return var_v0;
    }
    temp_a0_21 = *(Record **)(scratch + 0x2F4);
    __asm__ volatile("" : "=r"(temp_a0_21) : "0"(temp_a0_21) : "memory");
    x_actor59 = actor->unk2;
    __asm__ volatile("" : "=r"(x_actor59) : "0"(x_actor59) : "memory");
    x_other59 = temp_a0_21->unk2;
    __asm__ volatile("" : "=r"(x_other59) : "0"(x_other59) : "memory");
    temp_v0_5 = x_actor59 - x_other59;
    __asm__("" : "=r"(temp_v0_5) : "0"(temp_v0_5));
    x_sq59 = SQ(temp_v0_5);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : "=l"(x_sq59) : "0"(x_sq59));
#endif
    z_actor59 = actor->unk6;
    __asm__("" : "=r"(z_actor59) : "0"(z_actor59));
    z_other59 = temp_a0_21->unk6;
    __asm__ volatile("" : "=r"(z_other59) : "0"(z_other59) : "memory");
    temp_v0_6 = z_actor59 - z_other59;
    __asm__("" : "=r"(temp_v0_6) : "0"(temp_v0_6));
    z_sq59 = SQ(temp_v0_6);
    __asm__("" : : "r"(x_sq59), "r"(z_sq59));
    final_distance = x_sq59 + z_sq59;
    __asm__("" : "=r"(final_distance) : "0"(final_distance));
    if ((s32)final_distance >= 0x6400) {
        goto block_287;
    }
    /* 80046B44 produces this word on both branch outcomes. */
    helper_direction = 3;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__ volatile("" : : "r"(helper_direction));
#endif
    temp_a0_21->unk396 = helper_direction;
    temp_v0_34 = actor->unk38D;
    *(u8 *)(scratch + 0x2A9) = temp_v0_34;
    *(u8 *)(scratch + 0x2A8) = temp_v0_34;
    if (actor->unk38E != 0x15) {
        goto block_286;
    }
    func_8005BA30(actor, 0x16, 0);
    helper_direction = actor->unk392;
    __asm__ volatile("" : "=r"(helper_direction) : "0"(helper_direction) : "memory");
    temp_a0_10 = actor->unk398;
    __asm__ volatile("" : "=r"(temp_a0_10) : "0"(temp_a0_10) : "memory");
    owner = helper_direction * 0xC;
    __asm__("" : "=r"(owner) : "0"(owner));
    helper_direction = temp_a0_10 * 0x108;
    __asm__("" : "=r"(helper_direction) : "0"(helper_direction));
    owner = owner + helper_direction;
    __asm__("" : "=r"(owner) : "0"(owner));
    owner = *(u32 *)(D_8010C330 + owner);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    actor->unk3D0 = 4U;
    actor->unk396 = 0xEU;
    actor->unk3D1 = 0;
    actor->unk397 = 0x10U;
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    actor->unk3AC = (owner >> 4) & 1;
    goto block_143;
block_286:
    func_8005BA30(actor, 1, 0);
    actor->unk396 = 0U;
    actor->unk397 = 0U;
    goto block_143;
block_287:
    /* The taken edge observes the same real delay-slot word, then replaces it. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    helper_direction = 3;
    __asm__ volatile("" : : "r"(helper_direction));
#endif
    actor->unk396 = 0xEU;
    var_v0_4 = 0x30;
    goto block_288;
state_three_constructor:
    var_v0_4 = 3;
    goto block_288;
state_two_constructor:
    var_v0_4 = 2;
block_288:
    __asm__("" : "=r"(var_v0_4) : "0"(var_v0_4));
    actor->unk397 = var_v0_4;
    goto block_143;
dispatch_block_1428:
    var_s2 = func_80045064(actor, 1);
    temp_v1_23 = var_s2 & 0xFF;
    if (temp_v1_23 < 4) {
        goto block_294;
    }
    if (temp_v1_23 < 7) {
        goto block_293;
    }
    if (temp_v1_23 >= 0xB) {
        goto block_294;
    }
    if (temp_v1_23 < 8) {
        goto block_294;
    }
block_293:
    func_8005BA30(actor, 0x26, 5);
    goto block_334;
block_294:
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    var_v0 = 1;
    if ((side & 0xFF) != owner) {
        goto block_296;
    }
    var_v0 = 1;
    if (*(u8 *)(scratch + 0x2FC) == 0) {
        goto block_297;
    }
block_296:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 1;

    goto block_339;
block_297:
    if (actor->unk390 == 0) {
        goto block_300;
    }
    var_v0 = 0;
    if (S16R(scratch + 0x04E) < -0x5F) {
        return var_v0;
    }
block_300:
    func_8005BA30(actor, 4, 4);
    first_return = 1;
    __asm__("" : : "r"(first_return));
block_301:
    var_v1_2 = 3;
    __asm__("" : "=r"(var_v1_2) : "0"(var_v1_2));
block_302:
    __asm__("" : "=r"(var_v1_2), "=r"(first_return) : "0"(var_v1_2), "1"(first_return));
    actor->unk396 = var_v1_2;
    actor->unk397 = 2U;
    return first_return;
dispatch_block_1474:
    var_v0 = 1;
    if (func_80053EB8(actor) & 0xFF) {
        goto block_305;
    }
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0xF;

    goto block_339;
block_305:
    var_s2 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_35 = var_s2 & 0xFF;
    if ((u32) (temp_v0_35 - 4) >= 0x27U) {
        goto block_308;
    }
    switch (temp_v0_35) {
    case 4: goto dispatch_block_1488;
    case 5: goto dispatch_block_1488;
    case 6: goto dispatch_block_1488;
    case 8: goto dispatch_block_1488;
    case 9: goto dispatch_block_1488;
    case 10: goto dispatch_block_1488;
    case 7: goto dispatch_block_1496;
    case 11: goto dispatch_block_1496;
    case 12: goto dispatch_block_1496;
    case 14: goto dispatch_block_1496;
    case 15: goto dispatch_block_1496;
    case 16: goto dispatch_block_1496;
    case 17: goto dispatch_block_1496;
    case 18: goto dispatch_block_1496;
    case 19: goto dispatch_block_1496;
    case 20: goto dispatch_block_1496;
    case 21: goto dispatch_block_1496;
    case 22: goto dispatch_block_1496;
    case 23: goto dispatch_block_1496;
    case 24: goto dispatch_block_1496;
    case 25: goto dispatch_block_1496;
    case 26: goto dispatch_block_1496;
    case 27: goto dispatch_block_1496;
    case 28: goto dispatch_block_1496;
    case 29: goto dispatch_block_1496;
    case 40: goto dispatch_block_1496;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    } /* jtbl_800118E4 */
dispatch_block_1488:

    actor->unk3D1 = 2;
    goto block_333;
dispatch_block_1496:

block_308:
    side = *(u8 *)(scratch + 0x29A);
    owner = 1;
    __asm__("" : "=r"(side), "=r"(owner) : "0"(side), "1"(owner));
    var_v0 = 1;
    if ((side & 0xFF) != owner) {
        goto block_310;
    }
    var_v0 = 1;
    if (*(u8 *)(scratch + 0x2FC) == 0) {
        goto block_311;
    }
block_310:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x18;

    goto block_339;
block_311:
    if (func_80052E68(actor) & 0xFF) {
        goto block_313;
    }
    var_v0 = 0;
    if (S16R(scratch + 0x31C) >= 5) {
        return var_v0;
    }
block_313:
    scratch_index = *(u8 *)(scratch + 0x2A8);
    __asm__ volatile("" : "=r"(scratch_index) : "0"(scratch_index) : "memory");
    temp_v1_24 = actor->unk38D;
    if (temp_v1_24 == scratch_index) {
        var_v0_13 = 1;
        goto block_320;
    }
    if (temp_v1_24 == *(u8 *)(scratch + 0x2A9)) {
        goto block_316;
    }
    if (temp_v1_24 != *(u8 *)(scratch + 0x2AA)) {
        goto block_317;
    }
block_316:
    actor->unk396 = 3U;
    actor->unk397 = 2U;
    goto block_143;
block_317:
    if ((u32) (actor->unk397 - 0x20) >= 2U) {
        goto block_319;
    }
    var_v0_13 = 0x18;
    actor->unk3D1 = 0;
    goto block_320;
block_319:
    var_v0_13 = 1;
block_320:
    __asm__("" : "=r"(var_v0_13) : "0"(var_v0_13));
    actor->unk396 = var_v0_13;
    actor->unk397 = 0U;
    goto block_143;
dispatch_block_1565:
    temp_v0_36 = func_80045064(actor, func_80054D2C(actor) & 0xFF);
    temp_v0_37 = temp_v0_36 & 0xFF;
    if ((u32) (temp_v0_37 - 4) >= 0x27U) {
        goto block_324;
    }
    switch (temp_v0_37) {
    case 4: goto dispatch_block_1572;
    case 13: goto dispatch_block_1572;
    case 30: goto dispatch_block_1572;
    case 31: goto dispatch_block_1572;
    case 32: goto dispatch_block_1572;
    case 33: goto dispatch_block_1572;
    case 34: goto dispatch_block_1572;
    case 35: goto dispatch_block_1572;
    case 36: goto dispatch_block_1572;
    case 37: goto dispatch_block_1572;
    case 38: goto dispatch_block_1572;
    case 39: goto dispatch_block_1572;
    case 41: goto dispatch_block_1572;
    case 42: goto dispatch_block_1572;
    case 5: goto dispatch_block_1589;
    case 6: goto dispatch_block_1589;
    case 7: goto dispatch_block_1589;
    case 8: goto dispatch_block_1589;
    case 9: goto dispatch_block_1589;
    case 10: goto dispatch_block_1589;
    case 11: goto dispatch_block_1589;
    case 12: goto dispatch_block_1589;
    case 14: goto dispatch_block_1589;
    case 15: goto dispatch_block_1589;
    case 16: goto dispatch_block_1589;
    case 17: goto dispatch_block_1589;
    case 18: goto dispatch_block_1589;
    case 19: goto dispatch_block_1589;
    case 20: goto dispatch_block_1589;
    case 21: goto dispatch_block_1589;
    case 22: goto dispatch_block_1589;
    case 23: goto dispatch_block_1589;
    case 24: goto dispatch_block_1589;
    case 25: goto dispatch_block_1589;
    case 26: goto dispatch_block_1589;
    case 27: goto dispatch_block_1589;
    case 28: goto dispatch_block_1589;
    case 29: goto dispatch_block_1589;
    case 40: goto dispatch_block_1589;
    } /* jtbl_80011984 */
dispatch_block_1572:

    actor->unk396 = temp_v0_36;
    actor->unk397 = 0U;
    goto block_182;
dispatch_block_1589:

block_324:
    var_v0 = 0;
    if (!(func_80052E68(actor) & 0xFF)) {
        return var_v0;
    }
    owner = *(u8 *)(scratch + 0x2A9);
    __asm__ volatile("" : "=r"(owner) : "0"(owner) : "memory");
    side = actor->unk38D;
    __asm__ volatile("" : "=r"(side) : "0"(side) : "memory");
    if (side != owner) {
        goto block_327;
    }
    owner = 1;
    __asm__("" : : "r"(owner));
    actor->unk396 = 0x1BU;
    var_v0_14 = 1;
    goto block_330;
block_327:
    owner = 1;
    __asm__("" : : "r"(owner));
    actor->unk396 = 0x18U;
    actor->unk397 = 0U;
    var_v0 = 0;
    if ((B8R(scratch + 0x29A) & 0xFF) != owner) {
        return var_v0;
    }
    var_v0 = 0;
    side = actor->unk398;
    __asm__("" : "=r"(side) : "0"(side));
    indexed_scratch = scratch + side;
    __asm__("" : "=r"(indexed_scratch) : "0"(indexed_scratch));
    if (*(indexed_scratch + 0x2CF) != 0) {
        return var_v0;
    }
    actor->unk3D0 = 6U;
    var_v0_14 = 2;
block_330:
    __asm__("" : "=r"(var_v0_14) : "0"(var_v0_14));
    actor->unk397 = var_v0_14;
    goto block_182;
dispatch_block_1641:
    var_s2 = func_80045064(actor, 0);
    temp_v0_38 = var_s2 & 0xFF;
    if ((u32) (temp_v0_38 - 4) >= 0x27U) {
        goto block_335;
    }
    switch (temp_v0_38) {
    case 4: goto dispatch_block_1648;
    case 8: goto dispatch_block_1648;
    case 9: goto dispatch_block_1648;
    case 13: goto dispatch_block_1648;
    case 30: goto dispatch_block_1648;
    case 31: goto dispatch_block_1648;
    case 32: goto dispatch_block_1648;
    case 33: goto dispatch_block_1648;
    case 34: goto dispatch_block_1648;
    case 35: goto dispatch_block_1648;
    case 36: goto dispatch_block_1648;
    case 37: goto dispatch_block_1648;
    case 38: goto dispatch_block_1648;
    case 39: goto dispatch_block_1648;
    case 41: goto dispatch_block_1648;
    case 42: goto dispatch_block_1648;
    case 5: goto dispatch_block_1832;
    case 6: goto dispatch_block_1832;
    case 7: goto dispatch_block_1832;
    case 10: goto dispatch_block_1832;
    case 11: goto dispatch_block_1832;
    case 12: goto dispatch_block_1832;
    case 14: goto dispatch_block_1832;
    case 15: goto dispatch_block_1832;
    case 16: goto dispatch_block_1832;
    case 17: goto dispatch_block_1832;
    case 18: goto dispatch_block_1832;
    case 19: goto dispatch_block_1832;
    case 20: goto dispatch_block_1832;
    case 21: goto dispatch_block_1832;
    case 22: goto dispatch_block_1832;
    case 23: goto dispatch_block_1832;
    case 24: goto dispatch_block_1832;
    case 25: goto dispatch_block_1832;
    case 26: goto dispatch_block_1832;
    case 27: goto dispatch_block_1832;
    case 28: goto dispatch_block_1832;
    case 29: goto dispatch_block_1832;
    case 40: goto dispatch_block_1832;
    } /* jtbl_80011A24 */
dispatch_block_1648:

block_333:
block_334:
    actor->unk396 = var_s2;
    actor->unk397 = 0U;
    return 1;
dispatch_block_1832:

block_335:
    branch335 = func_80052E68(actor);
    var_v0 = 1;
    if (branch335 & 0xFF) {
        goto block_338;
    }
    var_v0 = 0;
    if ((u32) (*(u32 *)(scratch + 0x2B0) - 3) < 2U) {
        return var_v0;
    }
    var_v0 = 1;
block_338:
    first_return = 1;
    __asm__("" : : "r"(first_return));
    var_v1 = 0x24;

block_339:
    __asm__("" : "=r"(var_v1) : "0"(var_v1), "r"(first_return));
    actor->unk396 = var_v1;
    actor->unk397 = 0U;
initialized_return_edge:
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    __asm__("" : : "r"(first_return));
#else
    return first_return;
#endif
dispatch_block_1870:
/* 13/14 arrive with the actual dispatch-table LW/JR target in V0.
 * Other arrivals have a defined first_return and reach the zero-byte edge above. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        register u32 dispatch_target __asm__("$2");
        __asm__ volatile ("" : "=r"(dispatch_target));
        return dispatch_target;
    }
#else
    return -2147192980; /* signed word at native epilogue 80046F6C */
#endif
return_one_edge:
    first_return = 1;
    goto initialized_return_edge;
return_zero_edge:
    first_return = 0;
    goto initialized_return_edge;
}

