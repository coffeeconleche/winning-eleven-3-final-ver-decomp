#include "common.h"

typedef struct Record {
    u8 pad000[2]; s16 h002, h004, h006;
    u32 w008; u8 pad00c[4]; u32 w010;
    u8 pad014[0x379]; u8 b38d; u16 h38e;
    u8 pad390[2]; u8 b392; u8 pad393; u16 h394;
    u8 b396, b397, b398, b399, pad39a, b39b;
    u8 pad39c[8]; u8 b3a4; u8 pad3a5[5]; u8 b3aa;
    u8 pad3ab[5]; u8 b3b0; u8 pad3b1; u8 b3b2; u8 pad3b3; u8 b3b4;
    u8 pad3b5[13]; s16 h3c2, h3c4, h3c6, h3c8, h3ca;
    u8 b3cc, pad3cd; s16 h3ce; u8 pad3d0, b3d1;
} Record;
typedef struct {
    u8 unknown000[0x38D];
    u8 byte38D;
    u8 unknown38E[0xB];
    u8 byte399;
    u8 unknown39A;
    u8 byte39B;
    u8 unknown39C[4];
    u32 word3A0;
    u8 unknown3A4[0x24];
    s16 half3C8;
} Resident3EF94View;

#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
#define ACTUAL_MOD24_CALL(value) __extension__ ({ \
    register u32 n_ __asm__("$2") = (u32)(value); \
    register u32 magic_ __asm__("$3"); \
    register u32 hi_ __asm__("$8"); \
    register u32 q_ __asm__("$4"); \
    register u32 r_ __asm__("$2"); \
    unsigned long long p_; u32 hh_; \
    __asm__("" : "=r"(n_) : "0"(n_)); \
    magic_ = 0xAAAAAAABU; \
    __asm__("" : "=r"(magic_) : "0"(magic_)); \
    p_ = (unsigned long long)n_ * magic_; \
    __asm__("" : "=h"(hh_) : "x"(p_)); \
    hi_ = hh_; __asm__("" : : "r"(hi_)); \
    q_ = hi_ >> 4; __asm__("" : : "r"(q_), "r"(n_)); \
    r_ = n_ - q_ * 24U; __asm__("" : : "r"(r_)); r_; \
})
#else
#define ACTUAL_MOD24_CALL(value) ((u32)(value) % 24U)
#endif

extern u8 D_800FF748[], D_800C6C6C[], D_8010C32E[];
extern void func_8002D9F4(u8 *);
extern s32 func_8001E5A4(u32,s32), func_8001E694(u32,s32), func_8001E6B8(s32);
extern u32 func_8002EB3C(u32,u32), func_8002ECB0(u8 *,u32,u32);
extern u32 func_8002F2B0(Record *,u32,u32,u32,u32,u32,u32,s32,s32);
extern void func_8002F554(Record *);
extern s32 func_8002F6C8(u32);
extern u32 func_80049D94(u8 *);
extern void func_8004B0F0(u8 *,u32,u32,u32), func_800512B8(u8 *,u32);
extern s32 func_80052C6C(u8 *);
extern u8 func_80052D90(Resident3EF94View *);
extern u32 func_8005B36C(s32,s32,s32,s32), func_8005B61C(u32,u32,u32,u32);
extern s32 func_8005C7A0(u32), func_8005CE30(u32);
extern void func_800676C4(u32,s16,s16,u8), func_80067860(u32,s32,s32,u32,u32,u32), func_800AB620(u32);
extern u32 func_800B1128(u32);

void func_8002D9F4(u8 *input) {
    Record *arg0 = (Record *)input;
    u8 sp28;
    Record *temp_s0_3;
    Record *temp_s0_5;
    Record *var_s0_2;
    register Record *var_s4 __asm__("$20");
    register u8 *scratch __asm__("$22") = (u8 *)0x1F800000;
    s16 temp_a0;
    register s32 temp_a0_2 __asm__("$16");
    s16 temp_a0_4;
    register s32 temp_a1_3 __asm__("$5");
    s16 temp_a1_4;
    s16 temp_s0;
    s16 temp_v1_4;
    s32 temp_v1_8;
    register s16 var_s0 __asm__("$16");
    s16 var_s0_3;
    register s16 var_s0_4 __asm__("$16");
    register s32 var_s1 __asm__("$17");
    s16 var_s1_3;
    register s16 var_v0_3 __asm__("$2");
    register s32 var_v0_4 __asm__("$2");
    s16 var_v1;
    register s32 temp_a0_3 __asm__("$4");
    s32 temp_a0_6;
    register s32 temp_s0_2 __asm__("$16");
    register s32 temp_v0 __asm__("$2");
    register s32 temp_v0_2 __asm__("$2");
    register s32 z_work __asm__("$4");
    register u32 square_x __asm__("$6");
    register u32 square_z __asm__("$3");
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_a2_5;
    register s32 var_s1_2 __asm__("$17");
    register s32 var_s1_4 __asm__("$17");
    s32 var_s3_2;
    register s32 var_s7 __asm__("$23");
    register s32 var_v0 __asm__("$2");
    register s32 var_v0_2 __asm__("$2");
    s32 var_v0_5;
    u16 temp_a2;
    register u16 temp_s1_2 __asm__("$17");
    s32 temp_v0_3;
    s32 temp_v1_6;
    u16 temp_v1_7;
    u32 temp_s0_4;
    register u32 temp_s1 __asm__("$17");
    u32 temp_v1_12;
    register u32 temp_v1_2 __asm__("$3");
    register u32 temp_v1_9 __asm__("$3");
    u32 var_fp;
    u32 var_fp_2;
    register u32 var_s1_5 __asm__("$17");
    register u32 var_s3 __asm__("$19");
    register u32 var_s5 __asm__("$21");
    register u32 var_s5_2 __asm__("$21");
    u32 helper_result;
    s32 random_value;
    register u32 temp_a0_5 __asm__("$4");
    register u32 temp_a1_2 __asm__("$5");
    u8 temp_v1_10;
    u8 temp_v1_11;
    register Record *temp_a1 __asm__("$5");
    Record *temp_v0_7;
    u8 *temp_v0_8;
    Record *temp_v1_5;

    if ((s16) (u16) arg0->h3c2 != 0) {
        /* Guest addresses wrap at 32 bits; signed selectors can point
         * before the base. A host port must translate the guest address. */
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            union { long long full; struct { u32 high, low; } part; } product;
            s32 selector = arg0->h3c2;
            register s32 high __asm__("$8");
            register s32 sign __asm__("$3");
            register s32 quotient __asm__("$2");
            register u32 offset __asm__("$2");
            register u32 base __asm__("$8");
            product.full = (long long)selector * 0x2AAAAAABLL;
            __asm__("" : : "x"(product.full));
            high = (s32)product.part.high;
            sign = selector >> 31;
            __asm__("" : : "r"(high), "r"(sign));
            quotient = (high >> 2) - sign;
            __asm__("" : : "r"(quotient));
            offset = (u32)((s16)(selector - quotient * 24) * 0x3E8);
            __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$20");
            base = (u32)D_800FF748;
            __asm__("" : : "r"(offset), "r"(base));
            var_s4 = (Record *)(base + offset);
#else
            var_s4 = (Record *)((u32)D_800FF748 + (u32)((s16)(arg0->h3c2 % 24) * 0x3E8));
#endif
        }
    } else if (arg0->h3c4 != 5) {
        arg0->h3c4 = 6;
    }
    switch ((u32) arg0->h3c4) {
    case 0:
    case 2:
    case 3:
    default:
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 motion __asm__("$2") = var_s4->w008;
            register s32 coordinate __asm__("$3") = var_s4->h002;
            register s32 base_position __asm__("$3");
            register u32 direction __asm__("$2");
            register s32 offset __asm__("$4");
            __asm__("" : : "r"(motion), "r"(coordinate));
            base_position = (u32)coordinate + (motion * 4U);
            __asm__ volatile("" : : "r"(base_position) : "memory");
            direction = arg0->b399;
            offset = arg0->h3c6;
            __asm__("" : : "r"(base_position), "r"(direction), "r"(offset));
            var_s1 = (u32)base_position - (u32)offset;
            if (direction == 0) var_s1 = (u32)base_position + (u32)offset;
#else
            temp_v1 = var_s4->h002 + (var_s4->w008 * 4);
            temp_a0 = arg0->h3c6;
            var_s1 = (u32)temp_v1 - (u32)temp_a0;
            if (arg0->b399 == 0) var_s1 = (u32)temp_v1 + (u32)temp_a0;
#endif
        }
        temp_a1 = *(Record **)((u32)scratch + 0x2F4);
        temp_v0 = temp_a1->h002 - (s16)var_s1;
        square_x = (u32)temp_v0 * (u32)temp_v0;
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 motion_z __asm__("$2") = *(volatile u32 *)((u32)var_s4 + 0x10);
            register u32 coordinate_z __asm__("$4") = *(volatile u16 *)((u32)var_s4 + 6);
            __asm__("" : : "r"(motion_z), "r"(coordinate_z));
            z_work = coordinate_z + motion_z * 4U;
