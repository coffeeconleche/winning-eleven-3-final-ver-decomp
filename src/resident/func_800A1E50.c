#include "common.h"

/* Partial aligned guest record/scratch views, not complete historical types.
 * Side indices retain the full byte domain, with the native XOR1 pairing.
 * Absolute values widen signed-half inputs before negation. The clock word
 * uses ordinary unsigned /3600, and helper word APIs remain unchanged.
 * Empty constraints retain only initialized values used by actual C consumers. */

#define M(t, p, o) (*(t *)((u8 *)(p) + (o)))
extern s32 func_8001E6B8(s32);
extern u32 func_8004F3CC(void);
extern void func_800A2310(u32, u32);

void func_800A1E50(u8 *actor) {
    u8 *record  = actor;
    u8 *scratch;
    s32 actorPosition;
    s32 limitPosition;
    s32 phase0Position;
    s32 phase1Position;
    s32 phase2Position;
    s32 phase3Position;
    u32 clockWord;
    register s32 scoreDifferenceA __asm__("$2");
    register s32 scoreDifferenceB __asm__("$2");
    s32 phaseA;
    s32 phaseB;
    s32 phaseC;
    s32 callMode;
    register s32 positionRejected __asm__("$2");
    s32 randomWord;
    s32 absoluteDifferenceA;
    s32 absoluteDifferenceB;
    u32 scoreA;
    u8 queryIndex;
    u32 scoreAfterA;
    u32 sideIndexA;
    u32 sideSnapshot;
    u8 orientation;
    u32 scoreB;
    u32 scoreAfterB;
    register u32 callIndex __asm__("$4");
    u32 sideIndexB;
    u8 *scoreAddress;
    u32 pairedIndex;
    u8 *pairedAddress;
    s32 chanceResult;

    sideSnapshot = record[0x398];
    clockWord = func_8004F3CC();
    scratch = (u8 *)0x1F800000;
    __asm__("" : : "r"(scratch));

    if (scratch[0x2CF + record[0x398]] == 0) {
        if ((func_8001E6B8(5) == 0) && (((orientation = record[0x399], (orientation == 0)) && (M(s16, M(u8 *, scratch, 0x2F4), 2) < 0)) || ((orientation == 1) && (M(s16, M(u8 *, scratch, 0x2F4), 2) > 0)))) {
            callIndex = sideSnapshot;

            callMode = 1;
            goto call_state;
        }
        actorPosition = M(s16, record, 2);
        if (record[0x399] != 0) {
            positionRejected = -actorPosition < -0x1990;
        } else {
            positionRejected = actorPosition < -0x1990;
        }
        sideIndexA = sideSnapshot & 0xFF;
        if (positionRejected == 0) {

            scoreAddress = scratch + sideIndexA;

            scoreA = scoreAddress[0x2D1];
            pairedIndex = sideSnapshot ^ 1;

            pairedAddress = scratch + pairedIndex;

            scoreB = pairedAddress[0x2D1];
            if (scoreA < scoreB) {

                callIndex = sideIndexA;
                if ((scratch[0x29A] & 0xFF) == 4) {
                    __asm__("" : : "r"(callIndex));
                    callMode = 2;
                    goto call_state;
                }

                callMode = 1;
                if (scratch[0x2DF] != 0) {
                    limitPosition = M(s16, M(u8 *, scratch, 0x2F4), 2);
                    if (limitPosition < 0) {
                        limitPosition = -limitPosition;
                    }

                    callIndex = sideIndexA;
                    if (limitPosition >= 0x2E21) {
                        __asm__("" : : "r"(callIndex));
                        callMode = 2;
                        goto call_state;
                    }
                } else {
                    goto call_state;
                }
            } else {
                scoreDifferenceA = scoreA - scoreB;
                absoluteDifferenceA = scoreDifferenceA;
                if (scoreDifferenceA < 0) {
                    absoluteDifferenceA = -absoluteDifferenceA;
                }

                callIndex = sideIndexA;
                if (absoluteDifferenceA >= 2) {
                    __asm__("" : : "r"(callIndex));
                    callMode = 1;
                    goto call_state;
                }
                if (absoluteDifferenceA > 0) {
                    phaseA = scratch[0x2DF] & 0xFF;
                    switch (phaseA) {            /* switch 1; irregular */
                        case 0:                         /* switch 1 */
                        randomWord = func_8001E6B8(2);
                        __asm__("" : : "r"(randomWord));

                        callIndex = sideIndexA;
                        goto mask_random;
                        case 1:                         /* switch 1 */

                        callIndex = sideIndexA;
                        if ((clockWord / 3600U) >= 0x24U) {

                            callMode = 0;
                            goto call_state;
                        }
                        break;
                    }
                } else {

                    phaseB = scratch[0x2DF] & 0xFF;
                    switch (phaseB) {            /* switch 2; irregular */
                        case 0:                         /* switch 2 */
                        func_800A2310(sideIndexA, 1);
                        phase0Position = M(s16, M(u8 *, scratch, 0x2F4), 2);
                        if (phase0Position < 0) {
                            phase0Position = -phase0Position;
                        }

                        callIndex = sideIndexA;
                        if (phase0Position >= 0x2E21) {
                            __asm__("" : : "r"(callIndex));
                            callMode = 2;
                            goto call_state;
                        }
                        break;
                        case 1:                         /* switch 2 */
                        func_800A2310(sideIndexA, (func_8001E6B8(2) + 1) & 0xFF);
                        phase1Position = M(s16, M(u8 *, scratch, 0x2F4), 2);
                        if (phase1Position < 0) {
                            phase1Position = -phase1Position;
                        }

                        callIndex = sideIndexA;
                        if (phase1Position >= 0x2B21) {
                            __asm__("" : : "r"(callIndex));
                            callMode = 2;
                            goto call_state;
                        }
                        break;
                        case 2:                         /* switch 2 */
                        func_800A2310(sideIndexA, (func_8001E6B8(2) + 1) & 0xFF);
                        phase2Position = M(s16, M(u8 *, scratch, 0x2F4), 2);
                        if (phase2Position < 0) {
                            phase2Position = -phase2Position;
                        }

                        callIndex = sideIndexA;
                        if (phase2Position >= 0x2921) {
                            __asm__("" : : "r"(callIndex));
                            callMode = 2;
                            goto call_state;
                        }
                        break;
                        case 3:                         /* switch 2 */
                        func_800A2310(sideIndexA, (func_8001E6B8(2) + 1) & 0xFF);
                        phase3Position = M(s16, M(u8 *, scratch, 0x2F4), 2);
                        if (phase3Position < 0) {
                            phase3Position = -phase3Position;
                        }

                        callIndex = sideIndexA;
                        if (phase3Position >= 0x2721) {
                            __asm__("" : : "r"(callIndex));
                            callMode = 2;
                            goto call_state;
                        }
                        break;
                    }
                }
            }
        }
    } else {
        sideIndexB = sideSnapshot & 0xFF;
        if (scratch[0xA] != 0) {
            chanceResult = func_8001E6B8(5);
            __asm__("" : "=r"(sideSnapshot) : "0"(sideSnapshot));
            sideIndexB = sideSnapshot & 0xFF;
            if (chanceResult == 0) {

                queryIndex = sideSnapshot & 0xFF;
                if (scratch[0x2FF + queryIndex] == 2) {
                    func_800A2310(queryIndex, 1);
                    __asm__("" : "=r"(sideSnapshot) : "0"(sideSnapshot));
                    sideIndexB = sideSnapshot & 0xFF;
                    goto block_57;
                }
            }
        }
    block_57:
        scoreAddress = scratch + sideIndexB;

        scoreAfterA = scoreAddress[0x2D1];
        pairedIndex = sideSnapshot ^ 1;

        pairedAddress = scratch + pairedIndex;

        scoreAfterB = pairedAddress[0x2D1];
        if (scoreAfterA < scoreAfterB) {

            callIndex = sideIndexB;
            if (scratch[0x2DF] == 0) {
                __asm__("" : : "r"(callIndex));
                callMode = 1;
            } else {
                randomWord = func_8001E6B8(2);

                callIndex = sideIndexB;
                randomWord += 1;
                goto mask_random;
            }
        } else {
            scoreDifferenceB = scoreAfterA - scoreAfterB;
            absoluteDifferenceB = scoreDifferenceB;
            if (scoreDifferenceB < 0) {
                absoluteDifferenceB = -absoluteDifferenceB;
            }

            callIndex = sideIndexB;
            if (absoluteDifferenceB >= 2) {
                __asm__("" : : "r"(callIndex));
                callMode = 1;
            } else if (absoluteDifferenceB > 0) {

                callIndex = sideIndexB;
                if (scratch[0x2DF] == 0) {
                    __asm__("" : : "r"(callIndex));
                    callMode = 1;
                } else {
                    randomWord = func_8001E6B8(2);
                    __asm__("" : : "r"(randomWord));

                    callIndex = sideIndexB;
                    goto mask_random;
                }
            } else {
                phaseC = scratch[0x2DF] & 0xFF;
                if (phaseC == 1) goto final_timed_mode;
                if (phaseC < 2) {

                    callIndex = sideIndexB;
                    if (phaseC == 0) {

                        callMode = 1;
                        goto call_state;
                    }
                }
                goto final_default_random;
    final_timed_mode:

                callIndex = sideIndexB;
                if ((clockWord / 3600U) >= 0x24U) {

                    callMode = 2;
                    goto call_state;
                }
                randomWord = func_8001E6B8(2);

                callIndex = sideIndexB;
                goto mask_random;
    final_default_random:
                randomWord = func_8001E6B8(2);

                callIndex = sideSnapshot;
                goto mask_random;
            }
        }
        goto call_state;
    }
    return;
    mask_random:
    callMode = randomWord & 0xFF;
    call_state:
    func_800A2310(callIndex, callMode);
}
