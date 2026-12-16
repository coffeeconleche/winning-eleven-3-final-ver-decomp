#include "common.h"

/* Native word arithmetic wraps in u32. Empty target controls preserve only
 * initialized real values; other builds use the ordinary C expressions. */
#define FIELD(b,t,o) (*(t *)((b)+(o)))
#define P (*(u8 **)(scratch+0x2F4))
#define MUL(a,b) ((u32)((long long)(s32)(a)*(s32)(b)))
/* The pinned DIV operators retain native BREAK7/BREAK6 outcomes. The checked
 * host reference aborts on invalid operands, without assuming PS1 handler policy. */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__==2 && defined(__mips__)
#define TARGET_REG(name) __asm__(name)
#define OBSERVE(value) __asm__("" : : "r"(value))
#define OBSERVE_PAIR(left,right) __asm__("" : : "r"(left), "r"(right))
#define IDENTITY(value) __asm__("" : "=r"(value) : "0"(value))
#define SIDE_IDENTITY(value) __asm__ volatile("" : "=r"(value) : "0"(value))
#define BEGIN_SCRATCH(bank) __asm__("" : : "r"(bank) : "$17")
#define SDK_HANDOFF(base,angle,scale) __asm__("" : "=r"(base) : "0"(base), "r"(angle), "r"(scale) : "$16")
#define OBSERVE_MEMORY(left,right) __asm__("" : : "r"(left), "r"(right) : "memory")
#define SDK_OR(off) ((void *)((u32)scratch | (u32)(off)))
#define SREM(n,d) ((n)%(d))
#define UDIV(n,d) ((n)/(d))
#else
#include <stdlib.h>
#define TARGET_REG(name)
#define OBSERVE(value) ((void)(value))
#define OBSERVE_PAIR(left,right) ((void)(left), (void)(right))
#define IDENTITY(value) ((void)(value))
#define SIDE_IDENTITY(value) ((void)(value))
#define BEGIN_SCRATCH(bank) ((void)(bank))
#define SDK_HANDOFF(base,angle,scale) ((void)(base), (void)(angle), (void)(scale))
#define OBSERVE_MEMORY(left,right) OBSERVE_PAIR(left,right)

