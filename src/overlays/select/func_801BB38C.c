#include "common.h"

/* SELECT state dispatcher. Numeric offsets are guest access views, not complete
 * native-host objects. Word call carriers retain measured CPU argument context;
 * the reference arm uses established narrow APIs and E538's actual void(void).
 * All empty constraints consume or transparently preserve initialized values.
 * They emit no instructions. See the source-bound ABI/access/lifetime proof. */
#ifdef __mips__
#define SELECT_REG(name) __asm__(name)
#else
#define SELECT_REG(name)
#endif
#define M2C_FIELD(p,t,o) (*(t)((u8 *)(p)+(o)))
#define SELECT_GUEST_ADDRESS(p,a,b) ((u8 *)(unsigned long)((u32)(unsigned long)(p) + (u32)(a) + (u32)(b)))

typedef struct {
    u16 halves[4];
    u8 bytes[12];
} SelectWindow20;

#ifdef __mips__
/* Matching-build word carriers; these are not complete original prototypes. */
s32 func_80017178(s32);
s32 func_800171C4(s32);
s32 func_800171FC(s32);
s32 func_80019B64(s32);
s32 func_8001DF74(s32, s32);
s32 func_8004FC54(s32);
s32 func_8006EC80(s32);
s32 func_8006F07C(s32);
s32 func_8006F0DC(s32, s32);
s32 func_8006FA84(s32, s32);
s32 func_800AB620(s32);
s32 func_8018E538(s32);
s32 func_8018E5EC(s32, s32, s32);
s32 func_8018EA8C(s32, s32);
s32 func_8018EAF4(s32, s32, s32);
s32 func_8018EC3C(s32, s32);
s32 func_801940EC(s32, s32, s16 *, s32, s32, s32);
s32 func_801A9C54();
void func_801AB290(s32);
s32 func_801AB6E8(s32);
s32 func_801ACE2C(s32);
s32 func_801AD7EC();
s32 func_801AE294(s32);
s32 func_801BC968();
s32 func_801BCBA8();
void func_801BCCD8(void);
u8 *func_801BCF80();
s32 func_801BD3F0();
s32 func_801BD6EC(s32);
s32 func_801BD8E8();
s32 func_801BE744();
s32 func_801BF35C();
s32 func_801BFB24();
#define SELECT_E538_CONTEXT(word) func_8018E538(word)
#define SELECT_WINDOW(a,b,c,d,e,f) func_801940EC(a,b,c,d,e,f)
#else
/* Established APIs where available; other declarations retain observed words. */
void func_80017178(u32);
void func_800171C4(u32);
void func_800171FC(u32);
s32 func_80019B64(s32);
void func_8001DF74(s32, s32);
void func_8004FC54(u32);
s32 func_8006EC80(s32);
s32 func_8006F07C(u32);
s32 func_8006F0DC(s32, s32);
s32 func_8006FA84(u32, u32);
s32 func_800AB620(s32);
void func_8018E538(void);
s32 func_8018E5EC(s32, s32, s32);
s32 func_8018EA8C(s32, u8);
s32 func_8018EAF4(s32, s32, u8);
void func_8018EC3C(u8, s32);
void func_801940EC(u8, u32, SelectWindow20 *, u8, u16, u8);
void func_801A9C54(void);
void func_801AB290(u32);
s32 func_801AB6E8(s32);
s32 func_801ACE2C(s32);
s32 func_801AD7EC(void);
s32 func_801AE294(s32);
void func_801BC968(void);
u8 func_801BCBA8(void);
void func_801BCCD8(void);
u8 *func_801BCF80(void);
void func_801BD3F0(void);
void func_801BD6EC(u8);
s32 func_801BD8E8(void);
void func_801BE744(void);
void func_801BF35C(void);
void func_801BFB24(void);
#define SELECT_E538_CONTEXT(word) ((void)(word), func_8018E538())
#define SELECT_WINDOW(a,b,c,d,e,f) func_801940EC((u8)(a),(u32)(b),(SelectWindow20 *)(c),(u8)(d),(u16)(e),(u8)(f))
#endif

extern u16 D_800AD638;
extern u8 D_800FF748[];
extern u8 D_8010A322;
extern u16 D_8010A5A4;
extern u8 D_801D88F0;
extern u8 D_801D8B18;
extern s16 D_801D8D78;
extern s16 D_801D8D7A;
extern s16 D_801D8D7C;
extern s16 D_801D8D7E;
extern s8 D_801D8D80;
extern s8 D_801D8D81;
extern s8 D_801D8D82;
extern s8 D_801D8D83;
extern s8 D_801D8D84;
extern s8 D_801D8D85;
extern u8 D_801D8DFB;
extern s8 D_801D8DFC;
extern s8 D_801D92A3;
extern s16 D_801D92A8;
extern s16 D_801D92AC;
extern s8 D_801D92BF;
extern s16 D_801D92C4;
extern s16 D_801D92C8;
extern s8 D_801D92DB;
extern u8 D_801D94D8[];
extern s32 D_801DA058;
extern s32 D_801DA05C;
extern s8 D_801DA068;
extern s8 D_801DA069;
extern s8 D_801DA06A;
extern s8 D_801DA06B;
extern s8 D_801DA2F0;
extern s8 D_801DA2F8;
extern u8 D_801DA310[];
extern u8 D_801DA311[];
extern u8 D_801DA332;
extern u8 D_801DA342;
extern s16 D_801DA5D0;
extern s16 D_801DA5D2;
extern s16 D_801DA5D4;
extern s16 D_801DA5D6;
extern s8 D_801DAD85;
extern u8 D_801DAE50;