#else
            z_work = (u16) var_s4->h006 + (var_s4->w010 * 4);
#endif
        }
        temp_v0_2 = temp_a1->h006 - (s16)z_work;
        square_z = (u32)temp_v0_2 * (u32)temp_v0_2;
        temp_a0_2 = z_work;
        var_s3 = func_800B1128(square_x + square_z);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        /* Both genuine full-word coordinates remain live across B1128. */
        __asm__("" : : "r"(var_s1), "r"(temp_a0_2));
#endif
        if ((u32) ((u16) arg0->h3c4 - 2) < 2U && var_s3 >= 0x1201U) {
            arg0->h3c4 = 0;
        }
        var_s5 = func_8005B61C((u32) (s16) *(u16 *)((u32)scratch + 0x036), (u32) (s16) *(u16 *)((u32)scratch + 0x066), (u32) (s16)var_s1, (u32) (s16)temp_a0_2);
        if ((arg0->b39b != 0) || (arg0->b3b0 == 0)) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$2");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
#else
            u32 stat_offset = arg0->b392 * 0xC + arg0->b398 * 0x108;
            u32 stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
#endif
            var_s5 += func_8005C7A0((u32)(s16)(((9 - (stat_word & 0xF)) * 2) + 8));
        }
        {
            u32 flag = arg0->b39b;
            *(u8 *)&sp28 = (u8)var_s5;
            if ((flag == 0) && ((arg0->b3b0 != 0) || (arg0->h3ce < 0x38))) {
                var_s5 = func_8002ECB0((u8 *)arg0, var_s5 & 0xFF, var_s3);
            }
        }
        {
            u32 sp30;
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 distance_shift __asm__("$3");
#else
            u32 distance_shift = var_s3 >> 5;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 rank_byte __asm__("$2");
            register u32 rank_input __asm__("$3") = arg0->h394;
            u32 magic;
            unsigned long long product;
            u32 real_high;
            register u32 high __asm__("$8");
            register u32 quotient __asm__("$2");
            __asm__ volatile("" : "=r"(rank_input) : "0"(rank_input) : "$2");
            magic = 0xBA2E8BA3U;
            __asm__("" : "=r"(magic) : "0"(magic));
            product = (unsigned long long)rank_input * magic;
            __asm__("" : "=h"(real_high) : "x"(product));
            distance_shift = var_s3 >> 5;
            high = real_high;
            __asm__("" : : "r"(high));
            quotient = (high >> 4) & 0xFFFF;
            __asm__("" : : "r"(quotient));
            rank_byte = *(u8 *)((u32)D_800C6C6C + quotient);
            __asm__("" : : "r"(rank_byte));
#else
            u32 rank_byte = *(u8 *)((u32)D_800C6C6C + ((arg0->h394 / 22) & 0xFFFF));
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(distance_shift) : "0"(distance_shift), "r"(rank_byte));
#endif
            var_fp = distance_shift + 0x20;
            temp_s1 = rank_byte + 0x58;
        }
        if (temp_s1 < var_fp) {
            var_fp = temp_s1;
        }
        var_s1_2 = 0x98;
        if ((arg0->b39b != 0) || (arg0->b3b0 == 0)) {
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$2");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
            var_s0 = func_8001E6B8((9 - (s32)(stat_word & 0xF)) * 4) + 2;
#else
            var_s0 = func_8001E6B8((9 - ((*(u16 *)((u32)D_8010C32E + ((arg0->b392 * 0xC) + (arg0->b398 * 0x108)))) & 0xF)) * 4) + 2;
#endif
            }
        } else {
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register u32 side __asm__("$2") = arg0->b399;
                register u32 raw_difference __asm__("$2");
                temp_a1_2 = var_s4->b3a4;
                __asm__("" : : "r"(side), "r"(temp_a1_2));
                temp_a0_3 = side << 7;
                raw_difference = temp_a1_2 - (u32)temp_a0_3;
                __asm__ volatile("" : "=r"(raw_difference) : "0"(raw_difference) : "$17");
                temp_v1_2 = raw_difference & 0xFF;
#else
                u32 side = arg0->b399;
                temp_a1_2 = var_s4->b3a4;
                temp_a0_3 = side << 7;
                temp_v1_2 = (temp_a1_2 - temp_a0_3) & 0xFF;
#endif
            }
            var_s1_2 = 0xC8;
            if (temp_v1_2 >= 0x81U) {
                {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    register u32 reverse_difference __asm__("$2") = (temp_a0_3 - temp_a1_2) & 0xFF;
                    __asm__("" : "=r"(reverse_difference) : "0"(reverse_difference));
#else
                    u32 reverse_difference = (temp_a0_3 - temp_a1_2) & 0xFF;
#endif
                    var_v0 = (s32)reverse_difference >> 4;
                }
            } else {
                var_v0 = (s32) temp_v1_2 >> 4;
            }
            var_s0 = var_v0 + 2;
        }
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            /* Target arithmetic right shift preserves the native halfword
             * projection. The empty identity retains its initialized bits. */
            u32 shifted = (u32)*(u16 *)((u32)arg0 + 0x3CE) << 16;
            __asm__("" : "=r"(shifted) : "0"(shifted));
            temp_v0_3 = (s32)shifted >> 16;
            if (temp_v0_3 >= 0x20) var_s1_2 -= (s32)shifted >> 18;