#define SDK_OR(off) ((void *)(scratch+(off)))
static s32 checked_rem(s32 n,s32 d) {
    if (!d || (n==(s32)0x80000000U && d==-1)) abort();
    return n%d;
}
static u32 checked_div(u32 n,u32 d) {
    if (!d) abort();
    return n/d;
}
#define SREM(n,d) checked_rem((n),(d))
#define UDIV(n,d) checked_div((n),(d))
#endif
extern u8 D_800FF748[];
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32),func_8001E6B8(s32);
extern void func_8004B414(void),func_8004C0B0(void),func_800A7450(void),func_800A8F3C(void);
extern u8 *func_8004E6D4(u32,u32);
extern u32 func_8005B36C(s32,s32,s32,s32),func_800B1128(u32);
extern s32 func_800A8B24(void);
/* Both original A8B94 callers supply this real unused compatibility pointer. */
extern void func_800A8B94(u8 *),func_800989B4(u8 *);
extern void *func_800B1488(void *,void *),*func_800B1348(void *,void *),*func_800B1318(void *,void *);
extern s32 *func_800B12C8(u8 *,u16 *,s32 *);
void func_8004A2D0(void) {
    register u8 *scratch TARGET_REG("$17");
    register u8 *bank TARGET_REG("$20") = D_800FF748;
    s32 step;
    register u8 *physicsActor TARGET_REG("$3");
    register u32 firstSquare TARGET_REG("$4");
    register u32 secondSquare TARGET_REG("$3");
    register u32 dragProduct TARGET_REG("$3");
    u32 dragQuotient;
    register u32 dampedSpeed TARGET_REG("$2");
    register s32 caseOneProduct TARGET_REG("$3");
    register u8 *sideFlag TARGET_REG("$2");
    register u32 sideSet TARGET_REG("$3");
    register s32 caseZeroResult TARGET_REG("$2");
    u32 scaleXWord;
    register u32 scaleYWord TARGET_REG("$2");
    register u8 *anglePointer TARGET_REG("$4");
    register u32 spinSpeed TARGET_REG("$3");
    u8 *lastActor;
    register u32 mirrorSide TARGET_REG("$2");
    register s32 var_a2 TARGET_REG("$6");
    register u32 tailOffsetWord TARGET_REG("$2");
    register u32 padRawX TARGET_REG("$3");
    register u32 padRawZ TARGET_REG("$2");
    register s32 padX TARGET_REG("$4");
    register s32 padZ TARGET_REG("$5");
    register u32 selectedSide TARGET_REG("$3");
    register s32 temp_a0_15 TARGET_REG("$4");
    register s32 temp_a0_9 TARGET_REG("$4");
    s16 temp_v0;
    s16 temp_v0_6;
    register s32 temp_v1_21 TARGET_REG("$3");
    s16 temp_v1_7;
    s16 var_v0;
    s32 var_v0_11;
    s32 var_v0_12;
    register s16 var_v0_9 TARGET_REG("$2");
    register s32 temp_a0_11 TARGET_REG("$4");
    register s32 temp_a0_12 TARGET_REG("$4");
    register s32 temp_a0_17 TARGET_REG("$4");
    register u32 temp_a2_2 TARGET_REG("$6");
    register u32 temp_a2_3 TARGET_REG("$6");
    u32 temp_v0_4;
    u32 temp_v0_5;
    register s32 temp_v0_7 TARGET_REG("$2");
    register s32 temp_v0_8 TARGET_REG("$2");
    s32 temp_v0_9;
    u32 temp_v1_10;
    register u32 temp_v1_11 TARGET_REG("$3");
    s32 temp_v1_20;
    s32 temp_v1_27;
    register s32 var_a0 TARGET_REG("$4");
    register s32 var_a0_2 TARGET_REG("$4");
    s32 var_a0_3;
    s32 var_v0_10;
    register u32 var_v0_3 TARGET_REG("$2");
    register u32 var_v0_5 TARGET_REG("$2");
    u32 var_v0_6;
    u32 var_v0_8;
    register s32 var_v1_2 TARGET_REG("$3");
    register u32 temp_a0_16 TARGET_REG("$4");
    register u32 temp_a2 TARGET_REG("$6");
    u32 temp_v0_12;
    u32 temp_v1_12;
    u32 temp_v1_17;
    u32 temp_v1_9;
    register u32 var_v1 TARGET_REG("$3");
    u8 temp_v0_14;
    u8 temp_v0_15;
    u8 temp_v1;
    u8 temp_v1_19;
    u8 temp_v1_22;
    u8 temp_v1_24;
    u8 temp_v1_6;
    u8 var_v0_4;
    register u8 *temp_a0 TARGET_REG("$4");
    u8 *temp_a0_10;
    u8 *temp_a0_13;
    u8 *temp_a0_14;
    u8 *temp_a0_18;
    u8 *temp_a0_19;
    u8 *temp_a0_20;
    u8 *temp_a0_21;
    u8 *temp_a0_22;
    u8 *temp_a0_23;
    u8 *temp_a0_24;
    u8 *temp_a0_25;
    register u8 *temp_a0_26 TARGET_REG("$4");
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_a0_8;
    register u8 *temp_a1 TARGET_REG("$5");
    register u8 *temp_a1_2 TARGET_REG("$5");
    register u8 *temp_a1_3 TARGET_REG("$5");
    u8 *temp_a1_4;
    u8 *temp_a1_5;
    u8 *temp_a1_6;
    u8 *temp_a1_7;
    u8 *temp_a1_8;
    register u8 *temp_a2_4 TARGET_REG("$6");
    register u8 *temp_s0 TARGET_REG("$16");
    u8 *temp_s2;
    u8 *temp_v0_10;
    u8 *temp_v0_11;
    u8 *temp_v0_13;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1_13;
    u8 *temp_v1_14;
    u8 *temp_v1_15;
    u8 *temp_v1_16;
    u8 *temp_v1_18;
    u8 *temp_v1_23;
    u8 *temp_v1_25;
    u8 *temp_v1_26;
    register u8 *temp_v1_2 TARGET_REG("$3");
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    register u8 *temp_v1_8 TARGET_REG("$3");

    temp_s2 = bank + (u8)(*(u8 *)0x1F8002A8 % 24U) * 1000U;
    /* S1 is dead here. This empty compiler fence consumes only the initialized
     * bank; scratch receives its real address immediately afterward. */
    BEGIN_SCRATCH(bank);
    scratch = (u8 *)0x1F800000;
    temp_v1 = FIELD(temp_s2,u8,0x38D);
    if (((temp_v1 == 1) || (temp_v1 == 0xC)) && (((u8) FIELD(scratch,u8,0x332) < 4U) || (FIELD((P),s16,0x4) < -0x74))) {
        FIELD(scratch,u8,0x2FC) = 1;
    } else {
        FIELD(scratch,u8,0x2FC) = 0;
    }
    temp_v1_2 = P;
    temp_v0 = FIELD(temp_v1_2,s16,0x3CC);
    var_v0 = (s16)((temp_v0 < 2) ? 1 : (temp_v0-1));
    FIELD(temp_v1_2,s16,0x3CC) = var_v0;
    temp_v1_3 = P;
    FIELD(scratch,u8,0x2AC) = FIELD(scratch,u8,0x2AA);
    FIELD(temp_v1_3,s16,0x3C2) = (u16) FIELD(temp_v1_3,s16,0x2);
    temp_v1_4 = P;
    FIELD(temp_v1_4,s16,0x3C4) = (u16) FIELD(temp_v1_4,s16,0x4);
    temp_v1_5 = P;
    FIELD(temp_v1_5,s16,0x3C6) = (u16) FIELD(temp_v1_5,s16,0x6);
    temp_v1_6 = FIELD((P),u8,0x396);
    switch (temp_v1_6) {
    case 0:
        FIELD((P),u32,0x3A0) = 0U;
        FIELD((P),u32,0xC) = 0;
        break;
    case 4:
        temp_a0 = P;
        if (FIELD(temp_a0,u32,0xC) != 0) FIELD(temp_a0,u8,0x396) = 1;
        else if (FIELD(temp_a0,s16,0x4) != -0x20) FIELD(temp_a0,u8,0x396) = 1;
        else FIELD(temp_a0,u8,0x396) = 2;
        temp_a0_2 = P;
        var_v0_3 = FIELD(temp_a0_2,u32,0xC);
        spinSpeed = FIELD(temp_a0_2,u32,0x3A0);
        OBSERVE_PAIR(var_v0_3,spinSpeed);
        if ((s32)var_v0_3 < 0) {
            var_v0_3 = 0U - var_v0_3;
        }
        spinSpeed += var_v0_3;
        OBSERVE(spinSpeed);
        FIELD(temp_a0_2,u16,0x28) -= spinSpeed >> 5;
        break;
    case 1:
        temp_a0_3 = P;
        temp_v1_7 = FIELD(temp_a0_3,s16,0x3C8);
        if ((temp_v1_7 != 0) && (SREM(FIELD(scratch,s32,0x290), temp_v1_7) == 0)) {
            if (FIELD(temp_a0_3,s16,0x3CA) != 0) {
                var_v0_4 = FIELD(temp_a0_3,u8,0x3A4) + 1;
            } else {
                var_v0_4 = FIELD(temp_a0_3,u8,0x3A4) - 1;
            }
            FIELD(temp_a0_3,u8,0x3A4) = var_v0_4;
        }
        temp_v0_2 = P;
        step = func_8001E694(FIELD(temp_v0_2,u8,0x3A4), FIELD(temp_v0_2,u32,0x3A0));
        temp_a0_4 = P;
        FIELD(temp_a0_4,u16,0x2) += (u32)(step >> 8);
        temp_a0_5 = P;
        FIELD(temp_a0_5,s16,0x4) = (s16) ((u16) FIELD(temp_a0_5,s16,0x4) + ((s32) FIELD(temp_a0_5,u32,0xC) >> 8));
        temp_v0_3 = P;
        step = func_8001E5A4(FIELD(temp_v0_3,u8,0x3A4), FIELD(temp_v0_3,u32,0x3A0));
        temp_a0_6 = P;
        FIELD(temp_a0_6,u16,0x6) += (u32)(step >> 8);
        temp_a0_7 = P;
        FIELD(temp_a0_7,u16,0x26) = (s16) ((0x80 - FIELD(temp_a0_7,u8,0x3A4)) * 0x10);
        temp_a0_8 = P;
        var_v0_5 = FIELD(temp_a0_8,u32,0xC);
        spinSpeed = FIELD(temp_a0_8,u32,0x3A0);
        OBSERVE_PAIR(var_v0_5,spinSpeed);
        if ((s32)var_v0_5 < 0) {
            var_v0_5 = 0U - var_v0_5;
        }
        spinSpeed += var_v0_5;
        OBSERVE(spinSpeed);
        FIELD(temp_a0_8,u16,0x28) -= spinSpeed >> 5;
        temp_v1_8 = P;
        if (FIELD(temp_v1_8,s16,0x4) >= -0x20) {
            temp_a1 = *(u8 * volatile *)(scratch+0x2F4);
            FIELD(scratch,u16,0x2B8) = 0x7FFF;
            FIELD(scratch,u16,0x2B4) = 0x7FFF;
            temp_a2 = FIELD(temp_a1,u32,0x3A0);
            var_v0_6 = FIELD(temp_a1,u32,0xC) + 1;
            if ((s32)var_v0_6 < 0) {
                var_v0_6 = 0U - var_v0_6;
            }
            var_v1 = UDIV(temp_a2, var_v0_6);
            if ((s32) var_v1 >= 9) {
                var_v1 = 8;
            }
            temp_a0_9 = FIELD(temp_a1,s16,0x3BC);
            switch (temp_a0_9) {
            case 0:
                temp_v1_10 = var_v1 * 4;
                dampedSpeed = temp_a2 - (MUL(temp_a2, 0x40U-temp_v1_10) >> 8);
                OBSERVE(dampedSpeed);
                FIELD(temp_a1,u32,0x3A0) = dampedSpeed;
                temp_a1_2 = P;
                temp_a0_11 = FIELD(temp_a1_2,u32,0xC);
                caseZeroResult = (s32)MUL(temp_a0_11,0x60U-temp_v1_10);
                OBSERVE(caseZeroResult);
                caseZeroResult /= 256;
                caseZeroResult = (u32)temp_a0_11 - (u32)caseZeroResult;
                OBSERVE(caseZeroResult);
                FIELD(temp_a1_2,u32,0xC) = caseZeroResult;
                break;
            case 1:
                temp_v1_11 = 0x40U - var_v1*4U;
                OBSERVE(temp_v1_11);
                dampedSpeed = temp_a2 - (MUL(temp_a2,temp_v1_11) >> 7);
                IDENTITY(dampedSpeed);
                FIELD(temp_a1,u32,0x3A0) = dampedSpeed;
                temp_a1_2 = P;
                temp_a0_12 = FIELD(temp_a1_2,u32,0xC);
                caseOneProduct = (s32)MUL(temp_a0_12,temp_v1_11);
                OBSERVE(caseOneProduct);
                var_a0_2 = (u32)temp_a0_12 - (u32)(caseOneProduct/240);
                goto dampedVertical;
            case 2:
                temp_a2_3 = var_v1*4U;
                FIELD(temp_a1,s16,0x3BC) = 0;
                temp_a0_13 = P;
                temp_v1_12 = FIELD(temp_a0_13,u32,0x3A0);
                FIELD(temp_a0_13,u32,0x3A0) = temp_v1_12 - MUL(temp_v1_12,0x40U-temp_a2_3)/272U;
                temp_a1_2 = P;
                var_a0 = FIELD(temp_a1_2,u32,0xC);
                temp_v0_5 = 0x60U-temp_a2_3;
                var_v1_2 = (s32)MUL(var_a0,temp_v0_5)/288;
                goto subtractDamping;
            case 3:
                temp_a2_2 = var_v1*4U;
                FIELD(temp_a1,s16,0x3BC) = 0;
                temp_a0_10 = P;
                temp_v1_9 = FIELD(temp_a0_10,u32,0x3A0);
                FIELD(temp_a0_10,u32,0x3A0) = temp_v1_9 - MUL(temp_v1_9,0x40U-temp_a2_2)/288U;
                temp_a1_2 = P;
                var_a0 = FIELD(temp_a1_2,u32,0xC);
                temp_v0_4 = 0x48U-temp_a2_2;
                var_v1_2 = (s32)MUL(var_a0,temp_v0_4)/304;
subtractDamping:
                var_a0_2 = (u32)var_a0 - (u32)var_v1_2;
dampedVertical:
                FIELD(temp_a1_2,u32,0xC) = var_a0_2;
                break;
            }
            temp_v1_13 = P;
            FIELD(temp_v1_13,u32,0xC) = 0U - FIELD(temp_v1_13,u32,0xC);
            FIELD((P),s16,0x4) = -0x20;
            temp_a0_14 = P;
            temp_v0_6 = FIELD(temp_a0_14,s16,0x3C8);
            if (temp_v0_6 != 0) {
                FIELD(temp_a0_14,s16,0x3C8) = (s16) (temp_v0_6 + 2);
            }
            temp_v1_14 = P;
            FIELD(scratch,u8,0x2F2) = 0;
            if ((s32)FIELD(temp_v1_14,u32,0xC) >= -0x44FF) {
                FIELD(temp_v1_14,s16,0x3BC) = 0;
            }
            temp_v1_15 = P;
            if ((s32)FIELD(temp_v1_15,u32,0xC) >= -0x5BF) {
                FIELD(temp_v1_15,u32,0xC) = 0;
                FIELD((P),u8,0x396) = 2U;
            }
        } else {
            temp_a0_15 = FIELD(temp_v1_8,s16,0x3BC);
            switch (temp_a0_15) {
            case 0:
                var_v0_8 = FIELD(temp_v1_8,u32,0xC) + 0x2E0;
                goto applyGravity;
            case 1:
                var_v0_8 = FIELD(temp_v1_8,u32,0xC) + 0x2C0;
                goto applyGravity;
            case 2:
                var_v0_8 = FIELD(temp_v1_8,u32,0xC) + 0x320;
                goto applyGravity;
            case 3:
                var_v0_8 = FIELD(temp_v1_8,u32,0xC) + 0x338;
applyGravity:
                FIELD(temp_v1_8,u32,0xC) = var_v0_8;
                break;
            }
        }
        physicsActor = P;
        temp_v0_7 = FIELD(physicsActor,u32,0x3A0);
        firstSquare = MUL(temp_v0_7,temp_v0_7);
        OBSERVE(firstSquare);
        temp_v0_8 = FIELD(physicsActor,u32,0xC);
        secondSquare = MUL(temp_v0_8,temp_v0_8);
        OBSERVE(secondSquare);
        temp_v0_9 = func_800B1128(firstSquare+secondSquare);
        temp_a2_4 = P;
        temp_a0_16 = FIELD(temp_a2_4,u32,0x3A0);
        dragProduct = MUL(temp_v0_9,temp_a0_16);
        dragQuotient = dragProduct/14680064U;
        temp_a0_16 -= dragQuotient;
        FIELD(temp_a2_4,u32,0x3A0) = temp_a0_16;
        temp_a1_3 = P;
        temp_a0_17 = FIELD(temp_a1_3,u32,0xC);
        FIELD(temp_a1_3,u32,0xC) = (s32) ((u32)temp_a0_17 - (u32)((s32)MUL(temp_v0_9,temp_a0_17) / 14680064));
        break;
    case 2:
        temp_a0_18 = P;
        FIELD(temp_a0_18,u16,0x26) = (s16) ((0x80 - FIELD(temp_a0_18,u8,0x3A4)) * 0x10);
        temp_a0_19 = P;
        FIELD(temp_a0_19,u16,0x28) = (u16) (FIELD(temp_a0_19,u16,0x28) - ((u32) FIELD(temp_a0_19,u32,0x3A0) >> 4));
        temp_v0_10 = P;
        step = func_8001E694(FIELD(temp_v0_10,u8,0x3A4), FIELD(temp_v0_10,u32,0x3A0));
        temp_a0_20 = P;
        FIELD(temp_a0_20,u16,0x2) += (u32)(step >> 8);
        temp_v0_11 = P;
        step = func_8001E5A4(FIELD(temp_v0_11,u8,0x3A4), FIELD(temp_v0_11,u32,0x3A0));
        temp_a0_21 = P;
        FIELD(temp_a0_21,u16,0x6) += (u32)(step >> 8);
        FIELD((P),u32,0xC) = 0;
        FIELD((P),s16,0x3C8) = 0;
        temp_v1_16 = P;
        if ((u32) FIELD(temp_v1_16,u32,0x3A0) >= 0x3001U) {
            FIELD((P),s16,0x4) = (s16) (-0x20 - func_8001E6B8(8));
        } else {
            FIELD(temp_v1_16,s16,0x4) = -0x20;
        }
        temp_a0_22 = P;
        FIELD(scratch,u16,0x2B4) = 0x7FFF;
        temp_v0_12 = FIELD(temp_a0_22,u32,0x3A0);
        FIELD(temp_a0_22,u32,0x3A0) = (u32) (temp_v0_12 - (temp_v0_12 >> 6));
        temp_a1_4 = P;
        temp_v1_17 = FIELD(temp_a1_4,u32,0x3A0);
        FIELD(temp_a1_4,u32,0x3A0) = (u32) (temp_v1_17 - (MUL(temp_v1_17,temp_v1_17) / 14680064U));
        temp_v1_18 = P;
        if ((u32) FIELD(temp_v1_18,u32,0x3A0) < 0x100U) {
            FIELD(temp_v1_18,u8,0x396) = 0U;
        }
        break;
    case 3:
        FIELD(scratch+FIELD(temp_s2,u8,0x398),u8,0x2CF) = 0;
        sideFlag = scratch+(FIELD(temp_s2,u8,0x398)^1);
        sideSet = 1;
        FIELD(sideFlag,u8,0x2CF) = sideSet;
        /* Forget the compiler-known one only after its actual byte store. */
        SIDE_IDENTITY(sideSet);
        FIELD(bank,u8,0xAC4E) = 0xFF;
        FIELD((P),u8,0x3A4) = (u8) FIELD(temp_s2,u8,0x3AA);
        FIELD((P),u32,0x3A0) = (u32) (FIELD(temp_s2,u32,0x3A0) << 8);
        FIELD((P),u32,0xC) = 0;
        temp_a0_23 = P;
        FIELD(scratch,u32,0x2B0) = 0;
        FIELD(temp_a0_23,u16,0x26) = (s16) ((0x80 - FIELD(temp_a0_23,u8,0x3A4)) * 0x10);
        temp_a0_24 = P;
        FIELD(temp_a0_24,u16,0x28) = (u16) (FIELD(temp_a0_24,u16,0x28) - (FIELD(temp_s2,u32,0x3A0) * 0x10));
        temp_v1_19 = FIELD(scratch,u8,0x2A8);
        FIELD(scratch,u8,0x2F2) = 0;
        FIELD(scratch,u16,0x2B4) = 0x7FFF;
        FIELD(scratch,u16,0x2B8) = 0x7FFF;
        FIELD(scratch,u8,0x2A9) = temp_v1_19;
        FIELD(scratch,u8,0x2AC) = temp_v1_19;
        temp_v0_13 = func_8004E6D4(FIELD(temp_s2,u8,0x38E), FIELD(temp_s2,u8,0x390));
        FIELD(scratch,u32,0x13C) = (s32) FIELD(temp_s2,s16,0x2);
        FIELD(scratch,u32,0x140) = (s32) FIELD(temp_s2,s16,0x4);
        FIELD(scratch,u32,0x144) = (s32) FIELD(temp_s2,s16,0x6);
        FIELD(scratch,u16,0x124) = 0;
        temp_v1_20 = 0x1C0 - FIELD((P),u8,0x3A4);
        var_a0_3 = temp_v1_20;
        if (temp_v1_20 < 0) {
            var_a0_3 = temp_v1_20 + 0xFF;
        }
        FIELD(scratch,u16,0x126) = (s16) ((temp_v1_20 - ((u32)(var_a0_3 >> 8) << 8)) * 0x10);
        FIELD(scratch,u16,0x128) = 0;
        scaleXWord = FIELD(temp_s2,u32,0x2C);
        anglePointer = (u8 *)SDK_OR(0x124);
        FIELD(scratch,u32,0x14C) = scaleXWord;
        scaleYWord = FIELD(temp_s2,u32,0x30);
        /* Real initialized base and fields; forget only dead old S0 before
         * the actual matrix-address producer. No incoming value is read. */
        SDK_HANDOFF(scratch,anglePointer,scaleYWord);
        temp_s0 = scratch+0x104;
        IDENTITY(temp_s0);
        FIELD(scratch,u32,0x150) = scaleYWord;
        FIELD(scratch,u32,0x154) = (s32) FIELD(temp_s2,u32,0x34);
        func_800B1488(anglePointer, temp_s0);
        func_800B1348(temp_s0, SDK_OR(0x14C));
        func_800B1318(temp_s0, SDK_OR(0x13C));
        /* Same actual base, freshly handed off after the SDK call. */
        IDENTITY(scratch);
        mirrorSide = FIELD(temp_s2,u8,0x3AC);
        temp_v1_21 = FIELD(temp_v0_13,s16,0x0);
        if (mirrorSide != 0) var_v0_9 = -temp_v1_21;
        else var_v0_9 = temp_v1_21;
        FIELD(scratch,u16,0x134) = var_v0_9;
        FIELD(scratch,u16,0x136) = (u16) FIELD(temp_v0_13,s16,0x2);
        FIELD(scratch,u16,0x138) = (u16) FIELD(temp_v0_13,s16,0x4);
        func_800B12C8((u8 *)SDK_OR(0x104), (u16 *)SDK_OR(0x134), (s32 *)SDK_OR(0x13C));
        temp_a1_5 = P;
        temp_v1_22 = FIELD(temp_a1_5,u8,0x3B1);
        switch (temp_v1_22) {
        case 0:
            FIELD(temp_a1_5,s16,0x2) = (u16) ((s32) ((u32)((s32)FIELD(temp_a1_5,s16,0x2) * 3) + (u32)(s32)FIELD(temp_s2,s16,0x2) + FIELD(scratch,u32,0x13C)) >> 2);
            temp_a1_6 = P;
            FIELD(temp_a1_6,s16,0x4) = (s16) ((s32) ((u32)((s32)FIELD(temp_a1_6,s16,0x4) * 3) + (u32)(s32)FIELD(temp_s2,s16,0x4) + FIELD(scratch,u32,0x140)) >> 2);
            lastActor = P;
            var_v0_10 = (s32) ((u32)((s32)FIELD(lastActor,s16,0x6) * 3) + (u32)(s32)FIELD(temp_s2,s16,0x6) + FIELD(scratch,u32,0x144)) >> 2;
            goto storeBlendedZ;
        case 1:
            FIELD(temp_a1_5,s16,0x2) = (u16) ((s32)((u32)((s32)FIELD(temp_a1_5,s16,0x2) * 2) + (u32)(s32)FIELD(temp_s2,s16,0x2) + FIELD(scratch,u32,0x13C)) / 3);
            temp_a1_7 = P;
            FIELD(temp_a1_7,s16,0x4) = (s16) ((s32)((u32)((s32)FIELD(temp_a1_7,s16,0x4) * 2) + (u32)(s32)FIELD(temp_s2,s16,0x4) + FIELD(scratch,u32,0x140)) / 3);
            lastActor = P;
            var_v0_10 = (s32)((u32)((s32)FIELD(lastActor,s16,0x6) * 2) + (u32)(s32)FIELD(temp_s2,s16,0x6) + FIELD(scratch,u32,0x144)) / 3;
            goto storeBlendedZ;
        case 2:
            FIELD(temp_a1_5,s16,0x2) = (u16) ((s32) ((s16) FIELD(temp_a1_5,s16,0x2) + (u32)(s32)FIELD(temp_s2,s16,0x2) + FIELD(scratch,u32,0x13C)) >> 1);
            temp_a1_8 = P;
            FIELD(temp_a1_8,s16,0x4) = (s16) ((s32) (FIELD(temp_a1_8,s16,0x4) + (u32)(s32)FIELD(temp_s2,s16,0x4) + FIELD(scratch,u32,0x140)) >> 1);
            lastActor = P;
            var_v0_10 = (s32) ((s16) FIELD(lastActor,s16,0x6) + (u32)(s32)FIELD(temp_s2,s16,0x6) + FIELD(scratch,u32,0x144)) >> 1;
storeBlendedZ:
            FIELD(lastActor,s16,0x6) = (s16) var_v0_10;
            temp_v1_23 = P;
            FIELD(temp_v1_23,u8,0x3B1) = (u8) (FIELD(temp_v1_23,u8,0x3B1) + 1);
            break;
        default:
            FIELD((P),s16,0x2) = (u16) ((u16) (u32)(s32)FIELD(temp_s2,s16,0x2) + FIELD(scratch,u32,0x13C));
            FIELD((P),s16,0x4) = (s16) ((u16) (u32)(s32)FIELD(temp_s2,s16,0x4) + FIELD(scratch,u32,0x140));
            FIELD((P),s16,0x6) = (u16) ((u16) (u32)(s32)FIELD(temp_s2,s16,0x6) + FIELD(scratch,u32,0x144));
            temp_a0_25 = P;
            temp_v1_24 = FIELD(temp_a0_25,u8,0x3B1);
            if (temp_v1_24 < 0x20U) {
                FIELD(temp_a0_25,u8,0x3B1) = (u8) (temp_v1_24 + 1);
            }
            break;
        }
        break;
    }
    tailOffsetWord = (u8)((FIELD(scratch,volatile u8,0x2AC)&255)%24U)*1000U;
    OBSERVE(tailOffsetWord);
    temp_s2 = bank + tailOffsetWord;
    var_a2 = -0x3320;
    OBSERVE_MEMORY(temp_s2,var_a2);
    padRawX = FIELD(scratch,u16,0x36);
    padRawZ = FIELD(scratch,u16,0x66);
    OBSERVE_PAIR(padRawX,padRawZ);
    padX = (s16)padRawX;
    padZ = (s16)padRawZ;
    selectedSide = FIELD(temp_s2,u8,0x399);
    if (selectedSide == 0) var_a2 = 0x3320;
    FIELD((P),u8,0x3A8) = func_8005B36C(padX,padZ,var_a2,0);
    if ((FIELD(scratch,volatile u8,0x29A)&255)==1) {
        temp_v1_25 = P;
        temp_v0_14 = FIELD(temp_v1_25,u8,0x3B2);
        if (temp_v0_14 != 0) {
            FIELD(temp_v1_25,u8,0x3B2) = (u8) (temp_v0_14 - 1);
        } else {
            func_8004C0B0();
        }
        temp_a0_26 = P;
        temp_v0_15 = FIELD(temp_a0_26,u8,0x3B0);
        if (temp_v0_15 != 0) {
            FIELD(temp_a0_26,u8,0x3B0) = (u8) (temp_v0_15 - 1);
        }
        func_800A7450();
    } else {
        func_800A8F3C();
        if (FIELD(scratch,u16,0xE0) == 0) {
            temp_v1_26 = P;
            var_v0_11 = (s16) FIELD(temp_v1_26,s16,0x2);
            if (var_v0_11 < 0) {
                var_v0_11 = -var_v0_11;
            }
            if (var_v0_11 >= 0x3361) {
                var_v0_12 = (s16) FIELD(temp_v1_26,s16,0x3C2);
                if (var_v0_12 < 0) {
                    var_v0_12 = -var_v0_12;
                }
                if ((var_v0_12 < 0x3361) && (func_800A8B24() != 0)) {
                    func_800989B4(P);
                }
            }
            temp_v1_27 = FIELD(scratch,volatile u8,0x29A)&255;
            if ((temp_v1_27 != 8) && (temp_v1_27 != 6)) {
                func_800A8B94(P);
            }
        }
    }
    func_8004B414();
}