void func_801BB38C(void) {
    register s32 var_a0;
    register s32 var_a0_2 SELECT_REG("$4");
    register s32 var_a0_3 SELECT_REG("$4");
    register s32 var_a0_4;
    register s32 temp_a0_3;
    register s32 temp_a0_4;
    register s32 temp_a0_5;
    register s32 temp_v0 SELECT_REG("$2");
    register s32 temp_v0_10;
    register s32 temp_v0_11;
    register s32 temp_v0_2;
    register s32 temp_v0_7;
    register s32 temp_v0_8;
    register s32 temp_v0_9;
    register s32 temp_v1;
    register s32 temp_v1_2;
    register s32 temp_v1_3;
    register u32 var_a1 SELECT_REG("$5");
    register s32 var_a1_2 SELECT_REG("$5");
    register s32 var_v0_2 SELECT_REG("$2");
    register s32 var_v0_3 SELECT_REG("$2");
    register s32 var_v0_4 SELECT_REG("$2");
    register s32 temp_v0_5;
    register s32 temp_v0_6;
    register s32 temp_a0_2;
    register s32 temp_a1_2;
    register s32 temp_a2 SELECT_REG("$6");
    register s32 temp_a3 SELECT_REG("$7");
    register s32 var_v0 SELECT_REG("$2");
    register s32 var_v0_5;
    register s32 var_v0_6 SELECT_REG("$2");
    register s32 var_v0_7 SELECT_REG("$2");
    register s32 var_v1 SELECT_REG("$3");
    register u8 *base SELECT_REG("$20");
    register u8 *scratch;
    register s32 searchSelector SELECT_REG("$3");
    register s32 roundLimit SELECT_REG("$2");
    register u8 *resultsBase SELECT_REG("$3");
    register u32 searchOffset SELECT_REG("$4");
    register s32 searchCount SELECT_REG("$4");
    register s32 callMode SELECT_REG("$4");
    register u32 dispatch;
    register s32 initialButtons SELECT_REG("$2");
    register s32 indexLeft SELECT_REG("$2");
    register s32 indexRight SELECT_REG("$4");
    register s32 formatFlags SELECT_REG("$4");
    register s32 roundIndex SELECT_REG("$3");
    register u8 *rowLeft SELECT_REG("$3");
    register u8 *rowRight SELECT_REG("$2");
    register s32 windowMode SELECT_REG("$2");
    register s16 *window SELECT_REG("$6");
    register s16 *windowSaved SELECT_REG("$18");
    register s32 drawZero SELECT_REG("$5");
    register s32 drawOne SELECT_REG("$7");
    register s32 timer3 SELECT_REG("$2");
    register s32 timer18 SELECT_REG("$2");
    register s32 result3 SELECT_REG("$2");
    register s32 result18 SELECT_REG("$2");
    register u8 *temp_a0 SELECT_REG("$4");
    register u8 *temp_a1 SELECT_REG("$5");
    register u8 *temp_v0_3 SELECT_REG("$2");
    register u8 *temp_v0_4 SELECT_REG("$2");
    register u8 *var_a0_5 SELECT_REG("$4");

    initialButtons = func_8006EC80(0);
    base = D_800FF748;
#ifdef __mips__
    __asm__("" : "=r"(base) : "0"(base)); /* A001 */
#endif
    dispatch = D_8010A322;
    D_8010A5A4 = initialButtons;
    if (dispatch >= 0x91U) return;
    scratch = (u8 *)0x1F800000;
#ifdef __mips__
    __asm__("" : "=r"(scratch) : "0"(scratch)); /* A002 */
#endif
    switch (dispatch) {
    case 0x0:
        func_801BC968();
        func_801BCBA8();
        SELECT_E538_CONTEXT(0);
        scratch[0x2A2] = 0x20;
        func_801BD6EC(0);
        D_800AD638 = 0;
        D_801DA2F8 = 0;
        D_801DA2F0 = 0;
        D_801DAD85 = 0;
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v1) : "0"(var_v1)); /* A003 */
#endif
        D_801DA342 = 0x3C;
        D_801DA332 = 0;
#ifdef __mips__
        __asm__ volatile ("" : : : "memory"); /* A004 */
#endif
        var_v1 += 1;
        goto block_151;
    case 0x1:
    case 0x20:
    case 0x3D:
        var_a0 = 0x10;
block_4:
        if (func_8006F07C(var_a0) != 0) {
            goto block_174;
        }
    default:
        return;
    case 0x2:
    case 0x17:
        if (func_801BD8E8() != 0) {
            goto block_174;
        }
        break;
    case 0x3:
        timer3 = D_801DA342;
#ifdef __mips__
        __asm__("" : "=r"(timer3) : "0"(timer3)); /* A005 */
#endif
        if (timer3 != 0) {
            timer3 -= 1;
            D_801DA342 = timer3;
            D_801DA2F0 = 0;
        } else {
            timer3 = D_801DA332;
            D_801DA2F0 = 1;
            timer3 += 1;
            D_801DA332 = timer3;
        }
        result3 = func_8018EA8C(1, 0);
#ifdef __mips__
        __asm__("" : "=r"(result3) : "0"(result3)); /* A006 */
#endif
        var_v0_2 = result3;
        goto block_67;
    case 0x4:
        if (func_8006F0DC(0x10, 1) != 0) {
            goto block_174;
        }
        break;
    case 0x5:
        temp_a1 = func_801BCF80();
#ifdef __mips__
        __asm__("" : "=r"(temp_a1) : "0"(temp_a1)); /* A007 */
#endif
        M2C_FIELD(base, s8 *, 0xABA8) = 0;
        indexLeft = M2C_FIELD(temp_a1, u8 *, 0);
        indexRight = M2C_FIELD(temp_a1, u8 *, 2);
#ifdef __mips__
        __asm__("" : "=r"(indexLeft), "=r"(indexRight) : "0"(indexLeft), "1"(indexRight)); /* A008 */
#endif
        rowLeft = indexLeft * 0x24 + base;
        rowRight = indexRight * 0x24 + base;
#ifdef __mips__
        __asm__("" : "=r"(rowLeft), "=r"(rowRight) : "0"(rowLeft), "1"(rowRight)); /* A009 */