#else
            temp_v0_3 = arg0->h3ce;
            if (temp_v0_3 >= 0x20) var_s1_2 -= (s32)((u32)temp_v0_3 >> 2);
#endif
        }
        var_s7 = func_8002F6C8(var_s3);
        if (arg0->b3b0 == 0) {
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$4");
            register u32 nibble __asm__("$4");
            register s32 limit __asm__("$2");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
            limit = 0xC;
            nibble = stat_word & 0xF;
            __asm__("" : : "r"(limit), "r"(nibble));
            var_s7 += func_8001E6B8(limit - (s32)nibble);
#else
            var_s7 += func_8001E6B8(0xC - ((*(u16 *)((u32)D_8010C32E + ((arg0->b392 * 0xC) + (arg0->b398 * 0x108)))) & 0xF));
#endif
            }
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register Record *actual_record __asm__("$4") = var_s4;
            register u32 actual_masked_angle __asm__("$8");
            register u32 actual_control __asm__("$6");
            register u32 actual_speed __asm__("$7");
            __asm__("" : : "r"(actual_record), "r"(var_s7));
            actual_masked_angle = var_s5 & 0xFF;
            actual_control = (u32)var_s1_2 << 8;
            actual_speed = var_fp << 8;
            __asm__("" : : "r"(actual_masked_angle), "r"(actual_control), "r"(actual_speed));
            sp30 = actual_masked_angle;
            __asm__("" : "=&r"(sp30) : "0"(sp30), "r"(var_fp), "r"(var_s0), "r"(var_s1_2));
#else
        {
            Record *actual_record = var_s4;
            u32 actual_control = (u32)var_s1_2 << 8;
            u32 actual_speed = var_fp << 8;
            sp30 = var_s5 & 0xFF;
#endif
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 call_angle __asm__("$5") = sp30;
#else
            u32 call_angle = sp30;
#endif
            var_fp_2 = func_8002F2B0(actual_record, call_angle, actual_control,
                                   actual_speed,
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                                   ({ register u32 mode __asm__("$2") = 0x30U;
                                      __asm__("" : : "r"(mode)); mode; }),
                                   ({ register u32 auxiliary __asm__("$2") = var_fp + 8;
                                      __asm__("" : : "r"(auxiliary)); auxiliary; }),
#else
                                   0x30U, var_fp + 8,
#endif
                                   var_s3,
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                                   ({ register u32 shifted __asm__("$2") = (u32)(u16)var_s0 << 16;
                                      register s32 argument8 __asm__("$2");
                                      __asm__("" : "=r"(shifted) : "0"(shifted), "r"(var_s0), "r"(call_angle));
                                      argument8 = (s32)shifted >> 16;
                                      argument8; }),
#else
                                   (s32)var_s0,
#endif
                                   var_s7);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : : "r"(var_s1_2), "r"(var_s0));
#endif
        }
        }
        func_800676C4((u32) arg0->b399, (s16) *(u16 *)((u32)scratch + 0x0FE), (s16) *(u16 *)((u32)scratch + 0x100), 1U);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register u32 offset __asm__("$3") = (ACTUAL_MOD24_CALL(func_80049D94((u8 *)arg0) & 0xFF) & 0xFFU) * 0x3E8U;
            register u32 base __asm__("$8");
            __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$8");
            base = (u32)D_800FF748;
            __asm__("" : "=r"(base) : "0"(base), "r"(offset));
            var_s0_2 = (Record *)(base + offset);
        }
#else
        var_s0_2 = (Record *)((u32)D_800FF748 + ((((func_80049D94((u8 *)arg0) & 0xFF) % 24) & 0xFF) * 0x3E8));
#endif
        if ((var_s4 != var_s0_2) && !(func_80052C6C((u8 *)var_s0_2) & 0xFF)) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            {
                register u32 saved_byte __asm__("$2") = *(volatile u8 *)&sp28;
                register u32 saved_word __asm__("$8") = sp30;
                __asm__("" : : "r"(saved_byte), "r"(saved_word), "r"(var_fp_2));
                if ((saved_word != saved_byte) || (arg0->h3c6 == 0)) {
#else
            {
                if ((sp30 != sp28) || (arg0->h3c6 == 0)) {
#endif
                var_s4 = var_s0_2;
                arg0->h3c2 = (s16) var_s0_2->b38d;
            } else {
                goto block_71;
            }
            }
        }
        break;
        }
    case 1:
    case 4:
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$2");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
            temp_v1_3 = 9 - (stat_word & 0xF);
#else
            temp_v1_3 = 9 - ((*(u16 *)((u32)D_8010C32E + ((arg0->b392 * 0xC) + (arg0->b398 * 0x108)))) & 0xF);
#endif
        }
        if (temp_v1_3 == 1) goto random_64;
        if (temp_v1_3 < 2) {
            if (temp_v1_3 == 0) goto adjusted;
            goto random_recompute;
        }
        if (temp_v1_3 == 2) goto random_128;
        var_a0 = 0x80;
        if (temp_v1_3 == 3) goto random_extra;
        goto random_recompute;
random_64:
        random_value = func_8001E6B8(0x40);
        var_v1 = (u16)arg0->h3c6 + random_value;
        goto store_adjustment;
random_128:
        random_value = func_8001E6B8(0x80);
        var_v1 = (u16)arg0->h3c6 + random_value;
        goto store_adjustment;
random_recompute:
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$2");
            register s32 difference __asm__("$4");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
            difference = 9 - (s32)(stat_word & 0xF);
            __asm__("" : "=r"(difference) : "0"(difference));
            var_a0 = difference * 64;
#else
            var_a0 = (9 - ((*(u16 *)((u32)D_8010C32E + ((arg0->b392 * 0xC) + (arg0->b398 * 0x108)))) & 0xF)) * 64;
#endif
        }
random_extra:
        random_value = func_8001E6B8(var_a0);
        var_v1 = (u16)arg0->h3c6 + 0x40 + random_value;
store_adjustment:
        arg0->h3c6 = var_v1;
adjusted:
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register s32 offset __asm__("$4") = arg0->h3c6;
            register u32 side __asm__("$2");
            register s32 coordinate __asm__("$3");
            __asm__ volatile("" : : "r"(offset) : "memory");
            side = arg0->b399;
            __asm__ volatile("" : : "r"(side) : "memory");
            coordinate = var_s4->h002;
            __asm__("" : : "r"(offset), "r"(side), "r"(coordinate));
            var_s1_3 = coordinate - offset;
            if (side == 0) var_s1_3 = coordinate + offset;
#else
            temp_a0_4 = arg0->h3c6;
            temp_v1_4 = var_s4->h002;
            var_s1_3 = temp_v1_4 - temp_a0_4;
            if (arg0->b399 == 0) var_s1_3 = temp_v1_4 + temp_a0_4;
