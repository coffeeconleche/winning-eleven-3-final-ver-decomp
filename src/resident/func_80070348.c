/* Resident state/menu update. The PS1 branch retains measured GCC 2.7
 * allocation and access-order aids. Guest addresses and helper ABI word views
 * require guest-memory and helper adapters on a host; see analysis.md.
 */
#include "common.h"
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define MATCH_ASM __asm__
#define MATCH_ASM_VOLATILE __asm__ volatile
#else
#define REG_BIND(name)
#define MATCH_ASM(...)
#define MATCH_ASM_VOLATILE(...)
#endif
#define M2C_FIELD(base,type,off) (*(type)((u8 *)(base) + (off)))
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define HALF_AT(base,off) (*(u16 *)((u32)(off) + (u32)(base)))
#define REC_BYTE(base,idx) ({ register u8 *p REG_BIND("$2") = (base) + (idx) * 0x28; MATCH_ASM("" : "=r" (p) : "0" (p)); p[0x5DC4]; })
#define SIDE_EVEN(base,idx) ((u8 *)((u32)(idx) | (u32)(base)))
#define SIDE_ODD(base,idx) ((u8 *)(base) + (idx))
#define OBS_HALF(v) ({ register u32 y REG_BIND("$3") = (v); MATCH_ASM("" : "=r" (y) : "0" (y)); y; })
#define READ_ENTRY(idx) ({ register u32 off REG_BIND("$2") = (idx) * 2; MATCH_ASM("" : "=r" (off) : "0" (off)); *(u16 *)((u32)D_800FF6F0 + off); })
#else
#define HALF_AT(base,off) (*(u16 *)((u8 *)(base) + (off)))
#define REC_BYTE(base,idx) ((base)[(idx) * 0x28 + 0x5DC4])
#define SIDE_EVEN(base,idx) ((u8 *)(base) + (idx))
#define SIDE_ODD(base,idx) ((u8 *)(base) + (idx))
#define OBS_HALF(v) (v)
#define READ_ENTRY(idx) (D_800FF6F0[(idx)])
#endif
extern void func_8001CEE0(u32,u32,u32,s32,s32,u32,u32,s32);
extern void func_8001CDAC(u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern u32 func_8001D004(u32);
extern s32 func_8006F4A8(u32,u32); extern s32 func_8006FA60(u32,u32);
extern s32 func_8004FB68(u32); extern s32 func_8004FBC4(u32);
extern u32 func_8006EC80(u32); extern s32 func_8006FFC4(void);
extern void func_8006FDD4(void); extern void func_80020C14(void); extern void func_80072904(void);
extern void func_800AB620(s32); extern s32 func_800B6D78(void); extern s32 func_800198E8(s32);

extern u8 D_800C7BB8[];
extern u8 D_800C7C14[];
extern s16 D_800CA3E8[];
extern s16 D_800CA3EA[];
extern s16 D_800CA3EC[];
extern s16 D_800CA3EE[];
extern s16 D_800CA3F0[];
extern s16 D_800CA3F2[];
extern s16 D_800CA3F4[];
extern s16 D_800CA420[];
extern u8 D_800E6CC0[];
extern u8 D_800E7608[];
extern u16 D_800E760C;
extern u16 D_800E760E;
extern u16 D_800E7610;
extern u16 D_800E7612;
extern u16 D_800E7614;
extern u16 D_800E7616;
extern u8 D_800E7DEA;
extern u8 D_800EF839;
extern u8 D_800F0F72;
extern s8 D_800F106E;
extern u16 D_800FF6F0[];
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
/* No storage: this scalar view names the first existing array halfword. */
extern volatile u16 first_entry __asm__("D_800FF6F0");
#else
#define first_entry D_800FF6F0[0]
#endif
extern volatile u16 D_800FF6F2;
extern volatile u16 D_800FF6F4;
extern volatile u16 D_800FF6F6;
extern volatile u16 D_800FF6F8;
extern volatile u16 D_800FF6FA;
extern volatile u16 D_800FF6FC;
extern volatile u16 D_800FF6FE;
extern u8 D_800FF728;
extern u8 D_800FF740;
extern u8 D_800FF748[];
extern u8 D_8010A321;
extern u16 D_8010A5A4;
extern s8 D_8010A5DE;
extern u8 D_8010C1D0;

/* SIDE_EVEN uses OR only in the matching branch: the scratch base has
 * low 16 bits clear and the actual selector is a full unsigned byte. */
s32 func_80070348(void) {
    s16 temp_v1_12;
    register s16 var_a0_3 REG_BIND("$4");

    register s32 temp_a1_7 REG_BIND("$5");
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 temp_v1_10;

    s32 temp_v1_2;

    s32 temp_v1_5;
    s32 temp_v1_6;

    s32 var_a0;
    register s32 var_a0_2 REG_BIND("$4");
    register s32 var_s0 REG_BIND("$16");
    register s32 var_s1 REG_BIND("$17");
    u8 init_a, init_b, init_mode;
    u16 first_half, second_half;
    u32 w0, w1, w2, w3;
    register s32 eight REG_BIND("$21");
    register s32 var_s7 REG_BIND("$23");
    register u8 *base REG_BIND("$22") = D_800FF748;
    register u8 *scratch = (u8 *)0x1F800000;
    s32 var_v0;
    s32 var_v0_13;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;

    u16 temp_v0_2;
    u16 temp_v0_4;
    u16 temp_v1_11;

    register s32 var_a1 REG_BIND("$5");
    s32 var_a1_2;
    s32 var_a1_3;
    u16 var_v0_11;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a0_4;

    u32 temp_v1_8;
    u32 var_a1_4;
    u32 var_a1_5;
    u32 var_v1_2;

    register s32 var_v0_10 REG_BIND("$2");

    u8 var_v0_2;
    void *temp_a1;
    void *temp_v1;
    void *temp_v1_7;
    void *var_v0_4;

    var_s7 = 0;
    switch (D_8010A321) {                           /* switch 1 */
    case 0:                                         /* switch 1 */
        init_a = M2C_FIELD(base, u8 *, 0xABDE);
        init_b = M2C_FIELD(base, u8 *, 0xABDF);
        init_mode = scratch[0x333];
        D_8010A5DE = 0;
        D_800F0F72 = 0;
        D_800E7DEA = 0;
        M2C_FIELD(D_800E6CC0, u8 *, 0) = init_a;
        M2C_FIELD(D_800E6CC0, u8 *, 1) = init_b;
        var_s0 = 0;
        if (init_mode != 0) {
            register u16 *first REG_BIND("$8") = (u16 *)D_800E7608;
            register u16 *second REG_BIND("$7") = D_800FF6F0;
            register s32 one REG_BIND("$6") = 1;
            do {
                var_a0 = var_s0 & 0xFF;
                temp_a1 = base + ((var_a0 + 0x1A) * 0x28);
                if (M2C_FIELD(temp_a1, u8 *, 0x5DC4) != 0) {
                    register s32 off REG_BIND("$3") = var_a0 * 2;
                    register u16 first_value REG_BIND("$4");
                    register u16 second_value REG_BIND("$2");
                    MATCH_ASM("" : "=r" (off) : "0" (off));
                    first_value = M2C_FIELD(temp_a1, u16 *, 0x5DE0);
                    MATCH_ASM("" : "=r" (first_value) : "0" (first_value));
                    HALF_AT(first, off) = first_value;
                    second_value = M2C_FIELD(temp_a1, u16 *, 0x5DD0);
                    MATCH_ASM("" : "=r" (second_value) : "0" (second_value));
                    D_800F0F72 = one;
                    HALF_AT(second, off) = second_value;
                }
                var_s0 += 1;
            } while ((u32) (var_s0 & 0xFF) < 0xAU);
        } else {
            register s32 one REG_BIND("$5") = 1;
            if (scratch[0x29A] == 0) {
                register s32 one_true REG_BIND("$3") = 1;
                if (M2C_FIELD(base, u8 *, 0x61D4) != 0) {
                    register u16 x REG_BIND("$2") = M2C_FIELD(base, u16 *, 0x61EE);
                    register u16 y REG_BIND("$4") = M2C_FIELD(base, u16 *, 0x61F0);
                    D_800F0F72 = one_true;
                    M2C_FIELD(D_800E7608, u16 *, 0) = x;
                    M2C_FIELD(D_800E7608, u16 *, 2) = y;
                }
            } else {
                register u16 *second REG_BIND("$6") = D_800FF6F0;
                do {
                    var_a0_2 = var_s0 & 0xFF;
                    temp_v1 = base + ((var_a0_2 + 0x1A) * 0x28);
                    if (M2C_FIELD(temp_v1, u8 *, 0x5DC4) != 0) {
                        second_half = M2C_FIELD(temp_v1, u16 *, 0x5DD0);
                        D_800F0F72 = one;
                        second[var_a0_2] = second_half;
                    }
                    var_s0 += 1;
                } while ((u32) (var_s0 & 0xFF) < 0xAU);
            }
        }
        goto block_189;
    case 1:                                         /* switch 1 */
        if ((scratch[0x2A1] & 0xFF) == 1) {
            temp_v1_2 = scratch[0x2E1] & 0xFF;
            switch (temp_v1_2) {                    /* switch 2; irregular */
            case 0: case 1: case 2: case 3:
                if (scratch[0x2CE] == 0) {
                    D_800EF839 = 0;
                    var_v0_2 = 7;
                } else {
                case 4:                             /* switch 2 */
                    D_800EF839 = 2;
                    var_v0_2 = 3;
                }
                goto block_27;
            case 5:                                 /* switch 2 */
                D_800EF839 = 1;
                var_v0_2 = 7;
                goto block_27;
            }
        } else {
            D_800EF839 = 3;
            var_v0_2 = 4;
        block_27:
            D_800FF728 = var_v0_2;
        }
        goto block_189;
    case 2:                                         /* switch 1 */
        func_8001CEE0(7U, D_800FF740 + 0x50, 0U, 0, D_800EF839 == 2 ? 0x24 : 0, (eight = 8), 0U, (s16) (s32) *(const volatile u8 *)(scratch + 0x2A1));
        if (D_800EF839 != 2) {
            register s32 five REG_BIND("$17") = 5;
            register s32 row REG_BIND("$16");
            register s32 eight2 REG_BIND("$17");
            register s32 eight3 REG_BIND("$17");
            register u32 firstmode REG_BIND("$2") = scratch[0x2E1];
            s32 mode, key;
            MATCH_ASM("" : "=r" (firstmode) : "0" (firstmode));
            firstmode &= 0xFF;
            MATCH_ASM_VOLATILE ("" : "=r" (firstmode) : "0" (firstmode) : "$5");
            var_a1 = 0x5B;
            if (firstmode == five) {
                var_a1 = 0x5D;
            }
            MATCH_ASM_VOLATILE ("" : "=r" (var_a1) : "0" (var_a1) : "$16");
            {
                register u32 ordinal REG_BIND("$4") = 8;
                register u32 zeroarg REG_BIND("$6") = 0;
                MATCH_ASM_VOLATILE ("" : "=r" (ordinal), "=r" (zeroarg)
                : "0" (ordinal), "1" (zeroarg) : "$16");
                func_8001CEE0(ordinal, var_a1, zeroarg, 0, 0, eight, (row = 0x5C),
                (s16) (s32) *(D_800CA3E8 + (D_800EF839 * 7)));
            }
            if (scratch[0x2A1] == 0) {
                register u32 secondmode REG_BIND("$2") = scratch[0x2E1];
                MATCH_ASM_VOLATILE ("" : "=r" (secondmode) : "0" (secondmode) : "$5");
                var_a1_2 = 0x5A;
                if (secondmode == (u32)five) {
                    var_a1_2 = 0x5C;
                }
                func_8001CEE0(9U, var_a1_2, 0U, 0, 0, eight, row, 1);
            } else {
                func_8001CEE0(9U, *(D_800CA3EA + (D_800EF839 * 7)) + 0x51, 0U, 0, 0, eight, row, 1);
            }
            func_8001CEE0(0xAU, *(D_800CA3EC + (D_800EF839 * 7)) + 0x51, 0U, 0, D_800EF839 ? 0x12 : 0, 8, 0x5CU, 1);
            mode = D_800EF839;
            key = *(D_800CA3EE + mode * 7) + 0x51;
            if (mode != 3) {
                var_v0_3 = mode * 0x12;
            } else {
                var_v0_3 = -0x24;
            }
            func_8001CEE0(0xBU, key, 0U, 0, var_v0_3,
            ({
                MATCH_ASM_VOLATILE ("" : : : "memory", "$4", "$6", "$7");
                {
                    register u32 ordinal REG_BIND("$4") = 0xB;
                    register u32 zero6 REG_BIND("$6") = 0;
                    register u32 zero7 REG_BIND("$7") = 0;
                    MATCH_ASM_VOLATILE ("" : : "r" (ordinal), "r" (zero6), "r" (zero7) : "memory", "$16", "$17");
                }
                eight2 = 8;
            }), (row = 0x5C), 1);
            temp_v0 = D_800EF839 * 0xE;
            func_8001CEE0(0xCU, *((s16 *)((u8 *)D_800CA3F0 + temp_v0)) + 0x51, 0U, 0, 0, eight2, row, (s16) (s32) *((s16 *)((u8 *)D_800CA3F2 + temp_v0)));
            if (D_800EF839 != 3) {
                register u32 record REG_BIND("$5") = func_8001D004(*(D_800CA3F0 + (D_800EF839 * 7)) + 0x51);
                register s32 original REG_BIND("$2") = (s16)*(u16 *)(scratch + 0x336);
                register s32 quotient REG_BIND("$3");
                MATCH_ASM("" : "=r" (original) : "0" (original));
                quotient = original - 0x1A0;
                MATCH_ASM("" : "=r" (quotient) : "0" (quotient));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                if (quotient >= 0) quotient >>= 2;
                else {
                    quotient = original - 0x19D;
                    MATCH_ASM("" : "=r" (quotient) : "0" (quotient));
                    quotient >>= 2;
                }
#else
                quotient /= 4;
#endif
                MATCH_ASM("" : "=r" (quotient) : "0" (quotient), "r" (record));
                M2C_FIELD(record, s8 *, 0x19) = (s8) (0x20 - quotient);
            }
            if (scratch[0x2A1] == 0) {
                var_a1_3 = 0x58;
                if ((scratch[0x2E1] & 0xFF) == 5) {
                    var_a1_3 = 0x59;
                }
                func_8001CEE0(0xDU, var_a1_3, 0U, 0, -0x24, 8, 0x5C, 1);
            } else {
                func_8001CEE0(0xDU, *(D_800CA3F2 + (D_800EF839 * 7)) + 0x51, 0U, 0, 0, 8, 0x5C, 1);
            }
            {
                register u32 ordinal REG_BIND("$4") = 0xE;
                register u32 zero2 REG_BIND("$6") = 0;
                register s32 zeroarg REG_BIND("$7") = 0;
                MATCH_ASM("" : "=r" (ordinal), "=r" (zero2), "=r" (zeroarg) : "0" (ordinal), "1" (zero2), "2" (zeroarg));
                temp_v1_5 = D_800EF839 * 0xE;
                func_8001CEE0(ordinal, *((s16 *)((u8 *)D_800CA3F4 + temp_v1_5)) + 0x51, zero2, zeroarg, 0, (eight3 = 8), 0x5C, (s16) (s32) *((s16 *)((u8 *)D_800CA3F4 + temp_v1_5)));
            }
            func_8001CEE0(0x10U, 0x5EU, 0U, 0, 0, eight3, 0U, (s16) (s32) *(D_800CA3E8 + (D_800EF839 * 7)));
            func_8001CEE0(0x11U, 0x5EU, 0U, 0, 0x12, eight3, 0U, 1);
            func_8001CEE0(0x12U, 0x5EU, 0U, 0, 0x24, eight3, 0U, 1);
            func_8001CEE0(0x13U, 0x5EU, 0U, 0, 0x36, eight3, 0U, 1);
            func_8001CEE0(0x14U, 0x5EU, 0U, 0, 0x48, eight3, 0U, 1);
            func_8001CEE0(0x15U, 0x5EU, 0U, 0, 0x5A, eight3, 0U, (s16) (s32) *(D_800CA3F2 + (D_800EF839 * 7)));
            func_8001CEE0(0x16U, 0x5EU, 0U, 0, 0x6C, eight3, 0U, (s16) (s32) *(D_800CA3F4 + (D_800EF839 * 7)));
            {
                register u32 returned REG_BIND("$2") = func_8001D004(0x54U);
                register u32 record REG_BIND("$5");
                register u32 initial_position REG_BIND("$3") = scratch[0x2E6];
                MATCH_ASM("" : "=r" (initial_position) : "0" (initial_position));
                if (initial_position < 5U) {
                    record = returned;
                    MATCH_ASM("" : "=r" (record) : "0" (record));
                    M2C_FIELD(record, u8 *, 0x24) = 0xFF;
                    M2C_FIELD(record, u8 *, 0x25) = 0x1C;
                    M2C_FIELD(record, u8 *, 0x28) = (u8) ((scratch[0x2E6] * 0x10) - 0x80);
                    if ((u32) (scratch[0x2E6] - 3) < 2U) {
                        M2C_FIELD(record, u8 *, 0x25) = 0x20;
                        M2C_FIELD(record, u16 *, 0x2A) = 0x1A;
                    } else {
                        M2C_FIELD(record, u16 *, 0x2A) = 0x22;
                    }
                } else {
                    register s32 position REG_BIND("$2");
                    record = returned;
                    MATCH_ASM("" : "=r" (record) : "0" (record));
                    M2C_FIELD(record, u8 *, 0x24) = 0;
                    M2C_FIELD(record, u8 *, 0x25) = 0x10;
                    position = scratch[0x2E6];
                    MATCH_ASM("" : "=r" (position) : "0" (position));
                    M2C_FIELD(record, u16 *, 0x2A) = 0x16;
                    position = position * 0x10 - 0xD0;
                    MATCH_ASM("" : "=r" (position) : "0" (position));
                    M2C_FIELD(record, u8 *, 0x28) = (u8)position;
                }

            }
        } else {
            func_8001CEE0(9U, 0x5BU, 0U, 0, 0x1B, eight, 0x5CU, 1);
            func_8001CEE0(0xAU, 0x56U, 0U, 0, -0x2D, eight, 0x5CU, 1);
            func_8001CEE0(0xBU, 0x58U, 0U, 0, -0x2D, eight, 0x5CU, 1);
            func_8001CEE0(0x12U, 0x5EU, 0U, 0, 0x1B, eight, 0U, 1);
            func_8001CEE0(0x13U, 0x5EU, 0U, 0, 0x2D, eight, 0U, 1);
            func_8001CEE0(0x14U, 0x5EU, 0U, 0, 0x3F, eight, 0U, 1);
        }
        if ((scratch[0x2E1] & 0xFF) == 5) {
            M2C_FIELD(func_8001D004(0x52U), s8 *, 4) = (s8) ((M2C_FIELD(base, u8 *, 0xABDE) * 0x10) + 0x40);
        }
        {
            register s32 shared_eight REG_BIND("$17");
            register s32 shared_one REG_BIND("$16");
            register u32 ordinal REG_BIND("$4") = 0xF;
            register u32 key REG_BIND("$5") = 0x5F;
            register u32 zero6 REG_BIND("$6") = 0;
            register u32 zero7 REG_BIND("$7") = 0;
            MATCH_ASM_VOLATILE ("" : "=r" (ordinal), "=r" (key), "=r" (zero6), "=r" (zero7) : "0" (ordinal), "1" (key), "2" (zero6), "3" (zero7) : "$16", "$17");
            func_8001CEE0(ordinal, key, zero6, zero7, 0, (shared_eight = 8), 0U, (shared_one = 1));
            func_8001CEE0(0x19U, 0x60U, 0U, 0, 0, shared_eight, 0U, shared_one);
        }
        {
            register u32 points REG_BIND("$5") = func_8001D004(0x60U);
            var_s0 = 0;
            temp_a2 = (u8) D_800EF839 < 2U;
            temp_v1_6 = (3 - D_800EF839) * 9;
            do {
                var_v1_2 = var_s0 & 0xFF;
                var_a0_3 = -0x40;
                if (var_v1_2 < 2U) {
                    var_v0_4 = (void *)((var_v1_2 * 0xC) + points);
                    if (temp_a2 == 0) {
                        var_a0_3 = temp_v1_6 - 0x25;
                    }
                } else {
                    var_a0_3 = 0x44;
                    var_v0_4 = (void *)((var_v1_2 * 0xC) + points);
                    if (temp_a2 == 0) {
                        var_a0_3 = 0x29 - temp_v1_6;
                    }
                }
                MATCH_ASM("" : "=r" (var_a0_3) : "0" (var_a0_3));
                M2C_FIELD(var_v0_4, s16 *, 8) = var_a0_3;
                MATCH_ASM("" : : "r" (points));
                var_s0 += 1;
            } while ((u32) (var_s0 & 0xFF) < 4U);
        }
        if ((u8) D_800EF839 >= 2U) {
            var_s0 = 0;
            do {
                var_v0_5 = var_s0 & 0xFF;
                temp_v1_7 = base + ((var_v0_5 + 8) * 0x28);
                if (M2C_FIELD(temp_v1_7, u8 *, 0x5DC4) != 0) {
                    M2C_FIELD(temp_v1_7, u16 *, 0x5DD2) = (u16) (M2C_FIELD(temp_v1_7, u16 *, 0x5DD2) + 9);
                }
                var_s0 += 1;
            } while ((u32) (var_s0 & 0xFF) < 0x10U);
        }
        {
            register s32 magnitude REG_BIND("$4");
            {
                register s32 indicator REG_BIND("$2") = D_800E7DEA;
                register s32 nine REG_BIND("$3");
                MATCH_ASM("" : "=r" (indicator) : "0" (indicator));
                nine = indicator * 9;
                MATCH_ASM("" : "=r" (nine) : "0" (nine));
                magnitude = nine * 2;
            }
            MATCH_ASM_VOLATILE ("" : "=r" (magnitude) : "0" (magnitude) : "memory");
            {
                register s32 mode REG_BIND("$3") = D_800EF839;
                MATCH_ASM("" : "=r" (mode) : "0" (mode));
                if ((u32)mode >= 2U) {
                    register u32 summed REG_BIND("$2");
                    mode = (3 - mode) * 9;
                    MATCH_ASM("" : "=r" (mode) : "0" (mode), "r" (magnitude));
                    summed = magnitude + 0xFFE2;
                    MATCH_ASM("" : "=r" (summed) : "0" (summed), "r" (mode));
                    var_a1_4 = mode + summed;
                } else {
                    register u32 arg REG_BIND("$5") = magnitude;
                    MATCH_ASM("" : "=r" (arg) : "0" (arg));
                    var_a1_4 = arg + 0xFFC7;
                }
            }
            func_8006F4A8(0xFU, var_a1_4);
        }
        var_s0 = 0;
        var_s1 = 0;
        do {
            var_v0_6 = var_s0 & 0xFF;
            temp_a0_2 = var_v0_6 + 8;
            if (REC_BYTE(base, temp_a0_2) != 0) {
                {
                    register s32 old_count REG_BIND("$2") = var_s1;
                    u8 chosen = D_800E7DEA;
                    MATCH_ASM("" : "=r" (old_count) : "0" (old_count));
                    var_s1 += 1;
                    if ((old_count & 0xFF) == chosen) {
                        func_8006FA60(temp_a0_2, 0xFU);
                    }
                }
            }
            var_s0 += 1;
        } while ((u32) (var_s0 & 0xFF) < 8U);
        if (D_800F0F72 != 0) {
            if (scratch[0x333] != 0) {
                register u32 count REG_BIND("$18");
                {
                    register u32 ordinal REG_BIND("$4") = 0x1A;
                    register u32 key REG_BIND("$5") = 0x7F;
                    count = 7;
                    MATCH_ASM("" : "=r" (ordinal), "=r" (key), "=r" (count)
                    : "0" (ordinal), "1" (key), "2" (count));
                    {
                        register u32 half20 REG_BIND("$3") = M2C_FIELD(D_800E7608, u16 *, 0);
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = first_entry;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_EVEN(scratch, side);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, key, 0U, x, 0U, count, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x1B;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = M2C_FIELD(D_800E7608, u16 *, 2);
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6F2;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_ODD(scratch, side ^ 1);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x80U, 0U, x, 0U, count, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x1C;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E760C;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6F4;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_EVEN(scratch, side);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x7DU, 0U, x, 0U, 0xAU, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x1D;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E760E;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6F6;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_ODD(scratch, side ^ 1);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x7EU, 0U, x, 0U, 0xAU, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x1E;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E7610;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6F8;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_EVEN(scratch, side);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x7BU, 0U, x, 0U, 6U, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x1F;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E7612;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6FA;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_ODD(scratch, side ^ 1);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x7CU, 0U, x, 0U, 6U, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x20;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E7614;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6FC;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_EVEN(scratch, side);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x81U, 0U, x, 0U, 0xAU, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
                {
                    register u32 ordinal REG_BIND("$4") = 0x21;
                    MATCH_ASM("" : "=r" (ordinal) : "0" (ordinal));
                    {
                        register u32 half20 REG_BIND("$3") = D_800E7616;
                        register u32 side REG_BIND("$2");
                        register u32 x REG_BIND("$7");
                        MATCH_ASM_VOLATILE ("" : "=r" (half20) : "0" (half20) : "memory");
                        side = *(volatile u8 *)(scratch + 0x2E0);
                        __asm__ ("" : "=r" (side) : "0" (side), "r" (half20));
                        x = D_800FF6FE;
                        __asm__ ("" : "=r" (x) : "0" (x), "r" (side));
                        {
                            register u8 *address REG_BIND("$2") = SIDE_ODD(scratch, side ^ 1);
                            MATCH_ASM("" : "=r" (half20) : "0" (half20), "r" (address));
                            func_8001CDAC(ordinal, 0x82U, 0U, x, 0U, 0xAU, 0U, 0x1000U, half20, 0U, 0U, 0x80U, 0x80U, 0x80U, 0U, M2C_FIELD(address, u8 *, 0x334));
                        }
                    }
                }
            } else {
                temp_v1_8 = scratch[0x29A] & 0xFF;
                switch (temp_v1_8) {                /* switch 3 */
                case 12:                            /* switch 3 */
                    var_v0_7 = 3;
                    break;
                case 0:                             /* switch 3 */
                    var_v0_7 = 9;
                    break;
                case 9:                             /* switch 3 */
                    var_v0_7 = 1;
                    break;
                case 4:                             /* switch 3 */
                    var_v0_7 = 2;
                    break;
                case 3:                             /* switch 3 */
                    var_v0_7 = 0;
                    break;
                default:                            /* switch 3 */
                    var_v0_7 = 0xFF;
                    break;
                }
                {
                    register s32 raw REG_BIND("$2") = var_v0_7;
                    register u32 selection REG_BIND("$3");
                    MATCH_ASM("" : "=r" (raw) : "0" (raw));
                    selection = raw & 0xFF;
                    MATCH_ASM("" : "=r" (selection) : "0" (selection));
                    if (selection != 0xFF) {
                        if (selection == 9) {
                            func_8001CDAC(0x1AU, 0x23U, 0U, 0U, 0U, 6U, 0U,
                            M2C_FIELD(D_800E7608, u16 *, 0), M2C_FIELD(D_800E7608, u16 *, 2),
                            0U, 0U, 0x80U, 0x80U, 0x80U, 0U, 1U);
                        } else {
                            var_s0 = 0;
                            if (D_800C7BB8[selection] != 0) {
                                register u32 selected REG_BIND("$17") = selection;
                                register u8 *row_ptr REG_BIND("$18");
                                MATCH_ASM("" : "=r" (selected) : "0" (selected));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                                {
                                    register u32 table REG_BIND("$3") = (u32)D_800C7C14;
                                    register u32 offset REG_BIND("$2");
                                    MATCH_ASM("" : "=r" (table) : "0" (table), "r" (selected));
                                    offset = selected * 10;
                                    MATCH_ASM("" : "=r" (offset) : "0" (offset), "r" (table));
                                    row_ptr = (u8 *)(offset + table);
                                }
#else
                                row_ptr = D_800C7C14 + selected * 10;
#endif
                                do {
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                                    register u32 index REG_BIND("$2") = var_s0 & 0xFF;
                                    register u32 ordinal REG_BIND("$4");
                                    register u32 zeroarg REG_BIND("$6");
                                    register u32 keyaddr REG_BIND("$3");
                                    MATCH_ASM("" : "=r" (index) : "0" (index));
                                    ordinal = index + 0x1A;
                                    zeroarg = 0;
                                    MATCH_ASM("" : "=r" (ordinal), "=r" (zeroarg)
                                    : "0" (ordinal), "1" (zeroarg), "r" (index));
                                    keyaddr = (u32)row_ptr + index;
                                    MATCH_ASM("" : "=r" (keyaddr) : "0" (keyaddr));
                                    index *= 2;
                                    MATCH_ASM("" : "=r" (index) : "0" (index), "r" (ordinal), "r" (keyaddr));
                                    var_s0 += 1;
                                    func_8001CEE0(ordinal, *(u8 *)keyaddr - 0x38, zeroarg,
                                    *(u16 *)((u32)D_800FF6F0 + index) + 8, 0, 6U, 0U, 1);
#else
                                    var_v0_8 = var_s0 & 0xFF;
                                    var_s0 += 1;
                                    func_8001CEE0(var_v0_8 + 0x1A, row_ptr[var_v0_8] - 0x38, 0U,
                                    D_800FF6F0[var_v0_8] + 8, 0, 6U, 0U, 1);
#endif
                                    MATCH_ASM_VOLATILE ("" : : "r" (scratch) : "memory");
                                } while ((u32) (var_s0 & 0xFF) < D_800C7BB8[selected]);
                            }
                        }
                    }
                }
            }
        }
        goto block_189;
    case 3: {                                       /* switch 1 */
            register s32 status REG_BIND("$2") = func_8004FB68(0U);
            MATCH_ASM("" : "=r" (status) : "0" (status));
            if (status != 0) {
                temp_v0_2 = func_8006EC80(func_8006FFC4() & 0xFF);
                D_8010A5A4 = temp_v0_2;
                temp_v1_10 = temp_v0_2 & 0xFFFF;
                if ((temp_v1_10 == 0x1000) || (temp_v1_10 == 0x4000)) {
                    var_s0 = 0;
                    var_s1 = 0;
                    do {
                        var_v0_9 = var_s0 & 0xFF;
                        temp_a0_3 = var_v0_9 + 8;
                        if (REC_BYTE(base, temp_a0_3) != 0) {
                            {
                                register s32 old_count REG_BIND("$2") = var_s1;
                                u8 chosen = D_800E7DEA;
                                MATCH_ASM("" : "=r" (old_count) : "0" (old_count));
                                var_s1 += 1;
                                if ((old_count & 0xFF) == chosen) {
                                    func_8006FA60(temp_a0_3, 0x5CU);
                                }
                            }
                        }
                        var_s0 += 1;
                    } while ((u32) (var_s0 & 0xFF) < 7U);
                }
                temp_v1_11 = D_8010A5A4;
                switch (temp_v1_11) {                   /* switch 4; irregular */
                case 0x1000:
                    if (D_800E7DEA == 0) {
                        var_v0_10 = D_800FF728 - 1;
                    } else {
                        var_v0_10 = D_800E7DEA - 1;
                        D_800E7DEA = (u8)var_v0_10;
                    }
                    goto block_128;
                case 0x4000: {
                        register s32 limit REG_BIND("$2") = D_800FF728;
                        register s32 selected REG_BIND("$3");
                        MATCH_ASM_VOLATILE ("" : "=r" (limit) : "0" (limit) : "memory");
                        selected = D_800E7DEA;
                        MATCH_ASM("" : "=r" (selected) : "0" (selected), "r" (limit));
                        if (selected < limit - 1) {
                            var_v0_10 = selected + 1;
                            D_800E7DEA = (u8)var_v0_10;
                        } else {
                            var_v0_10 = 0;
                        }
                        goto block_128;
                    }
                block_128:
                    MATCH_ASM("" : "=r" (var_v0_10) : "0" (var_v0_10));
                    D_800E7DEA = (u8)var_v0_10;
                    func_800AB620(0x50D);
                    break;
                case 0x8000:                            /* switch 4 */
                case 0x2000:                            /* switch 4 */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                    {
                        register u32 index REG_BIND("$3") = D_800EF839;
                        register u32 table REG_BIND("$4");
                        register u32 row REG_BIND("$2");
                        MATCH_ASM_VOLATILE ("" : "=r" (index) : "0" (index) : "memory");
                        table = (u32)D_800CA420;
                        MATCH_ASM("" : "=r" (table) : "0" (table), "r" (index));
                        row = index * 14;
                        MATCH_ASM("" : "=r" (row) : "0" (row), "r" (table));
                        index = D_800E7DEA;
                        MATCH_ASM("" : "=r" (index) : "0" (index), "r" (row), "r" (table));
                        row += table;
                        MATCH_ASM("" : "=r" (index), "=r" (row) : "0" (index), "1" (row));
                        index = index * 2 + row;
                        temp_v1_12 = *(s16 *)index;
                    }
#else
                    temp_v1_12 = *((s16 *)((u8 *)D_800CA420 + D_800E7DEA * 2 + D_800EF839 * 0xE));
#endif
                    if (temp_v1_12 != 1) {
                        if (temp_v1_12 == 8) {
                            if (D_8010A5A4 == 0x8000) {
                                var_v0_11 = (*(u16 *)(scratch + 0x336)) + 4;
                            } else {
                                var_v0_11 = (*(u16 *)(scratch + 0x336)) - 4;
                            }
                            (*(u16 *)(scratch + 0x336)) = var_v0_11;
                            {
                                u32 key;
                                register u32 record REG_BIND("$5");
                                register s32 original REG_BIND("$2");
                                register s32 quotient REG_BIND("$3");
                                {
                                    register u32 current REG_BIND("$4") = *(volatile u16 *)(scratch + 0x336);
                                    register u32 mode REG_BIND("$3");
                                    MATCH_ASM("" : "=r" (current) : "0" (current));
                                    if ((s16)current >= 0x1A0) {
                                        if ((s16)current >= 0x221) current = 0x220;
                                    } else {
                                        current = 0x1A0;
                                    }
                                    mode = D_800EF839;
                                    MATCH_ASM("" : "=r" (mode) : "0" (mode), "r" (current));
                                    *(u16 *)(scratch + 0x336) = (u16)current;
                                    MATCH_ASM_VOLATILE ("" : "=r" (mode) : "0" (mode) : "memory");
                                    key = *(D_800CA3F0 + mode * 7) + 0x51;
                                }
                                record = func_8001D004(key);
                                original = (s16)*(u16 *)(scratch + 0x336);
                                MATCH_ASM("" : "=r" (original) : "0" (original));
                                quotient = original - 0x1A0;
                                MATCH_ASM("" : "=r" (quotient) : "0" (quotient));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                                if (quotient >= 0) quotient >>= 2;
                                else {
                                    quotient = original - 0x19D;
                                    MATCH_ASM("" : "=r" (quotient) : "0" (quotient));
                                    quotient >>= 2;
                                }
#else
                                quotient /= 4;
#endif
                                MATCH_ASM("" : "=r" (quotient) : "0" (quotient), "r" (record));
                                M2C_FIELD(record, s8 *, 0x19) = (s8) (0x20 - quotient);
                            }
                        }
                    } else {
                        {
                            register s32 value REG_BIND("$2");
                            if (D_8010A5A4 == 0x8000) {
                                value = scratch[0x2E6];
                                MATCH_ASM("" : "=r" (value) : "0" (value));
                                if (value != 0) {
                                    value -= 1;
                                    scratch[0x2E6] = (u8)value;
                                } else {
                                    value = 7;
                                }
                            } else {
                                register u32 current REG_BIND("$3") = scratch[0x2E6];
                                MATCH_ASM("" : "=r" (current) : "0" (current));
                                if (current < 7U) {
                                    value = current + 1;
                                    scratch[0x2E6] = (u8)value;
                                } else {
                                    value = 0;
                                }
                            }
                            MATCH_ASM("" : "=r" (value) : "0" (value));
                            scratch[0x2E6] = (u8)value;
                            MATCH_ASM_VOLATILE ("" : : "r" (scratch) : "memory");
                        }
                        {
                            register u32 flag REG_BIND("$2") = scratch[0x2A1];
                            MATCH_ASM("" : "=r" (flag) : "0" (flag));
                            if ((flag & 0xFF) == 1) {
                                scratch[0x2F0] = 0;
                                MATCH_ASM_VOLATILE ("" : : "r" (scratch) : "memory");
                                {
                                    register u32 a REG_BIND("$2") = *(u32 *)(scratch + 0x1F0);
                                    register u32 b REG_BIND("$3") = *(u32 *)(scratch + 0x1F4);
                                    register u32 c REG_BIND("$4") = *(u32 *)(scratch + 0x1F8);
                                    register u32 d REG_BIND("$5") = *(u32 *)(scratch + 0x1FC);
                                    MATCH_ASM("" : "=r" (a), "=r" (b), "=r" (c), "=r" (d)
                                    : "0" (a), "1" (b), "2" (c), "3" (d));
                                    *(u32 *)(scratch + 0x210) = a;
                                    *(u32 *)(scratch + 0x214) = b;
                                    *(u32 *)(scratch + 0x218) = c;
                                    *(u32 *)(scratch + 0x21C) = d;
                                }
                                MATCH_ASM_VOLATILE ("" : : "r" (scratch) : "memory");
                                {
                                    register u32 a REG_BIND("$2") = *(u32 *)(scratch + 0x200);
                                    register u32 b REG_BIND("$3") = *(u32 *)(scratch + 0x204);
                                    register u32 c REG_BIND("$4") = *(u32 *)(scratch + 0x208);
                                    register u32 d REG_BIND("$5") = *(u32 *)(scratch + 0x20C);
                                    MATCH_ASM("" : "=r" (a), "=r" (b), "=r" (c), "=r" (d)
                                    : "0" (a), "1" (b), "2" (c), "3" (d));
                                    *(u32 *)(scratch + 0x220) = a;
                                    *(u32 *)(scratch + 0x224) = b;
                                    *(u32 *)(scratch + 0x228) = c;
                                    *(u32 *)(scratch + 0x22C) = d;
                                }
                            }
                        }
                        {
                            register u32 record REG_BIND("$5") = func_8001D004(0x54U);
                            if ((u8) scratch[0x2E6] < 5U) {
                                M2C_FIELD(record, u8 *, 0x24) = 0xFF;
                                M2C_FIELD(record, u8 *, 0x25) = 0x1C;
                                M2C_FIELD(record, u8 *, 0x28) = (u8) ((scratch[0x2E6] * 0x10) - 0x80);
                                if ((u32) (scratch[0x2E6] - 3) < 2U) {
                                    M2C_FIELD(record, u8 *, 0x25) = 0x20;
                                    M2C_FIELD(record, u16 *, 0x2A) = 0x1A;
                                } else {
                                    M2C_FIELD(record, u16 *, 0x2A) = 0x22;
                                }
                            } else {
                                register s32 position REG_BIND("$2");
                                M2C_FIELD(record, u8 *, 0x24) = 0;
                                M2C_FIELD(record, u8 *, 0x25) = 0x10;
                                position = scratch[0x2E6];
                                MATCH_ASM("" : "=r" (position) : "0" (position));
                                M2C_FIELD(record, u16 *, 0x2A) = 0x16;
                                position = position * 0x10 - 0xD0;
                                MATCH_ASM("" : "=r" (position) : "0" (position));
                                M2C_FIELD(record, u8 *, 0x28) = (u8)position;
                            }
                            MATCH_ASM("" : : "r" (record));
                        }
                        func_80020C14();
                        func_80072904();
                    }
                    break;
                case 0x20:                              /* switch 4 */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
                    {
                        register u32 index REG_BIND("$3") = D_800EF839;
                        register u32 table REG_BIND("$4");
                        register u32 row REG_BIND("$2");
                        MATCH_ASM_VOLATILE ("" : "=r" (index) : "0" (index) : "memory");
                        table = (u32)D_800CA420;
                        MATCH_ASM("" : "=r" (table) : "0" (table), "r" (index));
                        row = index * 14;
                        MATCH_ASM("" : "=r" (row) : "0" (row), "r" (table));
                        index = D_800E7DEA;
                        MATCH_ASM("" : "=r" (index) : "0" (index), "r" (row), "r" (table));
                        row += table;
                        MATCH_ASM("" : "=r" (index), "=r" (row) : "0" (index), "1" (row));
                        index = index * 2 + row;
                        temp_v0_4 = *(u16 *)index;
                    }
#else
                    temp_v0_4 = *((u16 *)((u8 *)D_800CA420 + D_800E7DEA * 2 + D_800EF839 * 0xE));
#endif
                    D_8010C1D0 = (u8) temp_v0_4;
                    temp_v0_5 = temp_v0_4 & 0xFF;
                    switch (temp_v0_5) {                /* switch 5 */
                    case 2:                             /* switch 5 */
                    case 5:                             /* switch 5 */
                    case 6: {                           /* switch 5 */
                            register u32 next REG_BIND("$2");
                            func_800AB620(0x528);
                            next = D_8010C1D0;
                            MATCH_ASM_VOLATILE ("" : "=r" (next) : "0" (next) : "memory");
                            M2C_FIELD(base, u8 *, 0xABD9) = 0U;
                            M2C_FIELD(base, u8 *, 0xABD8) = (u8)next;
                            break;
                        }
                    case 3:                             /* switch 5 */
                    case 4:                             /* switch 5 */
                        M2C_FIELD(base, u8 *, 0xABD9) = (u8) (M2C_FIELD(base, u8 *, 0xABD9) + 1);
                        func_800AB620(0x528);
                        break;
                    case 7:                             /* switch 5 */
                        func_800AB620(0x528);
                        var_s7 = 2;
                        break;
                    }
                    if (((scratch[0x2E1] & 0xFF) == 5) && ((M2C_FIELD(D_800E6CC0, u8 *, 0) != M2C_FIELD(base, u8 *, 0xABDE)) || (M2C_FIELD(D_800E6CC0, u8 *, 1) != M2C_FIELD(base, u8 *, 0xABDF)))) {
                        if (M2C_FIELD(D_800E6CC0, u8 *, 0) == 1) {
                            M2C_FIELD(base, s8 *, 0x6314) = 0;
                        }
                        D_8010A5DE = 1;
                    }
                    break;
                case 0x40:                              /* switch 4 */
                    if (scratch[0x2A1] != 0) {
                    case 0x800:                         /* switch 4 */
                        if (((scratch[0x2E1] & 0xFF) == 5) && ((M2C_FIELD(D_800E6CC0, u8 *, 0) != M2C_FIELD(base, u8 *, 0xABDE)) || (M2C_FIELD(D_800E6CC0, u8 *, 1) != M2C_FIELD(base, u8 *, 0xABDF)))) {
                            if (M2C_FIELD(D_800E6CC0, u8 *, 0) == 1) {
                                M2C_FIELD(base, s8 *, 0x6314) = 0;
                            }
                            D_8010A5DE = 1;
                        }
                        func_800AB620(0x529);
                        var_s7 = 2;
                    }
                    break;
                }
                temp_v1_11 = D_8010A5A4;
                if ((temp_v1_11 == 0x1000) || (var_v0 = var_s7, (temp_v1_11 == 0x4000))) {
                    {
                        register s32 nine REG_BIND("$3") = D_800E7DEA * 9;
                        MATCH_ASM("" : "=r" (nine) : "0" (nine));
                        temp_a1_7 = nine * 2;
                    }
                    if ((u8) D_800EF839 >= 2U) {
                        register s32 difference REG_BIND("$2") = 3 - D_800EF839;
                        register s32 factor REG_BIND("$3");
                        register u32 summed REG_BIND("$2");
                        MATCH_ASM("" : "=r" (difference) : "0" (difference), "r" (temp_a1_7));
                        factor = difference * 9;
                        MATCH_ASM("" : "=r" (factor) : "0" (factor), "r" (temp_a1_7));
                        summed = temp_a1_7 + 0xFFE2;
                        MATCH_ASM("" : "=r" (summed) : "0" (summed), "r" (factor));
                        var_a1_5 = factor + summed;
                    } else {
                        var_a1_5 = temp_a1_7 + 0xFFC7;
                    }
                    func_8006F4A8(0xFU, var_a1_5);
                    var_s0 = 0;
                    var_s1 = 0;
                    do {
                        var_v0_13 = var_s0 & 0xFF;
                        temp_a0_4 = var_v0_13 + 8;
                        if (REC_BYTE(base, temp_a0_4) != 0) {
                            {
                                register s32 old_count REG_BIND("$2") = var_s1;
                                u8 chosen = D_800E7DEA;
                                MATCH_ASM("" : "=r" (old_count) : "0" (old_count));
                                var_s1 += 1;
                                if ((old_count & 0xFF) == chosen) {
                                    func_8006FA60(temp_a0_4, 0xFU);
                                }
                            }
                        }
                        var_s0 += 1;
                    } while ((u32) (var_s0 & 0xFF) < 7U);
                    return var_s7;
                }
                /* Preserve this native return join. */
                return var_v0;
            }
            return status;
        }
    case 4: {
            register s32 status REG_BIND("$2") = func_8004FBC4(0U);
            MATCH_ASM("" : "=r" (status) : "0" (status));
            if (status != 0) {
                func_8006FDD4();
                D_800F106E = 1;
                func_800B6D78();
                goto block_189;
            }
            return status;
        }
    block_189:
        {
            register s32 state REG_BIND("$2") = M2C_FIELD(base, u8 *, 0xABD9) + 1;
            MATCH_ASM("" : "=r" (state) : "0" (state));
            M2C_FIELD(base, u8 *, 0xABD9) = (u8) state;
        }
        MATCH_ASM("" : "=r" (var_s7) : "0" (var_s7));
        return var_s7;
    case 5:
        if (func_800198E8((s32) D_8010C1D0) != 0) {
            u8 next = D_8010C1D0;
            M2C_FIELD(base, u8 *, 0xABD9) = 0U;
            M2C_FIELD(base, u8 *, 0xABD8) = next;
        }
    default: {
            register s32 result REG_BIND("$2") = var_s7;
            MATCH_ASM("" : "=r" (result) : "0" (result));
            return result;
        }
    }

}