#endif
        formatFlags = M2C_FIELD(base, u8 *, 0x8F1F);
#ifdef __mips__
        __asm__ volatile ("" : : "r"(formatFlags) : "memory"); /* A010 */
#endif
        temp_a3 = M2C_FIELD(rowLeft, u8 *, 0x8F28);
        temp_a2 = M2C_FIELD(rowRight, u8 *, 0x8F28);
#ifdef __mips__
        __asm__ volatile ("" : : "r"(temp_a3), "r"(temp_a2) : "memory"); /* A011 */
#endif
        roundIndex = M2C_FIELD(base, u8 *, 0x8F22);
#ifdef __mips__
        __asm__("" : "=r"(roundIndex) : "0"(roundIndex)); /* A012 */
#endif
        if (formatFlags & 0x40) {
            roundLimit = 0x1D;
#ifdef __mips__
            __asm__("" : "=r"(roundLimit) : "0"(roundLimit)); /* A013 */
#endif
            if (roundIndex == roundLimit) {
                goto block_18;
            }
            goto selectionEnd;
        } else {
            roundLimit = 0xE;
#ifdef __mips__
            __asm__("" : "=r"(roundLimit) : "0"(roundLimit)); /* A014 */
#endif
            if (roundIndex != roundLimit) goto selectionEnd;
        }
block_18:
        var_v0_3 = temp_a3 - temp_a2;
        if (var_v0_3 >= 4) {
            roundIndex = M2C_FIELD(temp_a1, u8 *, 0);
            indexLeft = M2C_FIELD(base, u8 *, 0x8F21);
#ifdef __mips__
            __asm__("" : "=r"(roundIndex), "=r"(indexLeft) : "0"(roundIndex), "1"(indexLeft)); /* A015 */
#endif
            if (roundIndex == indexLeft) var_v0_4 = 2;
            else var_v0_4 = 1;
            M2C_FIELD(base, s8 *, 0xABA8) = var_v0_4;
        }
selectionEnd:
        func_801AB290(0);
        return;
    case 0x14:
        if (func_8006F0DC(0x10, 1) != 0) {
            D_801D8B18 = 0;
            func_801BC968();
            func_801A9C54();
            temp_v0 = func_801BCBA8() & 0xFF;
#ifdef __mips__
            __asm__ volatile ("" : : "r"(temp_v0) : "$3"); /* A016 */
#endif
            resultsBase = D_801D94D8;
#ifdef __mips__
            __asm__("" : "=r"(resultsBase) : "0"(resultsBase) : "$4"); /* A017 */
#endif
            temp_a0 = (u8 *)((unsigned long)(temp_v0 * 2) + (unsigned long)resultsBase);
#ifdef __mips__
            __asm__("" : "=r"(temp_a0) : "0"(temp_a0)); /* A018 */
#endif
            temp_v0_2 = temp_v0 * 4;
            *(temp_a0 + M2C_FIELD(base, u8 *, 0x8F15)) = scratch[0x2D1];
            temp_a1_2 = scratch[0x2D2];
            *(temp_a0 + (M2C_FIELD(base, u8 *, 0x8F15) ^ 1)) = temp_a1_2;
            *(D_801DA310 + ((M2C_FIELD(base, u8 *, 0x8F15) * 2) + temp_v0_2)) = scratch[0x2D3];
            *(D_801DA310 + (((M2C_FIELD(base, u8 *, 0x8F15) ^ 1) * 2) + temp_v0_2)) = scratch[0x2D7];
            *(D_801DA311 + ((M2C_FIELD(base, u8 *, 0x8F15) * 2) + temp_v0_2)) = scratch[0x2D4];
            temp_a0_2 = scratch[0x2D8];
            *(D_801DA311 + (((M2C_FIELD(base, u8 *, 0x8F15) ^ 1) * 2) + temp_v0_2)) = temp_a0_2;
            temp_v0_3 = base + (M2C_FIELD(base, u8 *, 0xABA0) * 0x24);
#ifdef __mips__
            __asm__("" : "=r"(temp_v0_3) : "0"(temp_v0_3)); /* A019 */
#endif
            M2C_FIELD(temp_v0_3, u8 *, 0x8F26) = (u8) (M2C_FIELD(temp_v0_3, u8 *, 0x8F26) + 1);
            temp_v0_4 = base + (M2C_FIELD(base, u8 *, 0xABA1) * 0x24);
#ifdef __mips__
            __asm__("" : "=r"(temp_v0_4) : "0"(temp_v0_4)); /* A020 */
#endif
            M2C_FIELD(temp_v0_4, u8 *, 0x8F26) = (u8) (M2C_FIELD(temp_v0_4, u8 *, 0x8F26) + 1);
            func_801BCCD8();
            D_801DA5D4 = 0xC;
            D_801DA06B = 0;
            D_801DA069 = 0;
            D_801DA06A = 0;
            D_801DA068 = 0;
            D_801DA5D0 = 0;
            D_801DA5D2 = 0;
            D_801DA5D6 = 0x10;
            D_800AD638 = 0;
            D_801DA2F8 = 0;
            D_801DA2F0 = 0;
            func_801BCF80();
            goto block_174;
        }
        break;
    case 0x15:
        func_801BC968();
        SELECT_E538_CONTEXT(0);
        scratch[0x2A2] = 0x21;
        func_801BD6EC(1);
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v1) : "0"(var_v1)); /* A021 */
#endif
        D_801DA342 = 0x3C;
        D_801DA332 = 0;
        var_v1 += 1;
        goto block_151;
    case 0x16:
        var_a0 = 0x40;
        goto block_4;
    case 0x18:
        timer18 = D_801DA342;
#ifdef __mips__
        __asm__("" : "=r"(timer18) : "0"(timer18)); /* A022 */