#endif
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register Record *record __asm__("$3") = *(Record **)((u32)scratch + 0x2F4);
            register s32 x_delta __asm__("$2") = record->h002 - var_s1_3;
            register u32 x_square __asm__("$4");
            register s32 z_delta __asm__("$2");
            register u32 base_z __asm__("$16");
            register u32 actor_z __asm__("$2");
            register u32 z_square __asm__("$3");
            __asm__("" : : "r"(record), "r"(x_delta));
            x_square = (u32)x_delta * (u32)x_delta;
            __asm__("" : : "r"(x_square));
            base_z = (u16)var_s4->h006;
            actor_z = (u16)arg0->h3c8;
            __asm__("" : : "r"(base_z), "r"(actor_z));
            temp_s0 = (s16)(base_z + actor_z);
            z_delta = record->h006 - temp_s0;
            __asm__("" : : "r"(z_delta), "r"(x_square));
            z_square = (u32)z_delta * (u32)z_delta;
            __asm__("" : : "r"(x_square), "r"(z_square));
            var_s3 = func_800B1128(x_square + z_square);
        }
#else
        temp_v1_5 = *(Record **)((u32)scratch + 0x2F4);
        temp_v0_4 = temp_v1_5->h002 - var_s1_3;
        temp_s0 = var_s4->h006 + (u16) arg0->h3c8;
        temp_v0_5 = temp_v1_5->h006 - temp_s0;
        var_s3 = func_800B1128(((u32)temp_v0_4 * (u32)temp_v0_4) + ((u32)temp_v0_5 * (u32)temp_v0_5));
#endif
        var_s5_2 = func_8005B61C((u32) (s16) *(u16 *)((u32)scratch + 0x036), (u32) (s16) *(u16 *)((u32)scratch + 0x066), (u32) var_s1_3, (u32) temp_s0);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        if ((arg0->b39b != 0) || (arg0->b3b0 == 0)) goto case1_stat_extra;
        {
            register s32 threshold __asm__("$2") = arg0->h3ce;
            __asm__("" : : "r"(threshold));
            if (threshold < 0x40) {
                var_v0_2 = var_s3 < 0x1401U;
                goto case1_stat_done;
            }
        }
case1_stat_extra:
#else
        if ((arg0->b39b != 0) || (arg0->b3b0 == 0) || (var_v0_2 = var_s3 < 0x1401U, ((arg0->h3ce < 0x40) == 0)))
#endif
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$4");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
#else
            u32 stat_word = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);
#endif
            var_s5_2 += func_8005C7A0((u32)(s16)(((9 - (stat_word & 0xF)) * 2) + 8));
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            {
                register s32 state __asm__("$3") = arg0->h3c4;
                __asm__("" : : "r"(state));
                if (state != 1) {
                    var_v0_2 = var_s3 < 0x1401U;
                    goto case1_second_stat_done;
                }
            }
#else
            var_v0_2 = var_s3 < 0x1401U;
            if (arg0->h3c4 == 1)
#endif
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register u32 player2 __asm__("$2") = arg0->b392;
                register u32 side2 __asm__("$4") = arg0->b398;
                register u32 player_offset2 __asm__("$3");
                register u32 side_offset2 __asm__("$2");
                register u32 stat_offset2 __asm__("$3");
                register u32 stat_word2 __asm__("$4");
                __asm__("" : : "r"(player2), "r"(side2));
                player_offset2 = player2 * 0xC;
                __asm__("" : "=r"(player_offset2) : "0"(player_offset2));
                side_offset2 = side2 * 0x108;
                __asm__("" : : "r"(player_offset2), "r"(side_offset2));
                stat_offset2 = player_offset2 + side_offset2;
                stat_word2 = *(u16 *)((u32)D_8010C32E + stat_offset2);
#else
                u32 stat_word2 = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);
#endif
                var_s3 += func_8001E6B8((9 - (s32)(stat_word2 & 0xF)) * 64);
                var_v0_2 = var_s3 < 0x1401U;
            }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
case1_second_stat_done:
            ;
#endif
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
case1_stat_done:
#endif
        if (var_v0_2 == 0) {
            var_s3 += func_8001E6B8((s32) ((u32) (var_s3 - 0x400) >> 3));
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register u32 ecb_result __asm__("$2") = func_8002ECB0((u8 *)arg0, var_s5_2 & 0xFF, var_s3 + 0x600);
            register u32 rank __asm__("$4") = (u16)arg0->h394;
#else
        var_s5 = func_8002ECB0((u8 *)arg0, var_s5_2 & 0xFF, var_s3 + 0x600);
        {
            u32 rank = (u16)arg0->h394;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 rank_value __asm__("$2");
#else
            u32 rank_value;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 raw_3ce __asm__("$3");
            register u32 magic __asm__("$3");
            register u32 high __asm__("$8");
            register u32 quotient __asm__("$2");
            unsigned long long product;
            u32 hardware_high;
            u32 shifted;
            __asm__ volatile("" : "=r"(rank) : "0"(rank) : "$3", "memory");
            magic = 0xBA2E8BA3U;
            __asm__("" : "=r"(magic) : "0"(magic));
            product = (unsigned long long)rank * magic;
            __asm__("" : : "x"(product), "r"(ecb_result));
            var_s5 = ecb_result;
            raw_3ce = *(u16 *)((u32)arg0 + 0x3CE);
            __asm__("" : "=h"(hardware_high) : "x"(product), "r"(raw_3ce));
            high = hardware_high;
            __asm__("" : : "r"(high));
            quotient = (high >> 4) & 0xFFFF;
            __asm__("" : : "r"(quotient), "r"(raw_3ce));
#else
            s32 raw_3ce = arg0->h3ce;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            rank_value = *(u8 *)((u32)D_800C6C6C + quotient);
#else
            rank_value = *(u8 *)((u32)D_800C6C6C + ((rank / 22) & 0xFFFF));
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(raw_3ce) : "0"(raw_3ce), "r"(rank_value));
            shifted = raw_3ce << 16;
            __asm__("" : "=r"(shifted) : "0"(shifted));
            temp_v1_6 = (s32)shifted >> 16;
#else
            temp_v1_6 = raw_3ce;
#endif
            var_s1_4 = rank_value + 0xC8;
            if (temp_v1_6 >= 0x20) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                var_s1_4 -= (s32)shifted >> 18;
#else
                var_s1_4 -= (s32)((u32)temp_v1_6 >> 2);
#endif
            }
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register s32 range_result __asm__("$2") = func_8002F6C8(var_s3);
            s32 limit = 9;
            __asm__("" : : "r"(range_result), "r"(limit));
#else
        temp_s0_2 = func_8002F6C8(var_s3);
        {
#endif
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)

            register u32 player __asm__("$3") = arg0->b392;
            register u32 side __asm__("$5") = arg0->b398;
            register u32 player_offset __asm__("$4");
            register u32 side_offset __asm__("$3");
            register u32 stat_offset __asm__("$4");
            u16 stat_word;
            u32 stat_address;
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_address = (u32)D_8010C32E + stat_offset;
            stat_word = *(u16 *)stat_address;


#else

            u16 stat_word = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);

#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(range_result) : "0"(range_result), "r"(stat_word), "r"(limit));
            temp_s0_2 = range_result;
            __asm__("" : : "r"(temp_s0_2), "r"(stat_word), "r"(limit));
            var_s7 = temp_s0_2 + func_8001E6B8(limit - (stat_word & 0xF));
#else
            var_s7 = temp_s0_2 + func_8001E6B8(9 - (stat_word & 0xF));
