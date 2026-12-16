/* Native actor/action update, 0x8004C39C..0x8004D460, 4296 bytes.
 * PS1 ABI: A0 record, A1 unsigned distance limit, plus genuine entry S4 on the
 * two D464 paths. The host/reference interface supplies context_s4 explicitly.
 * The known indexed caller has a 0..21 loop index in S4; no such bound is
 * imposed here. The guarded empty outputs below read this real ABI input.
 *
 * Record fields and gaps are views of existing storage, not allocated frame
 * objects or recovered complete layouts. Byte selectors retain all 256 values;
 * word3A0 retains all 32 bits. Squares/sums and counters wrap unsigned before
 * native signed interpretations. The field at0xC preserves wrapping
 * negation of INT_MIN; abs() is used only after shifts that exclude INT_MIN.
 *
 * Empty initialized-value handoffs, scalar register bindings and narrow
 * qualifier views retain measured allocation/order. They contain no opcodes.
 * No reciprocal, incoming HI/LO, frame padding or variable-shift workaround is
 * used. /180, /736 and /12 are ordinary signed C arithmetic on safe operands.
 * The random helper still has native fault outcomes for INT_MIN % -1; the
 * checked portable reference reports them without manufacturing a quotient.
 *
 * C710/C724 and C6EC/C6FC construct unused angle compatibility words for DEFC
 * and E2A0. These are not claims that the callees consume extra inputs. Guest
 * addresses, partial pointer/API views and the pinned signed conversions still
 * require a native host adapter. See the source-bound API/ABI proof package.
 */
#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define WE3_PS1_CONTEXT 1
#else
#define WE3_PS1_CONTEXT 0
#endif
#if WE3_PS1_CONTEXT
#define BIND(r) __asm__(r)
#define AID(s) s
#else
#define BIND(r)
#define AID(s) ((void)0)
#endif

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
    u8 pad_3AB[0x1];
    u8 unk3AC;
    u8 pad_3AD[0x3];
    u8 unk3B0;
    u8 unk3B1;
    u8 unk3B2;
    u8 pad_3B3[0xF];
    s16 unk3C2;
    s16 unk3C4;
    s16 unk3C6;
    s16 unk3C8;
    u8 pad_3CA[0x6];
    u8 unk3D0;
    u8 unk3D1;
    u8 pad_3D2[0x2];
    u16 unk3D4;
} Record;
s32 func_8001E5A4(u32, s32);
s32 func_8001E694(u32, s32);
s32 func_8001E6B8(s32);
extern s32 abs(s32);
void func_80045504(Record *, u32);
u32 func_80049398(Record *, u32, u32);
u32 func_80049D94(Record *);
void func_8004B0F0(Record *, u32, u32, u32);
void func_8004D464(Record *, u32, u32, u32);
u32 func_8004DA18(Record *);
/* These angle words are constructed at native callsites and ignored by the
 * callees. Host views use the reviewed one-pointer APIs. */
#if WE3_PS1_CONTEXT
u32 func_8004DEFC(Record *, u32);
void func_8004E2A0(Record *, u32);
#define CALL_DEFC(record, angle) func_8004DEFC(record, angle)
#define CALL_E2A0(record, angle) func_8004E2A0(record, angle)
#else
u32 func_8004DEFC(Record *);
void func_8004E2A0(Record *);
#define CALL_DEFC(record, angle) func_8004DEFC(record)
#define CALL_E2A0(record, angle) func_8004E2A0(record)
#endif

void func_800512B8(Record *, u32);
s32 func_80052C6C(Record *);
void func_80054A1C(Record *);
s32 func_80055610(Record *, Record *, u32);
u32 func_8005B36C(s32, s32, s32, s32);
u32 func_8005B7CC(u32, u32, u32);
void func_8005BA30(Record *, u32, u32);
void func_8005BA78(Record *, u32, u32);
s32 func_8005C7A0(u32);
u32 func_8005E0E8(u32);
/* The only call supplies side-byte, +/-4096, 0, 0, all canonical narrow words. */
#if WE3_PS1_CONTEXT
void func_800676C4(u32, s32, s32, u32);
#else
void func_800676C4(u32, s16, s16, u8);
#endif
extern u8 D_800C6B74[];
extern u8 D_800FF748[];
struct Word32 { u32 value; };
extern struct Word32 D_8010C32C[];
extern u8 D_8010C330[];