#endif
        if (timer18 != 0) {
            timer18 -= 1;
            D_801DA342 = timer18;
            D_801DA2F0 = 0;
        } else {
            timer18 = D_801DA332;
            D_801DA2F0 = 1;
            timer18 += 1;
            D_801DA332 = timer18;
        }
        result18 = func_8018EA8C(1, 0);
#ifdef __mips__
        __asm__("" : "=r"(result18) : "0"(result18)); /* A023 */
#endif
        var_v0_2 = result18;
        goto block_67;
    case 0x19:
        if (func_8006F0DC(0x40, 1) != 0) {
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A024 */
#endif
            scratch[0x2A2] = 0;
            D_801DA05C = 0;
        var_v0 += 1;
            goto block_176;
        }
        break;
    case 0x1A:
        func_8001DF74(0x180, 0x1E0);
        M2C_FIELD(base, u8 *, 0xABDA) = 0x1EU;
        return;
    case 0x1E:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A025 */
#endif
        D_801DA2F0 = 1;
        var_v0 += 1;
        goto block_176;
    case 0x1F:
        func_801BE744();
        goto block_174;
    case 0x21:
        temp_v0_5 = func_8006EC80(0);
        D_8010A5A4 = temp_v0_5;
        temp_v1 = temp_v0_5 & 0xFFFF;
        if ((temp_v1 == 0x1000) || (temp_v1 == 0x4000)) {
            func_800AB620(0x50D);
            D_800AD638 = func_8018E5EC(D_800AD638, 0, 0xF);
        }
        if (D_801D8DFB != 1) {
            if (D_801D8B18 == 1) {
                goto block_42;
            }
            goto block_66;
        } else {
block_42:
            var_v0_2 = func_8018EA8C(1, 0);
        }
        goto block_67;
    case 0x22:
        M2C_FIELD(base, u8 *, 0xABDA) = 0x28U;
        return;
    case 0x23:
        if (func_8006F0DC(0x10, 1) != 0) {
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A026 */
#endif
            D_801DA05C = 0;
            D_801DA332 = 0;
        var_v0 += 1;
            goto block_176;
        }
        break;
    case 0x24:
        SELECT_E538_CONTEXT(0);
        func_8001DF74(0x180, 0xF0);
        D_801DA2F8 = 0;
        M2C_FIELD(base, u8 *, 0xABDA) = 0x15U;
        return;
    case 0x28:
        var_a0_2 = 0;
        drawZero = 0;
        window = &D_801D8D78;
        drawOne = 1;
#ifdef __mips__
        __asm__("" : "=r"(window), "=r"(drawZero), "=r"(drawOne) : "0"(window), "1"(drawZero), "2"(drawOne)); /* A027 */
#endif
        indexLeft = 1;
        var_v1 = 1;
#ifdef __mips__
        __asm__("" : "=r"(indexLeft), "=r"(var_v1) : "0"(indexLeft), "1"(var_v1)); /* A028 */
#endif
        D_801DA2F0 = indexLeft;
block_48:
#ifdef __mips__
        __asm__ volatile ("" : : "r"(var_v1)); /* A029 */
#endif
        *window = 0x90;
        D_801D8D7A = -0xA1;
        D_801D8D7C = 0x1C;
        D_801D8D7E = 0x160;
        D_801DA058 = var_v1;
        D_801D8D80 = 0;
        D_801D8D81 = 0;
        D_801D8D82 = 0x60;
        D_801D8D83 = 0;
        D_801D8D84 = 0;
        D_801D8D85 = 0;
        SELECT_WINDOW(var_a0_2, drawZero, window, drawOne, var_v1, var_v1);
        goto block_174;
    case 0x29:
        D_801D92A8 = ((7U - (u32)D_801DA058) * 0x1CU) - 0x34U;
        D_801D92AC = ((u32)D_801DA058 * 0x1CU) + 0x1CU;
        temp_a0_3 = D_801DA058 < 7;
        D_801DA058 = (u32)D_801DA058 + 1U;
        if (temp_a0_3 != 0) {
            return;
        }
        goto block_174;
    case 0x2A:
        indexRight = 0x14;
        drawZero = 0;
        indexLeft = 0x23;
#ifdef __mips__
        __asm__("" : "=r"(indexRight), "=r"(drawZero), "=r"(indexLeft) : "0"(indexRight), "1"(drawZero), "2"(indexLeft)); /* A030 */
#endif
        scratch[0x2A2] = indexLeft;
        func_8006FA84(indexRight, drawZero);
        func_8006FA84(0x15, 1);
        var_a0_3 = 0;
block_52:
        drawZero = 0;
        window = &D_801D8D78;
        drawOne = 1;
#ifdef __mips__
        __asm__("" : "=r"(window), "=r"(drawZero), "=r"(drawOne) : "0"(window), "1"(drawZero), "2"(drawOne)); /* A031 */
#endif
        indexLeft = -0x34;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A032 */
#endif
        *window = indexLeft;
        indexLeft = -0xA1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A033 */
#endif
        D_801D8D7A = indexLeft;
        indexLeft = 0xE0;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A034 */
#endif
        D_801D8D7C = indexLeft;
        indexLeft = 0x160;
        D_801D8D7E = indexLeft;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft)); /* A035 */
#endif
        windowMode = 5;
block_53:
        SELECT_WINDOW(var_a0_3, drawZero, window, drawOne, windowMode, 1);
        goto block_174;
    case 0x2C:
        M2C_FIELD(base, u8 *, 0xABDA) = 0x32U;
        return;
    case 0x2D:
        var_a0_3 = 0;
        drawZero = 0;
        window = &D_801D8D78;
        drawOne = 1;
#ifdef __mips__
        __asm__("" : "=r"(window), "=r"(drawZero), "=r"(drawOne) : "0"(window), "1"(drawZero), "2"(drawOne)); /* A036 */
#endif

        indexLeft = 7;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A037 */
#endif
        D_801DA058 = indexLeft;
        indexLeft = 0x22;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A038 */
#endif
        scratch[0x2A2] = indexLeft;
        indexLeft = 1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A039 */