#endif
        }
        }
        if ((arg0->b39b != 0) || (arg0->b3b0 == 0) || (arg0->h3ce >= 0x38)) {
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register u32 player __asm__("$2") = arg0->b392;
                register u32 side __asm__("$4") = arg0->b398;
                register u32 player_offset __asm__("$3");
                register u32 side_offset __asm__("$2");
                register u32 stat_offset __asm__("$3");
                register u32 stat_word __asm__("$3");
                register s32 limit __asm__("$2");
                register s32 difference __asm__("$2");
                __asm__("" : : "r"(player), "r"(side));
                player_offset = player * 0xC;
                __asm__("" : "=r"(player_offset) : "0"(player_offset));
                side_offset = side * 0x108;
                __asm__("" : : "r"(player_offset), "r"(side_offset));
                stat_offset = player_offset + side_offset;
                stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
                __asm__ volatile("" : : "r"(stat_word) : "memory");
                limit = 9;
                __asm__("" : : "r"(limit), "r"(stat_word));
                difference = limit - (s32)(stat_word & 0xF);
#else
                u32 stat_word = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                var_s0_3 = 4 - func_8001E6B8(difference * 6 + 4);
#else
                var_s0_3 = 4 - func_8001E6B8((9 - (s32)(stat_word & 0xF)) * 6 + 4);
#endif
            }
            var_s7 += func_8001E6B8(3);
        } else {
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register u32 player __asm__("$2") = arg0->b392;
                register u32 side __asm__("$4") = arg0->b398;
                register u32 player_offset __asm__("$3");
                register u32 side_offset __asm__("$2");
                register u32 stat_offset __asm__("$3");
                u16 stat_word;
                u32 stat_address;
                __asm__("" : : "r"(player), "r"(side));
                player_offset = player * 0xC;
                __asm__("" : "=r"(player_offset) : "0"(player_offset));
                side_offset = side * 0x108;
                __asm__("" : : "r"(player_offset), "r"(side_offset));
                stat_offset = player_offset + side_offset;
                stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
#else
                u16 stat_word = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);
#endif
                var_s0_3 = 4 - func_8001E6B8((9 - (s32)(stat_word & 0xF)) * 3 + 2);
            }
        }
        var_fp_2 = func_8002F2B0(var_s4, var_s5 & 0xFF, (u32)var_s1_4 << 8, 0x4800U, (u32) var_s4->b3b4, 0x40U, var_s3, (s32) var_s0_3, var_s7);
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 raw_fe __asm__("$3") = *(u16 *)((u32)scratch + 0x0FE);
            register u32 side_fe __asm__("$2") = arg0->b399;
            register s32 signed_fe __asm__("$3");
            u32 shifted_fe;
            __asm__("" : : "r"(raw_fe), "r"(side_fe));
            shifted_fe = raw_fe << 16;
            __asm__("" : "=r"(shifted_fe) : "0"(shifted_fe));
            signed_fe = (s32)shifted_fe >> 16;

#else
            s32 signed_fe = (s16)*(u16 *)((u32)scratch + 0x0FE);
            u32 side_fe = arg0->b399;
#endif
            if (side_fe != 0) goto case1_plus_fe;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(signed_fe) : "0"(signed_fe));
#endif
            var_v0_3 = signed_fe - 0x40;
            goto case1_store_fe;
case1_plus_fe:
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(signed_fe) : "0"(signed_fe));
#endif
            var_v0_3 = signed_fe + 0x40;
case1_store_fe:
            ;
        }
        *(u16 *)((u32)scratch + 0x0FE) = (u16) var_v0_3;
        func_800676C4((u32) arg0->b399, var_v0_3, (s16) *(u16 *)((u32)scratch + 0x100), 0U);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        {
            register u32 offset __asm__("$3") = (ACTUAL_MOD24_CALL(func_80049D94((u8 *)arg0) & 0xFF) & 0xFFU) * 0x3E8U;
            register u32 base __asm__("$8");
            __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$8");
            base = (u32)D_800FF748;
            __asm__("" : "=r"(base) : "0"(base), "r"(offset));
            var_s0_2 = (Record *)(base + offset);
        }
#else
        var_s0_2 = (Record *)((u32)D_800FF748 + ((((func_80049D94((u8 *)arg0) & 0xFF) % 24) & 0xFF) * 0x3E8));
#endif
        if ((var_s4 != var_s0_2) && !(func_80052C6C((u8 *)var_s0_2) & 0xFF)) {
            goto block_71;
        }
        break;
block_71:
        var_s0_2->b396 = 0x1D;
        var_s0_2->b397 = 0;
        break;
    case 5:
        var_s3 = (u32) arg0->h3ca;
        var_s5 = (u32) arg0->b3cc;
        var_fp_2 = func_8002EB3C(var_s3, func_8001E6B8(0x1800) + 0x4800) & 0xFF;
        var_s7 = func_8002F6C8(var_s3);
        func_800676C4((u32) arg0->b399, (s16) *(u16 *)((u32)scratch + 0x0FE), (s16) *(u16 *)((u32)scratch + 0x100), 0U);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        { register u32 reciprocal __asm__("$16");
#endif
        {
            u32 selector = func_80049D94((u8 *)arg0) & 0xFF;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            union { unsigned long long full; struct { u32 high, low; } part; } product;
            u32 hardware_high;
            register u32 high __asm__("$8");
            register u32 quotient __asm__("$4");
            register u32 offset __asm__("$3");
            register u32 base __asm__("$8");
            __asm__ volatile("" : "=r"(selector) : "0"(selector) : "$16");
            reciprocal = 0xAAAAAAABU;
            __asm__("" : : "r"(reciprocal));
            product.full = (unsigned long long)selector * reciprocal;
            __asm__("" : "=h"(hardware_high) : "x"(product.full));
            high = hardware_high;
            __asm__("" : : "r"(high));
            quotient = high >> 4;
            __asm__("" : : "r"(quotient));
            offset = (u8)(selector - quotient * 24U) * 0x3E8U;
            __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$20");
            base = (u32)D_800FF748;
            __asm__("" : "=r"(base) : "0"(base), "r"(offset));
            var_s4 = (Record *)(base + offset);
#else
            var_s4 = (Record *)((u32)D_800FF748 + ((selector % 24) & 0xFF) * 0x3E8);
#endif
        }
        if (!(func_80052D90((Resident3EF94View *)var_s4) & 0xFF)) {
            func_800512B8((u8 *)var_s4, 1U);
            var_s4->b396 = 0x1B;
            var_s4->b397 = 0;
            var_s4->h3c2 = 0x10;
        }
        func_800676C4(arg0->b399 ^ 1, (s16) *(u16 *)((u32)scratch + 0x0FE), 0, 0U);
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            { register u32 side_offset2 __asm__("$2") = (arg0->b399 ^ 1) * 2U;
              register u32 side_address2 __asm__("$2");
              register u32 selector2 __asm__("$3");
              union { unsigned long long full; struct { u32 high, low; } part; } product2;
              u32 hardware_high2;
              register u32 high2 __asm__("$8");
              register u32 quotient2 __asm__("$4");
              register u32 offset2 __asm__("$2");
              register u32 base __asm__("$8");
              __asm__("" : "=r"(side_offset2) : "0"(side_offset2), "r"(scratch));
              side_address2 = (u32)scratch + side_offset2;
              __asm__("" : : "r"(side_address2));
              selector2 = *(u8 *)(side_address2 + 0x322);
              __asm__("" : : "r"(reciprocal));
              product2.full = (unsigned long long)selector2 * reciprocal;
              __asm__("" : "=h"(hardware_high2) : "x"(product2.full));
              high2 = hardware_high2;
              __asm__("" : : "r"(high2));
              quotient2 = high2 >> 4;
              __asm__("" : : "r"(quotient2), "r"(selector2));
              offset2 = (u8)(selector2 - quotient2 * 24U) * 0x3E8U;
              __asm__ volatile("" : "=r"(offset2) : "0"(offset2) : "$8");
              base = (u32)D_800FF748;
              __asm__("" : "=r"(base) : "0"(base), "r"(offset2));
              temp_s0_3 = (Record *)(base + offset2); }
#else
            u32 base = (u32)D_800FF748;
            temp_s0_3 = (Record *)(base + (((*(u8 *)((u32)scratch + 0x322 + ((arg0->b399 ^ 1) * 2)) % 24) & 0xFF) * 0x3E8));
#endif
        }
        if (!(func_80052D90((Resident3EF94View *)temp_s0_3) & 0xFF)) {
            temp_s0_3->b396 = 0x1B;
            temp_s0_3->b397 = 0;
            temp_s0_3->h3c2 = 1;
        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        }
