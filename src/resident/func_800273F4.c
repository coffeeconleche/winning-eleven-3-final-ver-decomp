/* Resident actor update, with measured GCC2 allocation/access-order aids.
 * The PS1 interface is actor/A0 plus genuine unrestricted entry S0/S2/S5.
 * The host view takes those contexts explicitly and requires guest-memory and
 * helper adapters. See analysis.md for native faults, aliases and lifetimes.
 */
#include "common.h"
#define SQ(x) ((u32)(x) * (u32)(x))
#define F(p,t,o) (*(t)((u8 *)(p)+(o)))
extern u8 D_800C6B74[];
extern u8 D_800FF748[];
extern u8 D_8010C32A[];
extern u8 D_8010C330[];
extern s32 func_8001E5A4(u32,s32);
extern s32 func_8001E694(u32,s32);
extern s32 func_8001E6B8(s32);
extern s32 func_80028C68(u8 *);
extern s32 func_8003D274(u8 *,u32,u32);
extern s32 func_800434D4(u8 *,u8);
extern s32 func_800494C0(u8 *);
extern s32 func_80053EB8(u8 *);
extern s32 func_8005C7A0(u32);
extern u32 func_80045504(u8 *,u32);
extern u32 func_800484F8(s32,s32,u32,u32);
extern u32 func_800489A8(void);
extern u32 func_80053D34(u8 *);
extern u32 func_800552F4(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B7CC(u32,u32,u32);
extern u32 func_8005BD1C(u8 *);
extern u32 func_800B1128(u32);
extern void func_8003172C(u8 *,u32);
extern void func_80038F18(u8 *,u32,u32,u32);
extern void func_800479B8(u8 *,u32);
extern void func_8004840C(u8 *);
extern void func_80048AD8(u8 *,u32,u32,u32);
extern void func_80048D94(u8 *,u32,u32,u32);
extern void func_80048FC4(u8 *,u32,u32,u32);
extern void func_800498AC(u8 *);
extern void func_80049F90(u8 *);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern void func_800512B8(u8 *,u32);
extern void func_800547A4(u8 *,s32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *,u32,u32);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define LOCAL_SQUARE(X) __extension__ ({ u32 difference_=(u32)(X); u32 square_=difference_*difference_; u32 low_; __asm__("" : "=l"(low_) : "0"(square_)); low_; })
#define INDEXED_SIDE(RETURNED,DEST) __extension__ ({ register u32 side_index_ __asm__("v1")=F(arg0,u8 *,0x398); register u8 *side_pointer_ __asm__("v1"); __asm__("" : "=r"(side_index_), "=r"(RETURNED) : "0"(side_index_), "1"(RETURNED)); (DEST)=(RETURNED); side_pointer_=scratch + side_index_; __asm__("" : "=r"(side_pointer_) : "0"(side_pointer_)); F(side_pointer_,u8 *,0x2CF); })
#define PS1_INPUTS 1
#define MATCH_DIVU(n,d) ((n)/(d))
#define SIGNED_SHIFTED_HALF(x) ((s32)(x) >> 16)
/* Ordinary signed /180 selects the native reciprocal and shared tail.
 * Factors are 100..227; the signed RNG path contributes 193..319. */
#define Q180(n) ((s32)(n)/180)
#define Q180_SIGNED(n) ((s32)(n)/180)
typedef union { u32 bits; s32 signed_word; } RealWordView;
typedef char real_word_view_is_four_bytes[(sizeof(RealWordView) == 4) ? 1 : -1];
static __inline__ s32 read_signed_word_view(const RealWordView *view) {
    return view->signed_word;
}
void func_800273F4(u8 *input) {
    register u8 *arg0 __asm__("s1") = input;
    register u8 *scratch __asm__("s4");
    register u8 *base __asm__("s6");
    register u8 *context_s0 __asm__("s0");
    register u32 context_s2 __asm__("s2");
    register u32 context_s5 __asm__("s5");
#else
#define LOCAL_SQUARE(X) SQ(X)
#define INDEXED_SIDE(RETURNED,DEST) __extension__ ({ u32 side_index_=F(arg0,u8 *,0x398); (DEST)=(RETURNED); F(scratch+side_index_,u8 *,0x2CF); })
#define PS1_INPUTS 0
/* Host fault policy only; native matching retains DIVU/BREAK behavior. */
extern void abort(void);
static s32 signed_word_reference(u32 word) {
    return word <= 0x7FFFFFFFU ? (s32)word : -1 - (s32)(~word);
}
static u32 checked_divu_reference(u32 numerator, u32 denominator) {
    if (denominator == 0) abort();
    return numerator / denominator;
}
#define MATCH_DIVU(n,d) checked_divu_reference((n),(d))
#define SIGNED_SHIFTED_HALF(x) ((s32)((u32)(x) >> 16) - (s32)((u32)(x) >> 31) * 65536)
#define Q180(n) ((n)/180)
#define Q180_SIGNED(n) ((n)/180)
void func_800273F4(u8 *arg0, u8 *context_s0, u32 context_s2, u32 context_s5) {
    u8 *scratch;
    u8 *base;
#endif
#if PS1_INPUTS
    register u32 side_return_work __asm__("v0");
#else
    u32 side_return_work;
#endif
#if PS1_INPUTS
    register u32 var_a2 __asm__("a2");
#else
    u32 var_a2;
#endif
#if PS1_INPUTS
    register u32 var_a2_2 __asm__("a2");
#else
    u32 var_a2_2;
#endif
#if PS1_INPUTS
    register u32 var_a2_3 __asm__("a2");
#else
    u32 var_a2_3;
#endif
    u32 var_a3;
    s32 temp_a0_7;
#if PS1_INPUTS
    register s32 temp_v0 __asm__("v0");
#else
    s32 temp_v0;
#endif
    s32 temp_v0_23;
#if PS1_INPUTS
    register s32 temp_v1_19 __asm__("s0");
#else
    s32 temp_v1_19;
#endif
    s32 temp_v1_21;
    s32 temp_v1_3;
    s32 var_v0;
#if PS1_INPUTS
    register s32 var_v0_13 __asm__("v0");
#else
    s32 var_v0_13;
#endif
    s32 var_v0_16;
    s32 var_v0_17;
    s32 var_v0_6;
#if PS1_INPUTS
    register s32 var_v1 __asm__("v1");
#else
    s32 var_v1;
#endif
    s32 temp_a0_11;
    s32 temp_a0_3;
    s32 scratch_x_offset, scratch_z_offset;
#if PS1_INPUTS
    register u32 temp_z_sum __asm__("v1");
    register u32 temp_x_raw __asm__("v1");
    register u32 temp_z_shift __asm__("v0");
    register s32 ground_level __asm__("v0");
#else
    u32 temp_z_sum, temp_x_raw, temp_z_shift;
    s32 ground_level;
#endif
    s32 signed_coordinate_1, signed_coordinate_2;
#if PS1_INPUTS
    register s32 adjusted_coordinate_1 __asm__("v0");
    register s32 adjusted_coordinate_2 __asm__("v0");
#else
    s32 adjusted_coordinate_1, adjusted_coordinate_2;
#endif
    s32 random_six, random_first, random_four;
#if PS1_INPUTS
    register s32 temp_s0_3 __asm__("s0");
#else
    s32 temp_s0_3;
#endif
#if PS1_INPUTS
    register u32 temp_s0_4 __asm__("s0");
#else
    u32 temp_s0_4;
#endif
#if PS1_INPUTS
    register s32 temp_s2_2 __asm__("s2");
#else
    s32 temp_s2_2;
#endif
#if PS1_INPUTS
    register s32 temp_s2_4 __asm__("s2");
#else
    s32 temp_s2_4;
#endif
#if PS1_INPUTS
    register s32 temp_s3_2 __asm__("s3");
#else
    s32 temp_s3_2;
#endif
#if PS1_INPUTS
    register s32 temp_s6 __asm__("s6");
#else
    s32 temp_s6;
#endif
#if PS1_INPUTS
    register s32 temp_s6_2 __asm__("s6");
#else
    s32 temp_s6_2;
#endif
    s32 temp_v0_15;
    s32 temp_v0_17;
    s32 temp_v0_19;
    s32 temp_v0_20;
    s32 temp_v0_6;
    s32 temp_v1_22;
#if PS1_INPUTS
    register s32 var_a1_2 __asm__("a1");
#else
    s32 var_a1_2;
#endif
    s32 var_a1_5;
    s32 var_a2_4;
#if PS1_INPUTS
    register s32 var_s0 __asm__("s0");
#else
    s32 var_s0;
#endif

#if PS1_INPUTS
    register s32 var_s3 __asm__("s3");
#else
    s32 var_s3;
#endif

#if PS1_INPUTS
    register s32 var_v0_10 __asm__("v0");
#else
    s32 var_v0_10;
#endif
#if PS1_INPUTS
    register u32 animation_four __asm__("s6");
#else
    u32 animation_four;
#endif
    s32 var_v0_12;
    s32 var_v0_18;
#if PS1_INPUTS
    register s32 var_v0_2 __asm__("v0");
#else
    s32 var_v0_2;
#endif
    s32 var_v0_7;
#if PS1_INPUTS
    register u32 var_v0_8 __asm__("v0");
#else
    u32 var_v0_8;
#endif
    s32 var_v0_9;
    s8 var_v0_11;
#if PS1_INPUTS
    register s32 var_v0_15 __asm__("v0");
#else
    s32 var_v0_15;
#endif
    u16 temp_a3;
#if PS1_INPUTS
    register u32 temp_v0_11 __asm__("v0");
#else
    u32 temp_v0_11;
#endif
#if PS1_INPUTS
    register u32 temp_v0_12 __asm__("v0");
#else
    u32 temp_v0_12;
#endif
#if PS1_INPUTS
    register u32 temp_v0_21 __asm__("v0");
#else
    u32 temp_v0_21;
#endif
    s32 signed_coordinate_3;
#if PS1_INPUTS
    register u32 temp_v0_2 __asm__("v0");
#else
    u32 temp_v0_2;
#endif
#if PS1_INPUTS
    register u32 temp_v0_3 __asm__("v0");
#else
    u32 temp_v0_3;
#endif
    u16 var_v0_4;
    u16 var_v0_5;
    u32 temp_a0_8;
#if PS1_INPUTS
    register u32 temp_s0 __asm__("s0");
#else
    u32 temp_s0;
#endif
#if PS1_INPUTS
    register u32 temp_s3 __asm__("s3");
#else
    u32 temp_s3;
#endif
    u32 temp_v1_14;
    u32 temp_v1_15;
    u32 temp_v1_17;
    u32 temp_v1_18;
    u32 temp_v1_20;
    u32 temp_v1_23;
    u32 temp_v1_24;
    u32 temp_v1_26;
    u32 temp_v1_27;
    u32 temp_v1_28;
    u32 temp_v1_29;
    u32 temp_v1_5;
    u32 temp_v1_6;
#if PS1_INPUTS
    register u32 var_s0_2 __asm__("s0");
#else
    u32 var_s0_2;
#endif
#if PS1_INPUTS
    register u32 var_s3_2 __asm__("s3");
#else
    u32 var_s3_2;
#endif
    u8 temp_a0_10;
    u8 temp_a0_12;
#if PS1_INPUTS
    register s32 temp_a0_13 __asm__("a0");
#else
    s32 temp_a0_13;
#endif
    u8 temp_a0_4;
    u8 temp_a0_6;
    u8 temp_a0_9;
    u8 temp_a1;
    u8 temp_a1_3;
    u8 temp_s0_2;
#if PS1_INPUTS
    register u32 temp_s2 __asm__("s2");
#else
    u32 temp_s2;
#endif
#if PS1_INPUTS
    register u32 temp_s2_3 __asm__("s2");
#else
    u32 temp_s2_3;
#endif

    u8 temp_v0_16;
#if PS1_INPUTS
    register u32 temp_v0_18 __asm__("s5");
#else
    u32 temp_v0_18;
#endif
    u8 temp_v0_27;

    u8 temp_v0_7;
    u8 temp_v1;
    u32 temp_v1_11;
    u8 temp_v1_2;
    u32 temp_v1_4;
#if PS1_INPUTS
    register u32 angle_work __asm__("v0");
#else
    u32 angle_work;
#endif
    u8 temp_v1_7;
#if PS1_INPUTS
    register u32 var_a0 __asm__("a0");
#else
    u32 var_a0;
#endif
#if PS1_INPUTS
    register u32 var_a0_2 __asm__("a0");
#else
    u32 var_a0_2;
#endif
#if PS1_INPUTS
    register u32 var_a0_3 __asm__("a0");
#else
    u32 var_a0_3;
#endif
#if PS1_INPUTS
    register u32 var_a1 __asm__("a1");
#else
    u32 var_a1;
#endif
#if PS1_INPUTS
    register u32 var_a1_3 __asm__("a1");
#else
    u32 var_a1_3;
#endif
#if PS1_INPUTS
    register u32 var_a1_4 __asm__("a1");
#else
    u32 var_a1_4;
#endif
#if PS1_INPUTS
    register s32 var_s2 __asm__("s2");
#else
    s32 var_s2;
#endif
#if PS1_INPUTS
    register s32 var_s2_2 __asm__("s2");
#else
    s32 var_s2_2;
#endif
#if PS1_INPUTS
    register u32 var_s2_3 __asm__("s2");
#else
    u32 var_s2_3;
#endif

#if PS1_INPUTS
    register u32 var_s5 __asm__("s5");
    register u32 var_s5_2 __asm__("s5");
#else
    u32 var_s5;
    u32 var_s5_2;
#endif
    void *temp_v0_22;
    void *temp_v0_28;
    void *temp_v0_8;
    void *temp_v1_16;

    F(arg0, s8 *, 0x3A7) = 1;
    func_8005BD1C(arg0);
    base = D_800FF748;
#if PS1_INPUTS
    __asm__("" : "=r"(base) : "0"(base));
#endif
    scratch = (u8 *)0x1F800000;
    if ((F(arg0, u8 *, 0x39A) == 0) || (var_s3 = 0, (F(scratch, u8 *, 0x328) != 0))) {
        var_s3 = 1;
    }
    temp_v1 = F(arg0, u8 *, 0x397);
    switch (temp_v1) {
    case 0x0:
        if ((F(scratch, u8 *, 0x2A9) != 0) || (F(arg0, u8 *, 0x38D) == F(scratch, u8 *, 0x2AA)) || (((temp_v1_2 = F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF), (temp_v1_2 != 0)) || ((s16) F(scratch, u16 *, 0x31C) >= 5)) && ((temp_v1_2 != 1) || ((s16) F(scratch, u16 *, 0x31C) >= 9)))) {
            temp_v0 = F(arg0, s16 *, 0x3C2);
            F(arg0, s8 *, 0x3D1) = 1;
            {
#if PS1_INPUTS
                register s32 original_state __asm__("a0") = temp_v0;
#else
                s32 original_state = temp_v0;
#endif
                if (temp_v0 == 0xFF) {
                    F(arg0, u8 *, 0x397) = 0x10U;
                } else {
#if PS1_INPUTS
                    __asm__("" : "=r"(original_state) : "0"(original_state));
#endif
                    F(arg0, u8 *, 0x397) = (u8) original_state;
                }
            }
            if (F(scratch, u32 *, 0x2B0) != 3) {
                temp_v1_3 = F(arg0, s16 *, 2);
                if (F(arg0, u8 *, 0x399) != 0) {
#if PS1_INPUTS
                    register s32 side_test __asm__("v0") = -temp_v1_3 < 0x23E3;
                    __asm__("" : "=r"(side_test) : "0"(side_test));
#else
                    s32 side_test = -temp_v1_3 < 0x23E3;
#endif
                    if (!side_test) goto case0_check_z;
                    goto case0_random;
                } else {
                    if (temp_v1_3 < 0x23E3) goto case0_random;
                }
case0_check_z:
                var_v0 = F(arg0, s16 *, 6);
                if (var_v0 < 0) var_v0 = -var_v0;
                if (var_v0 >= 0x12F4) goto case0_random;
            }
            F(arg0, u16 *, 0x3C4) = (u16) Q180((s32)(((((u32) *(u32 *)(D_8010C330 + ((F(arg0, u8 *, 0x398) * 0x108) + (F(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64) * 0x280));
            goto block_285;
case0_random:
            if (F(scratch, u32 *, 0x2B0) == 6) {
                F(arg0, u16 *, 0x3C4) = 0x30U;
            } else {
                var_v0_2 = (func_8001E6B8(0x40) + 0x100) * ((((u32) *(u32 *)(D_8010C330 + ((F(arg0, u8 *, 0x398) * 0x108) + (F(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64);
                F(arg0, u16 *, 0x3C4) = (u16) Q180_SIGNED(var_v0_2);
            }
            goto block_285;
        }
        goto block_67;
    case 0x1:
#if PS1_INPUTS
        /* Genuine entry S5 input: case1 heading context; every reaching path
         * preserves it until this capture. This is not an ordinary output. */
        __asm__("" : "=r"(context_s5));
#endif
        var_s5 = context_s5;
        if ((F(scratch, u8 *, 0x2A9) != 0) || (F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF) != 1) || (F(arg0, u8 *, 0x38D) == F(scratch, u8 *, 0x2AA)) || ((s16) F(scratch, u16 *, 0x31C) >= 5)) {
            {
#if PS1_INPUTS
                register s32 state_work __asm__("v0");
#else
                s32 state_work;
#endif
                state_work = (s16) F(scratch, u16 *, 0x04E) < -0x74;
#if PS1_INPUTS
                __asm__("" : "=r"(state_work) : "0"(state_work));
#endif
                if (state_work == 0) {
                    state_work = 2;
                } else {
                    state_work = 1;
                }
                F(arg0, s8 *, 0x3D1) = state_work;
#if PS1_INPUTS
                /* Completed real state store; A0 has no live value until the
                 * actor argument is subsequently prepared for4840C. */
                __asm__ volatile("" : : "r"(state_work) : "memory", "a0");
#endif
            }
            func_8004840C(arg0);
            if ((F(arg0, u8 *, 0x38D) != F(scratch, u8 *, 0x2AA)) && ((s16) F(scratch, u16 *, 0x31C) < 0x11) && (F(arg0, u16 *, 0x38E) != 4)) {
                var_s3 = 0;
            }
            temp_v0_2 = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
            __asm__("" : "=r"(temp_v0_2) : "0"(temp_v0_2));
#endif
            signed_coordinate_1 = SIGNED_SHIFTED_HALF(temp_v0_2);
            if (F(arg0, u8 *, 0x399) != 0) {
                if (-signed_coordinate_1 < 0x23E2) {

                } else {
                    goto block_40;
                }
            } else if (signed_coordinate_1 >= 0x23E2) {
block_40:
                if (F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF) == 0) {
                    temp_v1_4 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
#if PS1_INPUTS
                    __asm__("" : "=r"(temp_v1_4) : "0"(temp_v1_4));
#endif
                    angle_work = temp_v1_4 & 0xFF;
#if PS1_INPUTS
                    __asm__("" : "=r"(angle_work) : "0"(angle_work));
#endif
                    var_s2 = temp_v1_4;
                    if (angle_work >= 0x80U) {
                        var_s2 = -(s32)temp_v1_4;
                    }
                    angle_work = (var_s2 - 0x10) & 0xFF;
#if PS1_INPUTS
                    __asm__("" : "=r"(angle_work) : "0"(angle_work));
#endif
                    if (angle_work < 0x41U) {
                        temp_v0_3 = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
                        __asm__("" : "=r"(temp_v0_3) : "0"(temp_v0_3));
#endif
                        adjusted_coordinate_1 = SIGNED_SHIFTED_HALF(temp_v0_3);
                        if (F(arg0, u8 *, 0x399) == 0) {
#if PS1_INPUTS
                            __asm__("" : : "r"(adjusted_coordinate_1));
#endif
                            var_v0_4 = adjusted_coordinate_1 - 0x80;
                        } else {
#if PS1_INPUTS
                            __asm__("" : : "r"(adjusted_coordinate_1));
#endif
                            var_v0_4 = adjusted_coordinate_1 + 0x80;
                        }
                        F(scratch, u16 *, 0x0F8) = var_v0_4;
                    }
                }
            }
            {
#if PS1_INPUTS
                register u32 raw_coordinate __asm__("v1");
                register s32 difference __asm__("v0");
                register u32 x_square __asm__("a0"), z_square __asm__("v1");
                u32 x_product;
#else
                u32 raw_coordinate, x_square, z_square, x_product;
                s32 difference;
#endif
                raw_coordinate = (u32)F(scratch, u16 *, 0x0F8) << 16;
                difference = F(arg0, s16 *, 2) - SIGNED_SHIFTED_HALF(raw_coordinate);
                x_product = SQ(difference);
                raw_coordinate = (u32)F(scratch, u16 *, 0x0FC) << 16;
                difference = F(arg0, s16 *, 6);
#if PS1_INPUTS
                {
                    u32 x_low;
                    __asm__("" : "=l"(x_low), "=r"(raw_coordinate) : "0"(x_product), "1"(raw_coordinate));
                    x_square = x_low;
                }
#else
                x_square = x_product;
#endif
                difference -= SIGNED_SHIFTED_HALF(raw_coordinate);
                z_square = LOCAL_SQUARE(difference);
#if PS1_INPUTS
                __asm__("" : : "r"(x_square), "r"(z_square));
#endif
#if PS1_INPUTS
            {
                RealWordView square_sum_view;
                register s32 square_sum __asm__("v0");
                square_sum_view.bits = x_square + z_square;
                square_sum = read_signed_word_view(&square_sum_view);
                /* All four value bytes were initialized and read above. The
                 * exact bits field is now dead: this empty memory output is a
                 * compiler liveness marker, never a source of a live value.
                 * It removes a dead store while retaining the real view home;
                 * no view load/store/address operation remains in native code.
                 * This is a measured compiler aid, not a historical layout claim.
                 * The host branch below uses an ordinary defined word view. */
                __asm__ volatile("" : "=m"(square_sum_view.bits));
                __asm__("" : "=r"(square_sum) : "0"(square_sum));
                if (square_sum < 0x1000) {
#else
                if (signed_word_reference(x_square + z_square) < 0x1000) {
#endif
                if (F(arg0, u16 *, 0x38E) != 1) {
                    func_8005BA30(arg0, 1, 0);
                }
                if ((u32)func_800494C0(arg0) <= 0x18FFFFU) {
                    var_a0 = var_s5 & 0xFF;
                    var_a2 = 0x18;
                    var_a1 = (F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4) + 0x80) & 0xFF;
                    goto block_55;
                }
                temp_v0_6 = F(scratch, u8 *, 0x28C) & 0xFF;
                var_a1 = var_s5 & 0xFF;
                if (temp_v0_6 != 0) {
                    var_a0 = *(D_800C6B74 + temp_v0_6);
                    var_a2 = 0x20;
block_55:
                    var_s5 = func_8005B7CC(var_a0, var_a1, var_a2);
                }
                temp_v0_7 = func_8005B7CC(var_s5 & 0xFF, F(arg0, u8 *, 0x3AA), 0x10);
                temp_v1_5 = F(arg0, u32 *, 0x3A0);
                F(arg0, u8 *, 0x3AA) = temp_v0_7;
                F(arg0, u8 *, 0x3A4) = temp_v0_7;
                if (temp_v1_5 < 0x13U) {
                    F(arg0, u32 *, 0x3A0) = 0U;
                } else {
                    F(arg0, u32 *, 0x3A0) = (u32) (temp_v1_5 - 0x12);
                }
            } else {
                func_800479B8(arg0, var_s3);
            }
#if PS1_INPUTS
            }
#endif
            }
            temp_v0_8 = F(scratch, u8 **, 0x2F4);
            if (func_800434D4(arg0, func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), F(temp_v0_8, s16 *, 2), F(temp_v0_8, s16 *, 6)) & 0xFF) != 0) return;
            if (func_800552F4(arg0) != 0) goto block_285;
            goto block_148;
        } else {
            goto block_67;
        }
    case 0x10:
        if ((F(scratch, u8 *, 0x2A9) == 0) && (F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF) == 1) && (F(arg0, u8 *, 0x38D) != F(scratch, u8 *, 0x2AA)) && ((s16) F(scratch, u16 *, 0x31C) < 5)) {
block_67:
            func_80049F90(arg0);
            func_8005B908(arg0);
            return;
        }
        F(arg0, s8 *, 0x3D1) = 1;
        F(scratch, u16 *, 0x0F2) = (s16) -(s16) F(arg0, u16 *, 0x3C4);
        var_a3 = 0;
        if ((F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF) == 0) && ((temp_v1_6 = F(scratch, u32 *, 0x2B0), (temp_v1_6 == 2)) || (temp_v1_6 == 8))) {
            var_a3 = 1;
        }
        side_return_work = func_800484F8(F(arg0, s16 *, 2), F(arg0, s16 *, 6), F(arg0, u16 *, 0x3A0), var_a3);
        temp_v1_7 = INDEXED_SIDE(side_return_work,temp_s6);
        if ((temp_v1_7 == 1) && (F(scratch, u32 *, 0x2B0) == temp_v1_7)) {
            {
#if PS1_INPUTS
                register u8 *ball __asm__("v1");
                register s32 ball_x __asm__("a0"), ball_z __asm__("v1");
                register u32 raw_coordinate __asm__("v0");
                register s32 difference __asm__("v0");
                register u32 first_x __asm__("a2"), first_z __asm__("a1");
                register u32 second_x __asm__("a0"), second_z __asm__("v1");
                register u32 first_sum __asm__("v0");
#else
                u8 *ball;
                s32 ball_x, ball_z, difference;
                u32 raw_coordinate, first_x, first_z, second_x, second_z, first_sum;
#endif
                u32 product;
                temp_a3 = F(scratch, u16 *, 0x0FE);
                ball = F(scratch, u8 **, 0x2F4);
                raw_coordinate = (u32)temp_a3 << 16;
                ball_x = F(ball, s16 *, 2);
                difference = ball_x - SIGNED_SHIFTED_HALF(raw_coordinate);
                product = SQ(difference);
                raw_coordinate = (u32)F(scratch, u16 *, 0x100) << 16;
                ball_z = F(ball, s16 *, 6);
#if PS1_INPUTS
                {
                    u32 low;
                    __asm__("" : "=l"(low), "=r"(raw_coordinate) : "0"(product), "1"(raw_coordinate));
                    first_x = low;
                }
#else
                first_x = product;
#endif
                difference = ball_z - SIGNED_SHIFTED_HALF(raw_coordinate);
                product = SQ(difference);
                raw_coordinate = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
                {
                    u32 low;
                    __asm__("" : "=l"(low), "=r"(raw_coordinate) : "0"(product), "1"(raw_coordinate));
                    first_z = low;
                }
#else
                first_z = product;
#endif
                ball_x -= SIGNED_SHIFTED_HALF(raw_coordinate);
                product = SQ(ball_x);
                raw_coordinate = (u32)F(scratch, u16 *, 0x0FC) << 16;
#if PS1_INPUTS
                {
                    u32 low;
                    __asm__("" : "=l"(low), "=r"(raw_coordinate) : "0"(product), "1"(raw_coordinate));
                    second_x = low;
                }
#else
                second_x = product;
#endif
                ball_z -= SIGNED_SHIFTED_HALF(raw_coordinate);
                product = SQ(ball_z);
                first_sum = first_x + first_z;
#if PS1_INPUTS
                {
                    u32 low;
                    __asm__("" : "=l"(low), "=r"(first_sum) : "0"(product), "1"(first_sum));
                    second_z = low;
                }
#else
                second_z = product;
#endif
            if ((s32)first_sum < (s32)(second_x + second_z)) {
                F(scratch, u16 *, 0x0F8) = temp_a3;
                F(scratch, u16 *, 0x0FC) = (u16) F(scratch, u16 *, 0x100);
            }
            }
        }
        if ((s16) F(scratch, u16 *, 0x2B8) == 0x7FFF) {
            temp_v0_11 = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
            __asm__("" : "=r"(temp_v0_11) : "0"(temp_v0_11));
#endif
            signed_coordinate_2 = SIGNED_SHIFTED_HALF(temp_v0_11);
            if (F(arg0, u8 *, 0x399) != 0) {
                if (-signed_coordinate_2 < 0x23E2) {

                } else {
                    goto block_81;
                }
            } else if (signed_coordinate_2 >= 0x23E2) {
block_81:
                if (F((scratch + F(arg0, u8 *, 0x398)), u8 *, 0x2CF) == 0) {
                    temp_v1_11 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
#if PS1_INPUTS
                    __asm__("" : "=r"(temp_v1_11) : "0"(temp_v1_11));
#endif
                    angle_work = temp_v1_11 & 0xFF;
#if PS1_INPUTS
                    __asm__("" : "=r"(angle_work) : "0"(angle_work));
#endif
                    var_s2_2 = temp_v1_11;
                    if (angle_work >= 0x80U) {
                        var_s2_2 = -(s32)temp_v1_11;
                    }
                    angle_work = (var_s2_2 - 0x10) & 0xFF;
#if PS1_INPUTS
                    __asm__("" : "=r"(angle_work) : "0"(angle_work));
#endif
                    if (angle_work < 0x41U) {
                        temp_v0_12 = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
                        __asm__("" : "=r"(temp_v0_12) : "0"(temp_v0_12));
#endif
                        adjusted_coordinate_2 = SIGNED_SHIFTED_HALF(temp_v0_12);
                        if (F(arg0, u8 *, 0x399) == 0) {
#if PS1_INPUTS
                            __asm__("" : : "r"(adjusted_coordinate_2));
#endif
                            var_v0_5 = adjusted_coordinate_2 - 0x80;
                        } else {
#if PS1_INPUTS
                            __asm__("" : : "r"(adjusted_coordinate_2));
#endif
                            var_v0_5 = adjusted_coordinate_2 + 0x80;
                        }
                        F(scratch, u16 *, 0x0F8) = var_v0_5;
                    }
                }
            }
        }
        temp_s2 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), (s16) F(scratch, u16 *, 0x0F8), (s16) F(scratch, u16 *, 0x0FC));
        var_s5_2 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), (s16) F(scratch, u16 *, 0x036), (s16) F(scratch, u16 *, 0x066));
        {
#if PS1_INPUTS
            register u32 raw_coordinate __asm__("a0");
            register s32 difference __asm__("v1");
            register u32 x_square __asm__("a1"), z_square __asm__("v1");
#else
            u32 raw_coordinate, x_square, z_square;
            s32 difference;
#endif
            u32 x_product;
            raw_coordinate = (u32)F(scratch, u16 *, 0x0F8) << 16;
            difference = F(arg0, s16 *, 2) - SIGNED_SHIFTED_HALF(raw_coordinate);
            x_product = SQ(difference);
            raw_coordinate = (u32)F(scratch, u16 *, 0x0FC) << 16;
            difference = F(arg0, s16 *, 6);
#if PS1_INPUTS
            {
                u32 x_low;
                __asm__("" : "=l"(x_low), "=r"(raw_coordinate) : "0"(x_product), "1"(raw_coordinate));
                x_square = x_low;
            }
#else
            x_square = x_product;
#endif
            difference -= SIGNED_SHIFTED_HALF(raw_coordinate);
            z_square = LOCAL_SQUARE(difference);
#if PS1_INPUTS
            __asm__("" : : "r"(x_square), "r"(z_square));
#endif
            var_s3_2 = func_800B1128(x_square + z_square);
        }
        if (var_s3_2 >= 0x40U) {
            var_v0_6 = F(arg0, s16 *, 2);
            if (var_v0_6 < 0) var_v0_6 = -var_v0_6;
            if (var_v0_6 < 0x3340) goto case10_far;
        }
            if (F(arg0, u16 *, 0x38E) != 1) {
                func_8005BA30(arg0, 1, 0);
            }
            if ((u32)func_800494C0(arg0) <= 0x18FFFFU) {
                var_a0_2 = var_s5_2 & 0xFF;
                var_a2_2 = 0x18;
                var_a1_3 = (F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4) + 0x80) & 0xFF;
                goto block_99;
            }
            temp_v0_15 = F(scratch, u8 *, 0x28C) & 0xFF;
            var_a1_3 = var_s5_2 & 0xFF;
            if (temp_v0_15 != 0) {
                var_a0_2 = *(D_800C6B74 + temp_v0_15);
                var_a2_2 = 0x20;
block_99:
                var_s5_2 = func_8005B7CC(var_a0_2, var_a1_3, var_a2_2);
            }
            temp_v0_16 = func_8005B7CC(var_s5_2 & 0xFF, F(arg0, u8 *, 0x3AA), 0x10);
            temp_v1_17 = F(arg0, u32 *, 0x3A0);
            F(arg0, u8 *, 0x3AA) = temp_v0_16;
            F(arg0, u8 *, 0x3A4) = temp_v0_16;
            if (temp_v1_17 < 0x13U) {
                F(arg0, u32 *, 0x3A0) = 0U;
            } else {
                F(arg0, u32 *, 0x3A0) = (u32) (temp_v1_17 - 0x12);
            }
        goto case10_done;
case10_far:
            if (((s16) F(scratch, u16 *, 0x2B8) == 0x7FFF) || ((u32)func_800494C0(arg0) > 0xFFFFU) || (var_s3_2 >= 0x200U)) {
                temp_a0_3 = var_s3_2 / 34;
                var_s0 = temp_a0_3 + 8;
                if (F(arg0, u16 *, 0x38E) == 4) {
                    var_s0 = temp_a0_3 + 0xC;
                }
                if (func_80053D34(arg0) != 0) {
                    temp_a0_4 = F(arg0, u8 *, 0x3A4);
                    temp_a1 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                    temp_v1_14 = (temp_a1 - temp_a0_4) & 0xFF;
                    if (temp_v1_14 >= 0x81U) {
                        if (((temp_a0_4 - temp_a1) & 0xFF) >= 0x21) {

                        } else {
                            goto block_113;
                        }
                    } else if ((s32) temp_v1_14 < 0x21) {
block_113:
                        {
#if PS1_INPUTS
                            register u8 *other_actor __asm__("a0");
                            register s32 difference __asm__("v0"), other_coordinate __asm__("v1");
                            register u32 x_square __asm__("a1"), z_square __asm__("v1");
#else
                            u8 *other_actor;
                            s32 difference, other_coordinate;
                            u32 x_square, z_square;
#endif
                            u32 x_product;
                            other_actor = F(scratch, u8 **, 0x2F4);
                            difference = F(arg0, s16 *, 2);
                            other_coordinate = F(other_actor, s16 *, 2);
                            difference -= other_coordinate;
                            x_product = SQ(difference);
                            difference = F(arg0, s16 *, 6);
                            other_coordinate = F(other_actor, s16 *, 6);
#if PS1_INPUTS
                            {
                                u32 x_low;
                                __asm__("" : "=l"(x_low), "=r"(difference), "=r"(other_coordinate) : "0"(x_product), "1"(difference), "2"(other_coordinate));
                                x_square = x_low;
                            }
#else
                            x_square = x_product;
#endif
                            difference -= other_coordinate;
                            {
                                u32 z_product = SQ(difference);
#if PS1_INPUTS
                                u32 z_low;
                                register s32 distance_limit __asm__("v0") = 0x23FFF;
                                __asm__("" : "=l"(z_low), "=r"(distance_limit) : "0"(z_product), "1"(distance_limit));
                                z_square = z_low;
#else
                                s32 distance_limit = 0x23FFF;
                                z_square = z_product;
#endif
                        if ((s32)(x_square + z_square) <= distance_limit) {
                            {
#if PS1_INPUTS
                                register u32 raw_speed __asm__("v0") = F(other_actor, u32 *, 0x3A0);
                                __asm__("" : "=r"(raw_speed) : "0"(raw_speed));
#else
                                u32 raw_speed = F(other_actor, u32 *, 0x3A0);
#endif
                                temp_s0 = raw_speed >> 8;
                            }
                            if (var_s3_2 >= temp_s0) {
                                var_s3_2 = temp_s0;
                            }
                        }
                            }
                        }
                    }
                    func_80048AD8(arg0, temp_s2 & 0xFF, var_s5_2 & 0xFF, var_s3_2 & 0xFFFF);
                } else {
                    if (var_s3_2 >= 0x100U) goto case10_steer;
                    {
#if PS1_INPUTS
                        register u32 speed_byte __asm__("v0") = var_s0 & 0xFF;
                        register u32 target_byte __asm__("v1") = temp_s6 & 0xFF;
                        __asm__("" : "=r"(speed_byte), "=r"(target_byte) : "0"(speed_byte), "1"(target_byte));
#else
                        u32 speed_byte = var_s0 & 0xFF, target_byte = temp_s6 & 0xFF;
#endif
                        if (speed_byte >= target_byte) goto case10_steer;
                    }
block_120:
                    func_80048FC4(arg0, temp_s2 & 0xFF, var_s5_2 & 0xFF, var_s3_2 & 0xFFFF);
                    goto case10_steered;
case10_steer:
                    {
#if PS1_INPUTS
                        register u8 *steer_actor __asm__("a0");
                        register u32 steer_coordinate __asm__("v0") = (u32) F(scratch, u16 *, 0x31C) << 16;
                        /* A0 is dead here; its real actor definition follows. */
                        __asm__("" : "=r"(steer_coordinate) : "0"(steer_coordinate) : "a0");
#else
                        u8 *steer_actor;
                        u32 steer_coordinate = (u32) F(scratch, u16 *, 0x31C) << 16;
#endif
                        steer_actor = arg0;
                        if (SIGNED_SHIFTED_HALF(steer_coordinate) >= 0x18) {
#if PS1_INPUTS
                            __asm__("" : : "r"(steer_actor));
#endif
                            var_a1_2 = 1;
                        } else {
#if PS1_INPUTS
                            __asm__("" : : "r"(steer_actor));
#endif
                            var_a1_2 = 0;
#if PS1_INPUTS
                            __asm__("" : "=r"(var_a1_2) : "0"(var_a1_2));
#endif
                        }
                        func_800479B8(steer_actor, var_a1_2);
                    }
                }
            } else {
                goto block_120;
            }
case10_steered:
            temp_a0_6 = F(arg0, u8 *, 0x3AA);
            temp_v1_15 = (var_s5_2 - temp_a0_6) & 0xFF;
            if (temp_v1_15 >= 0x81U) {
                if ((s32)((temp_a0_6 - var_s5_2) & 0xFF) < 0x11) {
                    goto block_129;
                }
            } else if ((s32) temp_v1_15 < 0x11) {
block_129:
                if (F(arg0, u8 *, 0x3AA) == F(arg0, u8 *, 0x3A4)) {
                    temp_v1_16 = F(scratch, u8 **, 0x2F4);
                    if (F(temp_v1_16, s16 *, 4) >= -0x73) {
                        var_v0_7 = F(temp_v1_16, s32 *, 0xC) / 736;
                        if (var_v0_7 < 0) {
                            var_v0_7 = -var_v0_7;
                        }
                        if (var_v0_7 < 0xA) {
                            F(arg0, u8 *, 0x397) = 1U;
                        }
                    }
                }
            }
case10_done:
        if (func_800552F4(arg0) == 0) {
            func_800547A4(arg0, var_s5_2 & 0xFF);
            goto block_148;
        }
        goto block_285;
    case 0x18:
        F(arg0, s8 *, 0x3D1) = 1;
        if (F(arg0, u16 *, 0x38E) != 1) {
            func_8005BA30(arg0, 1, 0);
        }
        var_s2_3 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), (s16) F(scratch, u16 *, 0x036), (s16) F(scratch, u16 *, 0x066));
        if ((u32)func_800494C0(arg0) <= 0x18FFFFU) {
            var_a0_3 = var_s2_3 & 0xFF;
            var_a2_3 = 0x18;
            var_a1_4 = (F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4) + 0x80) & 0xFF;
            goto block_143;
        }
        temp_v0_17 = F(scratch, u8 *, 0x28C) & 0xFF;
        var_a1_4 = var_s2_3 & 0xFF;
        if (temp_v0_17 != 0) {
            var_a0_3 = *(D_800C6B74 + temp_v0_17);
            var_a2_3 = 0x20;
block_143:
            var_s2_3 = func_8005B7CC(var_a0_3, var_a1_4, var_a2_3);
        }
        temp_v0_16 = func_8005B7CC(var_s2_3 & 0xFF, F(arg0, u8 *, 0x3AA), 0x10);
        temp_v1_18 = F(arg0, u32 *, 0x3A0);
        F(arg0, u8 *, 0x3AA) = temp_v0_16;
        if (temp_v1_18 < 0x13U) {
            F(arg0, u32 *, 0x3A0) = 0U;
        } else {
            F(arg0, u32 *, 0x3A0) = (u32) (temp_v1_18 - 0x12);
        }
        func_8004840C(arg0);
block_148:
        func_80045504(arg0, 0x11);
        goto block_285;
    case 0x20:
        F(arg0, s8 *, 0x3D1) = 0;
        ground_level = -0xD0;
#if PS1_INPUTS
        __asm__("" : "=r"(ground_level) : "0"(ground_level));
#endif
        F(scratch, u16 *, 0x0F2) = (u16)ground_level;
        temp_s6_2 = func_800489A8();
        temp_s0_2 = F(arg0, u8 *, 0x3AB);
        scratch_x_offset = func_8001E694(temp_s0_2, 0xC0);
        temp_x_raw = F(scratch, u16 *, 0x0F8);
#if PS1_INPUTS
        __asm__("" : "=r"(temp_x_raw) : "0"(temp_x_raw));
#endif
        temp_s0_3 = temp_x_raw + (u32)scratch_x_offset;
        scratch_z_offset = func_8001E5A4(temp_s0_2, 0xC0);
        temp_z_sum = (u32)F(scratch, u16 *, 0x0FC) + (u32)scratch_z_offset;
        if (F(arg0, u8 *, 0x39A) != 0) {
            temp_a0_7 = F(arg0, s16 *, 2);
            if (F(arg0, u8 *, 0x399) != 0) {
                {
#if PS1_INPUTS
                    register s32 side_x __asm__("v0") = -temp_a0_7;
                    __asm__("" : "=r"(side_x) : "0"(side_x));
#else
                    s32 side_x = -temp_a0_7;
#endif
                    if (side_x < 0x25E2) {
                        var_v0_8 = (u32)temp_s0_3 << 0x10;
                    } else {
                        goto block_154;
                    }
                }
            } else {
                {
#if PS1_INPUTS
                    register s32 side_test __asm__("v0") = temp_a0_7 < 0x25E2;
                    __asm__("" : "=r"(side_test) : "0"(side_test));
#else
                    s32 side_test = temp_a0_7 < 0x25E2;
#endif
                    if (!side_test) {
block_154:
                        F(arg0, u16 *, 0x3D4) = (u16) F((scratch + F(arg0, u8 *, 0x398) * 2), u16 *, 0x12);
                        goto block_155;
                    }
                    var_v0_8 = (u32)temp_s0_3 << 0x10;
                }
            }
        } else {
block_155:
            var_v0_8 = (u32)temp_s0_3 << 0x10;
        }
        {
#if PS1_INPUTS
            register s32 point_x_argument __asm__("a2");
#else
            s32 point_x_argument;
#endif
        temp_s2_2 = SIGNED_SHIFTED_HALF(var_v0_8);
        point_x_argument = temp_s2_2;
#if PS1_INPUTS
        __asm__("" : "=r"(point_x_argument) : "0"(point_x_argument));
#endif
        temp_z_shift = temp_z_sum << 16;
#if PS1_INPUTS
        __asm__("" : "=r"(temp_z_shift) : "0"(temp_z_shift));
#endif
        temp_v1_19 = SIGNED_SHIFTED_HALF(temp_z_shift);
        temp_v0_18 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), point_x_argument, temp_v1_19);
        }
        func_8003172C(arg0, temp_v0_18 & 0xFF);
        if (!(func_80045504(arg0, 0x11) & 0xFF)) {
            if (func_80028C68(arg0) != 0) {
                F(arg0, s16 *, 0x3C6) = 0xFF;
            } else {
                temp_v0_19 = F(arg0, s16 *, 2) - temp_s2_2;
                temp_v0_20 = F(arg0, s16 *, 6) - temp_v1_19;
                temp_s3 = func_800B1128(SQ(temp_v0_19) + SQ(temp_v0_20));
                if ((F(scratch, u32 *, 0x2B0) == 2) && (temp_s3 >= 0x40U)) {
#if PS1_INPUTS
                    register s32 state_sentinel __asm__("v1") = 0x7FFF;
                    __asm__("" : "=r"(temp_s3) : "0"(temp_s3), "r"(state_sentinel));
#else
                    s32 state_sentinel = 0x7FFF;
#endif
                    if ((s16) F(scratch, u16 *, 0x2B8) == state_sentinel) {
                        temp_v0_21 = (u32)F(scratch, u16 *, 0x0F8) << 16;
#if PS1_INPUTS
                        __asm__("" : "=r"(temp_v0_21) : "0"(temp_v0_21));
#endif
                        signed_coordinate_3 = SIGNED_SHIFTED_HALF(temp_v0_21);
                        if (F(arg0, u8 *, 0x399) != 0) {
                            if (-signed_coordinate_3 >= 0x23E2) goto block_167;
                        } else {
                            if (signed_coordinate_3 >= 0x23E2) goto block_167;
                        }
                    }
                    goto block_170;
                }
block_167:
                var_v0_2 = ((((u32) *(u32 *)(D_8010C330 + ((F(arg0, u8 *, 0x398) * 0x108) + (F(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64) * 0x160;
                F(arg0, u8 *, 0x397) = 0x10U;
                F(arg0, u16 *, 0x3C4) = (u16) Q180_SIGNED(var_v0_2);
                goto block_285;
block_170:
                var_v0_9 = temp_s3 < 0x40U;
                    if (var_v0_9 != 0) {
                        if (F(arg0, u16 *, 0x38E) != 1) {
                            func_8005BA30(arg0, 1, 0);
                        }
                        temp_v1_20 = F(arg0, u32 *, 0x3A0);
                        if (temp_v1_20 < 0x13U) {
                            F(arg0, u32 *, 0x3A0) = 0U;
                        } else {
                            F(arg0, u32 *, 0x3A0) = (u32) (temp_v1_20 - 0x12);
                        }
                    } else {
                        {
#if PS1_INPUTS
                            register u32 divisor_byte __asm__("v0");
                            __asm__("" : "=r"(temp_s6_2) : "0"(temp_s6_2));
                            divisor_byte = temp_s6_2 & 0xFF;
                            __asm__("" : "=r"(divisor_byte) : "0"(divisor_byte));
#else
                            u32 divisor_byte = temp_s6_2 & 0xFF;
#endif
                            var_s0_2 = MATCH_DIVU(temp_s3, divisor_byte);
                        }
                        {
#if PS1_INPUTS
                            register u32 animation __asm__("v0") = F(arg0, u16 *, 0x38E);
                            __asm__("" : "=r"(animation) : "0"(animation));
#else
                            u32 animation = F(arg0, u16 *, 0x38E);
#endif
                            animation_four = 4;
#if PS1_INPUTS
                            __asm__("" : "=r"(animation_four) : "0"(animation_four));
#endif
                            if (animation == animation_four) {
                                var_s0_2 += 4;
                                var_v0_10 = var_s0_2 < 0x29U;
                            } else {
                                var_v0_10 = var_s0_2 < 0x29U;
                            }
                        }
#if PS1_INPUTS
                        __asm__("" : "=r"(var_v0_10) : "0"(var_v0_10));
#endif
                        if (var_v0_10 != 0) {
                            var_s0_2 = 0x28;
                        }
                        temp_s2_3 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), (s16) F(scratch, u16 *, 0x036), (s16) F(scratch, u16 *, 0x066));
                        {
#if PS1_INPUTS
                        register u8 *motion_actor __asm__("a0") = arg0;
#else
                        u8 *motion_actor = arg0;
#endif
                        if (var_s0_2 >= 0x30U) {
#if PS1_INPUTS
                            __asm__("" : : "r"(motion_actor));
#endif
                            var_a1_5 = temp_v0_18 & 0xFF;
                            if ((s16) F(scratch, u16 *, 0x31C) >= 0x10) {
                                {
#if PS1_INPUTS
                                register u32 action_work __asm__("v0");
#else
                                u32 action_work;
#endif
                                action_work = F(arg0, u16 *, 0x38E);
                                if (action_work != animation_four) {
                                    action_work = temp_s3 < 0x400U;
#if PS1_INPUTS
                                    __asm__("" : "=r"(action_work) : "0"(action_work));
#endif
                                    if (action_work == 0) {
                                        goto block_185;
                                    }
                                    var_a2_4 = temp_s2_3 & 0xFF;
                                    goto block_188;
                                }
                                }
block_185:
                                func_800479B8(arg0, 2);
                            } else {
                                goto block_187;
                            }
                        } else {
#if PS1_INPUTS
                            __asm__("" : : "r"(motion_actor));
#endif
                            var_a1_5 = temp_v0_18 & 0xFF;
block_187:
                            var_a2_4 = temp_s2_3 & 0xFF;
block_188:
                            func_80048D94(motion_actor, var_a1_5, var_a2_4, var_s0_2 & 0xFFFF);
                        }
                        }
                    }
            }
        }
        goto block_285;
    case 0x21:
        {
#if PS1_INPUTS
            register u8 *update_actor __asm__("a0") = arg0;
            register u32 update_mode __asm__("a1") = 3;
            register u32 actor_x __asm__("v0");
            register u32 delta_x __asm__("a2");
            register u32 actor_z __asm__("v1");
            register u32 delta_z __asm__("a3");
            __asm__("" : "=r"(update_actor), "=r"(update_mode) : "0"(update_actor), "1"(update_mode));
            actor_x = F(arg0, u16 *, 2);
            __asm__("" : "=r"(actor_x) : "0"(actor_x));
            delta_x = F(arg0, u16 *, 0x3CA);
            __asm__("" : "=r"(delta_x) : "0"(delta_x));
            actor_z = F(arg0, u16 *, 6);
            __asm__("" : "=r"(actor_z) : "0"(actor_z));
            delta_z = F(arg0, u16 *, 0x3CE);
#else
            u8 *update_actor = arg0;
            u32 update_mode = 3;
            u32 actor_x = F(arg0, u16 *, 2);
            u32 delta_x = F(arg0, u16 *, 0x3CA);
            u32 actor_z = F(arg0, u16 *, 6);
            u32 delta_z = F(arg0, u16 *, 0x3CE);
#endif
            actor_x += delta_x;
            actor_z += delta_z;
#if PS1_INPUTS
            __asm__("" : "=r"(actor_x), "=r"(actor_z) : "0"(actor_x), "1"(actor_z));
#endif
            F(arg0, u16 *, 2) = (u16)actor_x;
            F(arg0, u16 *, 6) = (u16)actor_z;
            func_80045504(update_actor, update_mode);
        }
        if ((F(arg0, u8 *, 0x390) == 5) && (func_8003D274(arg0, 0, 0) & 0xFF)) {
            {
#if PS1_INPUTS
                register s32 random_work __asm__("v0");
                register u32 index_work __asm__("v1");
                register u32 side_work __asm__("a1");
                register u32 table_work __asm__("a0");
#else
                s32 random_work;
                u32 index_work, side_work, table_work;
#endif
                random_work = func_8005C7A0(6);
                index_work = F(arg0, u8 *, 0x392);
                side_work = F(arg0, u8 *, 0x398);
                table_work = index_work * 0xC;
                index_work = side_work * 0x108;
                table_work += index_work;
                index_work = F(arg0, u8 *, 0x3AA);
                table_work = *(u16 *)(D_8010C32A + table_work);
                temp_s2_4 = (s32)index_work + random_work;
                table_work &= 0xF;
                random_work = 0x10;
                random_first = func_8001E6B8(random_work - (s32)table_work);
            }
            {
#if PS1_INPUTS
                register u32 raw_speed __asm__("v1");
                register s32 random_adjusted __asm__("v0");
                register s32 next_limit __asm__("a0") = 4;
                __asm__("" : "=r"(next_limit) : "0"(next_limit));
                raw_speed = F(arg0, u32 *, 0x3A0);
                __asm__("" : "=r"(raw_speed) : "0"(raw_speed));
                random_adjusted = random_first + 0xA;
                __asm__("" : "=r"(random_adjusted) : "0"(random_adjusted));
#else
                u32 raw_speed = F(arg0, u32 *, 0x3A0);
                s32 random_adjusted = random_first + 0xA;
                s32 next_limit = 4;
#endif
                temp_s0_4 = raw_speed + (u32)random_adjusted;
                random_four = func_8001E6B8(next_limit);
            }
            func_8004B0F0(arg0, temp_s2_4 & 0xFF, temp_s0_4, random_four - 2);
            F(scratch, u8 *, 0x2A9) = F(arg0, u8 *, 0x38D);
            F(F(scratch, u8 **, 0x2F4), s8 *, 0x396) = 4;
        }
        if (F(arg0, u8 *, 0x390) == 0) {
            if (F(arg0, s16 *, 0x3C6) != 0xFF) {
                func_8005BA30(arg0, 4, 4);
                F(arg0, u8 *, 0x397) = 0U;
                F(arg0, s8 *, 0x396) = (s8) (u16) F(arg0, s16 *, 0x3C6);
            } else if (F(arg0, u8 *, 0x38D) == F(scratch, u8 *, 0x2A9)) {
                temp_v0_22 = F(scratch, u8 **, 0x2F4);
                F(arg0, u8 *, 0x3AA) = func_8005B7CC(func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), F(temp_v0_22, s16 *, 2), F(temp_v0_22, s16 *, 6)) & 0xFF, F(arg0, u8 *, 0x3AA), 0xC);
                func_8005BA30(arg0, 4, 4);
                F(arg0, s8 *, 0x396) = 3;
                F(arg0, u8 *, 0x397) = 2U;
            } else {
                func_8005BA30(arg0, 0x26, 7);
                F(arg0, s8 *, 0x396) = 0x18;
                F(arg0, u8 *, 0x397) = 0U;
            }
        }
        goto block_286;
    case 0x30: {
#if PS1_INPUTS
        register u32 temp_s2_5 __asm__("s2");
        register s32 var_s2_4 __asm__("s2");
#else
        u32 temp_s2_5;
        s32 var_s2_4;
#endif
        temp_v1_21 = F(arg0, s16 *, 2);
        if (F(arg0, u8 *, 0x399) != 0) {
            var_v0_11 = 2;
            if (temp_v1_21 >= 0) {
                var_v0_11 = 1;
            }
        } else {
            var_v0_11 = 2;
            if (temp_v1_21 <= 0) {
                var_v0_11 = 1;
            }
        }
        F(arg0, s8 *, 0x3D1) = var_v0_11;
#if PS1_INPUTS
        __asm__ volatile("" : : : "memory");
#endif
        side_return_work = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), (s16) F(scratch, u16 *, 0x036), (s16) F(scratch, u16 *, 0x066));
        if ((INDEXED_SIDE(side_return_work,temp_s2_5) != 1) && (func_8004840C(arg0), (F(scratch, u32 *, 0x2B0) == 4))) {
            temp_a1_3 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
            temp_v1_22 = F(arg0, u8 *, 0x399) << 7;
            temp_a0_8 = (temp_v1_22 - temp_a1_3) & 0xFF;
            if (temp_a0_8 >= 0x81U) {
                if (((temp_a1_3 - temp_v1_22) & 0xFF) < 0x41) {
                    goto block_209;
                }
                goto block_231;
            }
            if ((s32) temp_a0_8 < 0x41) {
block_209:
                temp_a0_9 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                temp_v1_23 = (temp_a0_9 - temp_s2_5) & 0xFF;
                if (temp_v1_23 >= 0x81U) {
                    var_v0_12 = (s32)((temp_s2_5 - temp_a0_9) & 0xFF) < 0x60;
                } else {
                    var_v0_12 = (s32) temp_v1_23 < 0x60;
                }
                if (var_v0_12 != 0) {
                    {
#if PS1_INPUTS
                        register u32 scratch_coordinate __asm__("v0") = F(scratch, u16 *, 0x0F8);
#else
                        u32 scratch_coordinate = F(scratch, u16 *, 0x0F8);
#endif
                        var_v1 = F(arg0, s16 *, 2);
                        scratch_coordinate <<= 16;
#if PS1_INPUTS
                        __asm__("" : "=r"(scratch_coordinate) : "0"(scratch_coordinate));
#endif
                        var_v0_13 = SIGNED_SHIFTED_HALF(scratch_coordinate);
                    }
                    if (var_v0_13 < 0) {
                        var_v0_13 = -var_v0_13;
                    }
                    if (var_v1 < 0) {
                        var_v1 = -var_v1;
                    }
                    if (var_v0_13 < (var_v1 + 0x400)) {
                        goto block_218;
                    }
                    goto block_231;
                }
block_218:
                temp_a0_10 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                temp_v1_24 = (temp_a0_10 - temp_s2_5) & 0xFF;
                if (temp_v1_24 >= 0x81U) {
                    if ((s32)((temp_s2_5 - temp_a0_10) & 0xFF) < 0x60) {
                        goto block_225;
                    }
                    goto block_222;
                }
                if ((s32) temp_v1_24 >= 0x60) {
block_222:
                    {
#if PS1_INPUTS
                        register u32 current_ball_angle __asm__("v1");
                        register u32 angle_delta __asm__("v0");
#else
                        u32 current_ball_angle, angle_delta;
#endif
                        current_ball_angle = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                        angle_delta = (temp_s2_5 - current_ball_angle) & 0xFF;
#if PS1_INPUTS
                        __asm__("" : "=r"(angle_delta) : "0"(angle_delta), "r"(temp_s2_5), "r"(current_ball_angle));
#endif
                        if (angle_delta >= 0x81U) {
                            var_s2_4 = current_ball_angle + 0x40;
                        } else {
                            var_s2_4 = current_ball_angle - 0x40;
                        }
                        func_80048FC4(arg0, var_s2_4 & 0xFF, (F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4) + 0x80) & 0xFF, 0xFF);
                    }
                } else {
block_225:
                    if (F(arg0, u16 *, 0x38E) != 1) {
                        func_8005BA30(arg0, 1, 0);
                    }
                    temp_v1_26 = F(arg0, u32 *, 0x3A0);
                    if (temp_v1_26 < 0x13U) {
                        F(arg0, u32 *, 0x3A0) = 0U;
                    } else {
                        F(arg0, u32 *, 0x3A0) = (u32) (temp_v1_26 - 0x12);
                    }
                }
                F(scratch, u16 *, 0x0F8) = (u16) F(arg0, s16 *, 2);
                F(scratch, u16 *, 0x0FC) = (u16) F(arg0, s16 *, 6);
                F(arg0, u8 *, 0x3D0) = (u8) (func_8001E6B8(0xD - (*(u16 *)(D_8010C32A + ((F(arg0, u8 *, 0x398) * 0x108) + (F(arg0, u8 *, 0x392) * 0xC))) & 0xF)) + 0xD);
            } else {
                goto block_231;
            }
        } else {
block_231:
            F(arg0, u8 *, 0x397) = (u8) (F(arg0, u8 *, 0x397) + 1);
        }
        goto block_257;
    }
    case 0x31:
        if (((s16) F(scratch, u16 *, 0x31C) < 9) && (F(scratch, u8 *, 0x2A9) == 0) && ((temp_v1_27 = F(scratch, u32 *, 0x2B0), (temp_v1_27 == 4)) || (temp_v1_27 == 0xB) || (temp_v1_27 == 0xD))) {
            func_80049F90(arg0);
        } else {
            {
#if PS1_INPUTS
                register u32 timer_byte __asm__("v0") = F(arg0, u8 *, 0x3D0);
                __asm__("" : "=r"(timer_byte) : "0"(timer_byte));
#else
                u32 timer_byte = F(arg0, u8 *, 0x3D0);
#endif
                temp_s3_2 = timer_byte == 0;
            }
            temp_v0_23 = F(F(scratch, u8 **, 0x2F4), s16 *, 2);
            if (F(arg0, u8 *, 0x399) != 0) {
#if PS1_INPUTS
                __asm__("" : "=r"(temp_v0_23) : "0"(temp_v0_23));
#endif
                if (temp_v0_23 < 0) goto block_242;
                goto block_245;
            }
            if (temp_v0_23 > 0) {
block_242:
                func_8004840C(arg0);
                func_800479B8(arg0, temp_s3_2);
#if PS1_INPUTS
                /* Genuine entry S0 input: case31 helper record; every reaching path
                 * preserves it until this capture. This is not an ordinary output. */
                __asm__("" : "=r"(context_s0));
#endif
                if ((F(scratch, u32 *, 0x2B0) == 4) && ((s16) F(scratch, u16 *, 0x31C) == 0x14)) {
                    func_800512B8(context_s0, 1);
                }
            } else {
block_245:
                F(scratch, u16 *, 0x0F2) = (s16) ((u16) F(scratch, u16 *, 0x0F2) - ((s32)((((((u32) *(u32 *)(D_8010C330 + ((F(arg0, u8 *, 0x398) * 0x108) + (F(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64) * 0x140)) / 180));
                func_80038F18(arg0, 0, 0, 1);
#if PS1_INPUTS
                /* Genuine entry S2 input: case31 phase context; every reaching path
                 * preserves it until this capture. This is not an ordinary output. */
                __asm__("" : "=r"(context_s2));
#endif
                if (func_800434D4(arg0, context_s2 & 0xFF) == 0) {
                    {
#if PS1_INPUTS
                register u32 raw_coordinate __asm__("v1");
                register s32 difference __asm__("v0");
                register u32 x_square __asm__("a0"), z_square __asm__("v1");
                u32 x_product;
#else
                u32 raw_coordinate, x_square, z_square, x_product;
                s32 difference;
#endif
                raw_coordinate = (u32)F(scratch, u16 *, 0x0F8) << 16;
                difference = F(arg0, s16 *, 2) - SIGNED_SHIFTED_HALF(raw_coordinate);
                x_product = SQ(difference);
                raw_coordinate = (u32)F(scratch, u16 *, 0x0FC) << 16;
                difference = F(arg0, s16 *, 6);
#if PS1_INPUTS
                {
                    u32 x_low;
                    __asm__("" : "=l"(x_low), "=r"(raw_coordinate) : "0"(x_product), "1"(raw_coordinate));
                    x_square = x_low;
                }
#else
                x_square = x_product;
#endif
                difference -= SIGNED_SHIFTED_HALF(raw_coordinate);
                {
                    u32 z_product = SQ(difference);
#if PS1_INPUTS
                    u32 z_low;
                    register s32 distance_limit __asm__("v0") = 0x23FFFF;
                    __asm__("" : "=l"(z_low), "=r"(distance_limit) : "0"(z_product), "1"(distance_limit));
                    z_square = z_low;
#else
                    s32 distance_limit = 0x23FFFF;
                    z_square = z_product;
#endif
                    if (((s32)(x_square + z_square) <= distance_limit) && ((s16) F(scratch, u16 *, 0x31C) >= 0x20) && ((s16) F(scratch, u16 *, 0x05E) < -0x160)) {
                        F(arg0, s8 *, 0x396) = 0x24;
                        F(arg0, u8 *, 0x397) = 0U;
                    }
                    }
                    }
                }
            }
            if (!(func_80053EB8(arg0) & 0xFF)) {
                {
#if PS1_INPUTS
                    register s32 state_work __asm__("v0");
#else
                    s32 state_work;
#endif
                    state_work = F(F(scratch, u8 **, 0x2F4), s16 *, 2);
                    if (F(arg0, u8 *, 0x399) != 0) {
                        state_work = -state_work < -0x198F;
#if PS1_INPUTS
                        __asm__("" : "=r"(state_work) : "0"(state_work));
#endif
                        if (state_work == 0) {
                            state_work = 0x18;
                        } else {
                            state_work = 0xF;
                        }
                    } else {
                        state_work = state_work < -0x198F;
#if PS1_INPUTS
                        __asm__("" : "=r"(state_work) : "0"(state_work));
#endif
                        if (state_work == 0) {
                            state_work = 0x18;
                        } else {
                            state_work = 0xF;
                        }
                    }
                    F(arg0, s8 *, 0x396) = state_work;
                }
                F(arg0, u8 *, 0x397) = 0U;
            }
block_257:
            func_80045504(arg0, 0x12);
            goto block_285;
        }
        goto block_285;
    case 0x40: {
#if PS1_INPUTS
        register u32 var_s2_5 __asm__("s2");
        register s32 var_s5_3 __asm__("s5");
        register u32 temp_v0_29 __asm__("s2");
        register void *var_s0_3 __asm__("s0");
#else
        u32 var_s2_5, temp_v0_29;
        s32 var_s5_3;
        void *var_s0_3;
#endif
        F(arg0, s8 *, 0x3D1) = 0;
        temp_v0_27 = F(scratch, u8 *, 0x2A9);
        temp_a0_11 = temp_v0_27 & 0xFF;
        if (temp_a0_11 != 0) {
            if (F(arg0, u8 *, 0x38D) != temp_a0_11) {
                {
#if PS1_INPUTS
                    register u32 player_index __asm__("v1") = ((temp_v0_27 & 0xFF) % 24) & 0xFF;
                    register u32 player_offset __asm__("v0");
                    __asm__("" : "=r"(player_index) : "0"(player_index));
                    player_offset = player_index * 0x3E8;
                    __asm__("" : "=r"(player_offset) : "0"(player_offset));
#else
                    u32 player_index = ((temp_v0_27 & 0xFF) % 24) & 0xFF;
                    u32 player_offset = player_index * 0x3E8;
#endif
                    var_s0_3 = base + player_offset;
                }
                var_s2_5 = F(var_s0_3, u8 *, 0x3AB);
                goto block_262;
            }
            var_v0_15 = 1;
            goto block_284;
        }
        var_s0_3 = F(scratch, u8 **, 0x2F4);
        var_s2_5 = F(var_s0_3, u8 *, 0x3A4);
block_262:
        temp_v0_28 = F(scratch, u8 **, 0x2F4);
        {
#if PS1_INPUTS
            register u32 ball_delta __asm__("v0");
#else
            u32 ball_delta;
#endif
            ball_delta = (func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), F(temp_v0_28, s16 *, 2), F(temp_v0_28, s16 *, 6)) - var_s2_5) & 0xFF;
#if PS1_INPUTS
            __asm__("" : "=r"(ball_delta) : "0"(ball_delta));
#endif
            if (ball_delta >= 0x81U) {
                var_s5_3 = var_s2_5 + 0x40;
            } else {
                var_s5_3 = var_s2_5 - 0x40;
            }
        }
        temp_v0_29 = func_8005B36C(F(arg0, s16 *, 2), F(arg0, s16 *, 6), F(var_s0_3, s16 *, 2), F(var_s0_3, s16 *, 6));
        func_80048D94(arg0, var_s5_3 & 0xFF, temp_v0_29 & 0xFF, 0xFF);
        var_v0_16 = F(arg0, s16 *, 6);
        if (var_v0_16 < 0) var_v0_16 = -var_v0_16;
        if (var_v0_16 >= 0x2100) goto case40_set_seven;
        var_v0_17 = F(arg0, s16 *, 2);
        if (var_v0_17 < 0) var_v0_17 = -var_v0_17;
        if (var_v0_17 >= 0x3320) goto case40_set_seven;
        if (F(scratch, u8 *, 0x2A9) == 0) {
            temp_a0_12 = F(F(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
            temp_v1_28 = (temp_v0_29 - temp_a0_12) & 0xFF;
            if (temp_v1_28 >= 0x81U) {
                {
#if PS1_INPUTS
                    register s32 reverse_angle __asm__("v0") = (temp_a0_12 - temp_v0_29) & 0xFF;
                    __asm__("" : "=r"(reverse_angle) : "0"(reverse_angle));
#else
                    s32 reverse_angle = (temp_a0_12 - temp_v0_29) & 0xFF;
#endif
                    var_v0_18 = reverse_angle < 0x31;
                }
            } else {
                var_v0_18 = (s32) temp_v1_28 < 0x31;
            }
            if (var_v0_18 != 0) goto case40_set_seven;
            if (F(scratch, u8 *, 0x2A9) == 0) {
                temp_v1_29 = F(scratch, u32 *, 0x2B0);
                if (temp_v1_29 == 0) goto case40_set_seven;
                if (temp_v1_29 < 4U || temp_v1_29 == 8) goto block_285;
                goto case40_set_seven;
            }
        }
        temp_a0_13 = F(var_s0_3, u8 *, 0x396);
#if PS1_INPUTS
        __asm__("" : "=r"(temp_a0_13) : "0"(temp_a0_13));
#endif
        if (temp_a0_13 < 0) goto block_285;
        if (temp_a0_13 < 2) goto case40_set_seven;
        if (temp_a0_13 != 3) goto block_285;
case40_set_seven:
        var_v0_15 = 7;
block_284:
#if PS1_INPUTS
        __asm__("" : "=r"(var_v0_15) : "0"(var_v0_15));
#endif
        F(arg0, s8 *, 0x396) = var_v0_15;
        F(arg0, u8 *, 0x397) = 0U;
        goto block_285;
    }
    default:
        break;
    }
block_285:
    func_8005B908(arg0);
block_286:
    func_800498AC(arg0);
}