#endif
        M2C_FIELD(base, s8 *, 0x60E4) = indexLeft;
        M2C_FIELD(base, s8 *, 0x610C) = 0;
        indexLeft = -0x34;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A040 */
#endif
        *window = indexLeft;
        indexLeft = -0xA1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A041 */
#endif
        D_801D8D7A = indexLeft;
        indexLeft = 0xE0;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A042 */
#endif
        D_801D8D7C = indexLeft;
        indexLeft = 0x160;
        D_801D8D7E = indexLeft;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft)); /* A043 */
#endif
        windowMode = 1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(windowMode)); /* A044 */
#endif
        goto block_53;
    case 0x2E:
        D_801D92A8 = ((7U - (u32)D_801DA058) * 0x1CU) - 0x34U;
        temp_a0_4 = (s32)((u32)D_801DA058 - 1U);
        D_801D92AC = ((u32)D_801DA058 * 0x1CU) + 0x1CU;
        D_801DA058 = temp_a0_4;
        if (temp_a0_4 == -1) {
            D_801D92A3 = 0;
            M2C_FIELD(base, u8 *, 0xABDA) = 0x21U;
            return;
        }
        break;
    case 0x32:
        D_801DA2F0 = 1;
        func_801BD3F0();
        var_a0_2 = 1;
        drawZero = 0;
        window = &D_801D8D78;
        drawOne = 1;
#ifdef __mips__
        __asm__("" : "=r"(window), "=r"(drawZero), "=r"(drawOne) : "0"(window), "1"(drawZero), "2"(drawOne)); /* A045 */
#endif
        var_v1 = 1;
        goto block_48;
    case 0x33:
        D_801D92C4 = ((7U - (u32)D_801DA058) * 0x1CU) - 0x34U;
        D_801D92C8 = ((u32)D_801DA058 * 0x1CU) + 0x1CU;
        temp_v1_2 = D_801DA058 < 7;
        D_801DA058 = (u32)D_801DA058 + 1U;
        if (temp_v1_2 == 0) {
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A046 */
#endif
            D_801DA058 = 7;
        var_v0 += 1;
            goto block_176;
        }
        break;
    case 0x34:
        indexRight = 0x14;
        drawZero = 0;
        indexLeft = 0x24;
#ifdef __mips__
        __asm__("" : "=r"(indexRight), "=r"(drawZero), "=r"(indexLeft) : "0"(indexRight), "1"(drawZero), "2"(indexLeft)); /* A047 */
#endif
        scratch[0x2A2] = indexLeft;
        func_8006FA84(indexRight, drawZero);
        func_8006FA84(0x15, 1);
        var_a0_3 = 1;
        goto block_52;
    case 0x2B:
    case 0x35:
        temp_v0_6 = func_8006EC80(0);
        D_8010A5A4 = temp_v0_6;
        temp_v1_3 = temp_v0_6 & 0xFFFF;
        if ((temp_v1_3 == 0x1000) || (temp_v1_3 == 0x4000)) {
            func_800AB620(0x50D);
            D_800AD638 = func_8018E5EC(D_800AD638, 0, 0xF);
        }
block_66:
        var_v0_2 = func_8018EAF4(1, 2, 0);
block_67:
        M2C_FIELD(base, u8 *, 0xABDA) = (u8) (M2C_FIELD(base, u8 *, 0xABDA) + (u32)var_v0_2);
        return;
    case 0x36:
        if (func_8006F0DC(0x40, 1) != 0) {
            M2C_FIELD(base, u8 *, 0xABDA) = 0x3CU;
            return;
        }
        break;
    case 0x37:
        var_a0_3 = 1;
        drawZero = 0;
        window = &D_801D8D78;
        drawOne = 1;
#ifdef __mips__
        __asm__("" : "=r"(window), "=r"(drawZero), "=r"(drawOne) : "0"(window), "1"(drawZero), "2"(drawOne)); /* A048 */
#endif

        indexLeft = 0x23;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A049 */
#endif
        scratch[0x2A2] = indexLeft;
        indexLeft = -0x34;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A050 */
#endif
        *window = indexLeft;
        indexLeft = -0xA1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A051 */
#endif
        D_801D8D7A = indexLeft;
        indexLeft = 0xE0;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft) : "memory"); /* A052 */
#endif
        D_801D8D7C = indexLeft;
        indexLeft = 0x160;
        D_801D8D7E = indexLeft;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(indexLeft)); /* A053 */
#endif
        windowMode = 1;
#ifdef __mips__
        __asm__ volatile ("" : : "r"(windowMode)); /* A054 */
