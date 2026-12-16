#include "common.h"

/* Resident 8006CA58..8006DA9B, GCC 2.7.2 -O2 -G0.
 * Guest pointers and the record view describe the accessed PS1 storage only.
 * The selector is a byte and its /24 remainder is in 0..23; coordinate
 * differences are signed halfword differences and squares wrap as u32.
 *
 * Matching-only empty constraints order initialized values.  Each x/h
 * projection has the actual preceding full product as input, each l/0
 * projection has the actual scalar low product as its tied input.  The one
 * x/0 union projection deliberately uses this compiler's HI/LO scalar view;
 * the portable branch uses ordinary unsigned /24, not that union view.
 * Signed reciprocal numerators are -227*0x2E0..-100*0x128, and portable
 * branches use signed /180.  The separately checked reference records all
 * 256 byte selectors and all stat/scale cases.
 *
 * The reloaded speed divisor may be zero.  The pinned PS1 / expression is
 * retained for its verified DIVU/guard/BREAK sequence.  Invalid operands are
 * native fault outcomes, not defined abstract-C arithmetic.  Other builds
 * explicitly abort on zero; this policy does not establish whether a PS1
 * exception handler can resume after BREAK.
 */

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
#define V0_FENCE() ({ __asm__("" : : : "$2"); 1; })
#define DIV180_BOUND(n) \
    ({ \
        register s32 numerator __asm__("$2"); \
        register s32 sum __asm__("$3"); \
        long long product; \
        s32 hardwareHigh; \
        register s32 high __asm__("$12"); \
        halfMagic |= 0x60B7; \
        __asm__("" : "=r"(halfMagic) : "0"(halfMagic)); \
        numerator = (n); \
        product = (long long)numerator * (s32)halfMagic; \
        __asm__("" : "=h"(hardwareHigh) : "x"(product)); \
        high = hardwareHigh; \
        __asm__("" : : "r"(high)); \
        sum = high + numerator; \
        sum = (sum >> 7) - (numerator >> 31); \
        sum; \
    })
#else
#define V0_FENCE() 1
#define DIV180_BOUND(n) ((n) / 180)
#endif
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
#define LONG180(o) \
    ({ \
        register u32 magic __asm__("$5") = 0xB60B0000U; \
        register u32 stat __asm__("$3"); \
        register s32 numerator __asm__("$2"); \
        register s32 nibble __asm__("$4"); \
        register s32 high __asm__("$12"); \
        register s32 sum __asm__("$3"); \
        long long product; \
        s32 hardwareHigh; \
        stat = *(u32 *)(D_8010C330 + (o)); \
        __asm__("" : "=r"(magic) : "0"(magic), "r"(stat)); \
        magic |= 0x60B7; \
        __asm__("" : "=r"(magic) : "0"(magic)); \
        numerator = -(((s32)((stat >> 11) & 127U) + 100) * 0x2E0); \
        product = (long long)numerator * (s32)magic; \
        __asm__("" : : "x"(product)); \
        nibble = D_8010C32F[(o)]; \
        __asm__("" : : "r"(nibble) : "$7"); \
        long_mode = 0; \
        nibble &= 15; \
        __asm__("" : "=r"(nibble) : "0"(nibble), "r"(long_mode)); \
        __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(nibble), "r"(long_mode)); \
        high = hardwareHigh; \
        __asm__("" : : "r"(high)); \
        sum = high + numerator; \
        sum = (sum >> 7) - (numerator >> 31); \
        sum - nibble + 70; \
    })
#else
#define LONG180(o) (long_mode = 0, -(SKILL(o) * 0x2E0) / 180 - (D_8010C32F[o] & 15) + 70)
#endif
#define SKILL(o) ((s32)(((*(u32 *)(D_8010C330 + (o)) >> 11) & 127U) + 100U))
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
#define REAL_SHORT180(o) \
    ({ \
        register u32 magic __asm__("$4") = 0xB60B0000U; \
        register u32 stat __asm__("$3"); \
        register s32 numerator __asm__("$2"); \
        register s32 high __asm__("$12"); \
        register s32 sum __asm__("$3"); \
        long long product; \
        s32 hardwareHigh; \
        stat = *(u32 *)(D_8010C330 + (o)); \
        __asm__("" : "=r"(magic) : "0"(magic), "r"(stat)); \
        magic |= 0x60B7; \
        __asm__("" : "=r"(magic) : "0"(magic)); \
        numerator = -(((s32)((stat >> 11) & 127U) + 100) * 0x128); \
        product = (long long)numerator * (s32)magic; \
        __asm__("" : "=h"(hardwareHigh) : "x"(product)); \
        high = hardwareHigh; \
        __asm__("" : : "r"(high)); \
        sum = high + numerator; \
        (sum >> 7) - (numerator >> 31); \
    })
#else
#define REAL_SHORT180(o) (-(SKILL(o) * 0x128) / 180)
#endif
#define SQ(v) ((u32)(v) * (u32)(v))
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
#define LOCAL_SQUARE(v) \
    ({ \
        u32 d=(u32)(v); \
        u32 square=d*d; \
        u32 low; \
        __asm__("" : "=l"(low) : "0"(square)); \
        low; \
    })
#else
#define LOCAL_SQUARE(v) SQ(v)
#endif

typedef struct Record {
 u8 p0[2]; s16 x; u8 p4[2]; s16 z; u8 p8[0x385];
 u8 side; u8 p38e[4]; u8 player; u8 p393[3];
 u8 state; u8 p397; u8 slot; u8 direction; u8 p39a[10];
 u8 heading; u8 p3a5[13]; u8 flag; u8 p3b3;
 u8 speed; u8 p3b5[4]; u8 stamina; u8 p3ba[2];
 s16 flag3bc; u8 p3be[18]; u8 flag3d0; u8 p3d1[3];
 u16 mask; u8 p3d6[6]; u16 result;
} Record;
void func_8006CA58(Record *);
u32 func_800495B8(Record *);
u32 func_800484F8(s32,s32,u32,u32);
u32 func_800484B8(u32,u32,u32);
u32 func_800489A8(void);
u32 func_800B1128(u32);
/* Native D0E4 passes the actual squared distance as a fourth compatibility
 * argument. The callee overwrites a3 without reading it. */
s32 func_8006DA9C(Record *,Record *,s16,u32);
u32 func_8005B36C(s32,s32,s32,s32);

extern u8 D_800C8524[], D_800FF748[], D_8010C328[], D_8010C32F[], D_8010C330[];
#if !defined(_PSYQ) || !defined(__mips__) || (__GNUC__ != 2) || defined(WE3_PORTABLE_DIVISION)
extern void abort(void);
#endif