#endif
        break;
    case 6:
        var_fp_2 = 0x78;
        if (arg0->h38e == 0x13) {
            var_s3 = 0x800;
            var_fp_2 = 0x40;
        } else {
            var_s3 = 0x1000;
        }
        temp_v1_8 = arg0->h002;
        if (arg0->b399 != 0) {
            if (-temp_v1_8 < -0x28F0) {
                goto block_83;
            }
            goto block_101;
        }
        if (temp_v1_8 < -0x28F0) {
block_83:
            temp_a1_3 = arg0->h006;
            var_v0_4 = temp_a1_3;
            if (temp_a1_3 < 0) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                __asm__("" : "=r"(var_v0_4) : "0"(var_v0_4));
#endif
                var_v0_4 = -var_v0_4;
            }
            if (var_v0_4 < 0x12F4) {
                {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register u32 side __asm__("$2") = arg0->b399;
                register s32 x __asm__("$4") = arg0->h002;
                __asm__("" : : "r"(side), "r"(x));
#else
                u32 side = arg0->b399;
                s32 x = arg0->h002;
#endif
                var_a2_2 = 0x3320;
                if (side == 0) {
                    var_a2_2 = -0x3320;
                }
                helper_result = func_8005B36C(x, (s32) temp_a1_3, var_a2_2, 0);
                }
                if (((helper_result - arg0->b3cc) & 0xFF) >= 0x81U) {
                    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    register s32 x __asm__("$4") = arg0->h002;
                    register u32 side __asm__("$2");
                    register s32 z __asm__("$5");
                    __asm__ volatile("" : : "r"(x) : "memory");
                    side = arg0->b399;
                    __asm__ volatile("" : : "r"(side) : "memory");
                    z = arg0->h006;
                    __asm__("" : : "r"(side), "r"(x), "r"(z));
#else
                    s32 x = arg0->h002;
                    u32 side = arg0->b399;
                    s32 z = arg0->h006;
#endif
                    var_a2_3 = 0x3320;
                    if (side == 0) {
                        var_a2_3 = -0x3320;
                    }
                    helper_result = func_8005B36C(x, z, var_a2_3, 0);
                    }
                    if ((s32)((arg0->b3cc - helper_result) & 0xFF) < 0x21) {
                        goto block_96;
                    }
                    goto block_101;
                }
                {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register s32 x __asm__("$4") = arg0->h002;
                register u32 side __asm__("$2");
                register s32 z __asm__("$5");
                __asm__ volatile("" : : "r"(x) : "memory");
                side = arg0->b399;
                __asm__ volatile("" : : "r"(side) : "memory");
                z = arg0->h006;
                __asm__("" : : "r"(side), "r"(x), "r"(z));
#else
                s32 x = arg0->h002;
                u32 side = arg0->b399;
                s32 z = arg0->h006;
#endif
                var_a2_4 = 0x3320;
                if (side == 0) {
                    var_a2_4 = -0x3320;
                }
                helper_result = func_8005B36C(x, z, var_a2_4, 0);
                }
                if ((s32)((helper_result - arg0->b3cc) & 0xFF) < 0x21) {
block_96:
                    temp_a1_4 = arg0->h006;
                    var_s0_4 = 0x800;
                    if (temp_a1_4 < 0) {
                        var_s0_4 = -0x800;
                    }
                    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    register u32 side __asm__("$2") = arg0->b399;
                    register s32 x __asm__("$4") = arg0->h002;
                    __asm__("" : : "r"(side), "r"(x));
#else
                    u32 side = arg0->b399;
                    s32 x = arg0->h002;
#endif
                    var_a2_5 = 0x3320;
                    if (side == 0) {
                        var_a2_5 = -0x3320;
                    }
                    var_s5 = func_8005B36C(x, (s32) temp_a1_4, var_a2_5, (s32) var_s0_4);
                    }
                } else {
                    goto block_101;
                }
            } else {
                goto block_101;
            }
        } else {
block_101:
            if (arg0->h38e == 0x13) {
                {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    register u32 initial_angle __asm__("$2") = arg0->b3aa;
                    __asm__("" : : "r"(initial_angle));
#else
                    u32 initial_angle = arg0->b3aa;
#endif
                    var_s5 = initial_angle - 0x80U;
                }
            } else if ((*(u8 *)((u32)scratch + 0x29A) & 0xFF) == 1) {
                var_s5 = func_8002ECB0((u8 *)arg0, (u32) arg0->b3cc, var_s3);
            } else {
                var_s5 = (u32) (*(Record **)((u32)scratch + 0x2F4))->b3a4;
            }
        }
        var_s7 = func_8002F6C8(var_s3);
        temp_s0_4 = var_s5 & 0xFF;
        random_value = func_8001E694(temp_s0_4, (s32) var_s3);
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 input_angle __asm__("$4") = temp_s0_4;
            register u32 actor_x __asm__("$3");
            __asm__ volatile("" : : "r"(input_angle) : "memory");
            actor_x = (u16)arg0->h002;
            __asm__("" : : "r"(actor_x), "r"(input_angle));
#else
            u32 input_angle = temp_s0_4;
            u32 actor_x = (u16)arg0->h002;
#endif
            temp_s1_2 = actor_x + (u32)random_value;
            temp_v0_6 = func_8001E5A4(input_angle, (s32)var_s3);
        }
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 actor_z __asm__("$6") = (u16)arg0->h006;
            register u32 z_sum __asm__("$6");
            register u32 z_store __asm__("$16");
            register u32 arg_zero __asm__("$7");
            u16 fe_after;
            register s32 signed_fe __asm__("$5");
            __asm__ volatile("" : "=r"(actor_z) : "0"(actor_z) : "$7", "memory");
            arg_zero = 0;
            __asm__("" : : "r"(actor_z), "r"(arg_zero) : "memory");