#endif
        goto block_53;
    case 0x38:
        D_801D92C4 = ((7U - (u32)D_801DA058) * 0x1CU) - 0x34U;
        temp_a0_5 = (s32)((u32)D_801DA058 - 1U);
        D_801D92C8 = ((u32)D_801DA058 * 0x1CU) + 0x1CU;
        D_801DA058 = temp_a0_5;
        if (temp_a0_5 == -1) {
            D_801D92BF = 0;
            M2C_FIELD(base, u8 *, 0xABDA) = 0x2AU;
            return;
        }
        break;
    case 0x3C:
        D_801DA2F0 = 1;
        SELECT_E538_CONTEXT(0);
        func_801BF35C();
        goto block_174;
    case 0x3E: {
        register s16 *selection SELECT_REG("$16");
        register s16 *decrement SELECT_REG("$4");
        register s16 *increment SELECT_REG("$6");
        register s32 current SELECT_REG("$2");
        register s32 cursorDec SELECT_REG("$3");
        register s32 cursorInc SELECT_REG("$5");
        register s32 limit SELECT_REG("$3");
        register s32 width SELECT_REG("$4");
        switch (D_8010A5A4) {
        case 0x1000:
        case 0x4000:
            func_800AB620(0x50D);
            drawZero = 0;
#ifdef __mips__
            __asm__("" : "=r"(drawZero) : "0"(drawZero)); /* A055 */
#endif
            selection = &D_801DA5D2;
#ifdef __mips__
            __asm__("" : "=r"(selection) : "0"(selection)); /* A056 */
#endif
            *selection = func_8018E5EC(*selection, drawZero, D_801DA5D6 - 1);
            break;
        case 0x20:
            var_a0_4 = 0x528;
            var_v0_5 = 2;
            goto block_88;
        case 0x40:
            var_a0_4 = 0x529;
            var_v0_5 = 1;
block_88:
            D_801DAE50 = var_v0_5;
            func_800AB620(var_a0_4);
            M2C_FIELD(base, u8 *, 0xABDA) = M2C_FIELD(base, u8 *, 0xABDA) + 1;
            break;
        case 0x8000:
            decrement = &D_801DA5D0;
#ifdef __mips__
            __asm__("" : "=r"(decrement) : "0"(decrement)); /* A057 */
#endif
            current = *decrement;
#ifdef __mips__
            __asm__("" : "=r"(current) : "0"(current)); /* A058 */
#endif
            cursorDec = current;
            if (current != 0) {
                current = cursorDec - 1;
#ifdef __mips__
                __asm__("" : "=r"(current) : "0"(current)); /* A059 */
#endif
                *decrement = current;
                goto block_93;
            }
            break;
        case 0x2000:
            limit = 0x10;
#ifdef __mips__
            __asm__("" : "=r"(limit) : "0"(limit)); /* A060 */
#endif
            increment = &D_801DA5D0;
#ifdef __mips__
            __asm__("" : "=r"(increment) : "0"(increment)); /* A061 */
#endif
            current = *increment;
#ifdef __mips__
            __asm__("" : "=r"(current) : "0"(current)); /* A062 */
#endif
            width = D_801DA5D4;
#ifdef __mips__
            __asm__("" : "=r"(width) : "0"(width)); /* A063 */
#endif
            cursorInc = current;
#ifdef __mips__
            __asm__("" : "=r"(current), "=r"(cursorInc) : "0"(current), "1"(cursorInc)); /* A064 */
#endif
            limit -= width;
            current = current < limit;
#ifdef __mips__
            __asm__("" : "=r"(current) : "0"(current)); /* A065 */
#endif
            if (current != 0) {
                current = cursorInc + 1;
#ifdef __mips__
                __asm__("" : "=r"(current) : "0"(current)); /* A066 */
#endif
                *increment = current;
block_93:
                func_800AB620(0x50D);
            }
            break;
        }
        func_801BFB24();
        return;
    }
    case 0x3F:
        if (func_8006F0DC(0x10, 1) != 0) {
            if (D_801DAE50 != 1) {
                func_8001DF74(0x180, 0xF0);
                goto block_111;
            }
            goto block_174;
        }
        break;
    case 0x40:
        func_801BE744();
        indexRight = 0;
        drawZero = 0;
#ifdef __mips__
        __asm__ volatile ("" : "=r"(indexRight), "=r"(drawZero) : "0"(indexRight), "1"(drawZero) : "$18"); /* A067 */
#endif
        windowSaved = &D_801D8D78;
#ifdef __mips__
        __asm__("" : "=r"(windowSaved) : "0"(windowSaved)); /* A068 */
#endif

        scratch[0x2A2] = 0x24;
        M2C_FIELD(base, s8 *, 0x60E4) = 0;
        M2C_FIELD(base, s8 *, 0x610C) = 1;
        *windowSaved = -0x34;
        D_801D8D7A = -0xA1;
        D_801D8D7C = 0xE0;
        D_801D8D7E = 0x160;
        D_801D8D80 = 0;
        D_801D8D81 = 0;
        D_801D8D82 = 0x60;
        D_801D8D83 = 0;
        D_801D8D84 = 0;
        D_801D8D85 = 0;
        SELECT_WINDOW(indexRight, drawZero, windowSaved, 1, 5, 1);
        SELECT_WINDOW(1, 0, windowSaved, 1, 5, 1);
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A069 */
#endif
        D_801DA2F0 = 1;
        var_v0 += 1;
        goto block_176;
    case 0x41:
        if (func_8006F07C(0x10) != 0) {
            M2C_FIELD(base, u8 *, 0xABDA) = 0x35U;
            return;
        }
        break;
    case 0x46:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A070 */
#endif
        D_801DA2F0 = 0;
        M2C_FIELD(base, s8 *, 0xABD8) = 0;
#ifdef __mips__
        __asm__ volatile ("" : : : "memory"); /* A071 */
#endif
        var_v0 += 1;
        goto block_176;
    case 0x47:
        temp_v0_7 = func_801AE294(0);
        switch (temp_v0_7) {
        case 0x2: goto block_174;
        case 0x1:
            func_8001DF74(0x180, 0x1E0);
            var_v0_6 = 0x3C;
            goto block_135;
        }
        break;
    case 0x48:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A072 */
#endif
        D_801DA2F0 = 0;
        M2C_FIELD(base, s8 *, 0xABD8) = 0;
        var_v0 += 1;
        goto block_176;
    case 0x49:
        temp_v0_8 = func_801AE294(1);
        switch (temp_v0_8) {
        case 0x2:
            goto block_137;
        case 0x1:
block_111:
            M2C_FIELD(base, u8 *, 0xABDA) = 0x46U;
            return;
        }
        break;
    case 0x50:
        if (D_801D8B18 != 1) {
            indexLeft = M2C_FIELD(base, u8 *, 0x8F1F);
            roundIndex = M2C_FIELD(base, u8 *, 0x8F22);
#ifdef __mips__
            __asm__("" : "=r"(roundIndex) : "0"(roundIndex)); /* A073 */
#endif
            if (((u32)indexLeft >> 6) & 1) {
                if (roundIndex == 0x1D) goto block_117;
#ifdef __mips__
                __asm__ volatile ("" : : "r"(roundIndex)); /* A074 */
#endif
                goto block_174;
            }
            if (roundIndex == 0xE) {
block_117:
                D_801DAD85 = 1;
                goto block_118;
            }
            goto block_174;
        }
