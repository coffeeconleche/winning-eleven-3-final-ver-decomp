#include "common.h"

/* The reference build removes the measured empty register/ordering hints.
 * Both views name the same two existing state bytes; no storage is added. */
#ifdef WE3_FUNC_801D123C_REFERENCE
/* Convert a PS1 halfword to its signed value without an out-of-range cast. */
static __inline__ s32 reference_signed_half(u16 value) {
    return (s32)(value & 0x7FFFU) - (s32)(value & 0x8000U);
}
#define SIGNED_HALF(x) reference_signed_half(x)
#define func_801D123C func_801D123C_reference
#define MATCH_REG(n)
#define MATCH_KEEP(x) ((void)0)
#define MATCH_KEEP_VOL(x) ((void)0)
#define MATCH_USE6(a,b,c,d,e,f) ((void)0)
#define MATCH_FENCE() ((void)0)
extern u8 D_801D5D6A[];
#define STATE D_801D5D6A[0]
#define TIMER D_801D5D6A[1]
extern void func_8018E538(void);
#define CALL_INIT(x) func_8018E538()
extern void func_801942E0(u8,u8 *,u16,u16,u16,u8,u8,u8,u8,u8,u16,u8);
#else
#define SIGNED_HALF(x) ((s16)(x))
#define MATCH_REG(n) __asm__(n)
#define MATCH_KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define MATCH_KEEP_VOL(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define MATCH_USE6(a,b,c,d,e,f) __asm__("" : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e), "r"(f))
#define MATCH_FENCE() __asm__ volatile("" : : : "memory")
extern u8 D_801D5D6A;
extern u8 timer_801D5D6B __asm__("D_801D5D6A+1");
#define STATE D_801D5D6A
#define TIMER timer_801D5D6B
/* The native call supplies zero although the recovered callee takes no args. */
extern void func_8018E538(u32);
#define CALL_INIT(x) func_8018E538(x)
/* The native helper consumes the low byte/halfwords of these word arguments. */
extern void func_801942E0(s32,u8 *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
#endif

typedef struct { u16 halves[4]; u8 bytes[12]; } Fields20;
extern u8 D_800CA5DC, D_800CA5DD, D_800CA5DE, D_800FF748[], D_8010A5A8[];
extern u8 D_801D4299, D_801D5D68, D_801D8A40;
extern u8 D_801D8FA0, D_801D8FB8, D_801D92A3, D_801D92BF, D_801D94D0, D_801DA055;
extern s16 D_8010A5A4;
extern u8 *D_801D58C4[];
extern Fields20 D_801D8D78, D_801D8D90;
extern void func_800171C4(u32), func_800171FC(u32), func_800AB620(s32);
extern u32 func_8006EC80(u32);
extern void func_80192594(u32), func_801929B4(u32), func_801CFB84(void);
extern s32 func_80192608(u32), func_80192720(u32), func_801CD224(u32,u32), func_801CE010(u8,s32);
extern void func_801941E0(u8,u32,Fields20 *,u8,u16,u8);
extern s32 func_801C52E4(u32,s32,s32,u8 *,s32,s32);

s32 func_801D123C(s32 arg0) {
    register s32 temp_s1;
    s16 temp_v0_4;
    u8 **temp_s0;
    register s32 temp_v0 MATCH_REG("$16");
    register s32 var_s0 MATCH_REG("$16");
    s32 var_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 var_v0_2;

    register s32 mode MATCH_REG("$17") = arg0;
    register s32 var_s6 MATCH_REG("$22") = 0;
    register u8 *input MATCH_REG("$16") = D_8010A5A8;
    register u8 *base MATCH_REG("$19") = D_800FF748;
    register u8 *scratch MATCH_REG("$18") = (u8 *)0x1F800000;
    register Fields20 *left MATCH_REG("$20") = &D_801D8D78;
    Fields20 *right = &D_801D8D90;
    u32 state = STATE;
    if (state >= 10)
        goto return_result;

    switch (state) {
    case 0:
        if (D_800CA5DC != 0x31) {
            register u32 zero MATCH_REG("$4") = 0;
            MATCH_KEEP(zero);
            scratch[0x330] = 0;
            CALL_INIT(zero);
            func_80192594(0);
            func_801929B4(0);
            goto block_61;
        }
        if (D_801D4299 == 0) {
            func_80192594(0);
            func_801929B4(0);
        }
        STATE = (u8) (STATE + 1);
    case 1: {
        register u32 var_v0_3 MATCH_REG("$2");
        {
            register u32 current MATCH_REG("$2") = STATE;

            TIMER = 0U;
            D_801D5D68 = 0;
            scratch[0x2A2] = 0x89;
            STATE = current + 1;
            MATCH_FENCE();
        }
        {
            register u32 test MATCH_REG("$2") = (u8)mode;

            if (test) {
                func_801CFB84();
                if (base[0x8F13] == 0)
                    goto set_initial_nine;
                if (base[0x8F14] != 0)
                    goto initialized;
                goto set_initial_nine;
            }
            MATCH_KEEP_VOL(test);
        }
        temp_s1 = *(s16 *)(input + 0xC);
        if (temp_s1 == 0)
            goto set_initial_nine;
        if (temp_s1 != 1)
            goto initialized;
        MATCH_KEEP(temp_s1);
        temp_v0 = func_80192720(0);
        if (temp_v0 == -2)
            goto status_minus_two;
        if (temp_v0 < -1) {
            if (temp_v0 == -3)
                goto status_minus_three;
            goto set_initial_nine;
        }
        if (temp_v0 == 0)
            goto status_zero;
        if (temp_v0 == temp_s1)
            goto initialized;
        goto set_initial_nine;
status_zero:
        temp_v0_2 = TIMER + 1;
        TIMER = temp_v0_2;
        if (temp_v0_2 >= 0x78U)
            goto set_initial_nine;
        var_v0_3 = 1;
        goto set_initial_state;
status_minus_three:
        func_80192608(0);
        goto initialized;
status_minus_two:
        base[0x8F1E] = 0;
set_initial_nine:
        var_v0_3 = 9;
set_initial_state:
        STATE = var_v0_3;
initialized:
        var_v0 = var_s6;
        if (STATE == 2) {
            D_801DA055 = 0x18;
            D_801D94D0 = 0;
            scratch[0x330] = 0;
            left->halves[1] = 0x4E;
            left->halves[0] = 0;
            left->halves[2] = 8U;
            left->halves[3] = 2U;
            left->bytes[9] = 0x20;
            left->bytes[6] = 0x20;
            left->bytes[3] = 0x20;
            left->bytes[0] = 0x20;
            left->bytes[10] = 0x20;
            left->bytes[7] = 0x20;
            left->bytes[4] = 0x20;
            left->bytes[1] = 0x20;
            left->bytes[11] = 0x60;
            left->bytes[8] = 0x60;
            left->bytes[5] = 0x60;
            left->bytes[2] = 0x60;
            func_801941E0(0, 0, left, 0, 3, 1);
            right->halves[1] = 0;
            right->halves[0] = 0;
            right->halves[2] = 8U;
            right->halves[3] = 4U;
            right->bytes[0] = 0x20;
            right->bytes[1] = 0x20;
            right->bytes[2] = 0x60;
            func_801941E0(1, 0, right, 0, 3, 1);
            return var_s6;
        }
        return var_v0;
    }
    case 2:
        if ((u16) left->halves[2] < 0x140U) {
            u32 first = left->halves[2] + 0x4E;
            u32 second = right->halves[2];
            left->halves[2] = first;

            right->halves[2] = second + 0x32;
        } else if ((u16) left->halves[3] < 0x22U) {
            u32 first = left->halves[3] + 8;
            u32 second = right->halves[3];
            left->halves[3] = first;

            right->halves[3] = second + 0xC;
        } else {
            register u32 mode_case MATCH_REG("$2") = (u8)mode;

            var_s0 = 0x15;
            if (!mode_case) {
                var_s0 = 0x14;
            }
            {
                register s32 first MATCH_REG("$4") = 0;
                register s32 horizontal MATCH_REG("$6") = -0x9C;
                register s32 width MATCH_REG("$18") = 0x138;
                register s32 three MATCH_REG("$17") = 3;
                register s32 one MATCH_REG("$19") = 1;
                register u8 **table MATCH_REG("$2") = D_801D58C4;
                MATCH_USE6(first,horizontal,width,three,one,table);
                temp_s0 = table + var_s0;
                func_801942E0(first, *temp_s0, horizontal, 0x3E, width, 0, 0, 0, 0, three, 0, one);
                func_801942E0(1, *temp_s0, -0x9C, -0x12, width, three, 0, 4, 0, 0xC, 0, one);
            }
            TIMER = 0U;
            STATE = (u8) (STATE + 1);
            func_80192594(0);
            func_801929B4(0);
            do {
            } while (func_80192720(0) == 0);
        }
        goto block_69;
    case 3:
        temp_v0_3 = TIMER + 1;
        TIMER = temp_v0_3;
        if ((temp_v0_3 & 0xFF) == 0x30) {
            func_80192594(0);
            func_801929B4(0);
        }
        var_v0 = var_s6;
        if ((u8) TIMER >= 0x3DU) {
            TIMER = 0U;
            var_v0_2 = STATE + 1;
            goto block_62;
        }
        return var_v0;
    case 4: {
        register u32 mode_case MATCH_REG("$2") = (u8)mode;
        register u32 choice MATCH_REG("$2");
        register u32 result MATCH_REG("$3");
        register u32 zero MATCH_REG("$4");

        zero = 0;
        if (mode_case) {
            result = func_801CE010(zero, 0xFF) & 0xFF;
            if (result == 0)
                goto block_77;
            choice = 1;

            if (result != choice) {
                choice = 7;
                goto selection_failed;
            }
            result = D_801D5D68;
            choice = 2;

            if (result != choice)
                goto choose_default_0;
            choice = 0x1B;
            goto chosen_0;
choose_default_0:
            choice = 0x10;
chosen_0:

            D_801D8A40 = choice;
            MATCH_FENCE();
            D_801D5D68 = 0;
            var_v0_2 = STATE + 1;
            goto block_62;
        }

        result = func_801CD224(zero, 0xFF) & 0xFF;
        if (result == 0)
            goto block_77;
        choice = 1;

        if (result != choice) {
            choice = 7;
            goto selection_failed;
        }
        result = D_801D5D68;
        choice = 2;

        if (result != choice)
            goto choose_default_1;
        choice = 0x16;
        goto chosen_1;
choose_default_1:
        choice = 1;
chosen_1:

        D_801D8A40 = choice;
        MATCH_FENCE();
        D_801D5D68 = 0;
        var_v0_2 = STATE + 1;
        goto block_62;
selection_failed:
        STATE = choice;
        MATCH_FENCE();
        return var_s6;
    }
    default:
block_77:
        var_v0 = var_s6;
        return var_v0;
    case 5: {
        register u32 var_v0_6;
        if (func_801C52E4(1, SIGNED_HALF(right->halves[2]), SIGNED_HALF(right->halves[3]), D_801D58C4[D_801D8A40], -8, 0) & 0xFF) {
            register u32 selection = D_801D8A40;
            if (selection == 0x16 || selection == 0x1B) {
                var_v0_6 = 0x78;
            } else {
                var_v0_6 = 0x50;
            }

            TIMER = var_v0_6;
            goto block_61;
        }
        goto block_77;
    }
    case 6:
        TIMER = (u8) (TIMER - 1);
#ifdef WE3_FUNC_801D123C_REFERENCE
        {
            u32 raw_input = func_8006EC80(0);
            s32 signed_input = reference_signed_half((u16)raw_input);
            D_8010A5A4 = (s16)signed_input;
            if ((u32)signed_input & 0xFFFF0FFFU) {
                func_800AB620(0x528);
                TIMER = 0U;
            }
        }
#else
        temp_v0_4 = func_8006EC80(0);
        D_8010A5A4 = temp_v0_4;
        if (temp_v0_4 & 0xFFFF0FFF) {
            func_800AB620(0x528);
            TIMER = 0U;
        }
#endif
        var_v0 = var_s6;
        if (TIMER == 0) {
            goto block_61;
        }
        return var_v0;
block_61:
        var_v0_2 = STATE + 1;
block_62:
        STATE = var_v0_2;
        return var_s6;
    case 7:
        D_801D8FA0 = 0;
        D_801D8FB8 = 0;
        STATE = (u8) (STATE + 1);
        /* fallthrough */
    case 8:
        if ((u16) left->halves[2] >= 0x28U) {
            u32 first = left->halves[2] - 0x4E;
            u32 second = right->halves[2];

            left->halves[2] = first;
            right->halves[2] = second - 0x32;
        } else if ((u16) left->halves[3] >= 5U) {
            u32 first = left->halves[3] - 8;
            u32 second = right->halves[3];

            left->halves[3] = first;
            right->halves[3] = second - 0xC;
        } else {
            STATE = (u8) (STATE + 1);
        }
block_69:
        func_801941E0(0, 0, left, 0, 3, 1);
        func_801941E0(1, 0, right, 0, 3, 1);
        return var_s6;
    case 9:
        scratch[0x2A2] = 0;
        D_801D92A3 = 0;
        D_801D92BF = 0;
        TIMER = 0U;
        STATE = 0U;
        if (D_800CA5DC == 0x31) {
            register u32 pending;
            register u32 one MATCH_REG("$3") = 1;
            base[0xABDA] = 0U;
            pending = D_801D4299;

            scratch[0x29A] = one;
            if (pending != 0) {
                D_801D4299 = 0;
                scratch[0x29B] = 3;
            } else {
                scratch[0x330] = one;
                scratch[0x29B] = 0;
            }
        } else {
            func_800171C4(D_800CA5DC);
            func_800171FC(D_800CA5DD);
            {
                register u32 saved MATCH_REG("$3") = D_800CA5DE;

                scratch[0x330] = 1;
                base[0xABDA] = saved;
            }
        }
        D_800CA5DC = 0x31;
        var_s6 = 1;

        break;
    }
return_result:
    return var_s6;
}