#if WE3_PS1_CONTEXT
/* Genuine ambient input passed by func_8004C0B0 in S4. */
s32 func_8004C39C(Record *input, u32 arg1) {
#else
s32 func_8004C39C(Record *input, u32 arg1, u32 context_s4) {
#endif
    register Record *arg0 BIND("s1") = input;
    register u8 *base BIND("s5") = D_800FF748;
    register u8 *scratch BIND("s3");
    register u32 var_s0 BIND("s0");
    register u32 var_s2 BIND("s2");
    register u32 var_s4 BIND("s4");
    s32 temp_v0_13;
    register Record *call_record BIND("a0");
    register u32 call_a1 BIND("a1");
    register u32 first_square_a0 BIND("a0");
    register u32 first_square_a2 BIND("a2");
    register s32 dz BIND("v0");
    register s32 other_z BIND("v1");
    u32 published_id;
    Record *published_point;
    register s32 opposite BIND("v1");
    register u32 second_square BIND("v1");
    register u32 added_base BIND("v1");
    register s32 random_value BIND("v0");
    u32 packed3;
    s32 prediction_z;
    register u32 side_word BIND("v0");
    u16 saved_x, saved_z;
    s32 temp_v1_11;
    s32 var_a1;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_6;
    register s32 temp_a0_7 BIND("a0");
    register s32 temp_a2_2 BIND("a2");
    register s32 temp_v0 BIND("v0");
    s32 temp_v0_14;
    s32 temp_v0_17;
    s32 temp_v0_21;
    register s32 temp_v0_3 BIND("v0");
    register s32 temp_v0_5 BIND("v0");
    s32 temp_v1_15;
    s32 temp_v1_4;
    s32 temp_v1_9;
    register s32 var_a0 BIND("a0");
    register s32 var_a0_3 BIND("a0");
    register s32 var_a0_4 BIND("a0");
    register s32 var_v0 BIND("v0");
    s32 var_v0_5;
    u16 temp_v0_12;
    u16 temp_v1_5;
    u32 temp_v0_18;
    u32 temp_v0_20;
    u32 temp_v1_3;
    u32 temp_v1_7;
    u32 temp_v1_8;
    u32 var_v0_2;
    u8 temp_a0_2;
    u8 temp_a0_3;
    u8 temp_a0_4;
    u8 temp_a0_5;
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_v1;
    u8 temp_v1_10;
    u8 temp_v1_2;
    u8 temp_v1_6;
    register u32 var_a2 BIND("a2");
    register Record *temp_a0 BIND("a0");
    Record *temp_a2;
    Record *temp_v0_10;
    Record *temp_v0_11;
    Record *temp_v0_15;
    Record *temp_v0_19;
    Record *temp_v0_7;
    Record *temp_v0_9;
    Record *temp_v1_14;
    Record *temp_v1_16;
    Record *temp_v1_17;

    scratch = (u8 *)0x1F800000;
    temp_a3 = arg0->unk398;
    temp_a2 = *(Record **)0x1F8002F4;
    if ((-(((((s32)(*(u32 *)(D_8010C330 + ((temp_a3 * 0x108) + (arg0->unk392 * 0xC))) >> 0xB)) & 0x7F) + 0x64) * 0x1CC) / 180) < temp_a2->unk4) {
        temp_v1 = *(u8 *)(scratch + 0x2A9);
        if ((arg0->unk38D == temp_v1) || (temp_v1 == 0)) {
            temp_v1_2 = ((u8 *)(scratch + 0x2CF))[temp_a3];
            if ((temp_v1_2 == 1) && (*(s32 *)(scratch + 0x2B0) == temp_v1_2) && (*(s16 *)(scratch + 0x31C) < 0x10)) {
                temp_v0 = arg0->unk2;
                other_z = temp_a2->unk2;
                temp_v0 -= other_z;
                first_square_a0 = (u32)temp_v0 * (u32)temp_v0;
                dz = arg0->unk6;
                dz -= temp_a2->unk6;
                second_square = (u32)dz * (u32)dz;
                var_v0 = (s32)(first_square_a0 + second_square);
                AID(__asm__("" : : "r"(var_v0)));
                var_v0 = var_v0 < 0x2401;
                goto block_10;
            }
            temp_a0 = *(Record **)(scratch + 0x2F4);
            temp_v0_3 = arg0->unk2;
            other_z = temp_a0->unk2;
            temp_v0_3 -= other_z;
            first_square_a2 = (u32)temp_v0_3 * (u32)temp_v0_3;
            dz = arg0->unk6;
            dz -= temp_a0->unk6;
            second_square = (u32)dz * (u32)dz;
            var_v0 = (s32)(first_square_a2 + second_square);
            AID(__asm__("" : : "r"(var_v0)));
            var_v0 = arg1 < (u32)var_v0;
            if (var_v0) {
                goto block_8;
            }
            goto block_11;
    block_8:
            return 0;
        }
        temp_v0_5 = arg0->unk2;
        other_z = temp_a2->unk2;
        temp_v0_5 -= other_z;
        first_square_a0 = (u32)temp_v0_5 * (u32)temp_v0_5;
        dz = arg0->unk6;
        dz -= temp_a2->unk6;
        second_square = (u32)dz * (u32)dz;
        var_v0 = (s32)(first_square_a0 + second_square);
        AID(__asm__("" : : "r"(var_v0)));
        var_v0 = var_v0 < 0x4001;
    block_10:
        if (var_v0 != 0) {
    block_11:
            func_800512B8(arg0, 1U);
            temp_v0_7 = *(Record **)(scratch + 0x2F4);
            var_s0 = func_8005B36C((s32) arg0->unk2, (s32) arg0->unk6, (s32) temp_v0_7->unk3C2, (s32) temp_v0_7->unk3C6);
            temp_a0_2 = arg0->unk3AA;
            temp_v1_3 = (var_s0 - temp_a0_2) & 0xFF;
            if (temp_v1_3 >= 0x81U) {
                if ((s32)((temp_a0_2 - var_s0) & 0xFF) >= 0x49) {
                    goto block_15;
                }
                goto block_21;
            }
            if ((s32) temp_v1_3 >= 0x49) {
    block_15:
                temp_v0_9 = *(Record **)(scratch + 0x2F4);
                if ((u32) ((func_8005B36C((s32) arg0->unk2,
                    (s32) arg0->unk6,
                    (s32) temp_v0_9->unk2,
                    (s32) temp_v0_9->unk6) - arg0->unk3AA) & 0xFF) >= 0x81U) {
                    temp_v0_10 = *(Record **)(scratch + 0x2F4);
                    if ((s32)((arg0->unk3AA - func_8005B36C((s32) arg0->unk2,
                        (s32) arg0->unk6,
                        (s32) temp_v0_10->unk2,
                        (s32) temp_v0_10->unk6)) & 0xFF) >= 0x49) {
                        goto block_19;
                    }
                    goto block_21;
                }
                temp_v0_11 = *(Record **)(scratch + 0x2F4);
                if ((s32)((func_8005B36C((s32) arg0->unk2,
                    (s32) arg0->unk6,
                    (s32) temp_v0_11->unk2,
                    (s32) temp_v0_11->unk6) - arg0->unk3AA) & 0xFF) >= 0x49) {
    block_19:
                    if ((*(Record **)(scratch + 0x2F4))->unk4 < -0xA0) {
                        var_s0 = var_s0 & 0xFF;
                        (*(Record **)(scratch + 0x2F4))->unk2 = (s16) ((u16) arg0->unk2 + func_8001E694(var_s0, 0x68));
                        (*(Record **)(scratch + 0x2F4))->unk6 = (s16) ((u16) arg0->unk6 + func_8001E5A4(var_s0, 0x68));
                        CALL_E2A0(arg0, var_s0);
                        return 1;
                    }
                    goto block_21;
                }
                goto block_21;
            }
    block_21:
            (*(Record **)(scratch + 0x2F4))->unk3B1 = 0;
            *(u8 *)(scratch + 0x2F2) = 0;
            *(s16 *)(scratch + 0x2B4) = 0x7FFF;
            *(s16 *)(scratch + 0x2B8) = 0x7FFF;
            if (!(CALL_DEFC(arg0, var_s0 & 0xFF) & 0xFF) && (func_8004DA18(arg0) == 0)) {
                *(u8 *)(scratch + arg0->unk398 + 0x2CF) = 0;
                {
                    register u32 one BIND("v1") = 1;
                    *(u8 *)(scratch + (arg0->unk398 ^ 1) + 0x2CF) = one;
                }
                if (arg0->unk3D1 != 5) {
                    if (arg0->unk39A == 0) {
                        temp_v1_4 = *(u8 *)(scratch + 0x2E7) & 0xFF;
                        if (temp_v1_4 == 0) {
                            temp_v1_5 = arg0->unk3D4;
                            *(u8 *)(scratch + 0x28C) = ((u32) (temp_v1_5 & 0x7000) >> 0xB) | (temp_v1_5 >> 0xF);
                        } else if (temp_v1_4 == 0x80) {
                            temp_v0_12 = arg0->unk3D4;
                            *(u8 *)(scratch + 0x28C) = (temp_v0_12 >> 0xD) | ((u32) (temp_v0_12 & 0x1000) >> 9);
                        } else {
                            var_v0_2 = (u16) arg0->unk3D4 >> 0xC;
                            goto block_43;
                        }
                    } else if (*(u8 *)(scratch + 0x328) != 0) {
                        var_v0_3 = arg0->unk2;
                        if (var_v0_3 < 0) {
                            var_v0_3 = -var_v0_3;
                        }
                        if (var_v0_3 < 0x3120) {
                            var_v0_4 = arg0->unk6;
                            if (var_v0_4 < 0) {
                                var_v0_4 = -var_v0_4;
                            }
                            if (var_v0_4 < 0x1F00) {
                                temp_v0_13 = (*(Record **)(scratch + 0x2F4))->unk2;
                                if (arg0->unk399 != 0) {
                                    if (temp_v0_13 >= 0) {
                                        goto block_41;
                                    }
                                    goto block_42;
                                }
                                if (temp_v0_13 <= 0) {
    block_41:
                                    if (*(s32 *)(scratch + 0x2B0) == 1) {
                                        goto block_42;
                                    }
                                    goto block_44;
                                }
    block_42:
                                var_v0_2 = (u32) (func_8005E0E8((arg0->unk399 << 7) & 0x80) & 0xFFFF) >> 0xC;
    block_43:
                                *(u8 *)(scratch + 0x28C) = (u8) var_v0_2;
                            } else {
                                goto block_44;
                            }
                        } else {
                            goto block_44;
                        }
                    } else {
    block_44:
                        *(u8 *)(scratch + 0x28C) = 0;
                    }
                    if ((*(Record **)(scratch + 0x2F4))->unk4 >= -0x74) {
                        temp_v1_6 = *(u8 *)(scratch + 0x2AA);
                        if (arg0->unk38D != temp_v1_6) {
                            *(u8 *)(scratch + 0x2AB) = temp_v1_6;
                            *(u8 *)(scratch + 0x2AA) = arg0->unk38D;
                            if ((arg0->unk39A != 0) && (*(s32 *)(scratch + 0x2B0) == 0xC)) {
                                temp_a0_3 = arg0->unk399;
                                var_a1 = 0x1000;
                                if (temp_a0_3 == 0) {
                                    var_a1 = -0x1000;
                                }
                                func_800676C4((u32) temp_a0_3, var_a1, 0, 0U);
                                arg0->unk3C2 = func_80049D94(arg0) & 0xFF;
                                arg0->unk3C4 = 0;
                                *(u8 *)(scratch + 0x332) = 3;
                                arg0->unk396 = 5;
                                arg0->unk397 = 0;
                                *(s16 *)(scratch + 0x31C) = 0;
                                return 1;
                            }
                            if (arg0->unk3D1 == 1) {
                                temp_v0_14 = *(u8 *)(scratch + 0x28C) & 0xFF;
                                if (temp_v0_14 != 0) {
                                    temp_a1 = arg0->unk3AA;
                                    temp_a0_4 = D_800C6B74[temp_v0_14];
                                    temp_v1_7 = (temp_a1 - temp_a0_4) & 0xFF;
                                    if (temp_v1_7 >= 0x81U) {
                                        if (((temp_a0_4 - temp_a1) & 0xFF) >= 0x41) {
                                            goto block_58;
                                        }
                                        goto block_61;
                                    }
                                    if ((s32) temp_v1_7 >= 0x41) {
                                        goto block_58;
                                    }
                                    goto block_61;
                                }
    block_58:
                                {
                                    *(s32 *)(scratch + 0x2B0) = 0;
                                    func_80054A1C(arg0);
                                    if (arg0->unk38E != 0x16) {
                                        func_8005BA30(arg0, 0x16U, 0U);
                                    }
                                    var_s2 = 0;
                                    packed3 = *(u32 *)(D_8010C330 + ((arg0->unk398 * 0x108) + (arg0->unk392 * 0xC)));
                                    arg0->unk3D0 = 4;
                                    arg0->unk396 = 0xE;
                                    arg0->unk3D1 = 0;
                                    arg0->unk397 = 0x10;
                                    arg0->unk3AC = (packed3 >> 4) & 1;
                                }
                            } else {
    block_61:
                                temp_v0_15 = *(Record **)(scratch + 0x2F4);
                                var_s4 = func_8005B36C((s32) arg0->unk2,
                                    (s32) arg0->unk6,
                                    (s32) temp_v0_15->unk2,
                                    (s32) temp_v0_15->unk6);
                                temp_a0_5 = arg0->unk3AA;
                                temp_v1_8 = (var_s4 - temp_a0_5) & 0xFF;
                                if (temp_v1_8 >= 0x81U) {
                                    var_s0 = var_s4 & 0xFF;
                                    if ((s32)((temp_a0_5 - var_s4) & 0xFF) >= 0x31) {

                                    } else {
                                        goto block_65;
                                    }
                                } else {
                                    var_s0 = var_s4 & 0xFF;
                                    if ((s32) temp_v1_8 < 0x31) {
    block_65:
                                        (*(Record **)(scratch + 0x2F4))->unk2 = (s16) ((u16) arg0->unk2 + func_8001E694(var_s0,
                                            0x68));
                                        (*(Record **)(scratch + 0x2F4))->unk6 = (s16) ((u16) arg0->unk6 + func_8001E5A4(var_s0,
                                            0x68));
                                    }
                                }
                                AID(__asm__ volatile ("" : "=r"(var_s4) : "0"(var_s4)));
                                var_s2 = arg0->unk3A0;
                            }
                            var_v0_5 = (*(Record **)(scratch + 0x2F4))->unkC;
                            if (var_v0_5 < 0) {
                                var_v0_5 = (s32)(0U - (u32)var_v0_5);
                            }
                            if ((var_v0_5 >= 0x3981) && ((var_s0 = 9),
                                (s16) (u16) *(s16 *)(scratch + 0x31C) < 0x21) && (func_8001E6B8(var_s0 - (((u32) D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value >> 0xC) & 0xF)) != 0)) {
                                var_a0 = D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value;
                                var_a0 = ((u32)var_a0 >> 12) & 15;
                                var_a0 = ((s32)var_s0 - var_a0) * 4;
                                random_value = func_8001E6B8(var_a0);
                                added_base = var_s2 + 12U;
                                AID(__asm__("" : : "r"(added_base)));
                                var_s2 = added_base + (u32)random_value;
                                if ((s32)var_s2 < 0x38) {
                                    var_s2 = 0x38;
                                } else if ((s32)var_s2 >= 0x53) {
                                    var_s2 = 0x52;
                                }
                                var_a0 = abs((s32)(*(Record **)(scratch + 0x2F4))->unkC >> 1);
                                var_s0 = func_8001E6B8(var_a0 / 736);
                                func_8004B0F0(arg0, (arg0->unk3AA + func_8005C7A0(8U)) & 0xFF, (u32) var_s2, (u32) var_s0);
                                (*(Record **)(scratch + 0x2F4))->unk3B0 = 4;
                                if ((arg0->unk396 != 0xE) && !(func_80052C6C(arg0) & 0xFF)) {
                                    arg0->unk396 = 0x1B;
                                    arg0->unk397 = 1;
                                }
                                goto block_88;
                            }
                            if (func_80055610(arg0,
                                (Record *)(base + ((((*(u8 *)(scratch + 0x2AB) & 0xFF) % 24) & 0xFF) * 0x3E8)),
                                var_s2) != 0) {
                                random_value = func_8001E6B8(9 - (((u32) D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value >> 0xC) & 0xF));
                                added_base = var_s2 + 16U;
                                AID(__asm__("" : : "r"(added_base)));
                                var_s2 = added_base + (u32)random_value;
                                if ((s32)var_s2 < 0x34) {
                                    var_s2 = 0x34;
                                } else if ((s32)var_s2 >= 0x53) {
                                    var_s2 = 0x52;
                                }
                                func_8004B0F0(arg0, (u32) arg0->unk3AA, (u32) var_s2, func_8001E6B8(4));
                                published_id = arg0->unk38D;
                                published_point = *(Record **)(scratch + 0x2F4);
                                *(s16 *)(scratch + 0x31C) = 0;
                                *(u8 *)(scratch + 0x2A9) = published_id;
                                published_point->unk3B0 = 4;
                                if (!(func_80052C6C(arg0) & 0xFF)) {
                                    arg0->unk396 = 0x1B;
                                    arg0->unk397 = 1;
                                }

                                return 1;
                            }
    block_88:
                            (*(Record **)(scratch + 0x2F4))->unk3A4 = (u8) arg0->unk3AA;
                            *(s32 *)(scratch + 0x2B0) = 0;
                            *(s16 *)(scratch + 0x31C) = 0;
                            return 1;
                        }

                        return 1;
                    }
                    *(s16 *)(scratch + 0x31C) = 0;
                    if ((u32) arg0->unk3A0 >= 0x31U) {
                        random_value = func_8001E6B8(9 - (((u32) D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value >> 0xC) & 0xF));
                        added_base = arg0->unk3A0;
                        random_value = (u32)random_value + 6U;
                        var_s2 = added_base + (u32)random_value;
                    } else {
                        var_s2 = func_8001E6B8(9 - (((u32) D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value >> 0xC) & 0xF)) + 0x38;
                    }
                    if (arg0->unk39A == 0) {
                        temp_v0_17 = *(u8 *)(scratch + 0x28C) & 0xFF;
                        if (temp_v0_17 != 0) {
                            var_a2 = D_800C6B74[temp_v0_17];
                        } else {
                            var_a2 = arg0->unk3AA;
                        }
                    } else {
                        side_word = arg0->unk399;
                        var_a2 = side_word << 7;
                    }
                    if (arg0->unk38D == *(u8 *)(scratch + 0x2AA)) {
                        temp_v0_18 = func_8005B7CC(var_s0 & 0xFF, (u32) arg0->unk3AA, 0x10U);
                        temp_v1_9 = 0x1C0 - (temp_v0_18 & 0xFF);

                        arg0->unk3AA = (u8) temp_v0_18;
                        arg0->unk26 = (temp_v1_9 % 256) * 16;
                        var_s4 = arg0->unk3AA;
                        var_s0 = -5U;
                        if ((*(Record **)(scratch + 0x2F4))->unk4 < -0xBF) {
                            var_s0 = -7U;
                        }
                        AID(__asm__("" : "=r"(var_s4) : "0"(var_s4)));
                        func_8004B0F0(arg0, var_s4 & 0xFF, var_s2 - 6, var_s0);
                        *(u8 *)(scratch + 0x2A9) = arg0->unk38D;
                        (*(Record **)(scratch + 0x2F4))->unk3B0 = 6;
                        (*(Record **)(scratch + 0x2F4))->unk3B2 = 6;
                        temp_v1_10 = arg0->unk396;
                        switch (temp_v1_10) {
                        case 1:
                            var_v0 = 2;
                            AID(__asm__("" : "=r"(var_v0) : "0"(var_v0)));
                            arg0->unk3D0 = 0;
                            goto block_107;
                        case 3:
                            func_8005BA78(arg0, 4U, (u32)arg0->unk390);
                            var_v0 = 2;
                            break;
                        default:
                            return 1;
                        }
    block_107:
                        arg0->unk397 = var_v0;
                        goto block_145;
                    }
                    temp_v1_11 = arg0->unk2;
                    if (arg0->unk399 != 0) {
                        if (-temp_v1_11 < -0x28EF) {
                            goto block_112;
                        }
                        goto block_116;
                    }
                    if (temp_v1_11 < -0x28EF) {
    block_112:
                        var_v0_6 = arg0->unk6;
                        if (var_v0_6 < 0) {
                            var_v0_6 = -var_v0_6;
                        }
                        if (var_v0_6 < 0x420) {
                            side_word = arg0->unk399;
                            var_s4 = side_word << 7;
                            goto block_132;
                        }
                        goto block_116;
                    }
    block_116:
                    call_record = arg0;
                    if (arg0->unk3D1 != 1) {
#if WE3_PS1_CONTEXT
                        __asm__("" : "=r"(var_s4));
#else
                        var_s4 = context_s4;
#endif
                        func_8004D464(call_record, var_s4 & 255, var_a2 & 255, var_s2);
                        AID(__asm__ volatile ("" : : : "memory"));
                        return 1;
                    }
                    call_a1 = var_a2 & 255;
                    if (*(u8 *)(scratch + 0x28C) != 0) {
                        register u32 facing BIND("a0");
                        register u32 folded BIND("v1");
                        register s32 difference BIND("v0");
                        call_a1 = arg0->unk3A4;
                        facing = arg0->unk3AA;
                        difference = call_a1 - facing;
                        AID(__asm__("" : : "r"(difference)));
                        folded = difference & 255;
                        if (folded < 129U) goto first_forward;
                        difference = facing - call_a1;
                        difference &= 255;
                        AID(__asm__("" : : "r"(difference)));
                        difference = difference < 33;
                        if (difference) {
                            difference = facing - var_a2;
                            goto second_test;
                        }
                        call_record = arg0;
                        goto aim;
    first_forward:
                        difference = (s32)folded < 33;
                        call_record = arg0;
                        if (!difference) goto aim;
                        facing = *(volatile u8 *)((u8 *)arg0 + 0x3AA);
                        difference = facing - var_a2;
    second_test:
                        folded = difference & 255;
                        if (folded < 129U) goto second_forward;
                        difference = var_a2 - facing;
                        difference &= 255;
                        AID(__asm__("" : : "r"(difference)));
                        difference = difference < 33;
                        call_record = arg0;
                        if (difference) goto release;
                        goto aim;
    second_forward:
                        difference = (s32)folded < 33;
                        call_record = arg0;
                        if (!difference) goto aim;
    release:
                        difference = arg0->unk3A0 < 48U;
                        call_record = arg0;
                        if (difference) goto aim;
#if WE3_PS1_CONTEXT
                        __asm__("" : "=r"(var_s4));
#else
                        var_s4 = context_s4;
#endif
                        func_8004D464(call_record, var_s4 & 255, var_a2 & 255, var_s2);
                        return 1;
    aim:
                        AID(__asm__ volatile (""));
                        call_a1 = var_a2 & 255;
                    }
                    var_s4 = func_80049398(call_record, call_a1, 0x190000U);
    block_132:
                    temp_v0_19 = *(Record **)(scratch + 0x2F4);
                    var_s2 = var_s4 & 0xFF;
                    var_s0 = func_8005B7CC(var_s2,
                        func_8005B36C((s32) arg0->unk2,
                        (s32) arg0->unk6,
                        (s32) temp_v0_19->unk3C2,
                        (s32) temp_v0_19->unk3C6) & 0xFF,
                        0x28U) & 0xFF;
                    (*(Record **)(scratch + 0x2F4))->unk2 = (s16) ((u16) arg0->unk2 + func_8001E694(var_s0, 0x68));
                    temp_v1_14 = *(Record **)(scratch + 0x2F4);
                    temp_v1_14->unk4 = (s16) ((u16) temp_v1_14->unk4 + 0x20);
                    (*(Record **)(scratch + 0x2F4))->unk6 = (s16) ((u16) arg0->unk6 + func_8001E5A4(var_s0, 0x68));
                    temp_v0_20 = func_8005B7CC(var_s0, (u32) arg0->unk3AA, 0x28U);
                    temp_v1_15 = 0x1C0 - (temp_v0_20 & 0xFF);

                    arg0->unk3AA = (u8) temp_v0_20;
                    arg0->unk26 = (temp_v1_15 % 256) * 16;
                    var_s0 = (s32)(s16)((u16) arg0->unk2 + func_8001E694(var_s2, 0x300));
                    prediction_z = (s16)((u16)arg0->unk6 + func_8001E5A4(var_s2, 0x300));
                    temp_v1_16 = *(Record **)(scratch + 0x2F4);
                    var_s4 = func_8005B7CC(func_8005B36C(temp_v1_16->unk2,
                        temp_v1_16->unk6,
                        (s32)var_s0,
                        prediction_z) & 0xFF,
                        arg0->unk3AA,
                        0x38U);
                    temp_a2_2 = func_8001E6B8((9 - (((u32) D_8010C32C[(arg0->unk392 * 12 + arg0->unk398 * 264) / sizeof(struct Word32)].value >> 0xC) & 0xF)) * 2) + 2;
                    opposite = (*(Record **)(scratch + 0x2F4))->unk3A4;
                    opposite = (s32)(var_s4 - (u32)opposite);
                    temp_a0_7 = opposite - 128;
                    opposite = temp_a0_7 & 255;
                    if ((u32)opposite >= 129U) {
                        register s32 quotient BIND("v1");
                        quotient = (-temp_a0_7 & 255) / 12;
                        AID(__asm__("" : "=r"(quotient) : "0"(quotient)));
                        var_s2 = (u32)temp_a2_2 + (u32)quotient;
                    } else {
                        register s32 quotient BIND("v0");
                        quotient = opposite / 12;
                        var_s2 = (u32)temp_a2_2 + (u32)quotient;
                    }
                    temp_v1_17 = *(Record **)(scratch + 0x2F4);
                    if (temp_v1_17->unk4 < -0xE0) {
                        register u32 action BIND("a1") = 21;
                        AID(__asm__("" : : "r"(temp_a0_7), "r"(action)));
                        func_8005BA30(arg0, action, 0U);
                        arg0->unk3B0 = 0xB;
                        var_s0 = func_8001E6B8(4) - 0xA;
                    } else {
                        AID(__asm__("" : : "r"(temp_a0_7)));
                        arg0->unk3AC = (u32) ((temp_v1_17->unk3A4 - arg0->unk3AA) & 0xFF) < 0x81U;
                        func_8005BA30(arg0, 0x17U, 0U);
                        arg0->unk3B0 = 8;
                        temp_v0_21 = func_8001E6B8(2);
                        var_a0_3 = abs((s32)(*(Record **)(scratch + 0x2F4))->unkC >> 2);
                        var_s0 = temp_v0_21 - 8;
                        var_s2 += func_8001E6B8(var_a0_3 / 736);
                    }
                    var_a0_4 = abs((s32)(*(Record **)(scratch + 0x2F4))->unkC >> 2);
                    func_8004B0F0(arg0, var_s4 & 0xFF, var_s2, var_s0 + func_8001E6B8(var_a0_4 / 736));
                    *(u8 *)(scratch + 0x2A9) = arg0->unk38D;
                    saved_x = (u16)arg0->unk2;
                    saved_z = (u16)arg0->unk6;
                    arg0->unk3B2 = 0xFF;
                    arg0->unk3D0 = 4;
                    arg0->unk3D1 = 0;
                    arg0->unk3B1 = 0;
                    arg0->unk396 = 0xE;
                    arg0->unk397 = 0;
                    arg0->unk3A0 = 0;
                    arg0->unk3C6 = saved_x;
                    arg0->unk3C8 = saved_z;
                    func_80045504(arg0, 6U);
    block_145:

                    return 1;
                }
            }
            return 1;
        }
        goto block_8;
    }
    goto block_8;
}