void func_8006CA58(Record *input) {
    register Record *arg0 __asm__("$16") = input;
    register u8 *scratch __asm__("$18");
    register Record *temp_s1 __asm__("$17");
    s32 temp_v0_6;
    register s32 temp_v1_4 __asm__("$3");
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    register s32 var_v0_2 __asm__("$2");
    register s32 var_v0_3 __asm__("$2");
    register s32 var_v0_4 __asm__("$2");
    s32 var_v0_6;
    s32 var_v0_7;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a0_2;
    register s32 temp_a0_3 __asm__("$4");
    register s32 temp_a0_5 __asm__("$4");
    register s32 temp_a0_7 __asm__("$4");
    s32 temp_a0_8;
    register s32 temp_a2_3 __asm__("$6");
    register s32 temp_s3_2 __asm__("$19");
    register s32 temp_s4 __asm__("$20");
    s32 temp_v0;
    register s32 temp_v0_10 __asm__("$2");
    register s32 temp_v0_11 __asm__("$2");
    register s32 temp_v0_12 __asm__("$2");
    register u32 opponent_square_x __asm__("$5");
    register s32 temp_v0_13 __asm__("$2");
    register u32 opponent_square_z __asm__("$8");
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_17;
    register s32 temp_v0_18 __asm__("$2");
    register s32 temp_v0_19 __asm__("$2");
    register s32 temp_v0_20 __asm__("$2");
    register s32 temp_v0_21 __asm__("$2");
    register s32 temp_v0_22 __asm__("$2");
    register s32 temp_v0_23 __asm__("$2");
    register s32 temp_v0_24 __asm__("$2");
    register s32 adjustment_shifted __asm__("$3");
    register u32 adjustment_scaled __asm__("$2");
    register s32 temp_v0_2 __asm__("$2");
    register s32 temp_v0_3 __asm__("$2");
    register s32 temp_v0_4 __asm__("$2");
    register s32 ds_result __asm__("$2");
    register u16 ds_raw __asm__("$6");
    register s32 ds_shifted __asm__("$6");
    register s32 ds_actor __asm__("$2");
    register u16 ds_rawz __asm__("$5");
    register s32 ds_shiftz __asm__("$5");
    register u32 expected_mode __asm__("$2");
    register u32 ds_selector __asm__("$4");
    u32 ds_q; register u32 ds_q3 __asm__("$3");
    register s32 ds_sx __asm__("$6");
    register s32 ds_sz __asm__("$5");
    register s32 ds_diff __asm__("$2");
    register u32 ds_x2 __asm__("$8");
    register u32 ds_z2 __asm__("$7");
    register u32 ds_ox2 __asm__("$6");
    register u32 ds_oz2 __asm__("$9");
    register u32 ds_bound __asm__("$3");
    register u32 ds_sum __asm__("$2");
    register u8 *ds_base __asm__("$12");
    register u32 ds_offset __asm__("$2");
    register Record *ds_opponent __asm__("$4");
    register u16 check_raw_z __asm__("$3");
    register s32 check_shift_z __asm__("$3");
    register s32 check_opponent_z __asm__("$2");
    register u32 check_x2 __asm__("$5");
    register u32 check_z2 __asm__("$3");
    register u32 state_check __asm__("$2");
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    register u32 shared_magic24 __asm__("$7");
#endif
    register u32 move_x2 __asm__("$4");
    register u32 move_z2 __asm__("$3");
    register u32 distance_z __asm__("$8");
    register u32 radius_square __asm__("$13");
    register u32 speed_byte __asm__("$2");
    register u32 first_compare __asm__("$2");
    register u32 first_opp_x2 __asm__("$4");
    register u32 first_opp_z2 __asm__("$3");
    register u32 radius_product __asm__("$13");
    register u32 distance_x __asm__("$10");
    register u32 mid_square_x __asm__("$3");
    register s32 temp_v0_5 __asm__("$2");
    register u32 mid_square_z __asm__("$8");
    register s32 temp_v0_7 __asm__("$2");
    register s32 temp_v0_9 __asm__("$2");
    register s32 temp_v1 __asm__("$3");
    register s32 temp_v1_2 __asm__("$3");
    s32 temp_v1_5;
    register s32 temp_v1_8 __asm__("$3");
    s32 temp_v1_9;
    s32 var_a2;
    s32 var_a2_2;
    register s32 var_s7 __asm__("$23");
    register s32 var_v0 __asm__("$2");
    s32 var_v0_5;
    register s32 var_v0_8 __asm__("$2");
    register s32 var_v0_9 __asm__("$2");
    u16 temp_a1;
    u16 temp_a2;
    register u16 temp_s5 __asm__("$21");
    register u16 temp_s5_2 __asm__("$21");
    register u16 temp_s6 __asm__("$22");
    register u16 temp_s6_2 __asm__("$22");
    u16 temp_v0_8;
    u16 temp_v1_3;
    register u16 temp_v1_6 __asm__("$3");
    register u16 temp_v1_7 __asm__("$3");
    u32 temp_a0_12;
    u32 temp_a0_9;
    register u32 temp_s3 __asm__("$19");
    register u32 var_fp __asm__("$30");
    u32 var_fp_2;
    s32 var_hi;
    register s32 gate_signed __asm__("$3");
    register u16 gate_half __asm__("$3");
    u32 root_distance;
    u32 divisor;
    register u32 comparison_bound __asm__("$3");
    register u32 opponent_sum __asm__("$2");
    register s32 scratch_x __asm__("$6");
    register s32 scratch_z __asm__("$7");
    register u32 long_mode __asm__("$7");
    register u32 adjustment_product __asm__("$12");
    register u32 comparison_sum __asm__("$2");
    register s32 edge_x __asm__("$8");
    register s32 edge_z __asm__("$5");
    register u32 edge_x2 __asm__("$7");
    register u32 edge_z2 __asm__("$9");
    register u32 edge_dist __asm__("$4");
    register s32 sqrt_coord __asm__("$4");
    register u32 direction_byte __asm__("$3");
    register u32 stat_word __asm__("$3");
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    register u32 halfMagic __asm__("$5");
    register u32 mode __asm__("$3");
#endif
    register u32 player_index __asm__("$2");
    register u32 slot_index __asm__("$4");
    register u32 stat_offset __asm__("$3");
    register u32 slot_offset __asm__("$2");
    register u32 selected_slot __asm__("$2");
    register s32 coordinate_a __asm__("$2");
    register s32 coordinate_b __asm__("$3");
    register u32 squarex __asm__("$5");
    register u32 squarez __asm__("$3");
    register u32 var_s4 __asm__("$20");
    register u32 temp_a0_11 __asm__("$4");
    register u16 later_raw_x __asm__("$3");
    register u16 later_raw_z __asm__("$2");
    register s32 later_x __asm__("$3");
    register s32 later_z __asm__("$5");
    register u32 later_direction __asm__("$3");
    register u32 first_angle __asm__("$2");
    u8 temp_a1_2;
    u8 temp_a1_3;
    register u32 temp_a2_2 __asm__("$6");
    register u32 temp_t1 __asm__("$9");
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    register u32 shared_magic_cf __asm__("$11");
    u32 raw_xsq, raw_zsq, raw_oxsq, raw_ozsq, raw_radius, raw_radius_sq;
    u32 low_xsq, low_zsq, low_oxsq, low_ozsq, low_radius, low_radius_sq;
#endif
    Record *temp_a0;
    register Record *temp_a0_10 __asm__("$4");
    register Record *temp_a0_4 __asm__("$4");
    Record *temp_a0_6;
    register Record *temp_s1_2 __asm__("$17");

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    register u32 gate_numerator __asm__("$3");
    register u32 gate_magic __asm__("$2");
    u32 gate_hardware_high;
    register u32 gate_high __asm__("$12");
    register u32 gate_quotient __asm__("$4");
#endif
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
    {
        register u32 numerator __asm__("$3");
        register u32 magic __asm__("$2");
        register s32 limit __asm__("$2");
        register s32 observed __asm__("$3");
        register u32 high __asm__("$12");
        register s32 quotient __asm__("$4");
        unsigned long long product;
        u32 hardwareHigh;
        numerator = arg0->stamina;
        __asm__("" : : "r"(numerator) : "$2");
        magic = 0xCCCCCCCDU;
        __asm__("" : "=r"(magic) : "0"(magic));
        product = (unsigned long long)numerator * magic;
        __asm__("" : : "x"(product));
        arg0->flag = 0;
        limit = 23;
        observed = *(s16 *)0x1F80031C;
        __asm__("" : : "r"(limit), "r"(observed), "x"(product));
        __asm__("" : "=h"(hardwareHigh) : "x"(product));
        high = hardwareHigh;
        __asm__("" : : "r"(high));
        quotient = (high >> 3) & 255;
        if (observed < limit - quotient) return;
    }
#else
    arg0->flag = 0;
    if (*(s16 *)0x1F80031C < 23 - ((arg0->stamina / 10) & 255)) return;
#endif
    scratch = (u8 *)0x1F800000;
    __asm__("" : : "r"(scratch));
    switch (*(s32 *)(scratch + 0x2B0)) {
    case 4:
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
        { unsigned long long gate_product;
          gate_numerator = arg0->stamina;
          __asm__("" : : "r"(gate_numerator) : "$2");
          gate_magic = 0xCCCCCCCDU;
          __asm__("" : "=r"(gate_magic) : "0"(gate_magic));
          gate_product = (unsigned long long)gate_numerator * gate_magic;
          __asm__("" : "=h"(gate_hardware_high) : "x"(gate_product)); }
#else
        var_hi = arg0->stamina / 10U;
#endif
        gate_half = *(u16 *)(scratch + 0x31C);
        __asm__("" : : "r"(gate_half));
        var_v0 = 28;
        goto threshold;
    case 2:
        if (arg0->side == *(u8 *)(scratch + 0x2AA)) return;
        temp_a1_3 = (*(Record **)(scratch + 0x2F4))->heading;
        temp_v1_9 = arg0->direction << 7;
        temp_a0_12 = (temp_v1_9 - temp_a1_3) & 255;
        if (temp_a0_12 >= 129U) {
            if (((temp_a1_3 - temp_v1_9) & 255) >= 48) break;
            return;
        }
        if ((s32)temp_a0_12 >= 48) break;
        return;
    case 1:
    case 3:
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
        { unsigned long long gate_product;
          gate_numerator = arg0->stamina;
          __asm__("" : : "r"(gate_numerator) : "$2");
          gate_magic = 0xCCCCCCCDU;
          __asm__("" : "=r"(gate_magic) : "0"(gate_magic));
          gate_product = (unsigned long long)gate_numerator * gate_magic;
          __asm__("" : "=h"(gate_hardware_high) : "x"(gate_product)); }
#else
        var_hi = arg0->stamina / 10U;
#endif
        gate_half = *(u16 *)(scratch + 0x31C);
        __asm__("" : : "r"(gate_half));
        var_v0 = 33;
threshold:
        gate_signed = (s16)gate_half;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
        __asm__("" : : "r"(gate_signed), "r"(var_v0));
        gate_high = gate_hardware_high;
        __asm__("" : : "r"(gate_high));
        gate_quotient = (gate_high >> 3) & 255U;
        if (gate_signed < var_v0 - (s32)gate_quotient) return;
#else
        __asm__("" : : "r"(gate_signed));
        if (gate_signed < var_v0 - (var_hi & 255)) return;
#endif
        break;
    case 7:
        return;
    }
                temp_a0 = *(Record **)(scratch + 0x2F4);
                coordinate_a = arg0->x;
                coordinate_b = temp_a0->x;
                temp_v0_2 = coordinate_a - coordinate_b;
                squarex = SQ(temp_v0_2);
                coordinate_a = arg0->z;
                coordinate_b = temp_a0->z;
                temp_v0_3 = coordinate_a - coordinate_b;
                squarez = SQ(temp_v0_3);
                temp_s3 = squarex + squarez;
                __asm__("" : : "r"(temp_s3));
                if (((s16) *(u16 *)(scratch + 0x2B4) != 0x7FFF) || (expected_mode = 4, 0)) {
                    func_800495B8(arg0);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    mode = *(u32 *)(scratch + 0x2B0);
                    __asm__("" : : "r"(mode) : "$5");
                    halfMagic = 0xB60B0000U;
                    if ((mode == 4)
#else
                    if ((*(u32 *)(scratch + 0x2B0) == 4)
#endif
                    && (arg0->flag3bc != 0) && V0_FENCE() && (var_fp = 2, ((temp_s3 > 0x023FFFFFU) == 0))) {
                        player_index = arg0->player;
                        slot_index = arg0->slot;
                        __asm__("" : : "r"(player_index), "r"(slot_index));
                        stat_offset = player_index * 12;
                        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
                        slot_offset = slot_index * 264;
                        stat_offset += slot_offset;
                        stat_word = *(u32 *)(D_8010C330 + stat_offset);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        __asm__("" : "=r"(halfMagic) : "0"(halfMagic), "r"(stat_word));
#else
                        __asm__("" : : "r"(stat_word));
#endif
                        var_v1 = DIV180_BOUND(-(((s32)((stat_word >> 11) & 127U) + 100) * 0x128));
                    } else {
                        temp_a0_2 = (arg0->player * 0xC) + (arg0->slot * 0x108);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        {
                            register s32 numerator __asm__("$2");
                            register s32 sum __asm__("$3");
                            register u32 nibble __asm__("$4");
                            register s32 high __asm__("$12");
                            long long product; s32 hardwareHigh;
                            stat_word = *(u32 *)(D_8010C330 + temp_a0_2);
                            __asm__("" : "=r"(halfMagic) : "0"(halfMagic), "r"(stat_word));
                            halfMagic |= 0x60B7;
                            __asm__("" : "=r"(halfMagic) : "0"(halfMagic));
                            numerator = -(((s32)((stat_word >> 11) & 127U) + 100) * 0x2E0);
                            product = (long long)numerator * (s32)halfMagic;
                            __asm__("" : : "x"(product));
                            nibble = D_8010C32F[temp_a0_2];
                            __asm__("" : : "r"(nibble) : "$30");
                            var_fp = 3;
                            nibble &= 15;
                            __asm__("" : "=r"(nibble) : "0"(nibble), "r"(var_fp));
                            __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(nibble), "r"(var_fp));
                            high = hardwareHigh;
                            __asm__("" : : "r"(high));
                            sum = high + numerator;
                            sum = (sum >> 7) - (numerator >> 31);
                            var_v1 = sum - nibble + 70;
                        }
#else
                        var_fp = 3;
                        var_v1 = -(SKILL(temp_a0_2) * 0x2E0) / 180 - (D_8010C32F[temp_a0_2] & 15) + 70;
#endif
                    }
                    *(u16 *)(scratch + 0x0F2) = var_v1;
                    __asm__("" : "=r"(var_fp) : "0"(var_fp), "m"(*(u16 *)(scratch + 0x0F2)));
                    func_800484F8((s32) arg0->x, (s32) arg0->z, (arg0->speed - 1) & 0xFFFF, var_fp);
                    temp_s6 = *(u16 *)(scratch + 0x0F8);
                    temp_s5 = *(u16 *)(scratch + 0x0FC);
                    direction_byte = arg0->direction;
                    var_v0_2 = (s16) temp_s6;
                    if (direction_byte != 0) {
                        var_v0_2 = -var_v0_2;
                    }
                    if (var_v0_2 < -0x24E1) {
                        var_v0_3 = (s16) temp_s5;
                        if ((s16) temp_s5 < 0) {
                            var_v0_3 = -var_v0_3;
                        }
                        __asm__("" : "=r"(temp_s6) : "0"(temp_s6));
                        if (var_v0_3 < 0x12F5) {
                            temp_v0_4 = arg0->x - (s16) temp_s6;
                            mid_square_x = SQ(temp_v0_4);
                            temp_v0_5 = arg0->z - (s16) temp_s5;
                            mid_square_z = SQ(temp_v0_5);
                            if ((func_800B1128(mid_square_x + mid_square_z) >= 0x400U) || (temp_s3 > 0x100000U)) {
                                temp_v0_6 = (*(Record **)(scratch + 0x2F4))->x;
                                if (arg0->direction != 0) {
                                    if (-temp_v0_6 >= -0x2E08) {
                                        var_v0_4 = -0x240;
                                        goto block_34;
                                    }
                                    goto block_30;
                                }
                                if (temp_v0_6 < -0x2E08) {
block_30:
                                    var_v0_4 = (*(Record **)(scratch + 0x2F4))->z;
                                    if (var_v0_4 < 0) {
                                        var_v0_4 = -var_v0_4;
                                    }
                                    if (var_v0_4 >= 0x3B2) {
                                        var_v0_4 = -0x240;
                                        goto block_34;
                                    }
                                    var_v0_4 = -0x240;
                                    __asm__("" : : "r"(var_v0_4));
block_33:
                                    selected_slot = arg0->slot;
                                    __asm__("" : : "r"(selected_slot));
                                    var_v0_5 = selected_slot * 2;
                                    goto block_111;
                                }
                                var_v0_4 = -0x240;
block_34:
                                *(s16 *)(scratch + 0x0F2) = var_v0_4;
                                temp_s4 = func_800489A8() & 0xFF;
                                sqrt_coord = (s16)*(u16 *)(scratch + 0x0F8);
                                temp_v1 = arg0->x - sqrt_coord;
                                squarex = SQ(temp_v1);
                                sqrt_coord = (s16)*(u16 *)(scratch + 0x0FC);
                                temp_v1_2 = arg0->z - sqrt_coord;
                                squarez = SQ(temp_v1_2);
                                root_distance = func_800B1128(squarex + squarez);
                                divisor = arg0->speed;
#if !defined(_PSYQ) || !defined(__mips__) || (__GNUC__ != 2) || defined(WE3_PORTABLE_DIVISION)
                                if (divisor == 0) { abort(); return; }
#endif
                                if (temp_s4 >= (s32)(root_distance / divisor + 2U)) {
                                    arg0->mask = *(u16 *)((scratch + 0x032) + arg0->slot * 2);
                                    *(u16 *)(scratch + 0x0F8) = temp_s6;
                                    *(u16 *)(scratch + 0x0FC) = temp_s5;
                                    (*(Record **)(scratch + 0x2F4))->result = 1;
                                    return;
                                }
                                if ((*(u32 *)(scratch + 0x2B0) == 4) && (arg0->flag3bc != 0) && (temp_s3 <= 0x023FFFFFU)) {
                                    __asm__("" : : "r"(temp_s6));
                                    *(u16 *)(scratch + 0x0F8) = temp_s6;
                                    *(u16 *)(scratch + 0x0FC) = temp_s5;
                                    var_v0_5 = arg0->slot * 2;
                                    goto block_111;
                                }
                                temp_t1 = arg0->direction;
                                __asm__("" : "=r"(temp_t1) : "0"(temp_t1));
                                { register Record *actor_view __asm__("$16"); register u32 record_offset __asm__("$2"); register u8 *record_base __asm__("$12"); register u32 selector __asm__("$5"); register u32 quotient __asm__("$3"); register s32 shifted_x __asm__("$3"); register u16 raw_x __asm__("$3"); register u16 raw_z __asm__("$2"); register s32 actor_z __asm__("$4"); register s32 actor_x __asm__("$2");
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                union { unsigned long long full; struct { u32 high, low; } words; } first_product;
                                register u32 first_high __asm__("$8");

                                register u32 shifted_z __asm__("$2");
#endif
                                { register u32 selection_offset __asm__("$2") = (temp_t1 ^ 1) * 2; __asm__("" : "=r"(selection_offset) : "0"(selection_offset)); selector = *(scratch + selection_offset + 0x31E); }
                                __asm__("" : "=r"(selector) : "0"(selector));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                shared_magic_cf = 0xAAAAAAABU;
                                __asm__("" : "=r"(shared_magic_cf) : "0"(shared_magic_cf));
                                first_product.full = (unsigned long long)selector * shared_magic_cf;
#endif
                                raw_x = *(u16 *)(scratch + 0x0F8);
                                shifted_x = (s32)((u32)raw_x << 16);
                                __asm__("" : "=r"(shifted_x) : "0"(shifted_x));
                                actor_view = arg0;
                                __asm__("" : "=r"(actor_view) : "0"(actor_view), "r"(shifted_x));
                                actor_x = actor_view->x;
                                __asm__("" : "=r"(shifted_x) : "0"(shifted_x), "r"(actor_x));
                                #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                __asm__("" : "=x"(first_product.full) : "0"(first_product.full), "r"(actor_x));
                                first_high = first_product.words.high;
                                __asm__("" : "=r"(first_high) : "0"(first_high));
#else
                                quotient = selector / 24U;
#endif
                                scratch_x = shifted_x >> 16;
                                
                                
                                temp_v0_7 = actor_x - scratch_x;
                                #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_xsq = SQ(temp_v0_7);
#else
                                distance_x = SQ(temp_v0_7);
#endif
                                record_base = D_800FF748;
                                __asm__("" : "=r"(record_base) : "0"(record_base));
                                actor_z = arg0->z;
                                __asm__("" : "=r"(actor_z) : "0"(actor_z) : "$2");
                                raw_z = *(u16 *)(scratch + 0x0FC);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                __asm__("" : "=r"(first_high) : "0"(first_high), "r"(actor_z), "r"(raw_z));
                                quotient = first_high >> 4;
                                shifted_z = (u32)raw_z << 16;
                                scratch_z = (s32)shifted_z >> 16;
                                __asm__("" : "=l"(low_xsq) : "0"(raw_xsq), "r"(actor_z), "r"(scratch_z), "r"(quotient));
                                distance_x = low_xsq;
                                __asm__("" : "=r"(distance_x) : "0"(distance_x));
#else
                                scratch_z = (s16)raw_z;
#endif
                                __asm__("" : "=r"(quotient) : "0"(quotient), "r"(distance_x), "r"(actor_z), "r"(scratch_z));
                                temp_a0_3 = actor_z - scratch_z; __asm__("" : "=r"(temp_a0_3) : "0"(temp_a0_3), "r"(distance_x));
                                __asm__("" : "=r"(quotient) : "0"(quotient), "r"(temp_a0_3));
                                record_offset = quotient * 2U;
                                #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_zsq = SQ(temp_a0_3);
#else
                                distance_z = SQ(temp_a0_3);
#endif
                                __asm__("" : "=r"(temp_a0_3), "=r"(record_offset) : "0"(temp_a0_3), "1"(record_offset));
                                record_offset = (u8)(selector - (record_offset + quotient) * 8U) * 0x3E8;
                                __asm__("" : "=r"(record_offset) : "0"(record_offset));
                                temp_s1 = (Record *)(record_base + record_offset); }
                                temp_v0_9 = temp_s1->x;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                __asm__("" : "=l"(low_zsq) : "0"(raw_zsq), "r"(temp_v0_9));
                                distance_z = low_zsq;
#endif
                                __asm__("" : "=r"(temp_v0_9) : "0"(temp_v0_9), "r"(distance_z));
                                temp_v0_9 -= scratch_x;
                                #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_oxsq = SQ(temp_v0_9);
                                __asm__("" : "=l"(low_oxsq) : "0"(raw_oxsq));
                                first_opp_x2 = low_oxsq;
                                __asm__("" : "=r"(first_opp_x2) : "0"(first_opp_x2) : "$2");
#else
                                first_opp_x2 = SQ(temp_v0_9);
#endif
                                speed_byte = temp_s1->speed;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_radius = (u32)temp_s4 * speed_byte;
#else
                                radius_product = (u32)temp_s4 * speed_byte;
#endif
                                temp_v0_10 = temp_s1->z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                __asm__("" : "=l"(low_radius) : "0"(raw_radius), "r"(temp_v0_10));
                                radius_product = low_radius;
#endif
                                __asm__("" : "=r"(temp_v0_10) : "0"(temp_v0_10), "r"(radius_product));
                                temp_v0_10 -= scratch_z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_ozsq = SQ(temp_v0_10);
                                __asm__("" : "=l"(low_ozsq) : "0"(raw_ozsq));
                                first_opp_z2 = low_ozsq;
#else
                                first_opp_z2 = SQ(temp_v0_10);
#endif
                                __asm__("" : "=r"(radius_product) : "0"(radius_product), "r"(first_opp_z2));
                                temp_v0_11 = radius_product + 0x400;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                raw_radius_sq = SQ(temp_v0_11);
#else
                                radius_square = SQ(temp_v0_11);
#endif
                                first_opp_x2 += first_opp_z2;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                __asm__("" : "=l"(low_radius_sq) : "0"(raw_radius_sq), "r"(first_opp_x2));
                                radius_square = low_radius_sq; __asm__("" : "=r"(radius_square) : "0"(radius_square));
#endif
                                first_compare = first_opp_x2 < radius_square;
                                __asm__("" : "=r"(distance_x) : "0"(distance_x), "r"(first_compare));
                                temp_s3 = distance_x + distance_z;
                                if (first_compare) {
                                    { register u32 selection_offset __asm__("$2") = temp_t1 * 2;
                                      register u32 selector __asm__("$3"), quotient __asm__("$4"), offset __asm__("$2");
                                      register u8 *base __asm__("$12");
                                      __asm__("" : "=r"(selection_offset) : "0"(selection_offset));
                                      selector = *(scratch + selection_offset + 0x31E);
                                      #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                      { unsigned long long product; u32 hardware_high; register u32 high __asm__("$12");
                                        product = (unsigned long long)selector * shared_magic_cf;
                                        __asm__("" : "=h"(hardware_high) : "x"(product)); high = hardware_high;
                                        __asm__("" : "=r"(high) : "0"(high)); quotient = high >> 4; }
#else
                                      quotient = selector / 24U;
#endif
                                      __asm__("" : "=r"(quotient) : "0"(quotient), "r"(selector));
                                      offset = (u8)(selector - quotient * 24U) * 0x3E8;
                                      __asm__("" : "=r"(offset) : "0"(offset) : "$12");
                                      base = D_800FF748;
                                      __asm__("" : "=r"(base) : "0"(base), "r"(offset));
                                      temp_a0_4 = (Record *)(base + offset); }
                                    temp_v0_12 = temp_a0_4->x - scratch_x;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                    { u32 actual_x_square = SQ(temp_v0_12), projected_x;
#else
                                    { u32 actual_x_square = SQ(temp_v0_12);
#endif
                                    temp_v0_13 = temp_a0_4->z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                    __asm__("" : "=l"(projected_x) : "0"(actual_x_square), "r"(temp_v0_13));
                                    opponent_square_x = projected_x;
#else
                                    opponent_square_x = actual_x_square;
#endif
                                    __asm__("" : "=r"(opponent_square_x) : "0"(opponent_square_x));
                                    __asm__("" : "=r"(temp_v0_13) : "0"(temp_v0_13), "r"(opponent_square_x));
                                    temp_v0_13 -= scratch_z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                    { u32 actual_z_square = SQ(temp_v0_13), projected_z;
#else
                                    { u32 actual_z_square = SQ(temp_v0_13);
#endif
                                    comparison_bound = temp_s3 + 0x10000U;
                                    __asm__("" : "=r"(comparison_bound) : "0"(comparison_bound));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                    __asm__("" : "=l"(projected_z) : "0"(actual_z_square), "r"(comparison_bound));
                                    opponent_square_z = projected_z;
#else
                                    opponent_square_z = actual_z_square;
#endif
                                    __asm__("" : "=r"(opponent_square_z) : "0"(opponent_square_z));
                                    } }
                                    opponent_sum = opponent_square_x + opponent_square_z;
                                    __asm__("" : "=r"(opponent_sum) : "0"(opponent_sum), "r"(comparison_bound));
                                    if ((s32)opponent_sum >= (s32)comparison_bound) {
                                        if (func_8006DA9C(arg0, temp_s1, (s16)temp_s6, temp_s3) != 0) {
                                            var_v0_6 = arg0->flag3bc;
                                            goto block_109;
                                        }
                                    }
                                } else {
                                    temp_v1_4 = *(s16 *)(D_800C8524 + ((*(u32 *)(D_8010C328 + arg0->player * 12 + arg0->slot * 264) & 15) * 2));
                                    if (temp_t1 != 0) {
                                        if ((var_v0 = -scratch_x, var_v0 < temp_v1_4)) {
                                            goto block_48;
                                        }
                                        goto block_53;
                                    }
                                    var_v0 = scratch_x < temp_v1_4; __asm__("" : "=r"(var_v0) : "0"(var_v0)); if (var_v0) {
block_48:
                                        if (arg0->flag3bc != 0) {
                                            var_v0_7 = (s16) *(u16 *)(scratch + 0x0FC);
                                            if (var_v0_7 < 0) {
                                                var_v0_7 = -var_v0_7;
                                            }
                                            if (var_v0_7 < 0x6B6) {
                                                {
                                                    register u32 player __asm__("$2");
                                                    register u32 side __asm__("$3");
                                                    register u32 player_offset __asm__("$4");
                                                    register u32 side_offset __asm__("$2");
                                                    player = arg0->player;
                                                    side = arg0->slot;
                                                    __asm__("" : : "r"(player), "r"(side));
                                                    player_offset = player * 12;
                                                    __asm__("" : "=r"(player_offset) : "0"(player_offset));
                                                    side_offset = side * 264;
                                                    temp_a0_5 = player_offset + side_offset;
                                                }
                                                *(u16 *)(scratch + 0x0F2) = LONG180(temp_a0_5);
                                                __asm__("" : : "r"(arg0));
                                                func_800484F8((s32) arg0->x, (s32) arg0->z, (arg0->speed - 1) & 0xFFFF, long_mode);
                                                var_v0_5 = arg0->slot * 2;
                                                goto block_111;
                                            }
                                            goto block_53;
                                        }
                                        goto block_53;
                                    }
block_53:
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                    {
                                    register u32 magic __asm__("$2"), high __asm__("$3"), quotient __asm__("$2");
                                    unsigned long long product; u32 hardware_high;
                                    u32 raw_xsq, low_xsq, raw_zsq, low_zsq, raw_oxsq, low_oxsq, raw_ozsq, low_ozsq;
                                    { register u32 selection_offset __asm__("$2") = arg0->direction * 2;
                                      __asm__("" : "=r"(selection_offset) : "0"(selection_offset));
                                      ds_selector = *(scratch + selection_offset + 0x31E); }
                                    __asm__("" : "=r"(ds_selector) : "0"(ds_selector) : "$2");
                                    magic = 0xAAAAAAABU;
                                    __asm__("" : "=r"(magic) : "0"(magic));
                                    product = (unsigned long long)ds_selector * magic;
                                    ds_raw = *(u16 *)(scratch + 0x0F8);
                                    ds_shifted = (s32)((u32)ds_raw << 16);
                                    ds_actor = arg0->x;
                                    __asm__("" : "=h"(hardware_high) : "x"(product), "r"(ds_actor), "r"(ds_shifted));
                                    high = hardware_high;
                                    __asm__("" : "=r"(high) : "0"(high));
                                    ds_sx = ds_shifted >> 16;
                                    ds_diff = ds_actor - ds_sx;
                                    raw_xsq = SQ(ds_diff);
                                    ds_rawz = *(u16 *)(scratch + 0x0FC);
                                    ds_shiftz = (s32)((u32)ds_rawz << 16);
                                    quotient = high >> 4;
                                    __asm__("" : "=r"(quotient) : "0"(quotient), "r"(ds_shiftz));
                                    ds_q3 = quotient * 3U;
                                    __asm__("" : "=r"(ds_q3) : "0"(ds_q3));
                                    ds_actor = arg0->z;
                                    __asm__("" : "=l"(low_xsq) : "0"(raw_xsq), "r"(ds_actor), "r"(ds_shiftz), "r"(ds_q3));
                                    ds_x2 = low_xsq;
                                    __asm__("" : "=r"(ds_x2) : "0"(ds_x2));
                                    __asm__("" : "=r"(ds_shiftz) : "0"(ds_shiftz), "r"(ds_x2));
                                    ds_sz = ds_shiftz >> 16;
                                    ds_diff = ds_actor - ds_sz;
                                    raw_zsq = SQ(ds_diff);
                                    __asm__("" : "=r"(ds_diff), "=r"(ds_q3) : "0"(ds_diff), "1"(ds_q3), "r"(ds_x2) : "$12");
                                    ds_base = D_800FF748;
                                    __asm__("" : "=r"(ds_base) : "0"(ds_base));
                                    ds_offset = (u8)(ds_selector - ds_q3 * 8U) * 0x3E8;
                                    __asm__("" : "=r"(ds_offset) : "0"(ds_offset));
                                    ds_opponent = (Record *)(ds_base + ds_offset);
                                    ds_diff = ds_opponent->x;
                                    __asm__("" : "=l"(low_zsq) : "0"(raw_zsq), "r"(ds_diff));
                                    ds_z2 = low_zsq;
                                    __asm__("" : "=r"(ds_z2) : "0"(ds_z2));
                                    __asm__("" : "=r"(ds_diff) : "0"(ds_diff), "r"(ds_z2));
                                    ds_diff -= ds_sx;
                                    raw_oxsq = SQ(ds_diff);
                                    ds_diff = ds_opponent->z;
                                    __asm__("" : "=l"(low_oxsq) : "0"(raw_oxsq), "r"(ds_diff));
                                    ds_ox2 = low_oxsq;
                                    __asm__("" : "=r"(ds_ox2) : "0"(ds_ox2));
                                    __asm__("" : "=r"(ds_diff) : "0"(ds_diff), "r"(ds_ox2));
                                    ds_diff -= ds_sz;
                                    raw_ozsq = SQ(ds_diff);
                                    ds_bound = ds_x2 + ds_z2;
                                    __asm__("" : "=r"(ds_bound) : "0"(ds_bound));
                                    { register u32 addition __asm__("$2") = 0x40000U; __asm__("" : "=r"(addition) : "0"(addition), "r"(ds_bound)); ds_bound += addition; }
                                    __asm__("" : "=l"(low_ozsq) : "0"(raw_ozsq), "r"(ds_bound));
                                    ds_oz2 = low_ozsq;
                                    __asm__("" : "=r"(ds_oz2) : "0"(ds_oz2));
                                    ds_sum = ds_ox2 + ds_oz2;
                                    __asm__("" : "=r"(ds_sum) : "0"(ds_sum), "r"(ds_bound));
                                    }
#else
                                    { register u32 selection_offset __asm__("$2") = arg0->direction * 2; __asm__("" : "=r"(selection_offset) : "0"(selection_offset)); ds_selector = *(scratch + selection_offset + 0x31E); }
                                    __asm__("" : "=r"(ds_selector) : "0"(ds_selector));
                                    ds_raw = *(u16 *)(scratch + 0x0F8);
                                    ds_shifted = (s32)((u32)ds_raw << 16);
                                    __asm__("" : "=r"(ds_shifted) : "0"(ds_shifted));
                                    ds_q = ds_selector / 24U;
                                    __asm__("" : "=r"(ds_selector) : "0"(ds_selector) : "$2");
                                    ds_actor = arg0->x;
                                    __asm__("" : "=r"(ds_actor) : "0"(ds_actor), "r"(ds_shifted));
                                    ds_sx = ds_shifted >> 16;
                                    ds_diff = ds_actor - ds_sx;
                                    ds_x2 = SQ(ds_diff); __asm__("" : "=r"(ds_q) : "0"(ds_q));
                                    ds_rawz = *(u16 *)(scratch + 0x0FC);
                                    ds_shiftz = (s32)((u32)ds_rawz << 16);
                                    { register u32 quotient_stage __asm__("$2") = ds_q;
                                      __asm__("" : "=r"(quotient_stage) : "0"(quotient_stage), "r"(ds_shiftz));
                                      ds_q3 = quotient_stage * 3U; }
                                    ds_actor = arg0->z;
                                    __asm__("" : "=r"(ds_shiftz) : "0"(ds_shiftz), "r"(ds_x2), "r"(ds_actor));
                                    ds_sz = ds_shiftz >> 16;
                                    ds_diff = ds_actor - ds_sz;
                                    ds_z2 = SQ(ds_diff);
                                    __asm__("" : "=r"(ds_diff), "=r"(ds_q3) : "0"(ds_diff), "1"(ds_q3), "r"(ds_x2) : "$12");
                                    ds_base = D_800FF748;
                                    __asm__("" : "=r"(ds_base) : "0"(ds_base));
                                    ds_offset = (u8)(ds_selector - ds_q3 * 8U) * 0x3E8;
                                    __asm__("" : "=r"(ds_offset) : "0"(ds_offset));
                                    ds_opponent = (Record *)(ds_base + ds_offset);
                                    ds_diff = ds_opponent->x;
                                    __asm__("" : "=r"(ds_z2) : "0"(ds_z2), "r"(ds_diff));
                                    ds_diff -= ds_sx;
                                    ds_ox2 = SQ(ds_diff);
                                    ds_diff = ds_opponent->z - ds_sz;
                                    ds_oz2 = SQ(ds_diff);
                                    ds_bound = ds_x2 + ds_z2;
                                    __asm__("" : "=r"(ds_bound) : "0"(ds_bound));
                                    ds_bound += 0x40000U;
                                    ds_sum = ds_ox2 + ds_oz2;
                                    __asm__("" : "=r"(ds_sum) : "0"(ds_sum), "r"(ds_bound));
#endif
                                    if ((s32)ds_sum >= (s32)ds_bound) {
                                        ds_result = 2;
                                        __asm__("" : "=r"(ds_result) : "0"(ds_result));
                                        (*(Record **)(scratch + 0x2F4))->result = ds_result;
                                        {
                                            register u32 player __asm__("$2");
                                            register u32 side __asm__("$3");
                                            register u32 player_offset __asm__("$4");
                                            register u32 side_offset __asm__("$2");
                                            player = arg0->player;
                                            side = arg0->slot;
                                            __asm__("" : : "r"(player), "r"(side));
                                            player_offset = player * 12;
                                            __asm__("" : "=r"(player_offset) : "0"(player_offset));
                                            side_offset = side * 264;
                                            temp_a0_7 = player_offset + side_offset;
                                        }
                                        *(u16 *)(scratch + 0x0F2) = LONG180(temp_a0_7);
                                        __asm__("" : : "r"(scratch));
                                        func_800484F8((s32) arg0->x, (s32) arg0->z, (arg0->speed - 1) & 0xFFFF, long_mode);
                                        var_v0_5 = arg0->slot * 2;
                                        goto block_111;
                                    }
                                }
                            } else {
                                goto block_33;
                            }
                        }
                    }
                } else {
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    __asm__("" : "=r"(expected_mode) : "0"(expected_mode));
                    mode = *(u32 *)(scratch + 0x2B0);
                    __asm__("" : : "r"(mode) : "$5");
                    halfMagic = 0xB60B0000U;
                    if ((mode == expected_mode)
#else
                    if ((*(u32 *)(scratch + 0x2B0) == 4)
#endif
                    && (arg0->flag3bc != 0) && V0_FENCE() && (var_fp_2 = 2, ((temp_s3 > 0x023FFFFFU) == 0))) {
                        player_index = arg0->player;
                        slot_index = arg0->slot;
                        __asm__("" : : "r"(player_index), "r"(slot_index));
                        stat_offset = player_index * 12;
                        __asm__("" : "=r"(stat_offset) : "0"(stat_offset));
                        slot_offset = slot_index * 264;
                        stat_offset += slot_offset;
                        stat_word = *(u32 *)(D_8010C330 + stat_offset);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        __asm__("" : "=r"(halfMagic) : "0"(halfMagic), "r"(stat_word));
#else
                        __asm__("" : : "r"(stat_word));
#endif
                        var_v1_2 = DIV180_BOUND(-(((s32)((stat_word >> 11) & 127U) + 100) * 0x128));
                    } else {
                        temp_a0_8 = (arg0->player * 0xC) + (arg0->slot * 0x108);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        {
                            register s32 numerator __asm__("$2");
                            register s32 sum __asm__("$3");
                            register u32 nibble __asm__("$4"); register u32 mode3 __asm__("$30");
                            register s32 high __asm__("$12");
                            long long product; s32 hardwareHigh;
                            stat_word = *(u32 *)(D_8010C330 + temp_a0_8);
                            __asm__("" : "=r"(halfMagic) : "0"(halfMagic), "r"(stat_word));
                            halfMagic |= 0x60B7;
                            __asm__("" : "=r"(halfMagic) : "0"(halfMagic));
                            numerator = -(((s32)((stat_word >> 11) & 127U) + 100) * 0x2E0);
                            product = (long long)numerator * (s32)halfMagic;
                            __asm__("" : : "x"(product));
                            nibble = D_8010C32F[temp_a0_8];
                            __asm__("" : : "r"(nibble) : "$30");
                            mode3 = 3;
                            __asm__("" : "=r"(mode3) : "0"(mode3), "r"(nibble));
                            var_fp_2 = mode3;
                            nibble &= 15;
                            __asm__("" : "=r"(nibble) : "0"(nibble), "r"(var_fp_2));
                            __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(nibble), "r"(var_fp_2));
                            high = hardwareHigh;
                            __asm__("" : : "r"(high));
                            sum = high + numerator;
                            sum = (sum >> 7) - (numerator >> 31);
                            var_v1_2 = sum - nibble + 70;
                        }
#else
                        var_fp_2 = 3;
                        var_v1_2 = -(SKILL(temp_a0_8) * 0x2E0) / 180 - (D_8010C32F[temp_a0_8] & 15) + 70;
#endif
                    }
                    *(u16 *)(scratch + 0x0F2) = var_v1_2;
                    func_800484F8((s32) arg0->x, (s32) arg0->z, (u32) arg0->speed, var_fp_2);
                    temp_s6_2 = *(u16 *)(scratch + 0x0F8);
                    temp_s5_2 = *(u16 *)(scratch + 0x0FC);
                    direction_byte = arg0->direction;
                    var_v0_8 = (s16)temp_s6_2;
                    if (direction_byte != 0) {
                        if (-var_v0_8 >= -0x2462) {
                            var_s7 = 0;
                        } else {
                            goto block_64;
                        }
                    } else {
                        if (var_v0_8 < -0x2462) {
block_64:
                            var_v0_9 = (s16)temp_s5_2;
                            if (var_v0_9 < 0) var_v0_9 = -var_v0_9;
                            var_s7 = 1;
                            if (var_v0_9 >= 0x12F4) goto block_67;
                        } else {
block_67:
                            var_s7 = 0;
                        }
                    }
                    __asm__("" : "=r"(temp_s6_2), "=r"(temp_s5_2) : "0"(temp_s6_2), "1"(temp_s5_2));
                    temp_v0_18 = arg0->x - (s16) temp_s6_2;
                    move_x2 = SQ(temp_v0_18);
                    temp_v0_19 = arg0->z - (s16) temp_s5_2;
                    move_z2 = SQ(temp_v0_19);
                    var_s4 = move_x2 + move_z2;
                    if ((arg0->state != 0x9D) && (*(arg0->slot + scratch + 0x2CF) == 1) && (arg0->flag3bc == 0)) {
                        temp_a1_2 = (*(Record **)(scratch + 0x2F4))->heading;
                        temp_v1_5 = arg0->direction << 7;
                        temp_a0_9 = (temp_v1_5 - temp_a1_2) & 0xFF;
                        if (temp_a0_9 >= 0x81U) {
                            if (((temp_a1_2 - temp_v1_5) & 0xFF) < 0x70) {
                                goto block_83;
                            }
                            goto block_75;
                        }
                        if ((s32) temp_a0_9 >= 0x70) {
block_75:
                            var_v0_10 = (s16) *(u16 *)(scratch + 0x066);
                            if (var_v0_10 < 0) {
                                var_v0_10 = -var_v0_10;
                            }
                            if (var_v0_10 >= 0x400) {
                                var_v0_11 = (s16) *(u16 *)(scratch + 0x04C);
                                if (var_v0_11 < 0) {
                                    var_v0_11 = -var_v0_11;
                                }
                                if ((var_v0_11 >= 0x3321) || ((u32) *(u32 *)(scratch + 0x0AC) >= 0x4001U)) {
                                    arg0->flag3d0 = 1;
                                    return;
                                }
                                goto block_83;
                            }
                            goto block_83;
                        }
                        goto block_83;
                    }
block_83:
                    if ((var_s7 != 0) && (arg0->flag3bc != 0) && (*(u32 *)(scratch + 0x2B0) == 4)) {
                        var_v0_5 = arg0->slot * 2;
                        goto block_111;
                    }
                    temp_a2_2 = arg0->direction;
                    {
                        register u32 offset __asm__("$2");
                        register u32 selector __asm__("$3");
                        register u32 quotient __asm__("$4");
                        register u8 *base __asm__("$12");
                        { register u32 selection_offset __asm__("$2") = temp_a2_2 * 2; __asm__("" : "=r"(selection_offset) : "0"(selection_offset)); selector = *(scratch + selection_offset + 0x31E); } __asm__("" : "=r"(selector) : "0"(selector) : "$7");
                        #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        { unsigned long long product; u32 hardware_high; register u32 high __asm__("$12");
                          shared_magic24 = 0xAAAAAAABU; __asm__("" : "=r"(shared_magic24) : "0"(shared_magic24)); product = (unsigned long long)selector * shared_magic24;
                          __asm__("" : "=h"(hardware_high) : "x"(product)); high = hardware_high;
                          __asm__("" : "=r"(high) : "0"(high)); quotient = high >> 4; }
#else
                        quotient = selector / 24U;
#endif
                        __asm__("" : "=r"(quotient) : "0"(quotient), "r"(selector) : "$5");
                        offset = (u8)(selector - quotient * 24U) * 0x3E8;
                        __asm__("" : "=r"(offset) : "0"(offset) : "$12");
                        base = D_800FF748;
                        __asm__("" : "=r"(base) : "0"(base), "r"(offset));
                        temp_a0_10 = (Record *)(base + offset);
                    }
                    { register u16 raw_x __asm__("$3"); register s32 shifted_x __asm__("$3");
                      raw_x = *(u16 *)(scratch + 0x0F8);
                      temp_v0_20 = temp_a0_10->x;
                      shifted_x = (s32)((u32)raw_x << 16);
                      __asm__("" : "=r"(shifted_x) : "0"(shifted_x), "r"(temp_v0_20));
                      temp_v0_20 -= shifted_x >> 16;
                      __asm__("" : "=r"(temp_v0_20) : "0"(temp_v0_20)); }
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    { u32 actual_x_square = SQ(temp_v0_20), projected_x;
#else
                    { u32 actual_x_square = SQ(temp_v0_20);
#endif
                    check_raw_z = *(u16 *)(scratch + 0x0FC);
                    check_shift_z = (s32)((u32)check_raw_z << 16);
                    check_opponent_z = temp_a0_10->z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    __asm__("" : "=l"(projected_x) : "0"(actual_x_square), "r"(check_shift_z), "r"(check_opponent_z));
                    check_x2 = projected_x; __asm__("" : "=r"(check_x2) : "0"(check_x2));
#else
                    check_x2 = actual_x_square;
#endif
                    __asm__("" : "=r"(check_shift_z) : "0"(check_shift_z), "r"(check_x2));
                    temp_v0_21 = check_opponent_z - (check_shift_z >> 16); __asm__("" : "=r"(temp_v0_21) : "0"(temp_v0_21));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    { u32 actual_z_square = SQ(temp_v0_21), projected_z;
#else
                    { u32 actual_z_square = SQ(temp_v0_21);
#endif
                    { register u32 raw_state __asm__("$2") = arg0->state; __asm__("" : "=r"(raw_state) : "0"(raw_state)); state_check = raw_state != 0x9D; }
                    __asm__("" : "=r"(state_check) : "0"(state_check));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                    temp_s3_2 = state_check << 0xE; __asm__("" : "=l"(projected_z) : "0"(actual_z_square), "r"(temp_s3_2));
                    check_z2 = projected_z; __asm__("" : "=r"(check_z2) : "0"(check_z2));
#else
                    check_z2 = actual_z_square; temp_s3_2 = state_check << 0xE;
#endif
                    } }
                    comparison_sum = check_x2 + check_z2 + temp_s3_2;
                    if (comparison_sum >= var_s4) {
                        {
                            register u32 offset __asm__("$2");
                            register u32 opposite __asm__("$2");
                            register u32 selector __asm__("$3");
                            register u32 quotient __asm__("$4");
                            register u8 *base __asm__("$12");
                            opposite = temp_a2_2 ^ 1U;
                            __asm__("" : "=r"(opposite) : "0"(opposite));
                            { register u32 selection_offset __asm__("$2") = opposite * 2; __asm__("" : "=r"(selection_offset) : "0"(selection_offset)); selector = *(scratch + selection_offset + 0x31E); }
                            #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                            { unsigned long long product; u32 hardware_high; register u32 high __asm__("$12");
                              product = (unsigned long long)selector * shared_magic24;
                              __asm__("" : "=h"(hardware_high) : "x"(product)); high = hardware_high;
                              __asm__("" : "=r"(high) : "0"(high)); quotient = high >> 4; }
#else
                            quotient = selector / 24U;
#endif
                            __asm__("" : "=r"(quotient) : "0"(quotient), "r"(selector));
                            offset = (u8)(selector - quotient * 24U) * 0x3E8;
                            __asm__("" : "=r"(offset) : "0"(offset) : "$12");
                            base = D_800FF748;
                            __asm__("" : "=r"(base) : "0"(base), "r"(offset));
                            temp_s1_2 = (Record *)(base + offset);
                        }
                        func_800484B8((u32) temp_s1_2->x, (u32) temp_s1_2->z, (u32) temp_s1_2->speed);
                        temp_v1_6 = *(u16 *)(scratch + 0x0F8);
                        temp_v0_22 = temp_s1_2->x;
                        edge_x = (s16)temp_v1_6;
                        temp_v0_22 -= edge_x;
                        {
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        u32 actual_x_square = SQ(temp_v0_22), projected_x;
#else
                        u32 actual_x_square = SQ(temp_v0_22);
#endif
                        register u32 shifted_z __asm__("$3");
                        register u32 stat_below_seven __asm__("$2");
                        temp_v1_7 = *(u16 *)(scratch + 0x0FC);
                        temp_v0_23 = temp_s1_2->z;
                        shifted_z = (u32)temp_v1_7 << 16;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        __asm__("" : "=l"(projected_x) : "0"(actual_x_square), "r"(shifted_z), "r"(temp_v0_23));
                        edge_x2 = projected_x;
#else
                        edge_x2 = actual_x_square;
#endif
                        __asm__("" : "=r"(edge_x2) : "0"(edge_x2));
                        __asm__("" : "=r"(shifted_z) : "0"(shifted_z), "r"(edge_x2));
                        edge_z = (s32)shifted_z >> 16;
                        temp_v0_23 -= edge_z;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        { u32 actual_z_square = SQ(temp_v0_23), projected_z;
#else
                        { u32 actual_z_square = SQ(temp_v0_23);
#endif
                        #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        __asm__("" : "=r"(temp_v0_23), "=r"(edge_x2) : "0"(temp_v0_23), "1"(edge_x2) : "$4");
#endif
                        { register u32 player __asm__("$2"), slot __asm__("$4");
                          register u32 player_offset __asm__("$3"), slot_offset __asm__("$2"), stat_word __asm__("$2");
                          player = arg0->player; slot = arg0->slot;
                          __asm__("" : "=r"(player), "=r"(slot) : "0"(player), "1"(slot));
                          player_offset = player * 12U;
                          __asm__("" : "=r"(player_offset) : "0"(player_offset));
                          slot_offset = slot * 264U;
                          temp_a2_3 = player_offset + slot_offset;
                          stat_word = *(u32 *)(D_8010C328 + temp_a2_3);
                          __asm__("" : "=r"(stat_word) : "0"(stat_word));
                          temp_v1_8 = stat_word & 0xF; }
                        stat_below_seven = temp_v1_8 < 7;
                        __asm__("" : "=r"(stat_below_seven) : "0"(stat_below_seven));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                        __asm__("" : "=l"(projected_z) : "0"(actual_z_square), "r"(stat_below_seven));
                        edge_z2 = projected_z;
#else
                        edge_z2 = actual_z_square;
#endif
                        __asm__("" : "=r"(edge_z2) : "0"(edge_z2));
                        edge_dist = edge_x2 + edge_z2;
                        if (stat_below_seven) {
                            temp_v0_24 = 7 - temp_v1_8;
                            adjustment_shifted = temp_v0_24 << 7;
                            adjustment_product = (u32)temp_v0_24 * (u32)adjustment_shifted;
                            __asm__("" : : "r"(adjustment_product));
                            adjustment_scaled = adjustment_product << 7;
                            __asm__("" : : "r"(adjustment_scaled));
                            var_s4 += adjustment_scaled;
                        }
                        } }
                        comparison_sum = var_s4 + temp_s3_2;
                        __asm__("" : "=r"(comparison_sum) : "0"(comparison_sum));
                        if (comparison_sum < edge_dist) {
                            if (var_s7 == 0) {
                                { register s32 short_result __asm__("$3");
                                  short_result = REAL_SHORT180(temp_a2_3);
                                  __asm__("" : "=r"(var_fp_2) : "0"(var_fp_2), "r"(short_result));
                                  *(u16 *)(scratch + 0x0F2) = short_result; }
                                func_800484F8((s32) arg0->x, (s32) arg0->z, (u32) arg0->speed, var_fp_2);
                            } else {
                                __asm__("" : : "r"(temp_s5_2));
                                *(u16 *)(scratch + 0x0F8) = temp_s6_2;
                                *(u16 *)(scratch + 0x0FC) = temp_s5_2;
                            }
                            var_v0_5 = arg0->slot * 2;
                            goto block_111;
                        }
                        if (var_s7 != 0) {
                            var_v0_12 = edge_z;
                            if (edge_z < 0) {
                                var_v0_12 = -var_v0_12;
                            }
                            if (var_v0_12 < 0x8B6) {
                                var_a2 = -0x3320;
                                if (temp_s1_2->direction == 0) {
                                    var_a2 = 0x3320;
                                }
                                first_angle = func_8005B36C(edge_x, edge_z, var_a2, 0);
                                temp_a0_11 = temp_s1_2->direction;
                                var_a2_2 = -0x3320;
                                if (((first_angle - (temp_a0_11 << 7)) & 0xFF) >= 0x81U) {
                                    later_raw_x = *(u16 *)(scratch + 0x0F8);
                                    later_raw_z = *(u16 *)(scratch + 0x0FC);
                                    __asm__("" : : "r"(later_raw_x), "r"(later_raw_z));
                                    later_x = (s16)later_raw_x;
                                    later_z = (s16)later_raw_z;
                                    if (temp_a0_11 == 0) var_a2_2 = 0x3320;
                                    first_angle = func_8005B36C(later_x, later_z, var_a2_2, 0);
                                    later_direction = temp_s1_2->direction;
                                    if ((s32)(((later_direction << 7) - first_angle) & 255U) < 0x31) goto block_110;
                                } else {
                                    later_raw_x = *(u16 *)(scratch + 0x0F8);
                                    later_raw_z = *(u16 *)(scratch + 0x0FC);
                                    __asm__("" : : "r"(later_raw_x), "r"(later_raw_z));
                                    later_x = (s16)later_raw_x;
                                    later_z = (s16)later_raw_z;
                                    if (temp_a0_11 == 0) var_a2_2 = 0x3320;
                                    first_angle = func_8005B36C(later_x, later_z, var_a2_2, 0);
                                    later_direction = temp_s1_2->direction;
                                    var_v0_6 = (s32)((first_angle - (later_direction << 7)) & 255U) < 0x31;
block_109:
                                    if (var_v0_6 != 0) {
block_110:
                                        {
                                        register u32 final_slot __asm__("$2");
                                        register u32 flag_one __asm__("$3");
                                        final_slot = arg0->slot;
                                        __asm__("" : "=r"(final_slot) : "0"(final_slot) : "$3");
                                        flag_one = 1;
                                        __asm__("" : : "r"(flag_one));
                                        arg0->flag = flag_one;
                                        __asm__("" : "=r"(final_slot) : "0"(final_slot), "m"(arg0->flag));
                                        var_v0_5 = final_slot * 2;
                                        }
block_111:
                                        {
                                            #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                            register u32 address_word __asm__("$2") = var_v0_5;
                                            register u8 *address __asm__("$2");
                                            __asm__("" : "=r"(address_word) : "0"(address_word));
                                            address_word += (u32)scratch;
                                            address = (u8 *)address_word;
#else
                                            register u8 *address __asm__("$2") = var_v0_5 + scratch;
#endif
                                            __asm__("" : "=r"(address) : "0"(address));
                                            arg0->mask = *(u16 *)(address + 0x032);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
}
