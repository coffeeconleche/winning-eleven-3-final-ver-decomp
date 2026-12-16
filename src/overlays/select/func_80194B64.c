#include "common.h"

/* Word operations model MIPS wrap; the reference path avoids signed
 * overflow and models arithmetic halfword shifts without a host assumption. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define S32W(x) ((s32)(u32)(x))
#define HALF_SIGN(x) ((s16)(u16)(x))
#define HALF_SHIFT(x) (((s16)(u16)(x)) >> 1)
#else
static s32 signed_word(u32 x) { return x <= 0x7FFFFFFFU ? (s32)x : -1 - (s32)~x; }
static s32 signed_half(u32 x) { x &= 0xFFFFU; return x <= 0x7FFFU ? (s32)x : (s32)x - 0x10000; }
static s32 half_shift(u32 x) { s32 y = signed_half(x); return y >= 0 ? y / 2 : -1 - (-1 - y) / 2; }
#define S32W(x) signed_word((u32)(x))
#define HALF_SIGN(x) signed_half((u32)(x))
#define HALF_SHIFT(x) half_shift((u32)(x))
#endif
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define MATCH_ASM __asm__
#define MATCH_VOLATILE __asm__ volatile
#else
/* Reference: empty constraints and allocation bindings have no C effects.
 * Guest memory and symbols must be mapped to matching 32-bit addresses. */
#define REG_BIND(name)
#define MATCH_ASM(...)
#define MATCH_VOLATILE(...)
#endif
/* Guest pointers are represented by their mapped 32-bit numeric addresses. */
#define PTR_ADD(base, offset) ((u8 *)((u32)(base) + (u32)(offset)))

/* Text descriptors use 24-byte records. The eight-byte work slots start at
 * D_801D7DB8; their word field is addressed as (base + 3 + 8*n) + 1. */
extern u8 D_800F1018[], D_801D1B91[], D_801D1BF9[], D_801D7DB8[], D_801D8F90[];
extern u16 D_8010786C, D_8010786E;
extern void func_800B3FB8(void *, void *, u16);
extern void func_801962E4(u32 *, u16);
extern void func_801975B0(u32, s32, s32, u32);
extern void func_80197C78(void *, s32, void *, s32, s32);