block_118:
        M2C_FIELD(base, u8 *, 0xABDA) = 0x78U;
        return;
    case 0x51:
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v1) : "0"(var_v1)); /* A075 */
#endif
        D_801D8DFC = 1;
        M2C_FIELD(base, s8 *, 0xABD8) = 0;
        var_v1 += 1;
        goto block_151;
    case 0x52:
        indexLeft = M2C_FIELD(base, u8 *, 0x8F21);
        M2C_FIELD(base, u8 *, 0xABA0) = indexLeft;
        rowRight = (u8 *)((unsigned long)indexLeft + (unsigned long)base);
#ifdef __mips__
        __asm__("" : "=r"(rowRight) : "0"(rowRight)); /* A076 */
#endif
        roundIndex = M2C_FIELD(rowRight, u8 *, 0xAB80);
#ifdef __mips__
        __asm__("" : "=r"(roundIndex) : "0"(roundIndex)); /* A077 */
#endif
        rowRight = roundIndex * 0x24 + base;
#ifdef __mips__
        __asm__("" : "=r"(rowRight) : "0"(rowRight)); /* A078 */
#endif
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__ volatile ("" : "=r"(var_v1) : "0"(var_v1) : "memory"); /* A079 */
#endif
        indexLeft = M2C_FIELD(rowRight, u8 *, 0x8F25);
        var_v1 += 1;
        M2C_FIELD(base, u8 *, 0xABDA) = var_v1;
        scratch[0x2DD] = indexLeft;
        return;
    case 0x53:
        temp_v0_9 = func_801ACE2C((D_801D8DFB != 0) * 2);
        switch (temp_v0_9) {
        case 0x2:
            M2C_FIELD(base, u8 *, 0xABDA) = 0x55U;
            return;
        case 0x1:
            D_801D92DB = 0;
            func_8018EC3C(0, 0);
            goto block_169;
        case 0x3:
            scratch[0x29F] = 0;
            func_800171C4(0xFF);
            return;
        }
        break;
    case 0x55:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A080 */
#endif
        scratch[0x2A2] = 0;
        goto incrementLoaded;
    case 0x56:
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v1) : "0"(var_v1)); /* A081 */
#endif
        D_801D8DFC = 1;
        D_801D8DFB = 0;
        var_v1 += 1;
        goto block_151;
    case 0x57:
        M2C_FIELD(base, u8 *, 0xABDA) = 0U;
        M2C_FIELD(base, u8 *, 0x8F22) = (u8) (M2C_FIELD(base, u8 *, 0x8F22) + 1);
        return;
    case 0x5A:
        if (D_801D8DFB != 0) {
            indexLeft = 1;
#ifdef __mips__
            __asm__("" : "=r"(indexLeft) : "0"(indexLeft)); /* A082 */
#endif
            D_801DA2F0 = indexLeft;
            var_v0_6 = 0x1A;
            scratch[0x2A2] = 0;
block_135:
            D_801DA05C = 0;
            M2C_FIELD(base, u8 *, 0xABDA) = var_v0_6;
            return;
        }
block_137:
        M2C_FIELD(base, u8 *, 0xABDA) = 0x50U;
        return;
    case 0x5B:
        if (func_8006F07C(0x10) != 0) {
            D_801D8DFB = 0;
            M2C_FIELD(base, u8 *, 0xABDA) = 0x50U;
            return;
        }
        break;
    case 0x5C:
        func_8006F07C(0x40);
        return;
    case 0x78:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A083 */
#endif
        scratch[0x2A2] = 0;
        goto incrementLoaded;
    case 0x79:
        if (M2C_FIELD(base, u8 *, 0xAB50) == M2C_FIELD(base, u8 *, 0x8F21)) {
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
            M2C_FIELD(base, s8 *, 0xABA8) = 1;
        var_v0 += 1;
            goto block_176;
        }
        M2C_FIELD(base, s8 *, 0xABA8) = 0;
        D_801DAD85 = 1;
        M2C_FIELD(base, u8 *, 0xABDA) = 0x8CU;
        return;
    case 0x7A:
        if (func_8006F0DC(0x10, 1) != 0) {
            indexLeft = M2C_FIELD(base, u8 *, 0x8F21);
            rowRight = base + indexLeft;
#ifdef __mips__
            __asm__("" : "=r"(rowRight) : "0"(rowRight)); /* A084 */
#endif
            var_v1 = M2C_FIELD(rowRight, u8 *, 0xAB80);
            rowRight = var_v1 * 0x24 + base;
#ifdef __mips__
            __asm__("" : "=r"(rowRight) : "0"(rowRight)); /* A085 */
#endif
            var_v1 = M2C_FIELD(rowRight, u8 *, 0x8F25);
            indexLeft = M2C_FIELD(base, u8 *, 0x8F1F);
#ifdef __mips__
            __asm__("" : "=r"(indexLeft) : "0"(indexLeft)); /* A086 */
#endif
            scratch[0x2DD] = var_v1;
            if (indexLeft & 0x40) {
                M2C_FIELD(base, u8 *, 0xABE2) = (u8) (M2C_FIELD(base, u8 *, 0xABE2) | 4);
            }
            callMode = 7;
#ifdef __mips__
            __asm__("" : "=r"(callMode) : "0"(callMode)); /* A087 */
#endif
            D_801DA2F0 = 0;
            D_801DAD85 = 1;
            scratch[0x2A2] = 0;
            scratch[0x330] = 0;
            func_800AB620(callMode);
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A088 */
#endif
            M2C_FIELD(base, s8 *, 0xABD8) = 0;
        var_v0 += 1;
            goto block_176;
        }
        break;
    case 0x7B:
        func_801AD7EC();
        return;
    case 0x82:
        D_801DA2F0 = 1;
        scratch[0x2A2] = 0;
        D_801DA05C = 0;
        D_801DA5D0 = 0;
        D_801DA5D2 = 0;
        D_801DA5D4 = 0xC;
        var_v1 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v1) : "0"(var_v1)); /* A089 */
