#include "common.h"
#define FIELD(base,type,offset) (*(type *)((base)+(offset)))
typedef struct { u32 word[4]; } WordQuad;
/* Both factors are initialized signed words. Signed32 x signed32 fits s64;
 * its low32 equals the wrapping unsigned reference for every word pair.
 * The pinned target keeps this actual full product in HI/LO before the
 * legacy MD-pair projection; a portable backend uses the ordinary cast.
 * In this pinned compiler pair-resident scalar view word0 is HI and word1
 * is LO. This is NOT PS1 memory endianness or a general spilled-union rule;
 * each final native projection must be proved resident and equal to MFLO. */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_PRODUCTS)
#define LOW_WORD(fullValue) \
    ({ long long actualProduct = (fullValue); \
       union { long long full; struct { u32 mdHi, mdLo; } words; } registerView; \
       register u32 productLow __asm__("$8"); \
       registerView.full = actualProduct; \
       productLow = registerView.words.mdLo; \
       __asm__("" : : "r"(productLow)); \
       productLow; })
#else
#define LOW_WORD(fullValue) ((u32)(fullValue))
#endif

/* Matching-only initialized native reciprocal products. The exact u32
 * quotient proofs are in arithmetic-reference-003.json; ordinary division
 * remains the portable reference. MD word0 is proven HI in this allocation. */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_DIVISION)
#define NATIVE_QUOTIENTS 1
#define HIGH_WORD(fullValue) \
    ({ unsigned long long actualProduct = (fullValue); \
       union { unsigned long long full; struct { u32 mdHi, mdLo; } words; } registerView; \
       register u32 productHigh __asm__("$8"); \
       __asm__("" : : "x"(actualProduct)); \
       registerView.full = actualProduct; \
       productHigh = registerView.words.mdHi; \
       __asm__("" : : "r"(productHigh)); \
       productHigh; })
#else
#define NATIVE_QUOTIENTS 0
#endif