void func_80194B64(void) {
    s16 initialX;
    s16 initialY;
    s32 sp18;
    u8 *sp20;
    s32 sp28;
    register u32 var_s2_2 REG_BIND("$18");
    s16 temp_a0_4;
    s32 var_s3;
    register s32 var_s7 ;
    register s32 temp_a2 REG_BIND("$6");
    register s32 temp_a2_2 REG_BIND("$6");
    s32 temp_t4;
    register s32 temp_v1_10 REG_BIND("$3");
    register s32 temp_v1_12 REG_BIND("$3");
    register s32 temp_v1_17 REG_BIND("$3");
    register s32 temp_v1_22 REG_BIND("$3");
    register s32 temp_v1_23 REG_BIND("$3");
    register s32 temp_v1_24 REG_BIND("$3");
    register s32 temp_v1_25 REG_BIND("$3");
    register s32 temp_v1_3 REG_BIND("$3");
    register s32 temp_v1_7 REG_BIND("$3");
    register s32 var_a0_3 REG_BIND("$4");
    register s32 var_a0_5 REG_BIND("$4");
    register s32 var_a0_8 REG_BIND("$4");
    register s32 var_a1_2 REG_BIND("$5");
    register s32 var_a1_3 REG_BIND("$5");
    register s32 var_a1_4 REG_BIND("$5");
    register s32 var_a1_5 REG_BIND("$5");
    register s32 var_a1_6 REG_BIND("$5");
    register s32 var_a1_7 REG_BIND("$5");
    register s32 var_a2_2 REG_BIND("$6");
    register s32 var_a2_3 REG_BIND("$6");
    register s32 var_a2_5 REG_BIND("$6");
    register s32 var_a2_6 REG_BIND("$6");
    register s32 var_a3_2 REG_BIND("$7");
    register s32 var_a3_3 REG_BIND("$7");
    s32 var_s0;
    register s32 var_s2 REG_BIND("$18");
    register s32 var_s4_2 REG_BIND("$20");
    register s32 var_s5;
    s32 var_s5_2;
    register s32 var_t3 REG_BIND("$11");
    register s32 var_v0 REG_BIND("$2");
    register s32 var_v0_10 REG_BIND("$2");
    register s32 var_v0_11 REG_BIND("$2");
    register s32 var_v0_12 REG_BIND("$2");
    register s32 var_v0_13 REG_BIND("$2");
    register s32 var_v0_5 REG_BIND("$2");
    register s32 var_v0_6 REG_BIND("$2");
    register s32 var_v0_7 REG_BIND("$2");
    register s32 var_v0_8 REG_BIND("$2");
    register s32 var_v0_9 REG_BIND("$2");
    register u32 var_t1 REG_BIND("$9");
    register u32 var_t2 REG_BIND("$10");
    s8 var_v0_2;
    register u8 *var_s6 REG_BIND("$22");
    register u32 temp_a0 REG_BIND("$4");
    register u32 underscore REG_BIND("$2");
    u32 temp_v1_21;
    register u8 *temp_s4 REG_BIND("$20");
    register u8 *var_a0_2 REG_BIND("$4");
    register u8 *var_a0_4 REG_BIND("$4");
    register u8 *var_a0_6 REG_BIND("$4");
    register u8 *var_a1 REG_BIND("$5");
    register u8 *var_a1_8 REG_BIND("$5");
    register u8 *var_a2 REG_BIND("$6");
    register u8 *var_s1;
    register u8 *var_s3_2 REG_BIND("$19");
    register u8 *var_s4 REG_BIND("$20");
    u8 temp_v0;
    register u32 temp_v0_2 REG_BIND("$2");
    register u32 temp_v0_3 REG_BIND("$2");
    register u32 temp_v0_4 REG_BIND("$2");
    register u32 temp_v1 REG_BIND("$3");
    register u32 temp_v1_11 REG_BIND("$3");
    register s32 temp_v1_13 REG_BIND("$3");
    register u32 temp_v1_14 REG_BIND("$3");
    register u32 temp_v1_15 REG_BIND("$3");
    register u32 temp_v1_16 REG_BIND("$3");
    register u32 temp_v1_18 REG_BIND("$3");
    register u32 temp_v1_19 REG_BIND("$3");
    register u32 temp_v1_20 REG_BIND("$3");
    register u32 temp_v1_2 REG_BIND("$3");
    u8 temp_v1_4;
    register s32 temp_v1_5 REG_BIND("$3");
    u8 temp_v1_6;
    u8 temp_v1_8;
    u8 temp_v1_9;
    register u32 var_a0 REG_BIND("$4");
    register u32 var_a0_7 REG_BIND("$4");
    register u32 var_a3 REG_BIND("$7");
    register u32 var_t0 REG_BIND("$8");
    u8 var_v0_3;
    register s32 var_v0_4 REG_BIND("$2");
    register u8 *temp_a0_2 REG_BIND("$4");
    register u8 *temp_a0_3 REG_BIND("$4");
    register void *var_a2_4 REG_BIND("$6");
    register u8 *sharedDesc REG_BIND("$4");
    register s32 sharedY REG_BIND("$5");
    register u32 alignMode REG_BIND("$4");
    u32 centerMode;
    register s32 verticalY REG_BIND("$2");

    register u8 *scratch = (u8 *)0x1F800000;
    u32 glyphB0 = 0xB0;
    sp20 = D_801D8F90;
    var_s6 = PTR_ADD(sp20, 0xA);
    sp18 = 0;
    do {
        var_a0 = 0;
        if (var_s6[6] != 0) {
            var_s1 = D_801D7DB8;
            initialX = *(s16 *)(var_s6 - 8);
            var_s3 = initialX;
            var_s4 = ((u8 *)(*(u32 *)(var_s6 + 10)));
            initialY = *(s16 *)(var_s6 - 6);
            var_s7 = initialY;
            /* Retain the actual signed halfword coordinates and the other
             * descriptor operands before the subsequent byte reads. */
            MATCH_VOLATILE("" : : "r"(var_s1), "r"(initialX), "r"(var_s4), "r"(initialY) : "memory");
            temp_v1 = var_s6[1];
            MATCH_VOLATILE("" : "=r"(temp_v1) : "0"(temp_v1) : "memory");
            {
            u32 valueThree = 3;
            u32 valueSpace = 0x20;
            u32 valueSlash = 0x5C;
            u32 valueNewline = 10;
            register u32 alignment = var_s6[-2];
            sp28 = alignment;
            /* Alignment and mode are initialized descriptor bytes. */
            MATCH_VOLATILE("" : : "r"(alignment), "r"(temp_v1) : "memory");
            var_a2 = var_s4;
            if ((temp_v1 != valueThree) && (var_t3 = 1, (temp_v1 != 0xC))) {
                var_a1 = PTR_ADD(D_801D7DB8, 3);
                do {
                    var_t2 = 0;
                    if ((u8) var_a2[0] >= 0x21U) {
                        var_t1 = 0;
                        var_a3 = 0;
                        temp_s4 = var_a2;
                        var_t0 = var_a0;
                        if (var_a0 == 0) {
                            var_t0 = var_s6[1];
                        }
loop_8:
                        temp_v1_2 = *var_a2;
                        /* Preserve the real loaded character until its masked copy. */
                        MATCH_ASM("" : "=r"(temp_v1_2) : "0"(temp_v1_2));
                        underscore = 0x5F;
                        /* Keep the actual comparison value live in the byte-load delay. */
                        MATCH_VOLATILE("" : : "r"(underscore));
                        temp_a0 = temp_v1_2 & 0xFF;
                        if (temp_a0 == underscore) {
                            var_a3 = 8;
                            if ((var_t0 & 0xFF) == 4) {
                                var_a3 = 6;
                            }
                            goto block_34;
                        }
                        if (temp_a0 < 0x80U) {
                            temp_v1_3 = var_t0 & 0xFF;
                            {
                                register u32 fontTwo REG_BIND("$2") = 2;
                                if (temp_v1_3 == 1) goto font_one;
                                if (temp_v1_3 == fontTwo) goto font_two;
                                /* Keep the decoded font selector at the default join. */
                                MATCH_VOLATILE("" : : "r"(temp_v1_3));
                                var_a3 = 8;
                                goto block_34;
font_one:
                                {
                                    register u32 belowLowercase REG_BIND("$2") = temp_a0 < 0x61U;
                                    /* Keep the actual comparison through its branch. */
                                    MATCH_ASM("" : "=r"(belowLowercase) : "0"(belowLowercase));
                                    if (belowLowercase) goto font_upper;
                                    var_v0 = temp_a0 - 0x47;
                                    goto font_lookup;
font_upper:
                                    var_v0 = temp_a0 - 0x41;
font_lookup:
                                    var_a3 = *PTR_ADD(D_801D1B91, (u32)var_v0 * 2U);
                                }
                                var_a2 = PTR_ADD(var_a2, 1);
                                goto block_35;
font_two:
                                {
                                    register s32 glyphOffset REG_BIND("$2") = temp_a0 - 0x20;
                                    /* Preserve the real glyph offset before scaling it. */
                                    MATCH_ASM("" : "=r"(glyphOffset) : "0"(glyphOffset));
                                    var_a3 = *PTR_ADD(D_801D1BF9, (u32)glyphOffset * 2U);
                                }
                                var_a2 = PTR_ADD(var_a2, 1);
                            }
                            goto block_35;
                        }
                        if (temp_a0 >= 0x86U) {
                            if ((var_t0 & 0xFF) == 4) {
                                if ((temp_a0 == 0xB2) || (temp_a0 == 0xDB)) {
                                    var_a3 = 0x10;
                                } else if (temp_a0 == 0xCA) {
                                    var_a3 = 0x12;
                                } else if (temp_a0 == 0xC6) {
                                    var_a3 = 6;
                                }
                            } else {
                                var_t0 = 2;
                                if (temp_a0 < 0xA0U) {
                                    var_a3 = 0xA;
                                } else {
                                    register u32 adjusted = (temp_v1_2 + 0x59U) & 0xFFU;
                                    /* Both values are real character-derived operands. */
                                    MATCH_ASM("" : "=r"(adjusted) : "0"(adjusted), "r"(temp_v1_2));
                                    if (adjusted < 9U) {
                                        var_a3 = 7;
                                    } else {
                                        var_a3 = 8;
                                        if (temp_a0 == glyphB0) {
                                            var_a3 = 4;
                                        }
                                    }
                                }
                            }
block_34:
                            var_a2 = PTR_ADD(var_a2, 1);
block_35:
                            var_t1 += 1;
                            /* Native consumes the updated count before spacing. */
                            MATCH_VOLATILE("" : : "r"(var_t1));
                            {
                                register s32 spacing REG_BIND("$3") = *(s8 *)(var_s6 - 1);
                                var_t2 += var_a3 + spacing;
                            }
                            if ((u8) *var_a2 >= 0x21U) {
                                goto loop_8;
                            }
                        } else {
                            goto short_glyph;
                        }
record_glyph:
                        var_a0 = 0;
                        *var_s1 = 2;
                        var_a1[-2] = var_t2;
                        var_a1[-1] = var_t1;
                        var_a1[0] = var_t0;
                        (*(u32 *)(var_a1 + 1)) = (u32)temp_s4;
                        var_a1 = PTR_ADD(var_a1, 8);
                        var_s1 = PTR_ADD(var_s1, 8);
                        goto block_41;
short_glyph:
                        var_t2 = 0x10;
                        var_t1 = 1;
                        var_t0 = 5;
                        var_a2 = PTR_ADD(var_a2, 1);
                        goto record_glyph;
                    } else {
                        var_a1[-1] = 1;
                        (*(u32 *)(var_a1 + 1)) = 0;
                        temp_v1_4 = var_a2[0];
                        switch (temp_v1_4) {
                        case 32:
                        default:
                            *var_s1 = 1;
                            var_s1 = PTR_ADD(var_s1, 8);
                            var_a1[-2] = (u8)(*(u8 *)(var_s6 - 1) + 4);
                            var_a1 = PTR_ADD(var_a1, 8);
                            goto block_66;
                        case 10:
                            *var_s1 = 5;
                            var_a1[-2] = 0;
                            goto block_64;
                        case 11:
                            var_a2 = PTR_ADD(var_a2, 1);
                            *var_s1 = 6;
                            /* The stored token is an actual record field. */
                            MATCH_VOLATILE("" : : "m"(*var_s1));
                            var_a1[-2] = 0;
                            goto block_53;
                        case 9:
                            var_a2 = PTR_ADD(var_a2, 1);
                            *var_s1 = 8;
                            var_a1[-2] = 0;
                            goto block_53;
                        case 0:
                            var_t3 = 0;
                            *var_s1 = 0;
                            var_a1[-2] = 0;
                            goto block_64;
                        case 30:
                            *var_s1 = valueThree;
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_2 = (u8)(*(u8 *)(var_s6 - 1) + 0x12);
                            goto block_52;
                        case 31:
                            *var_s1 = 4;
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_2 = (u8)(*(u8 *)(var_s6 - 1) + 0x18);
                            goto block_52;
                        case 26:
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_a0 = *var_a2;
                            var_a2 = PTR_ADD(var_a2, 1);
                            goto block_41;
                        case 28:
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_3 = 9;
                            goto block_51;
                        case 29:
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_3 = 10;
block_51:
                            *var_s1 = var_v0_3;
                            var_v0_2 = 0x40;
block_52:
                            var_a1[-2] = var_v0_2;
block_53:
                            {
                                u32 actualByte = *var_a2;
                                var_s1 = PTR_ADD(var_s1, 8);
                                var_a1[0] = actualByte;
                            }
                            var_a1 = PTR_ADD(var_a1, 8);
                            goto block_66;
                        case 27:
                            var_a2 = PTR_ADD(var_a2, 1);
                            temp_v1_5 = *var_a2;
                            /* The byte is used as a signed word by dispatch. */
                            MATCH_ASM("" : "=r"(temp_v1_5) : "0"(temp_v1_5));
                            if (temp_v1_5 == 0x14) goto token20;
                            if (temp_v1_5 < 0x15) {
                                if (temp_v1_5 == 0) goto token0;
                                /* Preserve this actual selector at the join. */
                                MATCH_VOLATILE("" : : "r"(temp_v1_5));
                                var_a1 = PTR_ADD(var_a1, 8);
                                goto block_65;
                            }
                            {
                                register u32 token21Code REG_BIND("$2") = 0x15;
                                MATCH_ASM("" : "=r"(token21Code) : "0"(token21Code));
                                if (temp_v1_5 == token21Code) goto token21;
                            }
                            var_a1 = PTR_ADD(var_a1, 8);
                            goto block_65;
token0:
                            *var_s1 = 0xFF;
                            var_a2 = PTR_ADD(var_a2, 1);
                            goto block_64;
token20:
                            /* Retain the actual selected byte at this join. */
                            MATCH_ASM("" : "=r"(temp_v1_5) : "0"(temp_v1_5));
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_4 = 0x14;
                            goto token_store;
token21:
                            var_a2 = PTR_ADD(var_a2, 1);
                            var_v0_4 = 0x15;
token_store:
                            MATCH_VOLATILE("" : : "r"(var_v0_4));
                            *var_s1 = var_v0_4;
                            var_a1[-2] = 0x10;
                            var_a1[0] = *var_a2;
                            goto block_64;
                        }
                    }
                    goto block_41;
block_64:
                    var_a1 = PTR_ADD(var_a1, 8);
block_65:
                    var_s1 = PTR_ADD(var_s1, 8);
block_66:
                    var_a2 = PTR_ADD(var_a2, 1);
block_41:
                    var_s0 = 0;
                } while (var_t3 != 0);
                /* Retain the initialized termination flag at the parse join. */
                MATCH_VOLATILE("" : "=r"(var_t3) : "0"(var_t3));
                var_s1 = D_801D7DB8;
                var_s5 = 0;
                var_s2 = 0;
                var_s4_2 = 0;
                var_s3_2 = var_s1;
                do {
                    temp_v1_6 = var_s3_2[0];
                    switch (temp_v1_6) {            /* switch 2 */
                    case 2:                         /* switch 2 */
                    case 3:                         /* switch 2 */
                    case 4:                         /* switch 2 */
                    case 8:                         /* switch 2 */
                    case 9:                         /* switch 2 */
                    case 10:                        /* switch 2 */
                    case 20:                        /* switch 2 */
                    case 21:                        /* switch 2 */
                        var_s0 = S32W((u32)var_s0 + (u32)(var_s3_2[1]));
                        if ((s32) (*(u16 *)(var_s6 - 4)) < var_s0) {
                            var_a1_2 = 0;

                            if (var_s5 >= 2) {
                                        /* The initialized cursor participates in the address calculation. */
                                        MATCH_ASM("" : "=r"(var_a1_2) : "0"(var_a1_2));
                                temp_v1_7 = S32W((u32)var_s5 - 1U);
                                var_a3_2 = 0;
                                if (temp_v1_7 > 0) {
                                    var_v0_5 = S32W((u32)var_s2 + (u32)var_a1_2);
                                    do {
                                        {
                                            register u32 entryWidth REG_BIND("$2") = PTR_ADD(var_s1, (u32)var_v0_5 * 8U)[1];
                                            /* Retain the loaded width before advancing the actual count. */
                                            MATCH_VOLATILE("" : : "r"(entryWidth));
                                            var_a1_2 = S32W((u32)var_a1_2 + (u32)(1));
                                            var_a3_2 = S32W((u32)var_a3_2 + entryWidth);
                                        }
                                        {
                                            register u32 more REG_BIND("$2") = var_a1_2 < temp_v1_7;
                                            /* Actual native width-sum loop predicate. */
                                            MATCH_ASM("" : "=r"(more) : "0"(more));
                                            if (!more) break;
                                            var_v0_5 = S32W((u32)var_s2 + (u32)var_a1_2);
                                        }
                                    } while (1);
                                }
                                if (sp28 == 0) {
                                    {
                                        register u32 maxWidth REG_BIND("$2") = *(u16 *)(var_s6 - 4);
                                        /* Width is the actual descriptor halfword. */
                                        MATCH_ASM("" : "=r"(maxWidth) : "0"(maxWidth));
                                        temp_a2 = S32W(maxWidth - (u32)var_a3_2);
                                    }
                                                                        if (temp_a2 < 0) {
                                        {
                                            register u32 zero REG_BIND("$6") = 0;
                                            /* Preserve the actual clamped zero before decrement. */
                                            MATCH_ASM("" : "=r"(zero) : "0"(zero));
                                            var_a2_2 = S32W(zero - 1U);
                                        }
                                    } else {
                                        var_a2_2 = S32W((u32)temp_a2 - 1U);
                                    }
                                    var_a1_3 = 0;

                                    if (var_a2_2 != -1) {
                                        register s32 limit REG_BIND("$8") = S32W((u32)var_s5 - 2U);
                                        register s32 sentinel REG_BIND("$9") = -1;
                                        /* Real loop limit and termination value; retain both across the loop. */
                                        MATCH_ASM("" : "=r"(limit), "=r"(sentinel) : "0"(limit), "1"(sentinel));
                                        /* The initialized cursor participates in the address calculation. */
                                        MATCH_ASM("" : "=r"(var_a1_3) : "0"(var_a1_3));
                                        var_v0_6 = S32W((u32)var_s2 + (u32)var_a1_3);
                                        do {
                                            {
                                                register u32 offset REG_BIND("$2") = (u32)var_v0_6 * 8U;
                                                /* Retain the real scaled token offset. */
                                                MATCH_ASM("" : "=r"(offset) : "0"(offset));
                                                temp_a0_2 = (u8 *)(offset + (u32)var_s1);
                                            }
                                            if (temp_a0_2[0] == 1) {
                                                temp_v1_8 = temp_a0_2[1];
                                                if (temp_v1_8 < 0xAU) {
                                                    temp_a0_2[1] = (u8) (temp_v1_8 + 1);
                                                }
                                            }
                                            var_a1_3 = S32W((u32)var_a1_3 + (u32)(1));
                                            if (limit < var_a1_3) {
                                                var_a1_3 = 0;
                                            }
                                            var_a2_2 = S32W((u32)var_a2_2 - 1U);
                                            var_v0_6 = S32W((u32)var_s2 + (u32)var_a1_3);
                                        } while (var_a2_2 != sentinel);
                                    }
                                }
                                /* Keep the measured count across the justification test. */
                                MATCH_VOLATILE("" : : "r"(var_s5));
                                {
                                    register s32 yArg REG_BIND("$5");
                                    register u32 offset REG_BIND("$6");
                                    register u8 *tokenArg REG_BIND("$6");
                                    register u8 *descriptorArg REG_BIND("$4");
                                    register s32 count REG_BIND("$2");
                                    yArg = var_s7;
                                    offset = (u32)var_s2 * 8U;
                                    MATCH_ASM("" : "=r"(offset) : "0"(offset));
                                    tokenArg = PTR_ADD(var_s1, offset);
                                    descriptorArg = sp20;
                                    /* These are the four real call operands, before the count. */
                                    MATCH_VOLATILE("" : : "r"(yArg), "r"(tokenArg), "r"(descriptorArg));
                                    count = S32W((u32)var_s5 - 1U);
                                    MATCH_ASM("" : "=r"(count) : "0"(count));
                                    func_80197C78(descriptorArg, yArg, tokenArg, var_a3_2, count);
                                }
                                var_s5 = 1;
                                var_s2 = var_s4_2;
                                {
                                    register s32 nextY REG_BIND("$2") = S32W((u32)var_s7 + 14U);
                                    register s32 lineStep REG_BIND("$3") = *(s8 *)var_s6;
                                    var_s0 = (s32)var_s3_2[1];
                                    /* Preserve actual post-call reads and y intermediate. */
                                    MATCH_ASM("" : "=r"(nextY) : "0"(nextY), "r"(lineStep), "r"(var_s0));
                                    var_s7 = S32W((u32)nextY + (u32)lineStep);
                                }
                            }
                        } else {
                            goto block_104;
                        }
                        break;
                    case 1:                         /* switch 2 */
                        var_s0 = S32W((u32)var_s0 + (u32)(var_s3_2[1]));
                        var_a1_4 = 0;

                        if ((s32) (*(u16 *)(var_s6 - 4)) < var_s0) {
                            var_a3_3 = 0;
                            if (var_s5 > 0) {
                                        /* The initialized cursor participates in the address calculation. */
                                        MATCH_ASM("" : "=r"(var_a1_4) : "0"(var_a1_4));
                                var_v0_7 = S32W((u32)var_s2 + (u32)var_a1_4);
                                do {
                                    {
                                        register u32 entryWidth REG_BIND("$2") = PTR_ADD(var_s1, (u32)var_v0_7 * 8U)[1];
                                        /* Retain the loaded width before advancing the actual count. */
                                        MATCH_VOLATILE("" : : "r"(entryWidth));
                                        var_a1_4 = S32W((u32)var_a1_4 + (u32)(1));
                                        var_a3_3 = S32W((u32)var_a3_3 + entryWidth);
                                    }
                                    {
                                        register u32 more REG_BIND("$2") = var_a1_4 < var_s5;
                                        /* Actual native width-sum loop predicate. */
                                        MATCH_ASM("" : "=r"(more) : "0"(more));
                                        if (!more) break;
                                        var_v0_7 = S32W((u32)var_s2 + (u32)var_a1_4);
                                    }
                                } while (1);
                            }
                            if (sp28 == 0) {
                                {
                                        register u32 maxWidth REG_BIND("$2") = *(u16 *)(var_s6 - 4);
                                        /* Width is the actual descriptor halfword. */
                                        MATCH_ASM("" : "=r"(maxWidth) : "0"(maxWidth));
                                        temp_a2_2 = S32W(maxWidth - (u32)var_a3_3);
                                    }
                                                                if (temp_a2_2 < 0) {
                                    {
                                            register u32 zero REG_BIND("$6") = 0;
                                            /* Preserve the actual clamped zero before decrement. */
                                            MATCH_ASM("" : "=r"(zero) : "0"(zero));
                                            var_a2_3 = S32W(zero - 1U);
                                        }
                                } else {
                                    var_a2_3 = S32W((u32)temp_a2_2 - 1U);
                                }
                                var_a1_5 = 0;

                                if (var_a2_3 != -1) {
                                    register s32 limit REG_BIND("$8") = S32W((u32)var_s5 - 1U);
                                    register s32 sentinel REG_BIND("$9") = -1;
                                    /* Real loop limit and termination value; retain both across the loop. */
                                    MATCH_ASM("" : "=r"(limit), "=r"(sentinel) : "0"(limit), "1"(sentinel));
                                        /* The initialized cursor participates in the address calculation. */
                                        MATCH_ASM("" : "=r"(var_a1_5) : "0"(var_a1_5));
                                    var_v0_8 = S32W((u32)var_s2 + (u32)var_a1_5);
                                    do {
                                        {
                                                register u32 offset REG_BIND("$2") = (u32)var_v0_8 * 8U;
                                                /* Retain the real scaled token offset. */
                                                MATCH_ASM("" : "=r"(offset) : "0"(offset));
                                                temp_a0_3 = (u8 *)(offset + (u32)var_s1);
                                            }
                                        if (temp_a0_3[0] == 1) {
                                            temp_v1_9 = temp_a0_3[1];
                                            if (temp_v1_9 < 0xAU) {
                                                temp_a0_3[1] = (u8) (temp_v1_9 + 1);
                                            }
                                        }
                                        var_a1_5 = S32W((u32)var_a1_5 + (u32)(1));
                                        if (limit < var_a1_5) {
                                            var_a1_5 = 0;
                                        }
                                        var_a2_3 = S32W((u32)var_a2_3 - 1U);
                                        var_v0_8 = S32W((u32)var_s2 + (u32)var_a1_5);
                                    } while (var_a2_3 != sentinel);
                                }
                            }
                            MATCH_VOLATILE("" : : "r"(var_s5));
                            {
                                register u32 recordOffset REG_BIND("$6");
                                sharedY = var_s7;
                                recordOffset = (u32)var_s2 * 8U;
                                sharedDesc = sp20;
                                /* These are the real shared callback operands. */
                                MATCH_ASM("" : "=r"(recordOffset) : "0"(recordOffset), "r"(sharedY), "r"(sharedDesc));
                                var_a2_4 = PTR_ADD(var_s1, recordOffset);
                            }
                            goto block_106;
                        } else {
                            goto block_104;
                        }
                        break;
block_104:
                        var_s5 = S32W((u32)var_s5 + 1U);
                        goto switch_tail;
                    case 5:                         /* switch 2 */
                        {
                                register u32 recordOffset REG_BIND("$6");
                                sharedY = var_s7;
                                recordOffset = (u32)var_s2 * 8U;
                                MATCH_ASM("" : "=r"(recordOffset) : "0"(recordOffset));
                                var_a2_4 = PTR_ADD(var_s1, recordOffset);
                                sharedDesc = sp20;
                            }
                        var_a3_3 = var_s0;
block_106:
                            func_80197C78(sharedDesc, sharedY, var_a2_4, var_a3_3, var_s5);
                            var_s0 = 0;
                            var_s5 = 0;
                            var_s2 = S32W((u32)var_s4_2 + 1U);
                            {
                                register s32 nextY REG_BIND("$2");
                                register s32 lineStep REG_BIND("$3") = *(s8 *)var_s6;
                                /* Preserve the actual line-step read before the y increment. */
                                MATCH_ASM("" : : "r"(lineStep));
                                nextY = S32W((u32)var_s7 + 14U);
                                MATCH_ASM("" : "=r"(nextY) : "0"(nextY), "r"(lineStep));
                                var_s7 = S32W((u32)nextY + (u32)lineStep);
                            }
                        break;
                    case 6:                         /* switch 2 */
                        func_80197C78(sp20, var_s7, PTR_ADD(var_s1, (u32)var_s2 * 8U), var_s0, var_s5);
                        var_s0 = 0;
                        var_s5 = 0;
                        var_s2 = S32W((u32)var_s4_2 + 1U);
                        var_s7 = S32W((u32)var_s7 + (u32)(*(s8 *)(var_s3_2 + 3)));
                        break;
                    case 0:                         /* switch 2 */
                        func_80197C78(sp20, var_s7, PTR_ADD(var_s1, (u32)var_s2 * 8U), var_s0, var_s5);
                        break;
                    }
switch_tail:
                    temp_v0 = var_s3_2[0];
                    var_s3_2 = PTR_ADD(var_s3_2, 8);
                    var_s4_2 = S32W((u32)var_s4_2 + (u32)(1));
                } while (temp_v0 != 0);
            } else {
                (*(s16 *)(scratch + 0x176)) = 0;
                (*(s16 *)(scratch + 0x174)) = 0;
                (*(s16 *)(scratch + 0x17A)) = 0x1000;
                (*(s16 *)(scratch + 0x178)) = 0x1000;
                (*(u32 *)(scratch + 0x17C)) = 0;
                var_s5_2 = 0;
                if (var_s6[1] == 0xC) {
                    register u32 mode REG_BIND("$5") = 0xC;
                    register u32 expectedMode REG_BIND("$4") = 0xC;
                    /* The native scan retains and compares these two real mode words. */
                    MATCH_ASM("" : "=r"(mode), "=r"(expectedMode) : "0"(mode), "1"(expectedMode));
                    do {
                        temp_v0_2 = *var_s4;
                        /* Retain the actual loaded word before its byte copy. */
                        MATCH_ASM("" : "=r"(temp_v0_2) : "0"(temp_v0_2));
                        {
                            MATCH_VOLATILE("" : : "r"(valueSlash), "r"(temp_v0_2));
                            temp_v1_10 = temp_v0_2 & 0xFF;
                            temp_v0_2 -= 9U;
                            if (temp_v1_10 == valueSlash) goto block_120;
                        }
                        {
                            if ((temp_v0_2 < 2U) || temp_v1_10 == valueSpace) {
                                var_s4 = PTR_ADD(var_s4, 1);
                            } else {
                                var_s4 = PTR_ADD(var_s4, 2);
                                var_s5_2 = S32W((u32)var_s5_2 + 1U);
                            }
                        }
                    } while (mode == expectedMode);
                }
block_119:
                if (*var_s4 == valueSlash) {
block_120:
                    var_s4 = PTR_ADD(var_s4, 1);
                }
                {
                register u32 initialAlign REG_BIND("$2") = var_s6[-2];
                MATCH_ASM("" : "=r"(initialAlign) : "0"(initialAlign));
                if (initialAlign == valueThree) {
                    var_v0_9 = var_s5_2 < 0x3A;
                    MATCH_VOLATILE("" : : "r"(var_v0_9));
                    var_a0_2 = var_s4;
                    var_a1_6 = 0;
                    temp_v1_11 = *var_s4;
                    var_a2_5 = 0;
                    if (temp_v1_11 == 0xA) goto initial_measure_done;
                    if (temp_v1_11 == 0) goto initial_measure_done;
                    if (temp_v1_11 == valueSlash) goto initial_measure_done;
                    {
                        register u32 tabGuard REG_BIND("$2") = 9;
                        MATCH_ASM("" : "=r"(tabGuard) : "0"(tabGuard));
                        if (temp_v1_11 == tabGuard) goto initial_measure_done;
                    }
                        {
                            register u32 tab REG_BIND("$3") = 9;
                            register u32 verticalTab REG_BIND("$9") = 11;
                            register u32 newline REG_BIND("$8") = valueNewline;
                            register u32 slash REG_BIND("$7") = 0x5C;
                            MATCH_ASM("" : "=r"(tab), "=r"(verticalTab), "=r"(newline), "=r"(slash) : "0"(tab), "1"(verticalTab), "2"(newline), "3"(slash));
loop_127:
                        /* Native rereads the text byte even on the first pass. */
                        temp_v0_3 = *(volatile u8 *)var_a0_2;
                        if (temp_v0_3 != verticalTab) {
                            if (temp_v0_3 == valueSpace) {
                                var_a1_6 = S32W((u32)var_a1_6 + (u32)(1));
                                var_a0_2 = PTR_ADD(var_a0_2, 1);
                            } else {
                                var_a1_6 = S32W((u32)var_a1_6 + (u32)(2));
                                var_a0_2 = PTR_ADD(var_a0_2, 2);
                            }
                            temp_v0_4 = *var_a0_2;
                            var_a2_5 = S32W((u32)var_a2_5 + (u32)(1));
                            if ((temp_v0_4 != newline) && (temp_v0_4 != 0) && (temp_v0_4 != slash) && (temp_v0_4 != tab)) {
                                goto loop_127;
                            }
                        }
                        }
initial_measure_done:
                    ;
                    {
                        register s32 spacing REG_BIND("$3");
                        register u32 count REG_BIND("$2");
                        s32 spacingWidth;
                        register u32 byteCount REG_BIND("$3");
                        var_a2_5 = S32W((u32)var_a2_5 - 1U);
                        MATCH_VOLATILE("" : : "r"(var_a2_5));
                        spacing = *(s8 *)(var_s6 - 1);
                        MATCH_ASM("" : "=r"(spacing) : "0"(spacing));
                        count = (u32)var_a2_5 & 0xFF;
                        MATCH_ASM("" : "=r"(count), "=r"(spacing) : "0"(count), "1"(spacing));
                        spacingWidth = (s32)count * spacing;
                        byteCount = (u32)var_a1_6 & 0xFF;
                        MATCH_ASM("" : "=r"(byteCount) : "0"(byteCount));
                        temp_v1_12 = HALF_SHIFT(*(u16 *)(var_s6 - 4) - (byteCount * 6U + (u32)spacingWidth));
                    }
                    var_a0_3 = temp_v1_12;
                    if (temp_v1_12 < 0) {
                        var_a0_3 = 0;
                    }
                    {
                        register u32 startX REG_BIND("$2") = *(u16 *)(var_s6 - 8);
                        /* The actual position and clamped offset feed the result. */
                        MATCH_ASM("" : "=r"(startX), "=r"(var_a0_3) : "0"(startX), "1"(var_a0_3));
                        var_s3 = HALF_SIGN(startX + (u32)var_a0_3);
                    }
                    var_v0_9 = var_s5_2 < 0x3A;
                } else {
                    var_v0_9 = var_s5_2 < 0x3A;
                }
                }
                if (var_v0_9 != 0) {
                    register u32 vertical REG_BIND("$17") = 11;
                    /* The real vertical-tab code is used by measurement loops. */
                    MATCH_ASM("" : "=r"(vertical) : "0"(vertical));
loop_140:
                    temp_v1_13 = var_s4[0];
                    /* Keep the real loaded control byte in its native word view. */
                    MATCH_ASM("" : "=r"(temp_v1_13) : "0"(temp_v1_13));
                    if ((temp_v1_13 != 0) && (temp_v1_13 != valueSlash)) {
                        if (temp_v1_13 != valueSpace) {
                            if ((s32) temp_v1_13 < 0x21) {
                                var_v0_10 = var_s5_2 < 0x3A;
                                if (temp_v1_13 == 9) goto control_end;
                                if (temp_v1_13 < 9) goto glyph_path;
                                if (temp_v1_13 == valueNewline) goto newline_control;
                                verticalY = S32W((u32)var_s7 + 8U);
                                if (temp_v1_13 == vertical) goto vertical_control;
                                goto glyph_path;
newline_control:
                                    {
                                        register u32 nextCursor REG_BIND("$20") = (u32)var_s4 + 1U;
                                        /* Keep the actual advanced text cursor in its native register. */
                                        MATCH_ASM("" : "=r"(nextCursor) : "0"(nextCursor));
                                        var_s4 = (u8 *)nextCursor;
                                    }
                                    {
                                        register s32 nextY REG_BIND("$2") = S32W((u32)var_s7 + 0x10U);
                                        register s32 lineStep REG_BIND("$3");
                                        centerMode = valueThree;
                                        var_s3 = *(s16 *)(var_s6 - 8);
                                        MATCH_VOLATILE("" : : "r"(var_s3), "r"(nextY), "r"(centerMode) : "memory");
                                        lineStep = *(s8 *)var_s6;
                                        alignMode = var_s6[-2];
                                        MATCH_ASM("" : "=r"(nextY) : "0"(nextY), "r"(centerMode), "r"(lineStep), "r"(alignMode));
                                        var_s7 = S32W((u32)nextY + (u32)lineStep);
                                    }
                                    if (alignMode == centerMode) {
                                        var_a0_4 = var_s4;
                                        var_a1_7 = 0;
                                        temp_v1_14 = *var_s4;
                                        var_v0_11 = 0;
                                        if (temp_v1_14 != valueNewline && temp_v1_14 != 0 && temp_v1_14 != valueSlash && temp_v1_14 != 9) {
                                            register u32 newline REG_BIND("$8") = valueNewline;
                                            register u32 slash REG_BIND("$7") = 0x5C;
                                            register u32 tab REG_BIND("$6") = 9;
                                            /* These are the native scan terminators. */
                                            MATCH_ASM("" : "=r"(newline), "=r"(slash), "=r"(tab) : "0"(newline), "1"(slash), "2"(tab));
                                            MATCH_VOLATILE("" : : "r"(temp_v1_14));
loop_newline_measure:
                                            temp_v1_15 = *(volatile u8 *)var_a0_4;
                                            if (temp_v1_15 != vertical) {
                                                if (temp_v1_15 == valueSpace) { var_a1_7 = S32W((u32)var_a1_7 + 1U); var_a0_4 = PTR_ADD(var_a0_4, 1); }
                                                else { var_a1_7 = S32W((u32)var_a1_7 + 2U); var_a0_4 = PTR_ADD(var_a0_4, 2); }
                                                temp_v1_16 = *var_a0_4;
                                                var_v0_11 = S32W((u32)var_v0_11 + 1U);
                                                if (temp_v1_16 != newline && temp_v1_16 != 0 && temp_v1_16 != slash && temp_v1_16 != tab) goto loop_newline_measure;
                                            }
                                        }
                                        goto block_178;
                                    }
                                    goto block_216;
vertical_control:
                                    {
                                        register u32 nextCursor REG_BIND("$20") = (u32)var_s4 + 1U;
                                        /* Keep the actual advanced text cursor in its native register. */
                                        MATCH_ASM("" : "=r"(nextCursor) : "0"(nextCursor));
                                        var_s4 = (u8 *)nextCursor;
                                    }
                                    {
                                        register s32 nextY REG_BIND("$2") = verticalY;
                                        register s32 lineStep REG_BIND("$3");
                                        centerMode = valueThree;
                                        var_s3 = *(s16 *)(var_s6 - 8);
                                        MATCH_VOLATILE("" : : "r"(var_s3), "r"(nextY), "r"(centerMode) : "memory");
                                        lineStep = *(s8 *)var_s6;
                                        alignMode = var_s6[-2];
                                        MATCH_ASM("" : "=r"(nextY) : "0"(nextY), "r"(centerMode), "r"(lineStep), "r"(alignMode));
                                        var_s7 = S32W((u32)nextY + (u32)lineStep);
                                    }
                                    if (alignMode == centerMode) {
                                        var_a0_6 = var_s4;
                                        var_a1_7 = 0;
                                        temp_v1_18 = *var_s4;
                                        var_v0_11 = 0;
                                        if ((temp_v1_18 != valueNewline) && (temp_v1_18 != 0) && (temp_v1_18 != valueSlash) && (temp_v1_18 != 9)) {
                                            register u32 newline REG_BIND("$8") = valueNewline;
                                            register u32 slash REG_BIND("$7") = 0x5C;
                                            register u32 tab REG_BIND("$6") = 9;
                                            /* Real terminators stay live for this native scan. */
                                            MATCH_ASM("" : "=r"(newline), "=r"(slash), "=r"(tab) : "0"(newline), "1"(slash), "2"(tab));
                                            MATCH_VOLATILE("" : : "r"(temp_v1_18));
loop_170:
                                            temp_v1_19 = *(volatile u8 *)var_a0_6;
                                            if (temp_v1_19 != vertical) {
                                                if (temp_v1_19 == valueSpace) {
                                                    var_a1_7 = S32W((u32)var_a1_7 + (u32)(1));
                                                    var_a0_6 = PTR_ADD(var_a0_6, 1);
                                                } else {
                                                    var_a1_7 = S32W((u32)var_a1_7 + (u32)(2));
                                                    var_a0_6 = PTR_ADD(var_a0_6, 2);
                                                }
                                                temp_v1_20 = *var_a0_6;
                                                var_v0_11 = S32W((u32)var_v0_11 + (u32)(1));
                                                if ((temp_v1_20 != newline) && (temp_v1_20 != 0) && (temp_v1_20 != slash) && (temp_v1_20 != tab)) {
                                                    goto loop_170;
                                                }
                                            }
                                        }
                                        goto block_178;
                                    }
                                    goto block_216;
block_178:
                                        {
                                            register s32 spacing REG_BIND("$3");
                                            register u32 byteCount REG_BIND("$3");
                                            s32 spacingWidth;
                                            var_v0_12 = S32W((u32)var_v0_11 - 1U);
                                            MATCH_VOLATILE("" : : "r"(var_v0_12));
                                            spacing = *(s8 *)(var_s6 - 1);
                                            MATCH_ASM("" : "=r"(spacing) : "0"(spacing));
                                            var_v0_12 = (u32)var_v0_12 & 0xFF;
                                            spacingWidth = var_v0_12 * spacing;
                                            byteCount = (u32)var_a1_7 & 0xFF;
                                            MATCH_ASM("" : "=r"(byteCount) : "0"(byteCount));
                                            temp_v1_17 = HALF_SHIFT(*(u16 *)(var_s6 - 4) - (byteCount * 6U + (u32)spacingWidth));
                                        }
                                        var_a0_5 = temp_v1_17;
                                        if (temp_v1_17 < 0) {
                                            var_a0_5 = 0;
                                        }
                                        {
                                            register u32 startX REG_BIND("$2") = *(u16 *)(var_s6 - 8);
                                            MATCH_ASM("" : "=r"(startX), "=r"(var_a0_5) : "0"(startX), "1"(var_a0_5));
                                            var_s3 = HALF_SIGN(startX + (u32)var_a0_5);
                                        }
                                    goto block_216;
control_end:
                                ;
                            } else {
                                goto glyph_path;
space_control:
                                var_s3 = S32W((u32)var_s3 + 6U);
                                var_s4 = PTR_ADD(var_s4, 1);
                                goto block_216;
glyph_path:
                                temp_v1_21 = (var_s4[0] << 8) | var_s4[1];
                                if ((u32) (temp_v1_21 + 0xFFFF7E82) < 0x28U) {
                                    if (temp_v1_21 == 0x819B) goto special80;
                                    if (temp_v1_21 > 0x819B) goto special_high;
                                    var_s2_2 = 0x81;
                                    if (temp_v1_21 == 0x817E) goto special_submit;
                                    MATCH_VOLATILE("" : : "r"(temp_v1_21));
                                    var_s2_2 = 0;
                                    goto special_submit;
special_high:
                                    if (temp_v1_21 == 0x81A0) goto special83;
                                    {
                                        register u32 selector = 0x81A2;
                                        MATCH_ASM("" : "=r"(selector) : "0"(selector));
                                        var_s2_2 = 0x82;
                                        if (temp_v1_21 == selector) goto special_submit;
                                    }
                                    MATCH_VOLATILE("" : : "r"(temp_v1_21));
                                    var_s2_2 = 0;
                                    goto special_submit;
special80:
                                    var_s2_2 = 0x80;
                                    goto special_submit;
special83:
                                    var_s2_2 = 0x83;
special_submit:
                                    func_801975B0(var_s2_2, var_s3, var_s7, 0);
                                    {
                                    register void *packet REG_BIND("$4") = (void *)(scratch + 0x15C);
                                    MATCH_ASM("" : "=r"(packet) : "0"(packet));
                                    var_s3 = S32W((u32)var_s3 + 0x10U);
                                    var_s4 = PTR_ADD(var_s4, 2);
                                    (*(u8 *)(scratch + 0x170)) = 0x80;
                                    (*(u8 *)(scratch + 0x171)) = 0x80;
                                    (*(u8 *)(scratch + 0x172)) = 0x80;
                                    func_800B3FB8(packet, ((*(u8 *)(scratch + 0x29D)) * 0x14) + D_800F1018, *(u16 *)sp20);
                                    }
                                } else {
                                    (*(s16 *)(scratch + 0x168)) = 0x17;
                                    (*(s16 *)(scratch + 0x164)) = 0xC;
                                    (*(s16 *)(scratch + 0x166)) = 0x10;
                                    (*(s16 *)(scratch + 0x160)) = var_s3;
                                    (*(s16 *)(scratch + 0x162)) = var_s7;
                                    (*(u32 *)(scratch + 0x15C)) = 0;
                                    (*(u8 *)(scratch + 0x170)) = 0x80;
                                    (*(u8 *)(scratch + 0x171)) = 0x78;
                                    (*(u8 *)(scratch + 0x172)) = 0x78;
                                    (*(s16 *)(scratch + 0x16C)) = D_8010786E;
                                    (*(s16 *)(scratch + 0x16E)) = D_8010786C;
                                    {
                                        register s32 tileRow REG_BIND("$4") = var_s5_2 / 21;
                                        register s32 tileColumn REG_BIND("$3") = (var_s5_2 % 21) * 12;
                                        /* Actual tile coordinates, prior to byte narrowing. */
                                        MATCH_ASM("" : "=r"(tileRow), "=r"(tileColumn) : "0"(tileRow), "1"(tileColumn));
                                        (*(u8 *)(scratch + 0x16A)) = (u8)tileColumn;
                                        (*(u8 *)(scratch + 0x16B)) = (u8)(tileRow * 16 - 128);
                                    }
                                    func_801962E4((u32 *)(scratch + 0x15C), *(u16 *)sp20);
                                    (*(u32 *)(scratch + 0x15C)) = 0;
                                    (*(u8 *)(scratch + 0x170)) = 0;
                                    (*(u8 *)(scratch + 0x171)) = 0;
                                    (*(u8 *)(scratch + 0x172)) = 0;
                                    (*(s16 *)(scratch + 0x162)) = (u16) (*(s16 *)(scratch + 0x162)) + 1;
                                    var_s3 = S32W((u32)var_s3 + 0xCU);
                                    func_801962E4((u32 *)(scratch + 0x15C), *(u16 *)sp20);
                                    var_s4 = PTR_ADD(var_s4, 2);
                                    (*(s16 *)(scratch + 0x162)) = (u16) (*(s16 *)(scratch + 0x162)) - 1;
                                }
                                temp_a0_4 = (*(s16 *)(var_s6 - 8));
                                var_s3 = S32W((u32)var_s3 + (u32)(*(s8 *)(var_s6 - 1)));
                                var_s5_2 = S32W((u32)var_s5_2 + (u32)(1));
                                if ((s32) (*(u16 *)(var_s6 - 4)) < S32W((u32)var_s3 - (u32)temp_a0_4 + 0xCU)) {
                                    register u32 glyphAlignment REG_BIND("$2") = var_s6[-2];
                                    MATCH_ASM("" : "=r"(glyphAlignment) : "0"(glyphAlignment));
                                    var_a1_8 = var_s4;
                                    if (glyphAlignment == valueThree) {
                                        var_a2_6 = 0;
                                        var_a0_7 = *var_a1_8;
                                        MATCH_ASM("" : "=r"(var_a0_7) : "0"(var_a0_7), "r"(valueNewline));
                                        temp_v1_22 = var_a0_7 & 0xFF;
                                        var_v0_13 = 0;
                                        if ((temp_v1_22 != valueNewline) && (temp_v1_22 != 0) && (temp_v1_22 != valueSlash) && (temp_v1_22 != 9)) {
                                            register u32 newline REG_BIND("$9") = valueNewline;
                                            register u32 slash REG_BIND("$8") = 0x5C;
                                            register u32 tab REG_BIND("$7") = 9;
                                            /* Real terminators and loaded text byte. */
                                            MATCH_ASM("" : "=r"(newline), "=r"(slash), "=r"(tab) : "0"(newline), "1"(slash), "2"(tab), "r"(var_a0_7));
loop_203:
                                            MATCH_ASM("" : "=r"(var_a0_7) : "0"(var_a0_7));
                                            temp_v1_23 = var_a0_7 & 0xFF;
                                            {
                                            if (temp_v1_23 != vertical) {
                                                if (temp_v1_23 == valueSpace) {
                                                    var_a2_6 = S32W((u32)var_a2_6 + (u32)(1));
                                                    var_a1_8 = PTR_ADD(var_a1_8, 1);
                                                } else {
                                                    var_a2_6 = S32W((u32)var_a2_6 + (u32)(2));
                                                    var_a1_8 = PTR_ADD(var_a1_8, 2);
                                                }
                                                var_a0_7 = *var_a1_8;
                                                MATCH_ASM("" : "=r"(var_a0_7) : "0"(var_a0_7));
                                                MATCH_VOLATILE("" : : "r"(var_a0_7));
                                                temp_v1_24 = var_a0_7 & 0xFF;
                                                var_v0_13 = S32W((u32)var_v0_13 + (u32)(1));
                                                if ((temp_v1_24 != newline) && (temp_v1_24 != 0) && (temp_v1_24 != slash) && (temp_v1_24 != tab)) {
                                                    goto loop_203;
                                                }
                                            }
                                            }
                                        }
                                        {
                                            register s32 spacing REG_BIND("$3");
                                            register u32 byteCount REG_BIND("$3");
                                            s32 spacingWidth;
                                            var_v0_13 = S32W((u32)var_v0_13 - 1U);
                                            MATCH_VOLATILE("" : : "r"(var_v0_13));
                                            spacing = *(s8 *)(var_s6 - 1);
                                            MATCH_ASM("" : "=r"(spacing) : "0"(spacing));
                                            var_v0_13 = (u32)var_v0_13 & 0xFF;
                                            spacingWidth = var_v0_13 * spacing;
                                            byteCount = (u32)var_a2_6 & 0xFF;
                                            MATCH_ASM("" : "=r"(byteCount) : "0"(byteCount));
                                            temp_v1_25 = HALF_SHIFT(*(u16 *)(var_s6 - 4) - (byteCount * 6U + (u32)spacingWidth));
                                        }
                                        var_a0_8 = temp_v1_25;
                                        if (temp_v1_25 < 0) {
                                            var_a0_8 = 0;
                                        }
                                        {
                                            register u32 startX REG_BIND("$2") = *(u16 *)(var_s6 - 8);
                                            MATCH_ASM("" : "=r"(startX), "=r"(var_a0_8) : "0"(startX), "1"(var_a0_8));
                                            var_s3 = HALF_SIGN(startX + (u32)var_a0_8);
                                        }
                                    } else {
                                        var_s3 = temp_a0_4;
                                    }
                                    {
                                        register s32 lineStep REG_BIND("$3") = *(s8 *)var_s6;
                                        register s32 nextY REG_BIND("$2") = S32W((u32)var_s7 + 0x10U);
                                        MATCH_ASM("" : "=r"(nextY) : "0"(nextY), "r"(lineStep));
                                        var_s7 = S32W((u32)nextY + (u32)lineStep);
                                    }
                                }
                                goto block_216;
                            }
                        } else {
                            goto space_control;
block_216:
                            var_v0_10 = var_s5_2 < 0x3A;
                        }
                        if (var_v0_10 != 0) {
                            goto loop_140;
                        }
                    }
                }
            }
        }
        }
        temp_t4 = sp18 + 1;
        sp18 = temp_t4;
        MATCH_VOLATILE("" : : "r"(temp_t4));
        sp20 = PTR_ADD(sp20, 0x18);
        MATCH_VOLATILE("" : : "r"(sp20));
        MATCH_VOLATILE("" : : "r"(sp18));
        if (sp18 >= 0x20) break;
        var_s6 = PTR_ADD(var_s6, 0x18);
    } while (1);
}