#else
            u32 actor_z = (u16)arg0->h006;
            u32 z_sum, z_store;
            u32 arg_zero = 0;
            u16 fe_after;
            s32 signed_fe;
#endif
            *(u16 *)((u32)scratch + 0x0FE) = temp_s1_2;
            fe_after = *(volatile u16 *)((u32)scratch + 0x0FE);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : : "r"(actor_z), "r"(fe_after) : "memory");
#endif
            z_sum = actor_z + (u32)temp_v0_6;
            z_store = z_sum;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(z_sum) : "0"(z_sum), "r"(z_store));
#endif
            signed_fe = (s16)fe_after;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__ volatile("" : : "r"(signed_fe) : "memory");
#endif
            *(u16 *)((u32)scratch + 0x100) = (u16)z_store;
            func_800676C4((u32)arg0->b399, (s16)signed_fe, (s16)z_sum, arg_zero);
        }
        {
            u32 selector = func_80049D94((u8 *)arg0) & 0xFF;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 offset __asm__("$3") = (ACTUAL_MOD24_CALL(selector) & 0xFF) * 0x3E8;
            register u32 base __asm__("$8");
            __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$20");
            base = (u32)D_800FF748;
            __asm__("" : "=r"(base) : "0"(base), "r"(offset));
            var_s4 = (Record *)(base + offset);
#else
            var_s4 = (Record *)((u32)D_800FF748 + (ACTUAL_MOD24_CALL(selector) & 0xFF) * 0x3E8);
#endif
        }
        var_s4->b396 = 0x1B;
        var_s4->b397 = 0;
        var_s4->h3c2 = 1;
        break;
    }
    *(u16 *)((u32)scratch + 0x31C) = (u16) ((arg0->b399 ^ 1) & 0xFF);
    if (arg0->b3b0 == 0) {
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register u32 player __asm__("$2") = arg0->b392;
            register u32 side __asm__("$4") = arg0->b398;
            register u32 player_offset __asm__("$3");
            register u32 side_offset __asm__("$2");
            register u32 stat_offset __asm__("$3");
            register u32 stat_word __asm__("$4");
            __asm__("" : : "r"(player), "r"(side));
            player_offset = player * 0xC;
            __asm__("" : "=r"(player_offset) : "0"(player_offset));
            side_offset = side * 0x108;
            __asm__("" : : "r"(player_offset), "r"(side_offset));
            stat_offset = player_offset + side_offset;
            stat_word = *(u16 *)((u32)D_8010C32E + stat_offset);
#else
            u32 stat_word = *(u16 *)((u32)D_8010C32E + arg0->b392 * 0xC + arg0->b398 * 0x108);
#endif
            random_value = func_8001E6B8((s32)((stat_word & 0xF) >> 1));
        }
        {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register s32 adjusted_direction __asm__("$3") = (s32)*(u16 *)((u32)scratch + 0x31C) - 8;
            __asm__("" : "=r"(adjusted_direction) : "0"(adjusted_direction));
#else
            s32 adjusted_direction = (s32)*(u16 *)((u32)scratch + 0x31C) - 8;
#endif
            {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register s32 updated_direction __asm__("$3") = adjusted_direction - random_value;
                __asm__("" : : "r"(updated_direction));
#else
                s32 updated_direction = adjusted_direction - random_value;
#endif
                *(u16 *)((u32)scratch + 0x31C) = (u16)updated_direction;
            }
        }
    }
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 direction_raw __asm__("$2") = *(u16 *)((u32)scratch + 0x31C);
        register u32 direction_shifted __asm__("$2");
        register s32 current_direction __asm__("$5");
        __asm__("" : : "r"(direction_raw) : "memory");
        temp_a0_5 = arg0->b3aa;
        __asm__("" : "=r"(direction_raw) : "0"(direction_raw), "r"(temp_a0_5));
        direction_shifted = direction_raw << 16;
        __asm__("" : "=r"(direction_shifted) : "0"(direction_shifted));
        current_direction = (s32)direction_shifted >> 16;
#else
        s32 current_direction = (s16)*(u16 *)((u32)scratch + 0x31C);
        temp_a0_5 = arg0->b3aa;
#endif
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 angle_word __asm__("$2") = var_s5 - temp_a0_5;
        __asm__("" : "=r"(angle_word) : "0"(angle_word));
#else
        u32 angle_word = var_s5 - temp_a0_5;
#endif
        temp_v1_9 = angle_word & 0xFF;
    }
    if (temp_v1_9 < 0x81U) goto common_positive;
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 reverse_difference __asm__("$2") = (temp_a0_5 - var_s5) & 0xFF;
#else
        u32 reverse_difference = (temp_a0_5 - var_s5) & 0xFF;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        __asm__("" : "=r"(reverse_difference) : "0"(reverse_difference));
#endif
        var_v0_5 = (s32)reverse_difference >> 4;
    }
    goto common_apply_direction;
common_positive:
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 forward_difference __asm__("$3") = temp_v1_9;
#else
        u32 forward_difference = temp_v1_9;
#endif
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        __asm__("" : "=r"(forward_difference) : "0"(forward_difference));
#endif
        var_v0_5 = (s32)forward_difference >> 4;
    }
common_apply_direction:
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register s32 direction_result __asm__("$2") = current_direction - var_v0_5;
        __asm__("" : : "r"(direction_result));
#else
        s32 direction_result = current_direction - var_v0_5;
#endif
        *(u16 *)((u32)scratch + 0x31C) = (u16)direction_result;
    }
    }
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 actor_class __asm__("$3") = arg0->h38e;
        register u8 *actor_argument __asm__("$4");
        __asm__ volatile("" : "=r"(actor_class) : "0"(actor_class) : "$4", "memory");
#else
        u32 actor_class = arg0->h38e;
        u8 *actor_argument;
#endif
        if (actor_class != 0x13) goto common_actor_setup;
        actor_argument = (u8 *)arg0;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        __asm__("" : "=r"(actor_argument) : "0"(actor_argument));
#endif
        var_s1_5 = var_s5 & 0xFF;
        if (var_fp_2 < 0x78U) goto common_actor_call;
        var_fp_2 = 0x78;
common_actor_setup:
        actor_argument = (u8 *)arg0;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        __asm__("" : "=r"(actor_argument) : "0"(actor_argument));
#endif
        var_s1_5 = var_s5 & 0xFF;
common_actor_call:
        func_8004B0F0(actor_argument, var_s1_5, var_fp_2, (u32)var_s7);
    }
    /* Each native capture reloads this real pointer between stores. */
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register Record *record __asm__("$3") = *(Record *volatile *)((u32)scratch + 0x2F4);
        register u32 value __asm__("$2");
        __asm__ volatile("" : : "r"(record) : "memory");
        value = *(u16 *)((u32)scratch + 0x036);
#else
        Record *record = *(Record *volatile *)((u32)scratch + 0x2F4);
        u32 value = *(u16 *)((u32)scratch + 0x036);
#endif
        record->h002 = (s16)value;
    }
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register Record *record __asm__("$3") = *(Record *volatile *)((u32)scratch + 0x2F4);
        register u32 value __asm__("$2");
        __asm__ volatile("" : : "r"(record) : "memory");
        value = *(u16 *)((u32)scratch + 0x04E);