#define TARGET (*(u8 **)(scratch+0x2F4))
extern void func_800171DC(void);
extern u8 *func_8001D004(u32);
extern s32 func_8001E5A4(u32,s32);
extern s32 func_8001E694(u32,s32);
extern s32 func_8001E6B8(s32);
extern void func_800479B8(u8 *,u32);
extern void func_80049A94(u8 *,u32,u32,s32,s32);
extern void func_8004A0B0(u8 *,u32);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern void func_80051A84(u8 *);
extern void func_80059250(u8 *);
extern void func_80059420(u8 *,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B61C(u32,u32,u32,u32);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_8005C7A0(u32);
extern void func_8005C7EC(u8 *);
extern void func_80076D44(void);
extern void func_80079BA0(u8 *);
extern s32 func_80083D94(u8,u8);
extern s32 func_80083E88(u8 *);
extern void func_8009574C(void);
extern void func_800AB620(s32);
extern u8 D_800CA5C4[];
extern s8 D_800E6D60;
extern s32 D_800E7658;
extern u8 D_800E7DE9;
extern s8 D_800F0EA1;
extern s16 D_800F3566;
extern u8 D_800FF748[];
extern u8 D_8010A400;
extern u8 D_8010C32C[];
#define playerStatWords ((u32 *)D_8010C32C)
#define playerStatBytes ((u8 *)D_8010C32C)

void func_800828C8(u8 *input) {
    u8 *actor = input;
    u8 *messageTable;
    u32 selectedHalf;
    u32 recordOffset;
    register u8 *selectedRecordWork __asm__("$2");
    register u8 *bank __asm__("$19");
    u8 *scratch = (u8 *)0x1F800000;
    s16 targetZHalf;
#if NATIVE_QUOTIENTS
    register u32 reciprocalMagic __asm__("$3");
    unsigned long long divisionProduct;
    register u32 messageQuotient __asm__("$5");
    register u32 messageQuotient2 __asm__("$6");
    u32 frameMagic;
    u32 frameWord;
    unsigned long long frameProduct;
    u8 *frameActor;
    u32 animationTwo;
    register u32 frameQuotient __asm__("$3");
#endif
    register u16 loadedCoordinate __asm__("$8");
    u8 secondMode;
    u32 defaultAnimation;
    u32 targetWord;
    u32 statPlayer;
    u32 statSide;
    u32 statPlayerOffset;
    u32 statSideOffset;
    u32 statWord;
    u32 statByte;
    s32 statBound;
    u32 statTen;
    u32 actorMask;
    u32 controllerBits;
    s32 signHigh;
    s32 sign;
    u32 var_a1;
    u8 *animationActor;
    u32 var_a1_2;
    u8 *celebrationActor;
    register s32 facingWord __asm__("$4");
    s32 targetZWord;
    long long coordinateProduct;
    long long negativeFullProduct;
    register s32 targetX __asm__("$19");
    s32 var_v0_6;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1_12;
    s32 temp_v1_2;
    s32 temp_v1_6;
    s32 temp_v1_9;
    s32 var_v0;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_9;
    u16 temp_a0;
    u16 temp_v0_5;
    s32 temp_v1_17;
    u32 var_v0_2;
    u32 temp_v0;
    u32 temp_v0_12;
    u32 temp_v0_9;
    u32 temp_v1_10;
    u32 temp_v1_11;
    u32 temp_v1_15;
    u32 temp_v1_16;
    u32 temp_v1_4;
    u32 temp_v1_7;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u32 temp_a0_3;
    u32 temp_a0_5;
    register u32 temp_a0_6 __asm__("$4");
    u8 temp_a0_7;
    u32 directionWord;
    u32 angleDifference;
    u32 reverseDifference;
    u32 nearHeading;
    register u32 smallRandom __asm__("$2");
    u8 temp_a1_2;
    u8 temp_a1_5;
    u8 temp_a2;
    u8 temp_a2_2;
    u8 temp_v0_10;
    u8 temp_v0_11;
    register u32 arrivedHeading __asm__("$4");
    u32 wantedHeading;
    u32 temp_v0_8;
    u8 temp_v1;
    u32 temp_v1_3;
    u32 twistSide;
    register u32 var_a0_2 __asm__("$4");
    u32 var_v0_3;
    u32 messageParity;
    u32 messageSelector;
    u32 messageSelector2;
    u32 messageHalf;
    u32 messageHalf2;
    u8 *messageEntry;
    register u32 messageCode __asm__("$2");
    register u32 var_v0_7 __asm__("$2");
    u8 var_v0_8;
    u8 *temp_a1;
    u8 *temp_a1_4;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_v0_2;
    register u32 statIndex __asm__("$2");
    register u32 counterSide __asm__("$3");
    u8 *temp_v1_5;
    u8 *temp_v1_8;

    bank = D_800FF748;
    temp_v1 = FIELD(actor,u8,0x397);
    switch (temp_v1) {
    case 0x0:
        FIELD(actor,u8,0x3A7) = 1;
        FIELD(actor,u32,0x3A0) = 0U;
    default:
stateFinished:
        goto finish;
    case 0x1:
        FIELD(actor,u8,0x3A7) = 1;
        if ((D_800E7658 >= 0x10) && (FIELD(scratch,u8,0x309) != 0)) {
            func_80059250(actor);
            FIELD(scratch,u16,0x294) = 0U;
            FIELD(scratch,u16,0x296) = 0U;
            if ((u32) (FIELD(scratch,u8,0x2E2) - 2) < 2U) {
                selectedHalf = D_8010A400 & 1;

                recordOffset = selectedHalf * 40 + 0x65E0;

                selectedRecordWork = bank + recordOffset;

                FIELD(selectedRecordWork,u8,4) = 1;
            } else {
                secondMode = FIELD(scratch,volatile u8,0x2E2);

                FIELD(bank,u8,0x65E4) = 1;
                if ((secondMode & 255) == 1) FIELD(bank,u8,0x660C) = 1;
            }
            goto nextPhase;
        }
        goto stateFinished;
    case 0x2:
        FIELD(actor,u8,0x3A7) = 1;
        temp_a0 = FIELD(scratch,u16,0x296);
        if ((s16) temp_a0 < 0x5A) {
            FIELD(scratch,u16,0x296) = (u16) (temp_a0 + 1);
            FIELD(scratch,u16,0x294) = 0U;
        } else if ((s16) temp_a0 != 0xFF) {
            FIELD(scratch,u16,0x296) = 0xFFU;
            func_800AB620(0x516);
        } else {
            FIELD(scratch,u16,0x294) = (u16) (FIELD(scratch,u16,0x294) + 1);
            func_8005C7EC(actor);
            if ((FIELD(actor,u8,0x39A) != 0) && ((u16) FIELD(scratch,u16,0x294) >= 0x1EU)) {
                temp_v0 = func_8001E6B8(0xA);
                switch (temp_v0) {
                case 0:
                case 1:
                    FIELD(actor,u16,0x3D4) = 0x6000U;
                    break;
                case 2:
                case 3:
                    FIELD(actor,u16,0x3D4) = 0x2000U;
                    break;
                case 4:
                case 5:
                    FIELD(actor,u16,0x3D4) = 0xC000U;
                    break;
                case 6:
                case 7:
                    FIELD(actor,u16,0x3D4) = 0x8000U;
                    break;
                case 8:
                    FIELD(actor,u16,0x3D4) = 0x4000U;
                    break;
                case 9:
                    FIELD(actor,u16,0x3D4) = 0U;
                    break;
                }
                FIELD(actor,u16,0x3D6) = (u16) FIELD(scratch,u16,0x12+FIELD(actor,u8,0x398)*2);
            }
            actorMask = FIELD(actor,u16,0x3D6);
            controllerBits = FIELD(scratch,u16,0x12+FIELD(actor,u8,0x398)*2);
            if ((controllerBits & actorMask) || ((u16) FIELD(scratch,u16,0x294) >= 0x12DU)) {
                if ((FIELD(scratch,u8,0x29A) & 0xFF) == 8) {
                    facingWord = -1;
                } else {
                    facingWord = -1;
                    if (FIELD(actor,u8,0x399) == 0) {
                        facingWord = 1;
                    }
                }

                temp_v1_2 = FIELD(actor,u16,0x3D4) & 0xE000;
                switch (temp_v1_2) {
                case 0xC000:
                    D_800F0EA1 = 3;
                    signHigh = (s32)((u32)facingWord << 16);

                    sign = signHigh >> 16;
                    targetWord = sign * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    if (func_80083E88(actor) & 0xFF) {
                        var_v0 = func_8001E6B8(0x100) + 0x332;
                    } else {
                        var_v0 = (s16)func_8005C7A0(0x40) + 0x280;
                    }
                    targetZHalf = LOW_WORD((long long)var_v0 * sign);
                    goto strong;
                case 0x6000:
                    D_800F0EA1 = 5;
                    signHigh = (s32)((u32)facingWord << 16);

                    sign = signHigh >> 16;
                    targetWord = sign * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    if (func_80083E88(actor) & 0xFF) {
                        negativeFullProduct = (long long)(s32)(-0x332 - func_8001E6B8(0x100)) * sign;
                    } else {
                        negativeFullProduct = (long long)(s32)(-((s16)func_8005C7A0(0x40) + 0x280)) * sign;
                    }
                    targetZWord = LOW_WORD(negativeFullProduct);

                    targetZHalf = targetZWord;
                    goto strong;
                case 0x8000:
                    signHigh = (s32)((u32)facingWord << 16);

                    sign = signHigh >> 16;
                    targetWord = sign * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    D_800F0EA1 = 0;
                    targetZHalf = LOW_WORD((long long)(s32)((s16)func_8005C7A0(0x40) + 0x280) * sign);
                    FIELD(actor,u16,0x3C6) = 0x12U;
                    if (func_80083E88(actor) & 0xFF) {
                        if (func_8001E6B8(2) != 0) {
                            var_v0_2 = func_8001E6B8(4);
                            __asm__("" : : "r"(var_v0_2));
                            var_v0_2 += 0x14;
                            goto height;
                        } else {
                            coordinateProduct = (long long)(s32)(func_8001E6B8(0x100) + 0x332) * sign;
                            goto coordinate;
                        }
                    }
                    goto weak;
                case 0x2000:
                    signHigh = (s32)((u32)facingWord << 16);

                    sign = signHigh >> 16;
                    targetWord = sign * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    D_800F0EA1 = 2;
                    targetZHalf = LOW_WORD((long long)(s32)(-((s16)func_8005C7A0(0x40) + 0x280)) * sign);
                    FIELD(actor,u16,0x3C6) = 0x12U;
                    if (func_80083E88(actor) & 0xFF) {
                        if (func_8001E6B8(2) != 0) {
                            var_v0_2 = func_8001E6B8(4) + 0x14;
                            goto height;
                        }
                        coordinateProduct = (long long)(s32)(-0x332 - func_8001E6B8(0x100)) * sign;
coordinate:
                        targetZHalf = LOW_WORD(coordinateProduct);
                        goto weak;
                    }
                    goto weak;
                case 0x4000:
                    facingWord = (s16)facingWord;
                    targetWord = facingWord * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    D_800F0EA1 = 4;
                    targetZHalf = (s16)func_8005C7A0(0x80);
strong:
                    FIELD(actor,u16,0x3C6) = 3;
                    FIELD(actor,s16,0x3C2) = 1;
                    break;
                default:
                    defaultAnimation = 1;
                    __asm__("" : : "r"(defaultAnimation));
                    facingWord = (s16)facingWord;
                    D_800F0EA1 = defaultAnimation;
                    __asm__("" : : "m"(D_800F0EA1));
                    targetWord = facingWord * 0x3320;
                    __asm__("" :  : "r"(targetWord));
                    targetX = targetWord;
                    targetZHalf = (s16)func_8005C7A0(0x60);
                    if (func_80083E88(actor) & 0xFF) {
                        var_v0_2 = func_8001E6B8(4) + 0x18;
                    } else {
                        var_v0_2 = 0x12;
                    }
height:
                    FIELD(actor,u16,0x3C6) = var_v0_2;
weak:
                    FIELD(actor,s16,0x3C2) = 0;
                    break;
                }
                statPlayer = FIELD(actor,u8,0x392);
                statSide = FIELD(actor,u8,0x398);
                statPlayerOffset = statPlayer * 12;

                statSideOffset = statSide * 264;

                statPlayerOffset += statSideOffset;

                statWord = FIELD((u8 *)playerStatWords,u32,statPlayerOffset);

                /* Signed bound includes zero and negatives. The real helper
                 * retains its zero branch and faults for INT_MIN % -1;
                 * no successful value is invented for that helper input. */
                statBound = (s32)(9 - ((statWord >> 4) & 15)) >> 1;
                FIELD(actor,u16,0x3C6) += func_8001E6B8(statBound);
                __asm__("" :  : "m"(targetZHalf));
                loadedCoordinate = (u16)targetZHalf;

                temp_v0_2 = TARGET;
                FIELD(actor,u8,0x3AB) = func_8005B61C(FIELD(temp_v0_2,s16,0x2), FIELD(temp_v0_2,s16,0x6), (s16)targetX, (s16)loadedCoordinate);
                if ((FIELD(scratch,u8,0x29A) & 0xFF) != 8) {
                statPlayer = FIELD(actor,u8,0x392);
                statSide = FIELD(actor,u8,0x398);
                statPlayerOffset = statPlayer * 12;

                statSideOffset = statSide * 264;

                statPlayerOffset += statSideOffset;

                    statByte = FIELD(playerStatBytes,u8,statPlayerOffset);

                    statTen = 10;
                    FIELD(actor,u8,0x3AB) += func_8005C7A0(statTen - (statByte >> 4));
                }
                FIELD(scratch,u8,0x2C0) = 1;
                FIELD(scratch,u16,0x294) = 0U;
                func_8005BA30(actor, 0xF, 0);
                if (FIELD(actor,s16,0x3C2) == 0) {
                    FIELD(actor,u8,0x397) = 3U;
                } else {
                    twistSide = FIELD(actor,u8,0x3AC);
                    temp_v1_3 = FIELD(actor,u8,0x3AA);

                    if (twistSide != 0) {
                        var_v0_3 = temp_v1_3 + 4;
                    } else {
                        var_v0_3 = temp_v1_3 - 4;
                    }
                    FIELD(actor,u8,0x3AA) = var_v0_3;
                    FIELD(actor,u8,0x3A4) = var_v0_3;
                    FIELD(actor,u8,0x397) = 5U;
                }
            }
        }
        goto stateFinished;
    case 0x3:
        FIELD(actor,u8,0x3A7) = 1;
        func_8005BD1C(actor);
        func_80079BA0(actor);
        if (FIELD(actor,u8,0x390) == 0x1A) {
            FIELD(actor,u8,0x3AA) = func_8005B7CC(FIELD(actor,u8,0x3AB), FIELD(actor,u8,0x3AA), 0xA);
            func_8004B0F0(actor, FIELD(actor,u8,0x3AB), 0xBC, (s16) FIELD(actor,u16,0x3C6));
            temp_a1 = TARGET;
            FIELD(temp_a1,s16,0x3CA) = (s16) ((u32) ((FIELD(temp_a1,u8,0x3A4) - FIELD(actor,u8,0x3AA)) & 0xFF) < 0x81U);
            temp_s1 = TARGET;
            temp_a0_2 = 0xC - func_8001E6B8(2);
            temp_a2 = FIELD(actor,u8,0x3AA);
            temp_a1_2 = FIELD(TARGET,u8,0x3A4);
            temp_v1_4 = (temp_a2 - temp_a1_2) & 0xFF;
            if (temp_v1_4 >= 0x81U) {
                var_v0_4 = (s32) ((temp_a1_2 - temp_a2) & 0xFF) >> 6;
            } else {
                var_v0_4 = (s32) temp_v1_4 >> 6;
            }
            FIELD(temp_s1,s16,0x3C8) = (s16) (temp_a0_2 - var_v0_4);
            FIELD(TARGET,s16,0x2) = (s16) FIELD(scratch,u16,0x036);
            FIELD(TARGET,s16,0x6) = (s16) FIELD(scratch,u16,0x066);
            FIELD(TARGET,u8,0x396) = 4;
            FIELD(scratch,s32,0x2B0) = 9;
            func_8009574C();
            func_800AB620(0x507);
            FIELD(actor,u8,0x397) = (u8) (FIELD(actor,u8,0x397) + 1);
            if ((FIELD(scratch,u8,0x29A) & 0xFF) != 8) {
                func_80049A94(actor, 2, 0, (s16) FIELD(scratch,u16,0x2B4), (s32) (s16) FIELD(scratch,u16,0x2B6));
                FIELD(scratch,u8,0x2F2) = 3;
                func_80051A84(scratch+0x1F0);
                *(WordQuad *)(scratch+0x210) = *(WordQuad *)(scratch+0x1F0);
                *(WordQuad *)(scratch+0x220) = *(WordQuad *)(scratch+0x200);
                counterSide = FIELD(actor,u8,0x398);
                counterSide = (u32)bank + counterSide;
                temp_v1_5 = (u8 *)(counterSide + 0x8EC8);

                FIELD(temp_v1_5,u8,0) = (u8) (FIELD(temp_v1_5,u8,0) + 1);
                counterSide = FIELD(actor,u8,0x398);
                temp_a0_3 = FIELD(actor,u8,0x392);

                statIndex = counterSide * 22;
                statIndex += (u32)bank;

                statIndex += 0x88D1;

                temp_v0_3 = (u8 *)(statIndex + temp_a0_3);

                *temp_v0_3 += 1;
                func_80076D44();
                FIELD(scratch,u8,0x1E8) = 1;
                *(WordQuad *)(scratch+0x210) = *(WordQuad *)(scratch+0x1F0);
                *(WordQuad *)(scratch+0x220) = *(WordQuad *)(scratch+0x200);
                FIELD(scratch,u8,0x2F0) = 0;
                FIELD(scratch,u8,0x2F2) = 0;
            }
        }
        goto stateFinished;
    case 0x4:
        FIELD(actor,u8,0x3A7) = 1;
        func_8005BD1C(actor);
        func_80079BA0(actor);
        if (FIELD(actor,u8,0x390) == 0x2B) {
            temp_v1_6 = FIELD(scratch,u8,0x29A) & 0xFF;
            if (temp_v1_6 == 8) {
                FIELD(actor,u8,0x397) = 7U;
                FIELD(actor,u8,0x3B0) = 0;
                FIELD(scratch,u16,0x294) = 0U;
            } else {
                if (temp_v1_6 == 1) {
                    FIELD(scratch,u8,0x1E8) = 0;
                }
                FIELD(actor,u8,0x396) = 0;
                FIELD(actor,u8,0x397) = 0U;
            }
        }
        goto stateFinished;
    case 0x5:
        func_8005BD1C(actor);
        func_80079BA0(actor);
        if (FIELD(actor,u8,0x390) == 0x10) {
            animationActor = actor;
            var_a1 = 0x10;
            goto animation;
        }
        goto stateFinished;
    case 0x6:
        func_8005BD1C(actor);
        if ((u8) FIELD(actor,u8,0x390) < 0xBU) {
            func_8004A0B0(actor, 2);
        }
        if (FIELD(actor,u8,0x390) == 9) {
            func_8004B0F0(actor, FIELD(actor,u8,0x3AB), 0xB4, (s16) FIELD(actor,u16,0x3C6));
            temp_a1_4 = TARGET;
            FIELD(temp_a1_4,s16,0x3CA) = (s16) ((u32) ((FIELD(temp_a1_4,u8,0x3A4) - FIELD(actor,u8,0x3AA)) & 0xFF) < 0x81U);
            temp_s1_2 = TARGET;
            temp_a0_4 = 0xC - func_8001E6B8(2);
            temp_a2_2 = FIELD(actor,u8,0x3AA);
            temp_a1_5 = FIELD(TARGET,u8,0x3A4);
            temp_v1_7 = (temp_a2_2 - temp_a1_5) & 0xFF;
            if (temp_v1_7 >= 0x81U) {
                var_v0_5 = (s32) ((temp_a1_5 - temp_a2_2) & 0xFF) >> 6;
            } else {
                var_v0_5 = (s32) temp_v1_7 >> 6;
            }
            FIELD(temp_s1_2,s16,0x3C8) = (s16) (temp_a0_4 - var_v0_5);
            FIELD(TARGET,u8,0x396) = 4;
            FIELD(scratch,s32,0x2B0) = 9;
            func_8009574C();
            func_800AB620(0x507);
            FIELD(actor,u8,0x3AB) = (u8) FIELD(TARGET,u8,0x3A4);
            if ((FIELD(scratch,u8,0x29A) & 0xFF) == 2) {
                func_80049A94(actor, 2, 0, (s16) FIELD(scratch,u16,0x2B4), (s32) (s16) FIELD(scratch,u16,0x2B6));
                FIELD(scratch,u8,0x2F2) = 3;
                func_80051A84(scratch+0x1F0);
                *(WordQuad *)(scratch+0x210) = *(WordQuad *)(scratch+0x1F0);
                *(WordQuad *)(scratch+0x220) = *(WordQuad *)(scratch+0x200);
                counterSide = FIELD(actor,u8,0x398);
                counterSide = (u32)bank + counterSide;
                temp_v1_8 = (u8 *)(counterSide + 0x8EC8);

                FIELD(temp_v1_8,u8,0) = (u8) (FIELD(temp_v1_8,u8,0) + 1);
                counterSide = FIELD(actor,u8,0x398);
                temp_a0_5 = FIELD(actor,u8,0x392);

                statIndex = counterSide * 22;
                statIndex += (u32)bank;

                statIndex += 0x88D1;

                temp_v0_4 = (u8 *)(statIndex + temp_a0_5);

                *temp_v0_4 += 1;
                func_80076D44();
                FIELD(scratch,u8,0x1E8) = 1;
                *(WordQuad *)(scratch+0x210) = *(WordQuad *)(scratch+0x1F0);
                *(WordQuad *)(scratch+0x220) = *(WordQuad *)(scratch+0x200);
                FIELD(scratch,u8,0x2F0) = 0;
                FIELD(scratch,u8,0x2F2) = 0;
            }
        }
        if (FIELD(actor,u8,0x390) == 0x16) {
            temp_v1_9 = FIELD(scratch,u8,0x29A) & 0xFF;
            if (temp_v1_9 == 8) {
                FIELD(actor,u8,0x397) = 7U;
                FIELD(actor,u8,0x3B0) = 0;
                FIELD(scratch,u16,0x294) = 0U;
                goto block_97;
            }
            if (temp_v1_9 == 1) {
                FIELD(scratch,u8,0x1E8) = 0;
            }
            FIELD(actor,u8,0x396) = 0;
            FIELD(actor,u8,0x397) = 0U;
            return;
        }
block_97:
        FIELD(actor,u32,0x3A0) = (u32) FIELD(D_800CA5C4,u8,FIELD(actor,u8,0x390));
        goto stateFinished;
    case 0x7:
        temp_v1_10 = FIELD(actor,u32,0x3A0);
        FIELD(actor,u8,0x3A7) = 1;
        if (temp_v1_10 < 0x13U) {
            FIELD(actor,u32,0x3A0) = 0U;
        } else {
            FIELD(actor,u32,0x3A0) = (u32) (temp_v1_10 - 0x12);
        }
        temp_v0_5 = FIELD(scratch,u16,0x294) + 1;
        temp_v1_11 = temp_v0_5 & 0xFFFF;
        FIELD(scratch,u16,0x294) = temp_v0_5;
        if (temp_v1_11 >= 0xCU) {
            if (temp_v1_11 < 0x3CU) {
                if ((u32) ((func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, 0) - FIELD(TARGET,u8,0x3A4)) & 0xFF) >= 0x81U) {
                    if ((s32)((FIELD(TARGET,u8,0x3A4) - func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, 0)) & 0xFF) < 0x30) {
                        goto block_113;
                    }
                    goto block_107;
                }
                if ((s32)((func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, 0) - FIELD(TARGET,u8,0x3A4)) & 0xFF) >= 0x30) {
block_107:
                    if (FIELD(scratch,u16,0x0E0) == 0) {
                        var_v0_6 = FIELD(TARGET,s16,0x6);
                        if (var_v0_6 < 0) {
                            var_v0_6 = -var_v0_6;
                        }
                        if ((var_v0_6 >= 0x433) || ((temp_v1_12 = FIELD(scratch,s32,0x2B0), (temp_v1_12 != 0xB)) && (temp_v1_12 != 0xD))) {
                            goto block_113;
                        }
                    } else {
                        goto block_113;
                    }
                } else {
                    goto block_113;
                }
            } else {
block_113:
                if (D_800E7DE9 == 1) {
                    messageTable = func_8001D004(0x3F);
                    messageSelector = D_8010A400;
#if NATIVE_QUOTIENTS
                    __asm__("" : : "r"(messageSelector) : "$3");
#else

#endif
#if NATIVE_QUOTIENTS
                    reciprocalMagic = 0xCCCCCCCDU;
                    divisionProduct = (unsigned long long)messageSelector * reciprocalMagic;

#endif
                    messageParity = messageSelector & 1;

                    messageHalf = messageParity * 5;

#if NATIVE_QUOTIENTS
                    messageQuotient = HIGH_WORD(divisionProduct) >> 3;
                __asm__("" : : "r"(messageQuotient));
                    messageHalf += ((messageSelector - messageQuotient * 10U) & 255) >> 1;
#else
                    messageHalf += ((messageSelector % 10U) & 255) >> 1;
#endif

                    messageEntry = (u8 *)(messageHalf * 12 + (u32)messageTable);
                    messageCode = 0x80;

                    D_800E6D60 = messageHalf;
                    FIELD(messageEntry,u8,3) = messageCode;
                    if ((func_80083D94(FIELD(scratch,u8,0x2DB), FIELD(scratch,u8,0x2DC)) & 0xFF) && func_8001E6B8(3) != 0) {
                        var_v0_7 = 0x30;
                    } else {
                        temp_v0_6 = func_8001E6B8(0x10);
                        if (temp_v0_6 < 0xA) {
                            smallRandom = temp_v0_6 < 3;

                            if (smallRandom) {
                                var_v0_7 = 0x50;
                                goto selectedPhase;
                            }
                            var_v0_7 = 0x40;
                            goto selectedPhase;
                        } else var_v0_7 = 0x50;
                    }
selectedPhase:
                    FIELD(actor,u8,0x397) = var_v0_7;
                    celebrationActor = actor;
                    var_a1_2 = 1;
                } else {
                    D_800E7DE9 = 0;
                    func_800AB620(0x51C);
                    messageTable = func_8001D004(0x3F);
                    messageSelector2 = D_8010A400;
#if NATIVE_QUOTIENTS
                    __asm__("" : : "r"(messageSelector2) : "$3");
#else

#endif
#if NATIVE_QUOTIENTS
                    reciprocalMagic = 0xCCCCCCCDU;
                    divisionProduct = (unsigned long long)messageSelector2 * reciprocalMagic;

#endif
                    messageParity = messageSelector2 & 1;

                    messageHalf2 = messageParity * 5;

#if NATIVE_QUOTIENTS
                    messageQuotient2 = HIGH_WORD(divisionProduct) >> 3;
                __asm__("" : : "r"(messageQuotient2));
                    messageHalf2 += ((messageSelector2 - messageQuotient2 * 10U) & 255) >> 1;
#else
                    messageHalf2 += ((messageSelector2 % 10U) & 255) >> 1;
#endif

                    messageEntry = (u8 *)(messageHalf2 * 12 + (u32)messageTable);
                    messageCode = 0x90;

                    D_800E6D60 = messageHalf2;
                    FIELD(messageEntry,u8,3) = messageCode;
                    temp_v0_7 = func_8001E6B8(0x10);
                    if (temp_v0_7 >= 0) {
                        if (temp_v0_7 < 4) {
                            func_8005BA30(actor, 0x33, 0);
                            var_v0_8 = 0x68;
                        } else if (temp_v0_7 < 0xC) {
                            func_8005BA30(actor, 0x37, 0);
                            var_v0_8 = 0x70;
                        } else {
                            goto block_126;
                        }
                    } else {
block_126:
                        func_8005BA30(actor, 0x38, 0);
                        var_v0_8 = 0x78;
                    }
                    FIELD(actor,u8,0x397) = var_v0_8;
                    celebrationActor = actor;
                    var_a1_2 = 0;
                }

                func_80059420(celebrationActor, var_a1_2);
                FIELD(scratch,u16,0x294) = 0U;
                FIELD(bank,u8,0x65E4) = 0;
                FIELD(bank,u8,0x660C) = 0;
                func_800171DC();
            }
        }
        goto stateFinished;
    case 0x40:
        func_8005BD1C(actor);
        directionWord = func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, FIELD(actor,s16,0x3C4));
        temp_a0_6 = FIELD(actor,u8,0x3AA);
        temp_v0_8 = directionWord;
        angleDifference = temp_v0_8 - temp_a0_6;

        temp_v1_15 = angleDifference & 0xFF;
        if (temp_v1_15 >= 0x81U) {
            reverseDifference = (temp_a0_6 - temp_v0_8) & 0xFF;
            var_a0_2 = temp_v0_8 & 0xFF;
            if ((s32)reverseDifference < 0x21) goto block_133;

            goto block_137;
        }
        nearHeading = (s32)temp_v1_15 < 0x21;

        var_a0_2 = temp_v0_8 & 0xFF;
        if (nearHeading) {
block_133:
            FIELD(actor,u8,0x3AA) = func_8005B7CC(var_a0_2, FIELD(actor,u8,0x3AA), 0xC);
            FIELD(actor,u8,0x3A4) = temp_v0_8;
            if (FIELD(actor,u16,0x38E) != 2) {
#if NATIVE_QUOTIENTS
                frameMagic = 0x38E38E39U;
                frameWord = FIELD(actor,u8,0x390);
                frameProduct = (unsigned long long)frameWord * frameMagic;

                frameActor = actor;
                animationTwo = 2;

                frameQuotient = HIGH_WORD(frameProduct) >> 2;
                __asm__("" : : "r"(frameQuotient));
                func_8005BA30(frameActor, animationTwo, (frameWord - frameQuotient * 18U) & 255);
#else
                func_8005BA30(actor, 2, ((u32)FIELD(actor,u8,0x390) % 18U) & 0xFF);
#endif
            }
            temp_v0_9 = FIELD(actor,u32,0x3A0) + 0xC;
            FIELD(actor,u32,0x3A0) = temp_v0_9;
            if (temp_v0_9 >= 0x31U) {
                FIELD(actor,u32,0x3A0) = 0x30U;
            }
        } else {
block_137:
            if (FIELD(actor,u16,0x38E) != 5) {
                func_8005BA30(actor, 5, 0);
            }
            temp_v0_10 = func_8005B7CC(temp_v0_8 & 0xFF, FIELD(actor,u8,0x3AA), 8);
            FIELD(actor,u8,0x3AA) = temp_v0_10;
            FIELD(actor,u8,0x3A4) = temp_v0_10;
        }
        goto stateFinished;
    case 0x50:
        func_8005BA30(actor, 5, 0);
        FIELD(actor,u8,0x3AB) = func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, FIELD(actor,s16,0x3C4));
        FIELD(actor,u8,0x397) = (u8) (FIELD(actor,u8,0x397) + 1);
        /* fallthrough */
    case 0x51:
        func_8005BD1C(actor);
        temp_v0_11 = func_8005B7CC(FIELD(actor,u8,0x3AB), FIELD(actor,u8,0x3AA), 8);
        FIELD(actor,u8,0x3AA) = temp_v0_11;
        FIELD(actor,u8,0x3A4) = temp_v0_11;
        arrivedHeading = FIELD(actor,u8,0x3AA);
        wantedHeading = FIELD(actor,u8,0x3AB);
        if (arrivedHeading == wantedHeading) {
            __asm__ volatile("" :  : "r"(wantedHeading));
            goto nextPhase;
        }
        goto stateFinished;
    case 0x52:
        func_8005BD1C(actor);
        FIELD(actor,s32,0x8) = func_8001E694(FIELD(actor,u8,0x3A4), 0xC);
        FIELD(actor,s32,0x10) = func_8001E5A4(FIELD(actor,u8,0x3A4), 0xC);
        FIELD(actor,s16,0x2) = (s16) ((u32)(u16) FIELD(actor,s16,0x2) + (u32)FIELD(actor,s32,0x8));
        FIELD(actor,s16,0x6) = (s16) ((u32)(u16) FIELD(actor,s16,0x6) + (u32)FIELD(actor,s32,0x10));
        goto stateFinished;
    case 0x30:
        func_8005BD1C(actor);
        FIELD(scratch,u16,0x0F8) = 0;
        FIELD(scratch,u16,0x0FC) = 0;
        func_800479B8(actor, 0);
        temp_a0_7 = FIELD(actor,u8,0x3AA);
        temp_v1_16 = -(s32) temp_a0_7 & 0xFF;
        if (temp_v1_16 >= 0x81U) {
            if ((s8) temp_a0_7 < 0x10) {
                goto block_148;
            }
        } else if ((s32) temp_v1_16 < 0x10) {
block_148:
            FIELD(actor,u8,0x3B0) = 2;
            if (FIELD(actor,u16,0x38E) != 0x26) {
                func_8005BA30(actor, 0x26, 0xA);
            }
            FIELD(actor,u8,0x3AB) = func_8005B36C(FIELD(actor,s16,0x2), FIELD(actor,s16,0x6), 0, 0);
            D_800F3566 = 0x80;
            FIELD(actor,u8,0x396) = 0x33;
            FIELD(actor,u8,0x397) = 0x40U;
        }
        goto stateFinished;
    case 0x68:
        if ((u8) FIELD(actor,u8,0x390) < 0xFU) {
            goto advanceAnimation;
        }
        goto stateFinished;
    case 0x70:
        if ((u8) FIELD(actor,u8,0x390) < 0x1BU) {
            goto advanceAnimation;
        }
        goto stateFinished;
    case 0x78:
        if ((u8) FIELD(actor,u8,0x390) < 0xDU) {
            goto advanceAnimation;
        }
        goto stateFinished;
    case 0x80:
        if ((u8) FIELD(actor,u8,0x390) < 0x2DU) {
            goto advanceAnimation;
        }
        goto stateFinished;
    case 0x88:
        if (FIELD(actor,u16,0x38E) != 0x5A) {
            func_8005BA30(actor, 0x5A, 0);
        }
        FIELD(actor,u32,0x3A0) = 0U;
        FIELD(actor,u8,0x397) = 0x90U;
        goto stateFinished;
    case 0x98:
        if (FIELD(actor,u16,0x38E) != 1) {
            func_8005BA30(actor, 1, 0);
        }
        func_8005BD1C(actor);
        FIELD(actor,u8,0x3AA) = func_8005B7CC(0U, FIELD(actor,u8,0x3AA), 8);
        goto stateFinished;
    case 0x60:
        temp_v0_12 = func_8001E6B8(8);
        switch (temp_v0_12) {
        case 0:
        case 1:
            animationActor = actor;
            var_a1 = 0x38;
            break;
        case 2:
        case 3:
        case 4:
            animationActor = actor;
            var_a1 = 0x37;
            break;
        case 5:
        case 6:
        case 7:
        default:
            animationActor = actor;
            var_a1 = 0x33;
            break;
        }
animation:

        func_8005BA30(animationActor,var_a1,0);
nextPhase:
        FIELD(actor,u8,0x397) = FIELD(actor,u8,0x397)+1;
        goto finish;
    case 0x61:
        temp_v1_17 = FIELD(actor,u16,0x38E);
        switch (temp_v1_17) {
        case 0x33:
            temp_v1_17 = FIELD(actor,u8,0x390);
            var_v0_9 = 0xF;
            goto compareFrame;
        case 0x37:
            temp_v1_17 = FIELD(actor,u8,0x390);
            var_v0_9 = 0x1B;
            goto compareFrame;
        case 0x38:
            temp_v1_17 = FIELD(actor,u8,0x390);
            var_v0_9 = 0xD;
            break;
        default:
            goto finish;
        }
compareFrame:

        if (temp_v1_17 != var_v0_9) goto advanceAnimation;
        goto stateFinished;
     case 0x90:
        goto advanceAnimation;
    }
    goto finish;
advanceAnimation:
    func_8005BD1C(actor);
finish:
    func_8005B908(actor);
}
