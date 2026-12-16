#include "common.h"

/* Empty matching aids carry initialized C values or constrain scheduling.
 * Their physical producers, lifetimes and ordinary arithmetic references are
 * recorded in the accompanying source-bound proof. Field accesses retain the
 * original widths and callback-separated reloads. */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
#define REG(x) __asm__(x)
#define IDENT(v) __asm__("" : "=r"(v) : "0"(v))
#define OWN_POINT(v) __asm__ volatile("" : "=r"(v) : "0"(v) : "$6", "$17")
#define OFFSET_POINT(v) __asm__ volatile("" : "=r"(v) : "0"(v) : "$17")
#define ORDER(v) __asm__ volatile("" : "=r"(v) : "0"(v))
#define OBSERVE(v) __asm__("" : : "r"(v))
#define DEPEND(a,b) __asm__("" : "=r"(a) : "0"(a), "r"(b))
#define QUOTIENT_POINT(a,b) __asm__ volatile("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define SKILL_POINT(v) __asm__ volatile("" : "=r"(v) : "0"(v) : "memory")
#define RADIAL_GATE(a,b) __asm__ volatile("" : "=r"(a) : "0"(a), "r"(b) : "memory")
#define F2_POINT() __asm__ volatile("" : : : "$5", "memory")
#define MEMORY_POINT() __asm__ volatile("" : : : "memory")
#define POINTER_POINT(v) __asm__ volatile("" : : "r"(v) : "memory")
#else
#define REG(x)
#define IDENT(v) ((void)(v))
#define OWN_POINT(v) ((void)(v))
#define OFFSET_POINT(v) ((void)(v))
#define ORDER(v) ((void)(v))
#define OBSERVE(v) ((void)(v))
#define DEPEND(a,b) ((void)(a), (void)(b))
#define QUOTIENT_POINT(a,b) ((void)(a), (void)(b))
#define SKILL_POINT(v) ((void)(v))
#define RADIAL_GATE(a,b) ((void)(a), (void)(b))
#define F2_POINT() ((void)0)
#define MEMORY_POINT() ((void)0)
#define POINTER_POINT(v) ((void)(v))
#endif
#define SQSUM(a,b) ((s32)((u32)(a)*(u32)(a)+(u32)(b)*(u32)(b)))
#define FIELD(base,type,off) (*(type)((u8 *)(base)+(off)))
/* Partial record/bank access views. Helper parameter names and opaque ASM
 * helper contracts remain provisional; values use the native o32 registers. */