#else
        Record *record = *(Record *volatile *)((u32)scratch + 0x2F4);
        u32 value = *(u16 *)((u32)scratch + 0x04E);
#endif
        record->h004 = (s16)value;
    }
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register Record *record __asm__("$3") = *(Record *volatile *)((u32)scratch + 0x2F4);
        register u32 value __asm__("$2");
        __asm__ volatile("" : : "r"(record) : "memory");
        value = *(u16 *)((u32)scratch + 0x066);
#else
        Record *record = *(Record *volatile *)((u32)scratch + 0x2F4);
        u32 value = *(u16 *)((u32)scratch + 0x066);
#endif
        record->h006 = (s16)value;
    }
    (*(Record *volatile *)((u32)scratch + 0x2F4))->b396 = 4;
    *(u32 *)((u32)scratch + 0x2B0) = 1;
    *(u8 *)((u32)scratch + 0x332) = 0;
    func_800AB620(0x508U);
    arg0->b3d1 = 3;
    (*(Record **)((u32)scratch + 0x2F4))->b3b0 = 4;
    (*(Record **)((u32)scratch + 0x2F4))->b3b2 = 2;
    func_8002F554(arg0);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
    {
        register u32 argument_square __asm__("$8") = (u32)var_s3 * (u32)var_s3;
        register Record *actual_record __asm__("$2");
        register u32 actual_side __asm__("$4");
        register s32 actual_x __asm__("$5");
        register s32 actual_z __asm__("$6");
        register u32 actual_mode __asm__("$2");
        var_s3_2 = 0;
        actual_record = *(Record **)((u32)scratch + 0x2F4);
        actual_side = arg0->b399;
        actual_x = actual_record->h002;
        actual_z = actual_record->h006;
        actual_mode = 0x10U;
        __asm__("" : : "r"(argument_square), "r"(actual_side),
                 "r"(actual_x), "r"(actual_z), "r"(actual_mode));
        func_80067860(actual_side, actual_x, actual_z, var_s1_5,
                      actual_mode, argument_square);
    }
#else
    var_s3_2 = 0;
    temp_v0_7 = *(Record **)((u32)scratch + 0x2F4);
    func_80067860((u32) arg0->b399, (s32) temp_v0_7->h002, (s32) temp_v0_7->h006, var_s1_5, 0x10U, var_s3 * var_s3);
#endif
    do {
        {
            u32 side_offset = (u32)arg0->b399 * 2;
            u32 slot_base = side_offset + (u32)scratch;
            u32 slot_address;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            __asm__("" : "=r"(slot_base) : "0"(slot_base));
#endif
            slot_address = slot_base + var_s3_2 + 0x322;
            temp_v0_8 = (u8 *)slot_address;
        }
        if (*temp_v0_8 != 0xFF) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            {
                register u32 selector __asm__("$4") = *temp_v0_8;
                register u32 magic __asm__("$2");
                register u32 high __asm__("$8");
                register u32 quotient __asm__("$2");
                register u32 remainder __asm__("$3");
                register u32 offset __asm__("$2");
                register u32 base __asm__("$8");
                u32 hardware_high;
                unsigned long long product;
                __asm__ volatile("" : "=r"(selector) : "0"(selector) : "$2");
                magic = 0xAAAAAAABU;
                __asm__("" : "=r"(magic) : "0"(magic));
                product = (unsigned long long)selector * magic;
                __asm__("" : "=h"(hardware_high) : "x"(product));
                high = hardware_high;
                __asm__("" : : "r"(high));
                quotient = high >> 4;
                __asm__("" : : "r"(quotient), "r"(selector));
                remainder = (selector - quotient * 24U) & 0xFFU;
                __asm__("" : : "r"(remainder));
                offset = remainder * 0x3E8U;
                __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$8");
                base = (u32)D_800FF748;
                __asm__("" : "=r"(base) : "0"(base), "r"(offset));
                temp_s0_5 = (Record *)(base + offset);
            }
#else
            temp_s0_5 = (Record *)((u32)D_800FF748 + (((*temp_v0_8 % 24) & 0xFF) * 0x3E8));
#endif
            temp_v1_10 = temp_s0_5->b38d;
            if ((temp_v1_10 != arg0->b38d) && (temp_v1_10 != var_s4->b38d) && !(func_80052C6C((u8 *)temp_s0_5) & 0xFF)) {
                temp_v1_11 = temp_s0_5->b38d;
                if ((temp_v1_11 != 1) && (temp_v1_11 != 0xC)) {
                    temp_s0_5->b396 = 0x1B;
                    temp_s0_5->b397 = 0x40;
                }
            }
        }
        var_s3_2 += 1;
    } while (var_s3_2 < 2);
    {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        register u32 other_side __asm__("$2") = arg0->b398 ^ 1;
        register u32 flag_base __asm__("$2");
        __asm__("" : "=r"(other_side) : "0"(other_side));
        flag_base = (u32)scratch + other_side;
#else
        u32 other_side = arg0->b398 ^ 1;
        u32 flag_base = (u32)scratch + other_side;
#endif
    if (*(u8 *)(flag_base + 0x307) == 0) {
        temp_a0_6 = arg0->b399 << 7;
        temp_v1_12 = (temp_a0_6 - var_s5) & 0xFF;
        if (temp_v1_12 >= 0x81U) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            register s32 reverse_difference __asm__("$2") = (s32)((var_s5 - temp_a0_6) & 0xFF);
#else
            s32 reverse_difference = (s32)((var_s5 - temp_a0_6) & 0xFF);
#endif
            if (reverse_difference < 0x41) {
                goto block_130;
            }
        } else if ((s32) temp_v1_12 < 0x41) {
block_130:
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            {
                register u32 selector __asm__("$2") = (u32)func_8005CE30((u32)arg0->b38d) & 0xFFU;
                register u32 magic __asm__("$3");
                register u32 high __asm__("$8");
                register u32 quotient __asm__("$4");
                register u32 remainder __asm__("$2");
                register u32 offset __asm__("$4");
                register u32 base __asm__("$8");
                register u32 mode __asm__("$5");
                u32 hardware_high;
                unsigned long long product;
                __asm__("" : "=r"(selector) : "0"(selector));
                magic = 0xAAAAAAABU;
                __asm__("" : "=r"(magic) : "0"(magic));
                product = (unsigned long long)selector * magic;
                mode = 0U;
                __asm__("" : "=h"(hardware_high) : "x"(product), "r"(mode));
                high = hardware_high;
                __asm__("" : : "r"(high));
                quotient = high >> 4;
                __asm__("" : : "r"(quotient), "r"(selector));
                remainder = (selector - quotient * 24U) & 0xFFU;
                __asm__("" : : "r"(remainder));
                offset = remainder * 0x3E8U;
                __asm__ volatile("" : "=r"(offset) : "0"(offset) : "$8");
                base = (u32)D_800FF748;
                __asm__("" : "=r"(base) : "0"(base), "r"(offset));
                func_800512B8((u8 *)(base + offset), mode);
            }
#else
            func_800512B8((u8 *)((u32)D_800FF748 + (((((u32)func_8005CE30((u32) arg0->b38d) & 0xFFU) % 24U) & 0xFFU) * 0x3E8)), 0U);
#endif
        }
    }
    }
}