#endif
        D_801DA5D6 = 0x10;
        D_800AD638 = 0;
        D_801DA2F8 = 0;
        scratch[0x29F] = 0;
#ifdef __mips__
        __asm__ volatile ("" : : : "memory"); /* A090 */
#endif
        var_v1 += 1;
block_151:
#ifdef __mips__
        __asm__ volatile ("" : : "r"(var_v1)); /* A091 */
#endif
        M2C_FIELD(base, u8 *, 0xABDA) = var_v1;
        return;
    case 0x83:
        if (func_80019B64(0xCA) != 0) {
            goto block_174;
        }
        break;
    case 0x84:
        func_800AB620(0x205);
        M2C_FIELD(base, u8 *, 0xABDA) = 0x1AU;
        return;
    case 0x8D:
        indexLeft = M2C_FIELD(base, u8 *, 0xAB50);
        searchSelector = M2C_FIELD(base, u8 *, 0x8F21);
#ifdef __mips__
        __asm__ volatile ("" : "=r"(indexLeft), "=r"(searchSelector) : "0"(indexLeft), "1"(searchSelector) : "memory"); /* A092 */
#endif
        D_801D88F0 = 0;
        var_a1 = 1;
        if (indexLeft != searchSelector) {
            searchOffset = 0xAB50;
#ifdef __mips__
            __asm__("" : "=r"(searchOffset) : "0"(searchOffset)); /* A093 */
#endif
            do {
                D_801D88F0 += 1;
                indexLeft = M2C_FIELD(SELECT_GUEST_ADDRESS(base, var_a1, searchOffset), u8 *, 0);
                var_a1 += 1U;
            } while (indexLeft != searchSelector);
        }
        searchCount = D_801D88F0;
        roundLimit = 1;
#ifdef __mips__
        __asm__("" : "=r"(searchCount), "=r"(roundLimit) : "0"(searchCount), "1"(roundLimit)); /* A094 */
#endif
        if ((u8)searchCount == roundLimit) {
            var_v0_7 = 0x55;
        } else {
            indexLeft = (u32)searchCount - 2U;
            indexLeft = (u32)indexLeft < 6U;
#ifdef __mips__
            __asm__("" : "=r"(indexLeft) : "0"(indexLeft)); /* A095 */
#endif
            if (indexLeft == 0) var_v0_7 = 0x57;
            else var_v0_7 = 0x56;
        }
#ifdef __mips__
        __asm__ volatile ("" : : "r"(var_v0_7)); /* A096 */
#endif
        D_801D88F0 = var_v0_7;
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A097 */
#endif
        D_801DA058 = 0;
#ifdef __mips__
        __asm__ volatile ("" : : : "memory"); /* A098 */
#endif
        var_v0 += 1;
        goto block_176;
    case 0x8E:
        if (D_801DA058 < 0x10) {
            D_801DA058 = (u32)D_801DA058 + 1U;
            return;
        }
        temp_v0_10 = func_801AB6E8(D_801D88F0);
        switch (temp_v0_10) {
        case 0x2:
            func_801AB6E8(-1);
            var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
#ifdef __mips__
        __asm__("" : "=r"(var_v0) : "0"(var_v0)); /* A099 */
#endif
            D_801DA058 = 0;
        var_v0 += 1;
            goto block_176;
        case 0x1:
            func_801AB6E8(-1);
block_169:
            M2C_FIELD(base, u8 *, 0xABDA) = 0x48U;
            return;
        }
        break;
    case 0x8F:
        temp_v0_11 = D_801DA058 < 0x40;
        D_801DA058 = (u32)D_801DA058 + 1U;
        var_a1_2 = 0x37;
        if (temp_v0_11 != 0) {
            var_a0_5 = base + 0x898;
#ifdef __mips__
            __asm__("" : "=r"(var_a0_5) : "0"(var_a0_5)); /* A100 */
#endif
            do {
                var_a1_2 += 1;
                indexLeft = M2C_FIELD(var_a0_5, u8 *, 0x5DD6);
                var_v1 = M2C_FIELD(var_a0_5, u8 *, 0x5DD8);
#ifdef __mips__
                __asm__ volatile ("" : "=r"(indexLeft), "=r"(var_v1) : "0"(indexLeft), "1"(var_v1) : "memory"); /* A101 */
#endif
                indexLeft -= 2;
                M2C_FIELD(var_a0_5, u8 *, 0x5DD6) = indexLeft;
                indexLeft = M2C_FIELD(var_a0_5, u8 *, 0x5DD7);
                var_v1 -= 2;
                M2C_FIELD(var_a0_5, u8 *, 0x5DD8) = var_v1;
                indexLeft -= 2;
                M2C_FIELD(var_a0_5, u8 *, 0x5DD7) = indexLeft;
                var_a0_5 += 0x28;
            } while (var_a1_2 < 0x3A);
            return;
        }
        goto block_174;
    case 0x8C:
block_174:
block_175:
        var_v0 = M2C_FIELD(base, u8 *, 0xABDA);
incrementLoaded:
        var_v0 += 1;
block_176:
#ifdef __mips__
        __asm__ volatile ("" : : "r"(var_v0)); /* A102 */
#endif
        M2C_FIELD(base, u8 *, 0xABDA) = var_v0;
        return;
    case 0x90:
        func_80017178(6);
        func_800171C4(0);
        func_800171FC(0);
        scratch[0x2A2] = 0;
        func_8004FC54(0);
        SELECT_E538_CONTEXT(0);
        M2C_FIELD(base, u8 *, 0xABDA) = 0U;
        M2C_FIELD(base, s8 *, 0xABD8) = 0;
        break;
    }
}