extern u8 D_800FF748[], D_8010C32F[], D_8010C330[];
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E6B8(s32);
extern void func_800363B8(u8 *);
extern u32 func_800381F4(u8 *);
extern void func_80038F18(u8 *, s32, s32, u32);
extern void func_800391B8(u8 *);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern s32 func_8003D274(u8 *, u32, u32);
extern u32 func_800489A8(void);
extern s32 func_800494C0(u8 *);
extern void func_800498AC(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
/* Native callsite word view: selector is the fully initialized 36/50 word
 * held in S7. The callee consumes its low byte. This describes the measured
 * o32 callsite, not a historical or portable cross-translation-unit type. */
extern void func_8005C2AC(u8 *, u32, u8, u8, u8);
#else
extern void func_8005C2AC(u8 *, u8, u8, u8, u8);
#endif
extern s32 func_8005C454(s16 *, s16, s16);
extern s32 func_8005CE14(u32);
extern void func_800676C4(u32, s16, s16, u8);
extern u32 func_800B1128(u32);

void func_80036C60(u8 *input) {
    register u8 *arg0 REG("$18") = input;
    register u8 *scratch = (u8 *)0x1F800000;
    register u32 chosenRaw REG("$2");
    register s32 chosenShift REG("$3"), chosenSigned REG("$6");
    register s32 chosenRem REG("$3");
    register s32 chosenQuot REG("$2");
    register s32 chosenActorX REG("$4"), chosenActorY REG("$5");
    register s32 chosenOffset REG("$2");
    register s32 selection REG("$2");
    register u32 indexedOffset REG("$2"), indexActor REG("$3");
    register u8 *bankBase = D_800FF748;
    register u32 callMode REG("$6");
    register s32 pairAxis REG("$3");
    u8 sp18;
    u8 sp30;
    register s32 clampSigned REG("$3");
    register u32 clampBelow REG("$2");
    register u32 clampShift REG("$2"), clampSide REG("$3");
    register s32 clampedX REG("$2");
    register u32 oppOffset REG("$2");
    register u32 oppositeIndex REG("$2");
    register u32 ownOffset REG("$2");
    register u32 ownRemainder REG("$3");
    register u32 ownQuot REG("$2");
    register u32 ownSelector REG("$5");
    register u8 *updateBall REG("$2");
    register u32 updateAngle REG("$7"), updateVX REG("$4");
    register u32 updateY REG("$3"), updateVY REG("$5");
    register u32 updateX REG("$2"), updateZ REG("$3"), updateVZ REG("$4");
    register u32 lastSkill REG("$3"), lastRaw REG("$3");
    register s32 lastMagic REG("$5"), lastDividend REG("$2");
    long long earlyProduct;
    s32 earlyHigh;
    long long lastProduct;
    s32 lastHigh;
    register s32 lateHeight REG("$3"), lateThreshold REG("$4");
    register u32 decisionSide REG("$2");
    register s32 decisionX REG("$3");
    register s32 decisionValue REG("$2");
    register u32 lookupTeam REG("$2"), lookupActor REG("$3");
    register s32 lateBelow REG("$3");
    register u32 lateLimit REG("$2"), lateKind REG("$3");
    register u32 distA REG("$6"), distB REG("$5"), distC REG("$4");
    register s32 distDelta REG("$2"), distY REG("$3");
    register u32 distSum REG("$3"), distResult REG("$2");
    register s32 case3Rot REG("$2");
    register u32 case3X REG("$3"), case3VX REG("$4");
    register u32 case3Height REG("$2"), case3VZ REG("$5");
    register u32 case3Z REG("$3"), case3VH REG("$4");
    register u32 case3Frame REG("$3");
    register u8 *caseBall REG("$2");
    register s32 caseBallWord REG("$2");
    register s32 caseDX REG("$2");
    register s32 caseActorX REG("$2");
    register s32 caseOtherX REG("$3");
    register s32 caseY REG("$2");
    register s32 caseOtherY REG("$3");
    register s32 caseDY REG("$2");
    register u32 phaseRaw REG("$2");
    register s32 phaseDelta REG("$2");
    register u32 phaseSquare REG("$5");
    register u32 phaseYRaw REG("$3");
    register u32 phaseYShift REG("$3");
    register s32 phaseYValue REG("$2");
    register s32 phaseYDelta REG("$2");
    register u32 phaseYSquare REG("$3");
    register u32 closeCondition REG("$2");
    register s32 mirrorX REG("$2");
    register u32 xFar REG("$2");
    register u32 mirrorFar REG("$2");
    s32 secondThreshold;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
    register u32 skillWord180 REG("$2");
    register s32 dividend180 REG("$3");
    register s32 magic180 REG("$5");
    register u32 rawHeight180 REG("$2");
    long long product180;
    s32 high180;
#endif
    u32 firstDistance;
    register u32 firstStep REG("$5");
    register u32 tooEarly REG("$2");
    register u32 firstOffset REG("$2");
    register u32 caseOffset REG("$3");
    register u32 firstSquare REG("$4");
    register u32 firstRaw REG("$3");
    register u32 secondRaw REG("$3");
    register u32 secondSquare REG("$3");
    register u32 shiftedRaw REG("$3");
    register s32 otherZ REG("$2");
    register u32 transitionKind REG("$3");
    register u32 transitionLimit REG("$2");
    register u8 *transitionActor REG("$4");
    register u32 radial REG("$2");
    register u32 skill REG("$3");
    register u32 angleDelta REG("$2");
    register u32 angleResult REG("$2");
    register u32 angleSmall REG("$2");
    u32 selected;
    s32 var_a3;
    register s32 var_s7 REG("$23");
    register s32 temp_a0 REG("$4");
    register s32 temp_a0_3 REG("$4");
    register s32 temp_a1 REG("$5");
    s32 temp_a3;
    s32 temp_v1_10;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_3;
    s32 temp_v1_9;
    register s32 var_a2 REG("$6");
    register s32 var_s5 REG("$21");
    s32 var_v0_2;
    register s32 var_v0_3 REG("$2");
    s32 var_v0_6;
    s32 var_v0_7;
    register s32 temp_a0_6 REG("$4");
    s32 temp_a0_7;
    register s32 temp_s0_4 REG("$16");
    register u32 verticalRaw REG("$2");
    register s32 verticalHeight REG("$3");
    register u8 *verticalPointer REG("$3");
    register s32 temp_s1_6 REG("$17");
    s32 temp_s1_7;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_19;
    register s32 temp_v0_2 REG("$2");
    register s32 temp_v0_3 REG("$2");
    s32 temp_v1_12;
    register s32 temp_v1_6 REG("$3");
    register s32 temp_v1_7 REG("$3");
    register s32 var_a0 REG("$4");
    s32 var_a0_2;
    s32 var_a2_2;
    register s32 var_v0_10 REG("$2");
    register s32 var_v0_5 REG("$2");
    register s32 var_v0_8 REG("$2");
    register s32 var_v0_9 REG("$2");
    s32 var_v1_3;
    u16 temp_fp;
    u32 temp_v0;
    register s32 temp_v1_2 REG("$3");
    register u32 var_s5_2 REG("$21");
    u32 var_v1;
    u32 var_v1_2;
    register u32 temp_a0_5 REG("$4");
    register u32 temp_a2 REG("$6");
    u32 temp_v1_8;
    register u32 var_s3 REG("$19");
    register u32 temp_a0_2 REG("$4");
    register u32 actorNumber REG("$3");
    u32 temp_a0_4;
    register u32 temp_a1_2 REG("$5");
    u32 temp_a1_3;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_s0_3;
    register u32 temp_s6 REG("$22");
    u32 temp_v0_24;
    u32 temp_v0_25;
    u32 temp_v1;
    u32 temp_v1_4;
    register u32 var_s6 REG("$22");
    register u32 var_v0_11 REG("$2");
    register u32 var_v0_4 REG("$2");
    register u8 *temp_s1 REG("$17");
    register u8 *temp_s1_2 REG("$17");
    register u8 *temp_s1_3 REG("$17");
    register u8 *temp_s1_4 REG("$17");
    register u8 *temp_s1_5 REG("$17");
    register u8 *temp_s1_8 REG("$17");
    void *temp_v0_10;
    void *temp_v0_17;
    void *temp_v0_18;
    register u8 *temp_v1_5 REG("$3");

    temp_v1 = FIELD(arg0, u8 *, 0x397);
    FIELD(arg0, s8 *, 0x3A7) = 1;
    switch (temp_v1) {
    case 0:
        indexedOffset = FIELD(arg0, u8 *, 0x399);
        SKILL_POINT(indexedOffset);
        indexActor = 1;
        IDENT(indexActor);
        FIELD(arg0, s8 *, 0x3D1) = indexActor;
        MEMORY_POINT();
        indexActor = FIELD(arg0, u8 *, 0x38D);
        SKILL_POINT(indexActor);
        indexedOffset *= 2;
        IDENT(indexedOffset);
        if (indexActor == FIELD(((u32)scratch + indexedOffset), u8 *, 0x31E)) {
            var_v1 = (-((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180) - 0x60;
        } else {
            var_v1 = -((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180;
        }
        *(u16 *)(scratch+0x0F2) = var_v1;
        sp18 = func_800489A8();
        temp_v1_2 = (s16)*(u16 *)(scratch+0x0F8);
        if (FIELD(arg0, u8 *, 0x399) != 0) {
            var_s5 = -temp_v1_2;
        } else {
            var_s5 = temp_v1_2;
        }
        if ((s16)var_s5 < -0x331F) {
                if ((s16) *(u16 *)(scratch+0x0FA) < -0x27F) {
                func_8005BD1C(arg0);
                temp_v0_2 = func_8001E6B8(0xC0);
                transitionActor = arg0;
                FIELD(arg0, s16 *, 0x3C4) = temp_v0_2 + 0xC0;
                goto block_56;
            }
        }
        if ((s16)var_s5 < -0x23E2) {
            var_v0_2 = FIELD(arg0, s16 *, 6);
            if (var_v0_2 < 0) {
                var_v0_2 = -var_v0_2;
            }
            if (var_v0_2 < 0x12F4) {
                FIELD(arg0, u8 *, 0x396) = 0x25U;
            }
        }
        temp_v0 = *(u16 *)(scratch+0x0FC);
        /* Promote the complete signed halfword before taking its magnitude:
         * -32768 becomes 32768. The target ABS operation also exposes the real
         * V0 overwrite to the old compiler's delay-slot resource analysis. */
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
        var_v0_3 = __builtin_abs((s32)(s16)temp_v0);
#else
        var_v0_3 = (s16)temp_v0;
        if (var_v0_3 < 0) {
            var_v0_3 = -var_v0_3;
        }
#endif
        if ((var_v0_3 >= 0x12F5) || ((s16)var_s5 >= -0x23E1)) {
            OBSERVE(var_s5);
            func_800676C4(FIELD(arg0, u8 *, 0x399) ^ 1, (s16) *(u16 *)(scratch+0x0F8), (s16) temp_v0, 0);
            indexedOffset = (FIELD(arg0, u8 *, 0x399) ^ 1) * 2;
            IDENT(indexedOffset);
            firstOffset = ((FIELD(((u32)scratch + indexedOffset), u8 *, 0x322) % 24) & 0xFF) * 0x3E8;
            OFFSET_POINT(firstOffset);
            temp_s1 = bankBase + firstOffset;
            POINTER_POINT(temp_s1);
            firstRaw = *(u16 *)(scratch+0x0F8);
            IDENT(firstRaw);
            temp_v0_2 = FIELD(temp_s1, s16 *, 2) - (s16)firstRaw;
            IDENT(temp_v0_2);
            firstSquare = (u32)temp_v0_2 * (u32)temp_v0_2;
            secondRaw = *(u16 *)(scratch+0x0FC);
            IDENT(secondRaw);
            otherZ = FIELD(temp_s1, s16 *, 6);
            IDENT(otherZ);
            shiftedRaw = secondRaw << 16;
            ORDER(shiftedRaw);
            ORDER(firstSquare);
            temp_v0_3 = otherZ - ((s32)shiftedRaw >> 16);
            IDENT(temp_v0_3);
            secondSquare = (u32)temp_v0_3 * (u32)temp_v0_3;
            IDENT(secondSquare);
            firstDistance = func_800B1128(firstSquare + secondSquare) / FIELD(temp_s1, u8 *, 0x3B4);
            firstStep = sp18;
            if (firstStep + 8 < firstDistance) {
                tooEarly = firstStep < 0x11U;
                IDENT(tooEarly);
                if (!tooEarly) {
                    firstRaw = *(u16 *)(scratch+0x0F8);
                    IDENT(firstRaw);
                    temp_v0_2 = FIELD(temp_s1, s16 *, 2) - (s16)firstRaw;
                    IDENT(temp_v0_2);
                    firstSquare = (u32)temp_v0_2 * (u32)temp_v0_2;
                    secondRaw = *(u16 *)(scratch+0x0FC);
                    IDENT(secondRaw);
                    otherZ = FIELD(temp_s1, s16 *, 6);
                    IDENT(otherZ);
                    shiftedRaw = secondRaw << 16;
                    ORDER(shiftedRaw);
                    ORDER(firstSquare);
                    temp_v0_3 = otherZ - ((s32)shiftedRaw >> 16);
                    IDENT(temp_v0_3);
                    secondSquare = (u32)temp_v0_3 * (u32)temp_v0_3;
                    IDENT(secondSquare);
                    if ((s32)(firstSquare + secondSquare) > 0x240000 || *(u32 *)(scratch+0x2B0) == 0xB) {
                transitionKind = FIELD(arg0, u8 *, 0x396);
                IDENT(transitionKind);
                transitionLimit = 0x24;
                IDENT(transitionLimit);
                if (transitionKind == transitionLimit) {
                    var_v0_4 = 0x26;
                } else {
                    var_v0_4 = 0x28;
                }
                FIELD(arg0, u8 *, 0x396) = var_v0_4;
                FIELD(arg0, u8 *, 0x397) = 0U;
                MEMORY_POINT();
                func_8005BD1C(arg0);
                goto block_132;
                    }
                }
            }
        }
        FIELD(arg0, u8 *, 0x397) = FIELD(arg0, u8 *, 0x397) + 1;
    case 1:
        func_8005BD1C(arg0);
        FIELD(arg0, s8 *, 0x3D1) = 1;
        if ((s16) *(u16 *)(scratch+0x31C) == 1) goto block_35;
        {
            selected = func_8005CE14(FIELD(arg0, u8 *, 0x38D));
            if (FIELD(arg0, u8 *, 0x38D) != (selected & 0xFF)) {
                temp_v1_3 = FIELD(arg0, s16 *, 2);
                if (FIELD(arg0, u8 *, 0x399) != 0) {
                    if (temp_v1_3 > 0) {
                        goto block_34;
                    }
                    goto block_37;
                }
                if (temp_v1_3 < 0) {
block_34:
                    if (FIELD(*(u8 **)(scratch+0x2F4), s16 *, 0x3DC) == 2) {
                        goto block_35;
                    }
                    goto block_36;
                }
                goto block_36;
            }
            goto block_36;
block_35:
            FIELD(arg0, u8 *, 0x396) = 1U;
            FIELD(arg0, u8 *, 0x397) = 0U;
            func_8005B908(arg0);
            goto block_after_switch;
block_36:
block_37:
            indexedOffset = FIELD(arg0, u8 *, 0x399);
            indexActor = FIELD(arg0, u8 *, 0x38D);
            indexedOffset *= 2;
            IDENT(indexedOffset);
            if (indexActor == FIELD(((u32)scratch + indexedOffset), u8 *, 0x31E)) {
                var_v1_2 = (-((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180) - 0x60;
            } else {
                var_v1_2 = -((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180;
            }
            *(u16 *)(scratch+0x0F2) = var_v1_2;
            F2_POINT();
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
            magic180 = (s32)0xB60B0000U;
            IDENT(magic180);
            skillWord180 = *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC)));
            DEPEND(magic180, skillWord180);
            magic180 = (s32)((u32)magic180 | 0x60B7U);
            IDENT(magic180);
            dividend180 = -((s32)(((skillWord180 >> 11) & 0x7F) + 100) * 592);
            IDENT(dividend180);
            product180 = (long long)dividend180 * magic180;
            rawHeight180 = *(u16 *)(scratch+0x05E);
            IDENT(rawHeight180);
            var_a2 = (s32)(rawHeight180 << 16) >> 16;
            __asm__("" : "=h"(high180) : "x"(product180), "r"(var_a2));
            secondThreshold = ((high180 + dividend180) >> 7) - (dividend180 >> 31) - 96;
#else
            secondThreshold = (-((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180) - 0x60;
            var_a2 = (s16) *(u16 *)(scratch+0x05E);
#endif
            if (var_a2 < secondThreshold) {
                phaseRaw = *(u16 *)(scratch+0x046);
                SKILL_POINT(phaseRaw);
                temp_a0 = FIELD(arg0, s16 *, 2);
                IDENT(temp_a0);
                phaseDelta = temp_a0 - (s16)phaseRaw;
                IDENT(phaseDelta);
                phaseSquare = (u32)phaseDelta * (u32)phaseDelta;
                phaseYRaw = *(u16 *)(scratch+0x076);
                IDENT(phaseYRaw);
                phaseYShift = phaseYRaw << 16;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                __asm__("" : "=r"(phaseYShift) : "0"(phaseYShift) : "memory");
#else
                ORDER(phaseYShift);
#endif
                phaseYValue = FIELD(arg0, s16 *, 6);
                ORDER(phaseYValue);
                ORDER(phaseSquare);
                phaseYDelta = phaseYValue - ((s32)phaseYShift >> 16);
                IDENT(phaseYDelta);
                phaseYSquare = (u32)phaseYDelta * (u32)phaseYDelta;
                IDENT(phaseYSquare);
                if ((s32)(phaseSquare + phaseYSquare) > 0x24000) {
                    closeCondition = var_a2 < (s16)*(volatile u16 *)(scratch+0x0F2);
                    IDENT(closeCondition);
                    if (closeCondition) goto block_131;
                }
                {
                    if (FIELD(arg0, u8 *, 0x399) != 0) {
                        mirrorX = -temp_a0;
                        IDENT(mirrorX);
                        mirrorFar = mirrorX < -0x23E2;
                        ORDER(mirrorFar);
                        if (mirrorFar) {
                            OBSERVE(temp_a0);
                            goto block_48;
                        }
                        goto block_47;
                    }
                    xFar = temp_a0 < -0x23E2;
                    IDENT(xFar);
                    if (!xFar) {
block_47:
                        if ((FIELD(arg0, u8 *, 0x399) & 1) == (*(u32 *)(scratch+0x290) & 1)) {
                            goto block_48;
                        }
                        goto block_132;
                    }
                    goto block_48;
                }
            }
        case 2:
block_48:
            caseOffset = (((u32)(func_8005CE14(FIELD(arg0, u8 *, 0x38D)) & 0xFF) % 24U) & 0xFF) * 0x3E8;
            OFFSET_POINT(caseOffset);
            temp_s1_2 = bankBase + caseOffset;
            temp_v1_4 = FIELD(temp_s1_2, u8 *, 0x396);
            if (temp_v1_4 == 0x8C || temp_v1_4 == 0x90) {
                caseActorX = FIELD(arg0, s16 *, 2);
                ORDER(caseActorX);
                caseOtherX = FIELD(temp_s1_2, s16 *, 2);
                ORDER(caseOtherX);
                caseDX = caseActorX - caseOtherX;
                IDENT(caseDX);
                firstSquare = (u32)caseDX * (u32)caseDX;
                caseY = FIELD(arg0, s16 *, 6);
                IDENT(caseY);
                caseOtherY = FIELD(temp_s1_2, s16 *, 6);
                ORDER(caseOtherY);
                ORDER(firstSquare);
                caseDY = caseY - caseOtherY;
                IDENT(caseDY);
                secondSquare = (u32)caseDY * (u32)caseDY;
                IDENT(secondSquare);
                if ((s32)(firstSquare + secondSquare) <= 0x23FFF) goto block_transition_actor;
            }
            sp18 = 8;
            MEMORY_POINT();
            caseBall = *(u8 **)(scratch+0x2F4);
            POINTER_POINT(caseBall);
            var_s5_2 = *(u16 *)(scratch+0x046);
            SKILL_POINT(var_s5_2);
            caseBallWord = FIELD(caseBall, s32 *, 0xC);
            SKILL_POINT(caseBallWord);
            temp_fp = *(u16 *)(scratch+0x076);
            if (caseBallWord <= 0) goto block_52;
            temp_a0_2 = FIELD(arg0, u8 *, 0x399);
            SKILL_POINT(temp_a0_2);
            actorNumber = FIELD(arg0, u8 *, 0x38D);
            SKILL_POINT(actorNumber);
            indexedOffset = temp_a0_2 * 2;
            IDENT(indexedOffset);
            temp_v0_10 = (u32)scratch + indexedOffset;
            ownSelector = FIELD(temp_v0_10, u8 *, 0x31E);
            if (actorNumber == ownSelector) goto block_52;
            oppositeIndex = temp_a0_2 ^ 1;
            IDENT(oppositeIndex);
            oppositeIndex *= 2;
            IDENT(oppositeIndex);
            oppOffset = ((FIELD(((u32)scratch + oppositeIndex), u8 *, 0x31E) % 24U) & 0xFF) * 0x3E8;
            OFFSET_POINT(oppOffset);
            temp_s1_3 = bankBase + oppOffset;
            pairAxis = (s32)(var_s5_2 << 16);
            IDENT(pairAxis);
            caseDX = FIELD(temp_s1_3, s16 *, 2);
            ORDER(caseDX);
            pairAxis >>= 16;
            caseDX -= pairAxis;
            IDENT(caseDX);
            firstSquare = (u32)caseDX * (u32)caseDX;
            pairAxis = (s32)((u32)temp_fp << 16);
            caseDY = FIELD(temp_s1_3, s16 *, 6);
            QUOTIENT_POINT(pairAxis, caseDY);
            ORDER(firstSquare);
            pairAxis >>= 16;
            caseDY -= pairAxis;
            IDENT(caseDY);
            secondSquare = (u32)caseDY * (u32)caseDY;
            IDENT(secondSquare);
            if ((s32)(firstSquare + secondSquare) <= 0x100000) goto block_52;
            ownQuot = ownSelector / 24U;
            IDENT(ownQuot);
            ownRemainder = (ownSelector - ownQuot * 24U) & 0xFF;
            IDENT(ownRemainder);
            ownOffset = ownRemainder * 0x3E8;
            OWN_POINT(ownOffset);
            temp_s1_4 = bankBase + ownOffset;
            caseActorX = FIELD(arg0, s16 *, 2);
            ORDER(caseActorX);
            caseOtherX = FIELD(temp_s1_4, s16 *, 2);
            ORDER(caseOtherX);
            caseDX = caseActorX - caseOtherX;
            IDENT(caseDX);
            firstSquare = (u32)caseDX * (u32)caseDX;
            caseY = FIELD(arg0, s16 *, 6);
            IDENT(caseY);
            caseOtherY = FIELD(temp_s1_4, s16 *, 6);
            ORDER(caseOtherY);
            ORDER(firstSquare);
            caseDY = caseY - caseOtherY;
            IDENT(caseDY);
            secondSquare = (u32)caseDY * (u32)caseDY;
            IDENT(secondSquare);
            if ((s32)(firstSquare + secondSquare) > 0x3FFFF) goto block_52;
            {
block_transition_actor:
                MEMORY_POINT();
                transitionActor = arg0;
block_56:
                FIELD(arg0, u8 *, 0x396) = 0x1BU;
                FIELD(arg0, u8 *, 0x397) = 0x18U;
                func_8005B908(transitionActor);
                goto block_after_switch;
            }
block_52:
            {
                if (FIELD(arg0, u8 *, 0x396) == 0x25) {
                    FIELD(arg0, u16 *, 0x3C2) = 0U;
                } else {
                    FIELD(arg0, u16 *, 0x3C2) = func_800381F4(arg0) & 0xFF;
                }
                chosenRaw = FIELD(arg0, u16 *, 0x3C2);
                SKILL_POINT(chosenRaw);
                chosenShift = (s32)(chosenRaw << 16);
                IDENT(chosenShift);
                chosenSigned = chosenShift >> 16;
                if (chosenSigned == 0) {
                    chosenRaw = FIELD(arg0, u8 *, 0x399);
                    IDENT(chosenRaw);
                    var_s6 = chosenRaw << 7;
                } else {
                    chosenActorX = FIELD(arg0, s16 *, 2);
                    chosenActorY = FIELD(arg0, s16 *, 6);
                    chosenQuot = chosenSigned / 24;
                    IDENT(chosenQuot);
                    chosenRem = (s16)(chosenSigned - chosenQuot * 24);
                    IDENT(chosenRem);
                    chosenOffset = chosenRem * 0x3E8;
                    OFFSET_POINT(chosenOffset);
                    temp_s1_5 = bankBase + chosenOffset;
                    var_s6 = func_8005B36C(chosenActorX, chosenActorY, FIELD(temp_s1_5, s16 *, 2), FIELD(temp_s1_5, s16 *, 6));
                }
                selection = FIELD(arg0, s16 *, 0x3C2);
                IDENT(selection);
                if ((selection == 0) && (temp_a0_3 = FIELD(arg0, s16 *, 2), temp_v0_15 = temp_a0_3 - (s16) var_s5_2, temp_a1 = FIELD(arg0, s16 *, 6), temp_v0_16 = temp_a1 - (s16) temp_fp, ((((s32) (SQSUM(temp_v0_15, temp_v0_16)) / (s32) (sp18 + 1)) < 0x1C) == 0))) {
                    temp_v0_17 = *(u8 **)(scratch+0x2F4);
                    temp_s0 = func_8005B36C(temp_a0_3, temp_a1, FIELD(temp_v0_17, s16 *, 2), FIELD(temp_v0_17, s16 *, 6));
                    if ((u32) ((temp_s0 - func_8005B36C(FIELD(arg0, s16 *, 2), FIELD(arg0, s16 *, 6), (s16) var_s5_2, (s16) temp_fp)) & 0xFF) >= 0x81U) {
                        temp_s0_2 = func_8005B36C(FIELD(arg0, s16 *, 2), FIELD(arg0, s16 *, 6), (s16) var_s5_2, (s16) temp_fp);
                        temp_a0_3 = FIELD(arg0, s16 *, 2);
                        temp_v1_5 = *(u8 **)(scratch+0x2F4);
                        temp_a1 = FIELD(arg0, s16 *, 6);
                        if ((s32)((temp_s0_2 - func_8005B36C(temp_a0_3, temp_a1, FIELD(temp_v1_5, s16 *, 2), FIELD(temp_v1_5, s16 *, 6))) & 0xFF) >= 0x21) {
                            FIELD(arg0, u8 *, 0x3AB) = var_s6;
                            goto block_71;
                        }
                        goto block_69;
                    }
                    temp_a0_3 = FIELD(arg0, s16 *, 2);
                    temp_v0_18 = *(u8 **)(scratch+0x2F4);
                    temp_a1 = FIELD(arg0, s16 *, 6);
                    temp_s0_3 = func_8005B36C(temp_a0_3, temp_a1, FIELD(temp_v0_18, s16 *, 2), FIELD(temp_v0_18, s16 *, 6));
                    if ((s32)((temp_s0_3 - func_8005B36C(FIELD(arg0, s16 *, 2), FIELD(arg0, s16 *, 6), (s16) var_s5_2, (s16) temp_fp)) & 0xFF) < 0x21) {
block_69:
                        var_a2_2 = var_s5_2 << 0x10;
                        FIELD(arg0, u8 *, 0x3AB) = func_8005B36C(FIELD(arg0, s16 *, 2), FIELD(arg0, s16 *, 6), (s16) (var_a2_2 >> 0x10), (s16) temp_fp);
                    } else {
                        goto block_70;
                    }
                } else {
block_70:
                    FIELD(arg0, u8 *, 0x3AB) = var_s6;
block_71:
                    temp_a0_4 = FIELD(*(u8 **)(scratch+0x2F4), u8 *, 0x3A4);
                    temp_s1_6 = var_s6 + 0x80;
                    temp_v0_19 = temp_a0_4 - temp_s1_6;
                    if ((u32) (temp_v0_19 & 0xFF) >= 0x81U) {
                        sp30 = (s32)((temp_s1_6 - temp_a0_4) & 0xFF) / 3;
                    } else {
                        sp30 = (s32)(temp_v0_19 & 0xFF) / 3;
                    }
                    OBSERVE(temp_s1_6);
                    FIELD(arg0, u8 *, 0x3AB) = func_8005B7CC(FIELD(arg0, u8 *, 0x3AB), (FIELD(*(u8 **)(scratch+0x2F4), u8 *, 0x3A4) + 0x80) & 0xFF, sp30);
                }
                clampShift = var_s5_2 << 16;
                OBSERVE(clampShift);
                clampSigned = (s32)clampShift >> 16;
                if (clampSigned >= 0x3331) {
                    var_s5_2 = 0x3330;
                } else {
                    IDENT(clampSigned);
                    clampBelow = clampSigned < -0x3330;
                    IDENT(clampBelow);
                    if (clampBelow) {
                        var_s5_2 = -0x3330U;
                    }
                }
                clampShift = var_s5_2 << 16;
                IDENT(clampShift);
                clampSide = FIELD(arg0, u8 *, 0x399);
                IDENT(clampSide);
                clampedX = (s32)clampShift >> 16;
                if (clampSide != 0) {
                    if (-clampedX < -0x23E2) {
                        goto block_83;
                    }
                    goto block_85;
                }
                if (clampedX < -0x23E2) {
block_83:
                    indexedOffset = FIELD(arg0, u8 *, 0x399);
                    indexActor = FIELD(arg0, u8 *, 0x38D);
                    indexedOffset *= 2;
                    IDENT(indexedOffset);
                    var_s7 = 0x24;
                    if (indexActor == FIELD(((u32)scratch + indexedOffset), u8 *, 0x31E)) {
                        var_s7 = 0x32;
                    }
                } else {
block_85:
                    var_s7 = 0x24;
                    if (FIELD(arg0, u8 *, 0x399) == 0) {
                        var_s7 = 0x32;
                    }
                }
                func_8005C2AC(arg0, var_s7, 0, FIELD(arg0, u8 *, 0x3AB), (s32) FIELD(arg0, u8 *, 0x3AC));
                angleResult = func_8005B36C((s16) *(u16 *)(scratch+0x0F0), (s16) *(u16 *)(scratch+0x0F4), (s16) var_s5_2, (s16) temp_fp);
                temp_v1_6 = (s16) *(u16 *)(scratch+0x0F0) - (s16) var_s5_2;
                IDENT(temp_v1_6);
                firstSquare = (u32)temp_v1_6 * (u32)temp_v1_6;
                secondRaw = *(u16 *)(scratch+0x0F4);
                IDENT(secondRaw);
                shiftedRaw = secondRaw << 16;
                ORDER(shiftedRaw);
                ORDER(firstSquare);
                temp_v1_7 = ((s32)shiftedRaw >> 16) - (s16)temp_fp;
                IDENT(temp_v1_7);
                secondSquare = (u32)temp_v1_7 * (u32)temp_v1_7;
                temp_s6 = angleResult;
                ORDER(temp_s6);
                IDENT(secondSquare);
                radial = func_800B1128(firstSquare + secondSquare);
                temp_a2 = sp18 + 1;
                skill = *(D_8010C32F + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC)));
                SKILL_POINT(skill);
                temp_a1_2 = FIELD(arg0, u8 *, 0x3A4);
                RADIAL_GATE(radial, skill);
                var_s3 = radial / temp_a2;
                QUOTIENT_POINT(var_s3, skill);
                skill &= 0xF;
                IDENT(skill);
                angleDelta = temp_a1_2 - temp_s6;
                IDENT(angleDelta);
                temp_a0_5 = angleDelta & 0xFF;
                angleSmall = temp_a0_5 < 0x81U;
                IDENT(angleSmall);
                DEPEND(skill, angleSmall);
                skill += 0x16;
                if (!angleSmall) {
                    ORDER(temp_s6);
                    var_v0_5 = (s32)((temp_s6 - temp_a1_2) & 0xFF);
                    IDENT(var_v0_5);
                    var_v0_5 >>= 5;
                } else {
                    var_v0_5 = (s32) temp_a0_5 >> 5;
                }
                temp_v1_8 = skill - var_v0_5;
                temp_s1_7 = temp_s6 & 0xFF;
                if (temp_v1_8 < var_s3) {
                    var_s3 = temp_v1_8;
                }
                FIELD(arg0, s16 *, 0x3CA) = func_8001E694(temp_s1_7, var_s3);
                MEMORY_POINT();
                temp_s0_4 = sp18;
                OBSERVE(temp_s0_4);
                verticalRaw = *(u16 *)(scratch+0x0F2);
                QUOTIENT_POINT(temp_s0_4, verticalRaw);
                verticalPointer = (u8 *)((temp_s0_4 * 2) + (u32)scratch);
                IDENT(verticalPointer);
                verticalRaw = (u32)(s32)(s16)verticalRaw;
                IDENT(verticalRaw);
                verticalHeight = FIELD(verticalPointer, s16 *, 0x4E);
                DEPEND(temp_s0_4, verticalHeight);
                temp_s0_4 += 1;
                verticalHeight -= (s32)verticalRaw;
                FIELD(arg0, s16 *, 0x3CC) = (s16)(verticalHeight / temp_s0_4);
                func_8005C454((s16 *)(arg0 + 0x3CC), 0xC, (s16) ((var_s3 >> 8) - ((*(D_8010C32F + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) & 0xF) - 5)));
                FIELD(arg0, s16 *, 0x3CE) = func_8001E5A4(temp_s1_7, var_s3);
                *(u16 *)(scratch+0x0F0) += FIELD(arg0, s16 *, 0x3CA) * temp_s0_4;
                *(u16 *)(scratch+0x0F2) += FIELD(arg0, s16 *, 0x3CC) * temp_s0_4;
                *(u16 *)(scratch+0x0F4) += FIELD(arg0, s16 *, 0x3CE) * temp_s0_4;
                temp_v1_9 = FIELD(arg0, s16 *, 2);
                if (FIELD(arg0, u8 *, 0x399) != 0) {
                    if (-temp_v1_9 < -0x2E07) {
                        goto block_96;
                    }
                    goto block_99;
                }
                if (temp_v1_9 < -0x2E07) {
block_96:
                    var_v0_6 = FIELD(arg0, s16 *, 6);
                    if (var_v0_6 < 0) {
                        var_v0_6 = -var_v0_6;
                    }
                    if (var_v0_6 >= 0x8B7) {
                        goto block_99;
                    }
                    goto block_107;
                }
block_99:
                temp_v1_10 = FIELD(arg0, s16 *, 2);
                if (FIELD(arg0, u8 *, 0x399) != 0) {
                    if (-temp_v1_10 < -0x23E2) {
                        goto block_103;
                    }
                    goto block_120;
                }
                if (temp_v1_10 < -0x23E2) {
block_103:
                    var_v0_7 = FIELD(arg0, s16 *, 6);
                    if (var_v0_7 < 0) {
                        var_v0_7 = -var_v0_7;
                    }
                    if ((var_v0_7 < 0x12F5) && (func_800494C0(arg0) <= 0x23FFFFU)) {
block_107:
                        temp_a1_3 = FIELD(arg0, u8 *, 0x399);
                        indexedOffset = (temp_a1_3 ^ 1) * 2;
                        IDENT(indexedOffset);
                        firstOffset = (((FIELD(((u32)scratch + indexedOffset), u8 *, 0x31E) % 24) & 0xFF) * 0x3E8);
                        OFFSET_POINT(firstOffset);
                        temp_s1_8 = bankBase + firstOffset;
                        var_v0_8 = (s32)(var_s5_2 << 16);
                        OBSERVE(var_v0_8);
                        var_v0_8 >>= 16;
                        if (temp_a1_3 != 0) {
                            if (-var_v0_8 >= -0x3320) {
                                IDENT(var_s5_2);
                                var_a0 = var_s5_2 << 0x10;
                                goto block_115;
                            }
                            goto block_111;
                        }
                        if (var_v0_8 < -0x3320) {
block_111:
                            var_v0_9 = (s16)temp_fp;
                            if (var_v0_9 < 0) {
                                var_v0_9 = -var_v0_9;
                            }
                            var_a3 = 0xFF;
                            if (var_v0_9 >= 0x3B2) {
                                goto block_114;
                            }
                        } else {
block_114:
                            IDENT(var_s5_2);
                            var_a0 = var_s5_2 << 0x10;
block_115:
                            temp_a0_6 = var_a0 >> 0x10;
                            distDelta = FIELD(arg0, s16 *, 2) - temp_a0_6;
                            distA = (u32)distDelta * (u32)distDelta;
                            distY = (s32)((u32)temp_fp << 16);
                            distDelta = FIELD(arg0, s16 *, 6);
                            ORDER(distDelta);
                            ORDER(distA);
                            distY >>= 16;
                            distDelta -= distY;
                            distB = (u32)distDelta * (u32)distDelta;
                            distDelta = FIELD(temp_s1_8, s16 *, 2);
                            ORDER(distDelta);
                            ORDER(distB);
                            distDelta -= temp_a0_6;
                            distC = (u32)distDelta * (u32)distDelta;
                            distDelta = FIELD(temp_s1_8, s16 *, 6);
                            ORDER(distDelta);
                            ORDER(distC);
                            distDelta -= distY;
                            distSum = distA + distB;
                            distResult = distC + (u32)distDelta * (u32)distDelta;
                            var_a3 = 0xFF;
                            if ((s32)distResult >= (s32)distSum) {
                                var_a3 = 0;
                                OBSERVE(var_a3);
                            }
                        }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    lastMagic = (s32)0xB60B0000U;
                    IDENT(lastMagic);
                    lastSkill = *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC)));
                    DEPEND(lastMagic,lastSkill);
                    lastMagic = (s32)((u32)lastMagic | 0x60B7U);
                    IDENT(lastMagic);
                    lastDividend = -((s32)(((lastSkill >> 11) & 0x7F) + 100) * 592);
                    IDENT(lastDividend);
                    earlyProduct = (long long)lastDividend * lastMagic;
                    lastRaw = *(u16 *)(scratch+0x060);
                    IDENT(lastRaw);
                    lateHeight = (s32)(lastRaw << 16) >> 16;
                    __asm__("" : "=h"(earlyHigh) : "x"(earlyProduct), "r"(lateHeight));
                    lateThreshold = ((earlyHigh + lastDividend) >> 7) - (lastDividend >> 31);
#else
                    lateThreshold = -((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180;
                    lateHeight = (s16) *(u16 *)(scratch+0x060);
#endif
                        lateBelow = lateHeight < lateThreshold;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                        __asm__ volatile("" : "=r"(lateBelow) : "0"(lateBelow) : "$2");
#else
                        IDENT(lateBelow);
#endif
                        if (lateBelow) {
                            var_v0_10 = 0x9000;
                            goto nativeCall;
                        }
                        lookupTeam = FIELD(arg0, u8 *, 0x399);
                        SKILL_POINT(lookupTeam);
                        lookupActor = FIELD(arg0, u8 *, 0x38D);
                        ORDER(lookupActor);
                        lookupTeam *= 2;
                        IDENT(lookupTeam);
                        lookupTeam = FIELD(((u32)scratch + lookupTeam), u8 *, 0x31E);
                        ORDER(lookupTeam);
                        if (lookupActor != lookupTeam) {
                            var_v0_10 = 0x9000;
                            goto nativeCall;
                        }
                        var_v0_10 = 0x40000;
                        goto nativeCall;
                    } else {
                        goto block_120;
                    }
                } else {
block_120:
                    decisionSide = FIELD(arg0, u8 *, 0x399);
                    SKILL_POINT(decisionSide);
                    decisionX = FIELD(arg0, s16 *, 2);
                    if (decisionSide != 0) {
                        decisionValue = -decisionX;
                        IDENT(decisionValue);
                        if (decisionValue < -0x198F) {
                            OBSERVE(decisionX);
                            var_v0_10 = 0x9000;
                            goto block_126;
                        }
                        var_v0_10 = 0x10000;
                        goto block_partial144;
                    }
                    decisionValue = decisionX < -0x198F;
                    IDENT(decisionValue);
                    if (!decisionValue) {
                        var_v0_10 = 0x10000;
block_partial144:
                        var_v0_10 |= 0x4400;
                        var_a3 = 0xFF;
                    } else {
                        var_v0_10 = 0x9000;
block_126:
                        var_a3 = 0;
                    }
                }
nativeCall:
                transitionActor = arg0;
                callMode = 1;
                QUOTIENT_POINT(transitionActor, callMode);
                if ((func_8003CEE4(transitionActor, sp18, callMode, var_a3, var_v0_10) & 0xFF) && ((s16) *(u16 *)(scratch+0x05E) < ((s16) *(u16 *)(scratch+0x0F2) + 0x40))) {
                    func_8005BA30(arg0, var_s7, 0);
                    FIELD(arg0, s8 *, 0x3D1) = 3;
                    FIELD(arg0, u8 *, 0x3A4) = temp_s6;
                    MEMORY_POINT();
                    updateBall = *(u8 **)(scratch+0x2F4);
                    POINTER_POINT(updateBall);
                    updateVX = FIELD(arg0, u16 *, 0x3CA);
                    SKILL_POINT(updateVX);
                    updateY = FIELD(arg0, u16 *, 4);
                    SKILL_POINT(updateY);
                    updateVY = FIELD(arg0, u16 *, 0x3CC);
                    SKILL_POINT(updateVY);
                    updateAngle = FIELD(updateBall, u8 *, 0x3A4);
                    SKILL_POINT(updateAngle);
                    updateX = FIELD(arg0, u16 *, 2);
                    SKILL_POINT(updateX);
                    updateY += updateVY;
                    IDENT(updateY);
                    FIELD(arg0, u16 *, 4) = updateY;
                    updateZ = FIELD(arg0, u16 *, 6);
                    SKILL_POINT(updateZ);
                    updateX += updateVX;
                    IDENT(updateX);
                    updateVZ = FIELD(arg0, u16 *, 0x3CE);
                    SKILL_POINT(updateVZ);
                    FIELD(arg0, u8 *, 0x397) = 3U;
                    MEMORY_POINT();
                    FIELD(arg0, u16 *, 2) = updateX;
                    MEMORY_POINT();
                    updateX = FIELD(arg0, u8 *, 0x3AB);
                    SKILL_POINT(updateX);
                    updateZ += updateVZ;
                    IDENT(updateZ);
                    updateX = (u8)((u32)((updateX - updateAngle - 0x80) & 0xFF) >= 0x81U);
                    FIELD(arg0, u16 *, 6) = updateZ;
                    FIELD(arg0, u8 *, 0x3AC) = updateX;
                } else {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    lastMagic = (s32)0xB60B0000U;
                    IDENT(lastMagic);
                    lastSkill = *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC)));
                    DEPEND(lastMagic,lastSkill);
                    lastMagic = (s32)((u32)lastMagic | 0x60B7U);
                    IDENT(lastMagic);
                    lastDividend = -((s32)(((lastSkill >> 11) & 0x7F) + 100) * 592);
                    IDENT(lastDividend);
                    lastProduct = (long long)lastDividend * lastMagic;
                    lastRaw = *(u16 *)(scratch+0x060);
                    IDENT(lastRaw);
                    lateHeight = (s32)(lastRaw << 16) >> 16;
                    __asm__("" : "=h"(lastHigh) : "x"(lastProduct), "r"(lateHeight));
                    lateThreshold = ((lastHigh + lastDividend) >> 7) - (lastDividend >> 31);
#else
                    lateThreshold = -((s32)(((((u32) *(u32 *)(D_8010C330 + ((FIELD(arg0, u8 *, 0x398) * 0x108) + (FIELD(arg0, u8 *, 0x392) * 0xC))) >> 0xB) & 0x7F) + 0x64)) * 0x250) / 180;
                    lateHeight = (s16) *(u16 *)(scratch+0x060);
#endif
                    lateBelow = lateHeight < lateThreshold;
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                    __asm__ volatile("" : "=r"(lateBelow) : "0"(lateBelow) : "$2");
#else
                    IDENT(lateBelow);
#endif
                    lateLimit = 0x24;
                    if (lateBelow) {
block_131:
block_132:
                        func_80038F18(arg0, 0, 0, 0);
                    } else {
                        lateKind = FIELD(arg0, u8 *, 0x396);
                        IDENT(lateKind);
                        if (lateKind == lateLimit) {
                            var_v0_11 = 0x26;
                        } else {
                            var_v0_11 = 0x28;
                        }
                        FIELD(arg0, u8 *, 0x396) = var_v0_11;
                        FIELD(arg0, u8 *, 0x397) = 0U;
                    }
                    func_8005B908(arg0);
                }
            }
        }
        break;
    case 3:
        func_8005BD1C(arg0);
        temp_v0_24 = func_8005B7CC(FIELD(arg0, u8 *, 0x3AB), FIELD(arg0, u8 *, 0x3AA), 0xCU);
        temp_v1_12 = 0x1C0 - (temp_v0_24 & 0xFF);
        var_a0_2 = temp_v1_12;
        FIELD(arg0, u8 *, 0x3AA) = temp_v0_24;
        if (temp_v1_12 < 0) {
            var_a0_2 = temp_v1_12 + 0xFF;
        }
        case3Rot = temp_v1_12 - ((var_a0_2 >> 8) << 8);
        IDENT(case3Rot);
        case3X = FIELD(arg0, u16 *, 2);
        case3VX = FIELD(arg0, u16 *, 0x3CA);
        ORDER(case3X);
        ORDER(case3VX);
        case3Rot *= 0x10;
        FIELD(arg0, s16 *, 0x26) = (s16)case3Rot;
        case3Height = FIELD(arg0, u16 *, 4);
        case3VZ = FIELD(arg0, u16 *, 0x3CE);
        ORDER(case3Height);
        ORDER(case3VZ);
        case3X += case3VX;
        IDENT(case3X);
        FIELD(arg0, u16 *, 2) = case3X;
        case3Z = FIELD(arg0, u16 *, 6);
        case3VH = FIELD(arg0, u16 *, 0x3CC);
        ORDER(case3Z);
        ORDER(case3VH);
        case3Z += case3VZ;
        IDENT(case3Z);
        FIELD(arg0, u16 *, 6) = case3Z;
        case3Frame = FIELD(arg0, u8 *, 0x390);
        ORDER(case3Frame);
        case3Height += case3VH;
        IDENT(case3Height);
        FIELD(arg0, u16 *, 4) = case3Height;
        if (case3Frame == 8) {
            FIELD(arg0, u8 *, 0x397) = FIELD(arg0, u8 *, 0x397) + 1;
            FIELD(arg0, s16 *, 0x3CC) = (s16) ((s32) (FIELD(arg0, s16 *, 0x3CC) * 3) / 2);
            if (func_8003D274(arg0, 1, 1) & 0xFF) {
                func_800391B8(arg0);
            }
        }
        break;
    case 4:
        func_8005BD1C(arg0);
        if ((FIELD(arg0, u8 *, 0x390) == 9) && (func_8003D274(arg0, 1, 1) & 0xFF)) {
            func_800391B8(arg0);
        }
        temp_v0_25 = func_8005B7CC(FIELD(arg0, u8 *, 0x3AB), FIELD(arg0, u8 *, 0x3AA), 8U);
        temp_a0_7 = 0x1C0 - (temp_v0_25 & 0xFF);
        var_v1_3 = temp_a0_7;
        FIELD(arg0, u8 *, 0x3AA) = temp_v0_25;
        if (temp_a0_7 < 0) {
            var_v1_3 = temp_a0_7 + 0xFF;
        }
        temp_a3 = (s16) FIELD(arg0, u16 *, 4);
        temp_v1_13 = FIELD(arg0, s16 *, 0x3CA);
        FIELD(arg0, s16 *, 0x26) = (s16) ((temp_a0_7 - ((var_v1_3 >> 8) << 8)) * 0x10);
        temp_v1_14 = FIELD(arg0, s16 *, 0x3CE);
        FIELD(arg0, s16 *, 2) = (s16) ((u16) FIELD(arg0, s16 *, 2) + (u16) FIELD(arg0, s16 *, 0x3CA));
        FIELD(arg0, s16 *, 6) = (s16) ((u16) FIELD(arg0, s16 *, 6) + (u16) FIELD(arg0, s16 *, 0x3CE));
        FIELD(arg0, u16 *, 4) = (u16) ((temp_a3 * 8) / 10);
        FIELD(arg0, s16 *, 0x3CA) = (s16) ((temp_v1_13 * 9) / 10);
        FIELD(arg0, s16 *, 0x3CE) = (s16) ((temp_v1_14 * 9) / 10);
        if ((u8) FIELD(arg0, u8 *, 0x390) >= 0xFU) {
            FIELD(arg0, u16 *, 4) = 0U;
            if ((FIELD(arg0, u8 *, 0x39B) != 0) && (func_8001E6B8(3) == 0)) {
                func_800363B8(arg0);
            } else {
                FIELD(arg0, u8 *, 0x397) = FIELD(arg0, u8 *, 0x397) + 1;
            }
        }
        break;
    case 5:
        func_8005BD1C(arg0);
        if (FIELD(arg0, u8 *, 0x390) == 0) {
            func_8005BA30(arg0, 1, 0);
            FIELD(arg0, u8 *, 0x396) = 0U;
            FIELD(arg0, u8 *, 0x397) = 0U;
        }
        break;
    }
block_after_switch:
    func_800498AC(arg0);
}
