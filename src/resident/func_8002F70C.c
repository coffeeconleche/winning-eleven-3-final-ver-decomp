/* Actor state update; raw PS1 addresses need guest-memory/helper adapters on hosts.
 * Empty compiler observations retain initialized native values and access order.
 * See the source-bound native/domain/access/lifetime proofs in the handoff.
 */
#include "common.h"
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define REG_BIND(name) __asm__(name)
#define MATCH_ASM __asm__
/* Preserve the original compiler DIV/guard/BREAK fault sequences. */
#define F70C_UDIV(n,d) ((n) / (d))
#define F70C_SDIV(n,d) ((n) / (d))
#else
#define REG_BIND(name)
#define MATCH_ASM(...)
/* Defined host arithmetic policy: terminate on a native arithmetic fault.
 * This does not assert that a native exception handler cannot resume. */
extern void abort(void);
static u32 f70c_checked_udiv(u32 n, u32 d) {
    if (d == 0) abort();
    return n / d;
}
static s32 f70c_checked_sdiv(s32 n, s32 d) {
    if (d == 0 || (n == (-2147483647 - 1) && d == -1)) abort();
    return n / d;
}
#define F70C_UDIV(n,d) f70c_checked_udiv((n),(d))
#define F70C_SDIV(n,d) f70c_checked_sdiv((n),(d))
#endif
#define FIELD(p,t,o) (*(t)((u8 *)(p)+(o)))
extern u8 D_800C6B74[], D_8010C32B[], D_8010C330[];
extern s32 func_8001E6B8(s32);
extern void func_8002A83C(u8 *,u32),func_8002C28C(u8 *),func_8003172C(u8 *,u32);
extern void func_800479B8(u8 *,u32),func_8004840C(u8 *),func_80048D94(u8 *,u32,u32,u32),func_80048FC4(u8 *,u32,u32,u32);
extern void func_800512B8(u8 *,u32),func_80054A1C(u8 *),func_8005B908(u8 *),func_8005BA30(u8 *,u32,u32),func_8005BA78(u8 *,u32,u32);
extern u32 func_80045504(u8 *,u32),func_800484B8(u32,u32,u32),func_80049398(u8 *,u32,u32),func_8004A07C(const u8 *);
extern s32 func_800494C0(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32),func_8005BD1C(u8 *),func_800B1128(u32);
void func_8002F70C(void *input) {
    register u8 *callActor REG_BIND("$4");
    u32 firstB3;
    u32 headingFirst, headingNext;
    u32 oldXsquare, oldZsquare;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s16 temp_a0;
    s16 temp_a0_8;
    s16 temp_a1;
    s16 temp_a2_2;
    s16 temp_a3_2;
    s16 temp_v1_16;
    s16 temp_v1_34;
    s16 temp_v1_35;
    s32 temp_a0_2;
    s32 temp_a0_9;
    s32 temp_a1_3;
    u32 temp_lo;
    u32 temp_lo_3;
    u32 temp_lo_4;
    u32 temp_lo_5;
    u32 temp_lo_6;
    register s32 temp_s6 REG_BIND("$22");
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_16;
    s32 temp_v0_17;
    s32 temp_v0_18;
    s32 temp_v0_19;
    s32 temp_v0_21;
    s32 temp_v0_22;
    s32 temp_v0_25;
    s32 temp_v0_26;
    s32 temp_v0_27;
    s32 temp_v0_28;
    s32 temp_v0_2;
    s32 temp_v0_35;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_9;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_17;
    s32 temp_v1_20;
    s32 temp_v1_25;
    s32 temp_v1_26;
    s32 temp_v1_29;
    s32 temp_v1_30;
    register s32 var_s0 REG_BIND("$16");
    s32 var_v0;
    s32 var_v0_5;
    s32 var_v0_8;
    s32 var_v0_9;
    u16 temp_a2;
    u16 temp_a3;
    u32 temp_a0_11;
    u32 temp_lo_2;
    register u32 temp_s0 REG_BIND("$16");
    register u32 temp_s4 REG_BIND("$20");
    register u32 temp_s4_2 REG_BIND("$20");
    register u32 temp_s4_3 REG_BIND("$20");
    register u32 temp_s4_4 REG_BIND("$20");
    register u32 temp_v0_15 REG_BIND("$20");
    u32 temp_v0_24;
    u32 temp_v0_36;
    register u32 temp_v0_7 REG_BIND("$20");
    u32 temp_v1_10;
    u32 temp_v1_14;
    u32 temp_v1_18;
    u32 temp_v1_19;
    u32 temp_v1_23;
    u32 temp_v1_31;
    u32 temp_v1_32;
    u32 temp_v1_33;
    u32 temp_v1_3;
    u32 temp_v1_4;
    u32 temp_v1_6;
    u32 temp_v1_8;
    u32 temp_v1_9;
    register u32 var_s0_2 REG_BIND("$16");
    register u32 var_s0_3 REG_BIND("$16");
    u32 var_v0_4;
    u8 temp_a0_10;
    u8 temp_a0_12;
    u8 temp_a0_13;
    u32 temp_a0_14;
    u8 temp_a0_3;
    u8 temp_a0_5;
    u8 temp_a0_6;
    u8 temp_a1_2;
    u8 temp_a1_6;
    u8 temp_a1_7;
    register u32 temp_s0_2 REG_BIND("$16");
    register u32 temp_s2 REG_BIND("$18");
    register u32 temp_s2_2 REG_BIND("$18");
    register u32 temp_s2_3 REG_BIND("$18");
    register u32 temp_s3 REG_BIND("$19");
    register u32 temp_s3_2 REG_BIND("$19");
    register u32 temp_s3_3 REG_BIND("$19");
    register u32 temp_s3_4 REG_BIND("$19");
    register u32 temp_s3_5 REG_BIND("$19");
    register u32 temp_s3_6 REG_BIND("$19");
    u8 temp_v0_12;
    register u32 temp_v0_20 REG_BIND("$19");
    u8 temp_v0_23;
    register u32 temp_v0_32 REG_BIND("$18");
    register u32 temp_v0_33 REG_BIND("$19");
    u8 temp_v0_34;
    register s32 temp_v0_4 REG_BIND("$19");
    u8 temp_v1_22;
    u32 temp_v1_27;
    u8 temp_v1_2;
    u8 temp_v1_36;
    register u32 var_a0 REG_BIND("$4");
    register s32 var_s2 REG_BIND("$18");
    register u32 var_v0_3 REG_BIND("$2");
    register u32 var_v0_7 REG_BIND("$2");
    void *temp_a0_15;
    void *temp_a0_4;
    void *temp_a1_4;
    void *temp_a1_8;
    void *temp_a1_9;
    void *temp_v0_29;
    void *temp_v0_30;
    void *temp_v0_31;
    void *temp_v0_3;
    void *temp_v1_11;
    void *temp_v1_15;
    void *temp_v1_21;
    void *temp_v1_24;
    void *temp_v1_28;
    void *temp_v1_7;

    register u8 *actor REG_BIND("$17") = input;
    register u32 distance REG_BIND("$20");
    register u8 *scratch REG_BIND("$21") = (u8 *)0x1F800000;
    FIELD(actor, s8 *, 0x3A7) = 1;
    switch (FIELD(actor, u8 *, 0x397)) {
    case 0:
        temp_v1_2 = FIELD(actor, u8 *, 0x38D);
        if ((temp_v1_2 == FIELD(scratch, u8 *, 0x240)) || (temp_v1_2 == FIELD(scratch, u8 *, 0x241))) {
            FIELD(actor, s16 *, 0x3C8) = 1;
        } else {
            FIELD(actor, s16 *, 0x3C8) = 0;
        }
        temp_v1_2 = FIELD(scratch, u8 *, 0x2AA);
        FIELD(actor, s16 *, 0x3CC) = 0xFF;
        FIELD(actor, s16 *, 0x3C2) = (s16) temp_v1_2;
        temp_a2 = FIELD(scratch, u16 *, 0x0FE);
        temp_a0 = FIELD(actor, s16 *, 2);
        temp_v0 = temp_a0 - (s16) temp_a2;
        temp_a3 = FIELD(scratch, u16 *, 0x100);
        temp_a1 = FIELD(actor, s16 *, 6);
        temp_v0_2 = temp_a1 - (s16) temp_a3;
        distance = (u32)temp_v0 * (u32)temp_v0 + (u32)temp_v0_2 * (u32)temp_v0_2;
        FIELD(actor, u8 *, 0x3AB) = func_8005B36C(temp_a0, temp_a1, (s16) temp_a2, (s16) temp_a3);
        FIELD(actor, u8 *, 0x3D1) = 5U;
        if (distance > 0x23FFFU) {
            goto block_11;
        }
        temp_a1_2 = FIELD(actor, u8 *, 0x3AB);
        temp_a0_2 = FIELD(actor, u8 *, 0x399) << 7;
        temp_v1_3 = (temp_a0_2 - temp_a1_2) & 0xFF;
        if (temp_v1_3 >= 0x81U) {
            if (((temp_a1_2 - temp_a0_2) & 0xFF) < 0x11) goto block_11;
        } else if ((s32)temp_v1_3 < 0x11) {
block_11:
            func_8005BA78(actor, 0x26, FIELD(actor, u8 *, 0x390));
            FIELD(actor, u8 *, 0x397) = 2U;
            break;
        }
        FIELD(actor, u8 *, 0x397)++;
        case 1:
            FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 1);
            temp_v0_3 = FIELD(scratch, u8 **, 0x2F4);
            temp_v0_4 = func_8005B36C(FIELD(temp_v0_3, s16 *, 2), FIELD(temp_v0_3, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
            temp_a0_3 = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
            temp_v1_4 = (temp_v0_4 - temp_a0_3) & 0xFF;
            if (temp_v1_4 >= 0x81U) {
                var_v0 = ((temp_a0_3 - temp_v0_4) & 0xFF) < 0x41;
            } else {
                var_v0 = (s32) temp_v1_4 < 0x41;
            }
            MATCH_ASM("" : : "r"(temp_v0_4));
            if (var_v0 != 0) {
                if (FIELD(FIELD(scratch, u8 **, 0x2F4), u32 *, 0x3A0) >= 0x2000U) goto case1_continue;
            }
            func_8005BD1C(actor);
            MATCH_ASM("" : "=r"(actor) : "0"(actor));
            FIELD(actor, u8 *, 0x397) = 3U;
            MATCH_ASM("" : : "m"(FIELD(actor, u8 *, 0x397)));
            callActor = actor; MATCH_ASM("" : "=r"(callActor) : "0"(callActor));
            var_a1 = 7;
            goto block_210;
case1_continue:
                temp_v0_5 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x0FE);
                temp_v0_6 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x100);
                temp_v0_7 = func_800B1128((u32)((long long)temp_v0_5 * temp_v0_5) + (u32)((long long)temp_v0_6 * temp_v0_6));
                if (temp_v0_7 < 0x40U) {
                    FIELD(actor, s16 *, 2) = (s16) ((s32) (FIELD(actor, s16 *, 2) + (s16) FIELD(scratch, u16 *, 0x0FE)) >> 1);
                    temp_a1_3 = (s32) (FIELD(actor, s16 *, 6) + (s16) FIELD(scratch, u16 *, 0x100)) >> 1;
                    FIELD(actor, s16 *, 6) = (s16) temp_a1_3;
                    {
        register u32 var_v1;
        register u32 var_v0_2 REG_BIND("$2");
        register u32 temp_v0_8 REG_BIND("$2");
        register u32 stateCode;
        register u32 rowIndex REG_BIND("$2");
        register u32 teamIndex REG_BIND("$4");
        register u32 tableOffset;
                    if ((u32) ((func_8005B36C(FIELD(actor, s16 *, 2), (s16) temp_a1_3, (s16) FIELD(scratch, u16 *, 0x03E), (s16) FIELD(scratch, u16 *, 0x06E)) - FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4)) & 0xFF) >= 0x81U) {
                        if ((s32)((FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4) - func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x03E), (s16) FIELD(scratch, u16 *, 0x06E))) & 0xFF) < 0x41) {
                            goto block_25;
                        }
                        goto block_35;
                    }
                    if ((s32)((func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x03E), (s16) FIELD(scratch, u16 *, 0x06E)) - FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4)) & 0xFF) < 0x41) {
block_25:
                        temp_v0_8 = FIELD(actor, u8 *, 0x3D1);
                        stateCode = 1;
                        MATCH_ASM("" : "=r"(stateCode) : "0"(stateCode), "r"(temp_v0_8));
                        if (temp_v0_8 == stateCode) {
                            MATCH_ASM("" : "=r"(stateCode) : "0"(stateCode));
                            if (FIELD(scratch, u8 *, 0x28C) == 0) {
                                if (FIELD(actor, u16 *, 0x38E) != 0x16) {
                                    func_8005BA30(actor, 0x16, 0);
                                }
                                rowIndex = FIELD(actor, u8 *, 0x392);
                                teamIndex = FIELD(actor, u8 *, 0x398);
                                MATCH_ASM("" : : "r"(rowIndex), "r"(teamIndex));
                                tableOffset = rowIndex * 12;
                                MATCH_ASM("" : "=r"(tableOffset) : "0"(tableOffset));
                                rowIndex = teamIndex * 0x108;
                                tableOffset += rowIndex;
                                rowIndex = *(u32 *)(D_8010C330 + tableOffset);
                                FIELD(actor, s8 *, 0x3AC) = (s8)((rowIndex >> 4) & 1);
                            } else {
                                var_v1 = stateCode;
                                var_v0_2 = FIELD(actor, u16 *, 0x38E);
                                MATCH_ASM("" : "=r"(var_v0_2) : "0"(var_v0_2));
                                goto block_36;
                            }
                        } else if (temp_v0_8 == 0) {
                            callActor = actor;
                            if (FIELD(actor, u16 *, 0x38E) != 0xE) {
                                var_a1_2 = 0xE;
                                goto block_38;
                            }
                        } else {
                            var_v1 = stateCode;
                            var_v0_2 = FIELD(actor, u16 *, 0x38E);
                            goto block_36;
                        }
                    } else {
block_35:
                        var_v1 = FIELD(actor, u16 *, 0x38E);
                        var_v0_2 = 1;
block_36:
                        callActor = actor;
                        if (var_v1 != var_v0_2) {
                            var_a1_2 = 1;
block_38:
                            func_8005BA30(callActor, var_a1_2, 0);
                        }
                    }
                    }
                    {
                    register s32 temp_v1_5;
                    temp_s3 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x036), (s16) FIELD(scratch, u16 *, 0x066));
                    temp_v1_5 = FIELD(actor, s16 *, 0x3CA);
                    if ((temp_v1_5 == 0) || (temp_v1_5 != 1)) {
                        temp_a0_4 = FIELD(scratch, u8 **, 0x2F4);
                        temp_v0_9 = FIELD(actor, s16 *, 2) - FIELD(temp_a0_4, s16 *, 2);
                        temp_lo = (u32)((long long)temp_v0_9 * temp_v0_9);
                        temp_v0_10 = FIELD(actor, s16 *, 6) - FIELD(temp_a0_4, s16 *, 6);
                        temp_s4 = func_800B1128(temp_lo + ((u32)((long long)temp_v0_10 * temp_v0_10)));
                        {
                        register u32 savedDirection REG_BIND("$5");
                        register u32 opponentDirection REG_BIND("$2");
                        if ((s16) FIELD(scratch, u16 *, 0x04E) >= -0x74) {
                            register u32 heading REG_BIND("$4");
                            if (FIELD(actor, u8 *, 0x39A) == 0) {
                                if (FIELD(scratch, u8 *, 0x28C) != 0) {
                                    var_s2 = func_8004A07C(actor);
                                } else {
                                    goto block_46;
                                }
                            } else {
block_46:
                                callActor = actor;
                                MATCH_ASM("" : : "r"(callActor));
                                { register u32 side REG_BIND("$2") = FIELD(actor, u8 *, 0x399);
                                  MATCH_ASM("" : : "r"(side));
                                  var_s2 = side << 7; }
                                var_s2 = func_80049398(actor, var_s2 & 0x80, 0x90000);
                            }
                            temp_a1_4 = FIELD(scratch, u8 **, 0x2F4);
                            heading = var_s2 & 0xFF;
                            if ((u32) ((u32) FIELD(temp_a1_4, u32 *, 0x3A0) >> 5) < (u32) (temp_s4 + 0x100)) {
                                var_s2 = func_8005B7CC(heading, (FIELD(temp_a1_4, u8 *, 0x3A4) + 0x80) & 0xFF, 0x20);
                            }
                            var_a0 = var_s2 & 0xFF;
                            MATCH_ASM("" : "=r"(var_a0) : "0"(var_a0));
                            savedDirection = FIELD(actor, u8 *, 0x3AA);
                            var_a2 = 0x10;
                        } else {
                            opponentDirection = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                            savedDirection = FIELD(actor, u8 *, 0x3AA);
                            var_a2 = 0x20;
                            var_s2 = opponentDirection - 0x80;
                            var_a0 = var_s2 & 0xFF;
                            MATCH_ASM("" : "=r"(var_a0) : "0"(var_a0));
                        }
                        FIELD(actor, u8 *, 0x3AA) = func_8005B7CC(var_a0, savedDirection, var_a2);
                        }
                        FIELD(actor, u8 *, 0x3A4) = *(volatile u8 *)(actor + 0x3AA);
                        if ((s16) FIELD(scratch, u16 *, 0x31C) >= 9) {
                            temp_a0_5 = FIELD(actor, u8 *, 0x3AA);
                            temp_v1_6 = (var_s2 - temp_a0_5) & 0xFF;
                            if (temp_v1_6 >= 0x81U) {
                                register s32 reverse REG_BIND("$2") = (temp_a0_5 - var_s2) & 0xFF;
                                MATCH_ASM("" : "=&r"(var_s2) : "0"(var_s2), "r"(reverse));
                                if (reverse < 0x21) {
                                    goto block_56;
                                }
                            } else if ((s32) temp_v1_6 < 0x21) {
block_56:
                                temp_v1_7 = FIELD(scratch, u8 **, 0x2F4);
                                if ((u32) (((u32) FIELD(temp_v1_7, u32 *, 0x3A0) >> 5) + 0x100) < temp_s4) {
                                    if (FIELD(actor, u8 *, 0x39A) == 0) {
                                        temp_v0_11 = FIELD(scratch, u8 *, 0x28C) & 0xFF;
                                        if (temp_v0_11 != 0) {
                                            temp_a0_6 = *(D_800C6B74 + temp_v0_11);
                                            temp_v1_8 = (temp_a0_6 - temp_s3) & 0xFF;
                                            if (temp_v1_8 >= 0x81U) {
                                                register u32 reverse REG_BIND("$2") = (temp_s3 - temp_a0_6) & 0xFF;
                                                MATCH_ASM("" : "=&r"(temp_s3) : "0"(temp_s3), "r"(reverse));
                                                if ((s32)reverse >= 0x31) {

                                                } else {
                                                    goto block_71;
                                                }
                                            } else {
                                                if ((s32) temp_v1_8 >= 0x31) goto case1_after71;
                                                goto block_71;
                                            }
                                        }
                                    } else {
                                        register u32 temp_a1_5 REG_BIND("$5");
                                        register s32 temp_a0_7 REG_BIND("$4");
                                        register u32 rawSide REG_BIND("$2");
                                        register u32 enabled REG_BIND("$4");
                                        register u32 helperResult REG_BIND("$2");
                                        register u32 sum;
                                        temp_lo_2 = temp_s4 * temp_s4;
                                        temp_a1_5 = FIELD(temp_v1_7, u8 *, 0x3A4);
                                        rawSide = FIELD(actor, u8 *, 0x399);
                                        MATCH_ASM("" : : "r"(rawSide));
                                        temp_a0_7 = (rawSide ^ 1) << 7;
                                        temp_v1_9 = (temp_a1_5 - temp_a0_7) & 0xFF;
                                        MATCH_ASM("" : : "r"(temp_a1_5), "r"(temp_a0_7), "r"(temp_v1_9));
                                        if (temp_v1_9 >= 0x81U) {
                                            register u32 reverse REG_BIND("$2") = (temp_a0_7 - temp_a1_5) & 0xFF;
                                            MATCH_ASM("" : "=&r"(reverse) : "0"(reverse), "r"(temp_a0_7), "r"(temp_a1_5));
                                            var_s0 = reverse * 2;
                                        } else {
                                            MATCH_ASM("" : "=r"(temp_v1_9) : "0"(temp_v1_9));
                                            var_s0 = temp_v1_9 * 2;
                                        }
                                        {
                                        register s32 angleSquare;
                                        MATCH_ASM("" : "=&r"(var_s0) : "0"(var_s0), "r"(temp_v1_9));
                                        angleSquare = var_s0 * var_s0;
                                        MATCH_ASM("" : "=r"(angleSquare) : "0"(angleSquare) : "$4");
                                        helperResult = (u32)func_800494C0(actor);
                                        sum = (u32)angleSquare + 0x24000U;
                                        MATCH_ASM("" : "=&r"(sum) : "0"(sum), "r"(angleSquare), "r"(helperResult) : "memory");
                                        enabled = FIELD(scratch, u8 *, 0x328);
                                        MATCH_ASM("" : : "r"(enabled));
                                        }
                                        if (enabled != 0) {
                                            register u8 *ball REG_BIND("$2");
                                            register u32 ballSpeed REG_BIND("$2");
                                            register u32 distanceTest REG_BIND("$2");
                                            temp_s0 = sum + helperResult;
                                            MATCH_ASM("" : : "r"(temp_s0));
                                            ball = FIELD(scratch, u8 **, 0x2F4);
                                            MATCH_ASM("" : : "r"(ball));
                                            ballSpeed = FIELD(ball, u32 *, 0x3A0);
                                            MATCH_ASM("" : "=r"(ballSpeed) : "0"(ballSpeed));
                                            if (ballSpeed < 0x2801U) goto block_71;
                                            MATCH_ASM("" : "=r"(temp_s0) : "0"(temp_s0));
                                            distanceTest = temp_s0 < temp_lo_2;
                                            MATCH_ASM("" : "=&r"(distanceTest) : "0"(distanceTest), "r"(temp_s0), "r"(temp_lo_2));
                                            if (distanceTest && (temp_lo_2 <= 0x8FFFFFU)) goto block_71;
                                        }
                                        goto case1_after71;
block_71:
                                        FIELD(actor, u8 *, 0x397) = 3U;
case1_after71:
                                        ;
                                    }
                                }
                            }
                        }
                        {
                        register u32 sideIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x398);
                        register u32 maskValue = FIELD(actor, u16 *, 0x3D4);
                        register u32 flags REG_BIND("$2");
                        MATCH_ASM("" : : "r"(sideIndex), "r"(maskValue));
                        flags = FIELD((sideIndex * 2 + (u32)scratch), u16 *, 0x2E);
                        MATCH_ASM("" : : "r"(flags), "r"(maskValue));
                        if (flags & maskValue) {
                            FIELD(actor, u8 *, 0x3D1) = 0U;
                            FIELD(FIELD(scratch, u8 **, 0x2F4), s8 *, 0x3B0) = 0x10;
                        } else {
                            var_v0_3 = 1;
                            goto block_77;
                        }
                        }
                    } else {
                        temp_v0_12 = func_8005B7CC(func_8005B7CC((FIELD(actor, u8 *, 0x399) << 7) & 0x80, temp_s3 & 0xFF, 0x10) & 0xFF, FIELD(actor, u8 *, 0x3AA), 8);
                        FIELD(actor, u8 *, 0x3AA) = temp_v0_12;
                        temp_v0_13 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x036);
                        temp_v0_14 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x066);
                        {
                        register s32 limit REG_BIND("$2") = 0xFFFF;
                        register s32 combined = (s32)(((u32)((long long)temp_v0_13 * temp_v0_13)) + ((u32)((long long)temp_v0_14 * temp_v0_14)));
                        MATCH_ASM("" : : "r"(limit), "r"(combined));
                        if (combined <= limit) {
                            FIELD(actor, s16 *, 0x3C4) = 4;
                            FIELD(actor, u8 *, 0x3A4) = temp_v0_12;
                            FIELD(actor, s8 *, 0x3B0) = 0;
                            FIELD(actor, s8 *, 0x396) = 5;
                            FIELD(actor, u8 *, 0x397) = 0U;
                            func_8002C28C(actor);
                        }
                        var_v0_3 = 2;
                        }
block_77:
                        FIELD(actor, u8 *, 0x3D1) = var_v0_3;
                    }
                    }
                    temp_v1_10 = FIELD(actor, u32 *, 0x3A0);
                    if (temp_v1_10 < 0x13U) {
                        FIELD(actor, u32 *, 0x3A0) = 0U;
                    } else {
                        FIELD(actor, u32 *, 0x3A0) = (u32) (temp_v1_10 - 0x12);
                    }
                } else {
                    temp_s3_2 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
                    func_80048FC4(actor, temp_s3_2 & 0xFF, func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x036), (s16) FIELD(scratch, u16 *, 0x066)) & 0xFF, temp_v0_7 & 0xFFFF);
                    FIELD(actor, u8 *, 0x3D1) = 1U;
                }
                func_8005BD1C(actor);
                callActor = actor; MATCH_ASM("" : "=r"(callActor) : "0"(callActor));
                var_a1 = 7;
                goto block_210;
    case 2:
        func_8005BD1C(actor);
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 1);
        temp_s3_3 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
        temp_v1_11 = FIELD(scratch, u8 **, 0x2F4);
        temp_s2 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(temp_v1_11, s16 *, 2), FIELD(temp_v1_11, s16 *, 6));
        temp_v1_12 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x0FE);
        temp_lo_3 = (u32)((long long)temp_v1_12 * temp_v1_12);
        temp_v1_13 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x100);
        temp_v0_15 = func_800B1128(temp_lo_3 + ((u32)((long long)temp_v1_13 * temp_v1_13)));
        if (temp_v0_15 < 0x40U) {
            temp_v1_14 = FIELD(actor, u32 *, 0x3A0);
            if (temp_v1_14 < 0x13U) {
                FIELD(actor, u32 *, 0x3A0) = 0U;
            } else {
                FIELD(actor, u32 *, 0x3A0) = (u32) (temp_v1_14 - 0x12);
            }
            FIELD(actor, u8 *, 0x397) = 1U;
        } else {
            register s32 denominator REG_BIND("$2") = FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 0x3CC);
            register u32 animation;
            MATCH_ASM("" : "=r"(denominator) : "0"(denominator) : "memory");
            animation = FIELD(actor, u16 *, 0x38E);
            MATCH_ASM("" : : "r"(denominator), "r"(animation));
            var_s0_2 = F70C_UDIV(temp_v0_15, (u32)(denominator + 1));
            if (animation == 4) {
                var_s0_2 += 8;
            }
            {
            register u32 sideIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x398);
            register u32 maskValue = FIELD(actor, u16 *, 0x3D4);
            register u32 flags REG_BIND("$2");
            MATCH_ASM("" : : "r"(sideIndex), "r"(maskValue));
            flags = FIELD((sideIndex * 2 + (u32)scratch), u16 *, 0x22);
            MATCH_ASM("" : : "r"(flags), "r"(maskValue));
            if ((flags & maskValue) && ((s32)var_s0_2 >= 0x31)) goto case2_fallback;
            if (temp_v0_15 >= 0x801U) goto case2_fallback;
            temp_s6 = (s32)var_s0_2 < 0x35;
            if (temp_s6 != 0) goto case2_helper;
case2_fallback:
            FIELD(scratch, u16 *, 0x0F8) = (u16) FIELD(scratch, u16 *, 0x0FE);
            FIELD(scratch, u16 *, 0x0FC) = (u16) FIELD(scratch, u16 *, 0x100);
            func_800479B8(actor, 1);
            if ((FIELD(actor, u32 *, 0x3A0) >= 0x30U) && (FIELD(actor, u16 *, 0x38E) != 4)) {
                func_80054A1C(actor);
                func_8005BA78(actor, 4, FIELD(actor, u8 *, 0x390));
            }
            goto case2_done;
case2_helper:
            func_80048D94(actor, temp_s3_3 & 0xFF, temp_s2 & 0xFF, temp_v0_15 & 0xFFFF);
            MATCH_ASM("" : "=r"(temp_s6) : "0"(temp_s6));
            {
            if (FIELD(actor, u32 *, 0x3A0) == 0x30) {
                register s32 lt40 REG_BIND("$2") = (s32)var_s0_2 < 0x28;
                MATCH_ASM("" : "=&r"(lt40) : "0"(lt40), "r"(var_s0_2));
                FIELD(actor, u32 *, 0x3A0) = var_s0_2;
                if (lt40) {
                    var_v0_4 = 0x28;
                    goto case2_store;
                }
                var_v0_4 = 0x34;
                if (temp_s6 == 0) {
case2_store:
                    FIELD(actor, u32 *, 0x3A0) = var_v0_4;
                }
            }
            }
case2_done:
            ;
            }
        }
        {
        register u32 sideIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x398);
        register u32 maskValue = FIELD(actor, u16 *, 0x3D4);
        register u32 flags REG_BIND("$2");
        MATCH_ASM("" : : "r"(sideIndex), "r"(maskValue));
        flags = FIELD((sideIndex * 2 + (u32)scratch), u16 *, 0x2E);
        MATCH_ASM("" : : "r"(flags), "r"(maskValue));
        if (flags & maskValue) {
            FIELD(actor, u8 *, 0x3D1) = 0U;
            FIELD(FIELD(scratch, u8 **, 0x2F4), s8 *, 0x3B0) = 0x10;
        } else {
            FIELD(actor, u8 *, 0x3D1) = 1U;
        }
        }
        func_8004840C(actor);
        temp_v1_15 = FIELD(scratch, u8 **, 0x2F4);
        temp_a0_8 = FIELD(temp_v1_15, s16 *, 2);
        temp_v0_16 = temp_a0_8 - (s16) FIELD(scratch, u16 *, 0x0FE);
        temp_lo_4 = (u32)((long long)temp_v0_16 * temp_v0_16);
        temp_v1_16 = FIELD(temp_v1_15, s16 *, 6);
        temp_v0_17 = temp_v1_16 - (s16) FIELD(scratch, u16 *, 0x100);
        temp_lo_5 = (u32)((long long)temp_v0_17 * temp_v0_17);
        temp_a0_9 = temp_a0_8 - (s16) FIELD(scratch, u16 *, 0x0F8);
        temp_v1_17 = temp_v1_16 - (s16) FIELD(scratch, u16 *, 0x0FC);
        if ((s32)(temp_lo_4 + temp_lo_5) <= (s32)(((u32)((long long)temp_a0_9 * temp_a0_9)) + ((u32)((long long)temp_v1_17 * temp_v1_17)))) {
            func_8005BD1C(actor);
            FIELD(actor, u8 *, 0x397) = 3U;
        }
        callActor = actor;
        MATCH_ASM("" : "=r"(callActor) : "0"(callActor));
        var_a1 = 7;
        goto block_210;
    case 3:
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 1);
        if (FIELD(actor, u8 *, 0x3D1) != 0) {
            FIELD(actor, u8 *, 0x3D1) = 1U;
        }
        func_8005BD1C(actor);
        func_8004840C(actor);
        temp_s3_4 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0F8), (s16) FIELD(scratch, u16 *, 0x0FC));
        temp_s2_2 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x036), (s16) FIELD(scratch, u16 *, 0x066));
        if ((s16) FIELD(scratch, u16 *, 0x31C) >= 8) {
            register u32 sideIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x398);
            register u32 maskValue = FIELD(actor, u16 *, 0x3D4);
            register u32 flags REG_BIND("$2");
            MATCH_ASM("" : : "r"(sideIndex), "r"(maskValue));
            flags = FIELD((sideIndex * 2 + (u32)scratch), u16 *, 0x22);
            MATCH_ASM("" : : "r"(flags), "r"(maskValue));
            if (!(flags & maskValue)) {
                temp_a0_10 = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
                temp_v1_18 = (temp_a0_10 - temp_s2_2) & 0xFF;
                if (temp_v1_18 >= 0x81U) {
                    if ((s32)((temp_s2_2 - temp_a0_10) & 0xFF) < 0x51) {
                        goto block_118;
                    }
                    goto block_119;
                }
                if ((s32) temp_v1_18 < 0x51) {
                    goto block_118;
                }
                goto block_119;
            }
block_118:
            func_800479B8(actor, 1);
            var_v0_5 = temp_s2_2 - temp_s3_4;
        } else {
block_119:
            temp_v0_18 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x0F8);
            temp_v0_19 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x0FC);
            func_80048D94(actor, temp_s3_4 & 0xFF, temp_s2_2 & 0xFF, func_800B1128(((u32)((long long)temp_v0_18 * temp_v0_18)) + ((u32)((long long)temp_v0_19 * temp_v0_19))) & 0xFFFF);
            if (FIELD(actor, u32 *, 0x3A0) == 0x30) {
                FIELD(actor, u32 *, 0x3A0) = 0x36U;
            }
            var_v0_5 = temp_s2_2 - temp_s3_4;
        }
        temp_v1_19 = var_v0_5 & 0xFF;
        if (temp_v1_19 >= 0x81U) {
            register s32 reverse REG_BIND("$2") = (temp_s3_4 - temp_s2_2) & 0xFF;
            MATCH_ASM("" : "=r"(reverse) : "0"(reverse));
            if (reverse < 5) goto block_125;
            goto block_127;
        }
        if ((s32) temp_v1_19 < 5) {
block_125:
            if (FIELD(actor, u8 *, 0x3D1) == 0) {
                FIELD(scratch, u32 *, 0x2B0) = 0;
                FIELD(actor, s8 *, 0x396) = 1;
                FIELD(actor, u8 *, 0x397) = 0U;
            } else {
                goto block_127;
            }
        } else {
block_127:
            callActor = actor;
            MATCH_ASM("" : : "r"(callActor));
            var_a1 = 7; goto block_210;
        }
        break;
    case 16:
        func_8005BD1C(actor);
        func_8005BA78(actor, 0x26, FIELD(actor, u8 *, 0x390));
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 2);
        temp_a1_6 = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
        temp_v1_20 = FIELD(actor, u8 *, 0x399) << 7;
        temp_a0_11 = (temp_v1_20 - temp_a1_6) & 0xFF;
        if (temp_a0_11 >= 0x81U) {
            if (((temp_a1_6 - temp_v1_20) & 0xFF) < 0x11) {
                goto block_132;
            }
        } else if ((s32) temp_a0_11 < 0x11) {
block_132:
            temp_v1_21 = FIELD(scratch, u8 **, 0x2F4);
            FIELD(temp_v1_21, s16 *, 0x3CC) = (s16) ((u16) FIELD(temp_v1_21, s16 *, 0x3CC) + 2);
        }
        FIELD(actor, s16 *, 0x3CC) = 0xFF;
        FIELD(actor, u8 *, 0x3D1) = 5U;
        FIELD(actor, s16 *, 0x3CA) = 2;
        FIELD(actor, u8 *, 0x3AB) = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
        temp_v1_22 = FIELD(actor, u8 *, 0x38D);
        if ((temp_v1_22 == FIELD(scratch, u8 *, 0x240)) || (temp_v1_22 == FIELD(scratch, u8 *, 0x241))) {
            FIELD(actor, s16 *, 0x3C8) = 1;
        } else {
            FIELD(actor, s16 *, 0x3C8) = 0;
        }
        temp_a1_7 = FIELD(actor, u8 *, 0x3AB);
        temp_a0_12 = FIELD(actor, u8 *, 0x3AA);
        temp_v1_23 = (temp_a1_7 - temp_a0_12) & 0xFF;
        if (temp_v1_23 >= 0x81U) {
            if (((temp_a0_12 - temp_a1_7) & 0xFF) < 0x11) {
                goto block_141;
            }
            goto block_143;
        }
        if ((s32) temp_v1_23 < 0x11) {
block_141:
            if ((u32) FIELD(actor, u32 *, 0x3A0) >= 0x20U) {
                {
                register u32 nextState REG_BIND("$2") = 0x12U;
                MATCH_ASM("" : "=r"(nextState) : "0"(nextState));
                FIELD(actor, u8 *, 0x397) = nextState;
                }
            } else {
                goto block_143;
            }
        } else {
block_143:
            {
            register u32 rowIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x392);
            register u32 teamIndex REG_BIND("$4") = FIELD(actor, u8 *, 0x398);
            register u32 tableOffset;
            u32 info;
            MATCH_ASM("" : : "r"(rowIndex), "r"(teamIndex));
            tableOffset = rowIndex * 12U;
            MATCH_ASM("" : "=r"(tableOffset) : "0"(tableOffset));
            rowIndex = teamIndex * 0x108U;
            tableOffset += rowIndex;
            info = D_8010C32B[tableOffset];
            FIELD(actor, u8 *, 0x3D0) = (u8)(func_8001E6B8((9 - (s32)(info & 15U)) * 2) + 3);
            }
            FIELD(actor, u8 *, 0x397) = (u8) (FIELD(actor, u8 *, 0x397) + 1);
        }
        break;
    case 17:
        FIELD(actor, u8 *, 0x3D1) = 5U;
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 2);
        func_8005BD1C(actor);
        temp_v0_20 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
        callActor = actor;
        MATCH_ASM("" : : "r"(callActor));
        temp_s0_2 = temp_v0_20 & 0xFF;
        func_8003172C(callActor, temp_s0_2);
        temp_v0_21 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x0FE);
        temp_v0_22 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x100);
        temp_s4_2 = func_800B1128(((u32)((long long)temp_v0_21 * temp_v0_21)) + ((u32)((long long)temp_v0_22 * temp_v0_22)));
        temp_v1_24 = FIELD(scratch, u8 **, 0x2F4);
        func_80048D94(actor, temp_s0_2, func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(temp_v1_24, s16 *, 2), FIELD(temp_v1_24, s16 *, 6)) & 0xFF, temp_s4_2 & 0xFFFF);
        {
        register u32 near REG_BIND("$2") = temp_s4_2 < 0x40U;
        MATCH_ASM("" : "=&r"(near) : "0"(near), "r"(temp_s4_2));
        if (near) {
            register u32 nextState REG_BIND("$2");
            func_8005BA30(actor, 1, 0);
            nextState = 0x14U;
            MATCH_ASM("" : "=r"(nextState) : "0"(nextState));
            FIELD(actor, u8 *, 0x397) = nextState;
        } else if ((FIELD(actor, u8 *, 0x3D0) == 0) && (FIELD(actor, u32 *, 0x3A0) == 0x30)) {
            register u32 nextState REG_BIND("$2") = 0x12U;
            MATCH_ASM("" : "=r"(nextState) : "0"(nextState));
            FIELD(actor, u8 *, 0x3AB) = temp_v0_20;
            FIELD(actor, u8 *, 0x397) = nextState;
        }
        }
        break;
    case 18:
        FIELD(actor, u8 *, 0x3D1) = 5U;
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 2);
        func_8005BD1C(actor);
        temp_s3_5 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
        temp_v1_25 = FIELD(actor, s16 *, 2) - (s16) FIELD(scratch, u16 *, 0x0FE);
        temp_lo_6 = (u32)((long long)temp_v1_25 * temp_v1_25);
        temp_v1_26 = FIELD(actor, s16 *, 6) - (s16) FIELD(scratch, u16 *, 0x100);
        temp_s4_3 = func_800B1128(temp_lo_6 + ((u32)((long long)temp_v1_26 * temp_v1_26)));
        callActor = actor;
        MATCH_ASM("" : : "r"(callActor));
        temp_s2_3 = temp_s3_5 & 0xFF;
        func_8003172C(callActor, temp_s2_3);
        { register s32 denominator REG_BIND("$2") = FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 0x3CC);
          register u32 animation;
          MATCH_ASM("" : "=r"(denominator) : "0"(denominator) : "memory");
          animation = FIELD(actor, u16 *, 0x38E);
          MATCH_ASM("" : : "r"(denominator), "r"(animation));
          denominator += 1;
          MATCH_ASM("" : "=r"(denominator) : "0"(denominator));
          var_s0_3 = F70C_UDIV(temp_s4_3, (u32)denominator);
        if (animation == 4) {
            var_s0_3 += 2;
        }
        }
        if ((s32)var_s0_3 >= 0x31) {
            func_80054A1C(actor);
            func_8005BA78(actor, 4, FIELD(actor, u8 *, 0x390));
            temp_v0_23 = func_8005B7CC(temp_s2_3, FIELD(actor, u8 *, 0x3AA), 4);
            FIELD(actor, u8 *, 0x3AA) = temp_v0_23;
            temp_v0_23 = func_8005B7CC(temp_s2_3, temp_v0_23 & 0xFF, 4);
            temp_v1_27 = FIELD(actor, u8 *, 0x3B4);
            FIELD(actor, u8 *, 0x3A4) = temp_v0_23;
            if ((s32) var_s0_3 >= (s32) temp_v1_27) {
                var_s0_3 = (u32) temp_v1_27;
            }
            temp_v1_27 = FIELD(actor, u8 *, 0x3B5);
            temp_v1_27 = F70C_SDIV((s32)var_s0_3, (s32)temp_v1_27);
            temp_v0_24 = FIELD(actor, u32 *, 0x3A0) + temp_v1_27;
            FIELD(actor, u32 *, 0x3A0) = temp_v0_24;
            if (var_s0_3 < temp_v0_24) {
                FIELD(actor, u32 *, 0x3A0) = var_s0_3;
            }
        } else {
            if ((s32) var_s0_3 < 0x29) {
                var_s0_3 = 0x28;
            }
            func_80048D94(actor, temp_s2_3, func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x038), (s16) FIELD(scratch, u16 *, 0x068)) & 0xFF, var_s0_3 & 0xFFFF);
        }
        func_800484B8(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(actor, u8 *, 0x3B4));
        temp_v1_28 = FIELD(scratch, u8 **, 0x2F4);
        temp_a2_2 = FIELD(temp_v1_28, s16 *, 2);
        temp_v0_25 = temp_a2_2 - (s16) FIELD(scratch, u16 *, 0x0FE);
        oldXsquare = (u32)((long long)temp_v0_25 * temp_v0_25);
        temp_a3_2 = FIELD(temp_v1_28, s16 *, 6);
        temp_v0_26 = temp_a3_2 - (s16) FIELD(scratch, u16 *, 0x100);
        oldZsquare = (u32)((long long)temp_v0_26 * temp_v0_26);
        temp_v0_27 = temp_a2_2 - (s16) FIELD(scratch, u16 *, 0x0F8);
        temp_v0_28 = temp_a3_2 - (s16) FIELD(scratch, u16 *, 0x0FC);
        if ((s32)(oldXsquare + oldZsquare) <= (s32)(((u32)((long long)temp_v0_27 * temp_v0_27)) + ((u32)((long long)temp_v0_28 * temp_v0_28)))) goto case18_set13;
        headingFirst = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), temp_a2_2, temp_a3_2);
        if (((headingFirst - FIELD(actor, u8 *, 0x3AB)) & 0xFF) >= 0x81U) {
            temp_v0_29 = FIELD(scratch, u8 **, 0x2F4);
            headingNext = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(temp_v0_29, s16 *, 2), FIELD(temp_v0_29, s16 *, 6));
            if ((s32)((FIELD(actor, u8 *, 0x3AB) - headingNext) & 0xFF) < 0x10) goto case18_set13;
        } else {
            temp_v0_30 = FIELD(scratch, u8 **, 0x2F4);
            headingNext = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), FIELD(temp_v0_30, s16 *, 2), FIELD(temp_v0_30, s16 *, 6));
            if ((s32)((headingNext - FIELD(actor, u8 *, 0x3AB)) & 0xFF) < 0x10) goto case18_set13;
        }
        { register u8 *ball REG_BIND("$2") = FIELD(scratch, u8 **, 0x2F4);
        headingFirst = func_8005B36C(FIELD(ball, s16 *, 2), FIELD(ball, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100)); }
        temp_a1_8 = FIELD(scratch, u8 **, 0x2F4);
        if (((headingFirst - FIELD(temp_a1_8, u8 *, 0x3A4)) & 0xFF) >= 0x81U) {
            headingNext = func_8005B36C(FIELD(temp_a1_8, s16 *, 2), FIELD(temp_a1_8, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
            temp_v0_31 = FIELD(scratch, u8 **, 0x2F4);
            if ((s32)((FIELD(temp_v0_31, u8 *, 0x3A4) - headingNext) & 0xFF) >= 0x41) goto case18_set13;
        } else {
            headingNext = func_8005B36C(FIELD(temp_a1_8, s16 *, 2), FIELD(temp_a1_8, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x0FE), (s16) FIELD(scratch, u16 *, 0x100));
            temp_v0_31 = FIELD(scratch, u8 **, 0x2F4);
            if ((s32)((headingNext - FIELD(temp_v0_31, u8 *, 0x3A4)) & 0xFF) >= 0x41) goto case18_set13;
        }
        if (FIELD(FIELD(scratch, u8 **, 0x2F4), u32 *, 0x3A0) < 0x2000U) { var_v0_7 = 0x13; goto case21_store; }
        { register u32 near REG_BIND("$2") = temp_s4_3 < 0x40U;
          MATCH_ASM("" : "=&r"(near) : "0"(near), "r"(temp_s4_3));
          if (!near) goto block_209; }
        func_8005BA30(actor, 1, 0);
        var_v0_7 = 0x14;
        goto case21_store;
case18_set13:
        var_v0_7 = 0x13;
        goto case21_store;
    case 19:
        FIELD(actor, u8 *, 0x3D1) = 5U;
        FIELD(actor, u16 *, 0x3AE) = (u16) (FIELD(actor, u16 *, 0x3AE) - 2);
        func_8005BD1C(actor);
        func_8004840C(actor);
        func_800479B8(actor, 1);
        goto block_209;
    case 20:
        func_8005BD1C(actor);
        {
        register s32 targetX REG_BIND("$6") = -0x3320;
        register u32 timer REG_BIND("$2") = FIELD(actor, u16 *, 0x3AE);
        register s32 x REG_BIND("$4") = FIELD(actor, s16 *, 2);
        register s32 z REG_BIND("$5") = FIELD(actor, s16 *, 6);
        register u32 side REG_BIND("$2");
        MATCH_ASM("" : : "r"(targetX), "r"(timer), "r"(x), "r"(z));
        timer -= 2U;
        MATCH_ASM("" : "=r"(timer) : "0"(timer));
        FIELD(actor, u16 *, 0x3AE) = (u16)timer;
        MATCH_ASM("" : : "m"(FIELD(actor, u16 *, 0x3AE)) : "memory");
        side = FIELD(actor, u8 *, 0x399);
        FIELD(actor, u8 *, 0x3D1) = 1U;
        if (side == 0) targetX = 0x3320;
        temp_s3_6 = func_8005B36C(x, z, targetX, 0);
        }
        temp_v0_32 = func_8005B36C(FIELD(actor, s16 *, 2), FIELD(actor, s16 *, 6), (s16) FIELD(scratch, u16 *, 0x036), (s16) FIELD(scratch, u16 *, 0x066));
        temp_v0_33 = func_8005B7CC(temp_s3_6 & 0xFF, temp_v0_32 & 0xFF, 0x40);
        temp_v0_34 = func_8005B7CC(temp_v0_33 & 0xFF, FIELD(actor, u8 *, 0x3AA), 0x10);
        FIELD(actor, u8 *, 0x3AA) = temp_v0_34;
        FIELD(actor, u8 *, 0x3A4) = temp_v0_34;
        FIELD(actor, s16 *, 2) = (s16) ((s32) (FIELD(actor, s16 *, 2) + (s16) FIELD(scratch, u16 *, 0x0FE)) >> 1);
        temp_v1_29 = (s32) (FIELD(actor, s16 *, 6) + (s16) FIELD(scratch, u16 *, 0x100)) >> 1;
        FIELD(actor, s16 *, 6) = (s16) temp_v1_29;
        temp_a1_9 = FIELD(scratch, u8 **, 0x2F4);
        temp_v0_35 = FIELD(actor, s16 *, 2) - FIELD(temp_a1_9, s16 *, 2);
        temp_v1_30 = temp_v1_29 - FIELD(temp_a1_9, s16 *, 6);
        temp_s4_4 = ((u32)((long long)temp_v0_35 * temp_v0_35)) + ((u32)((long long)temp_v1_30 * temp_v1_30));
        temp_v1_31 = (temp_v0_32 - temp_v0_33) & 0xFF;
        if (temp_v1_31 >= 0x81U) {
            register s32 reverse REG_BIND("$2") = (temp_v0_33 - temp_v0_32) & 0xFF;
            MATCH_ASM("" : "=r"(reverse) : "0"(reverse));
            var_v0_8 = reverse < 9;
        } else {
            var_v0_8 = (s32) temp_v1_31 < 9;
        }
        if (var_v0_8 == 0) {
            temp_a0_13 = FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4);
            temp_v1_32 = (temp_v0_33 - temp_a0_13) & 0xFF;
            if (temp_v1_32 >= 0x81U) {
                register s32 reverse REG_BIND("$2") = (temp_a0_13 - temp_v0_33) & 0xFF;
                MATCH_ASM("" : "=r"(reverse) : "0"(reverse));
                var_v0_9 = reverse < 9;
            } else {
                var_v0_9 = (s32) temp_v1_32 < 9;
            }
            if ((var_v0_9 != 0) || ((FIELD(FIELD(scratch, u8 **, 0x2F4), s16 *, 0x3CC) < 2) && (temp_s4_4 > 0x90000U))) {
                goto block_184;
            }
        } else {
block_184:
            FIELD(actor, u8 *, 0x397) = 0x13U;
        }
        if ((FIELD(actor, s16 *, 0x3CC) == 4) && (temp_s4_4 > 0x90000U)) {
            FIELD(actor, s8 *, 0x396) = 4;
            FIELD(actor, s8 *, 0x3B1) = 0;
            FIELD(actor, s16 *, 0x3C2) = 0;
            FIELD(actor, s8 *, 0x3B0) = 0;
            FIELD(actor, u8 *, 0x397) = 1U;
        } else {
            goto block_209;
        }
        break;
    case 21:
        func_8005BD1C(actor);
        temp_v0_34 = func_8005B7CC(FIELD(FIELD(scratch, u8 **, 0x2F4), u8 *, 0x3A4), FIELD(actor, u8 *, 0x3AA), 8);
        temp_v1_33 = FIELD(actor, u32 *, 0x3A0);
        FIELD(actor, u8 *, 0x3AA) = temp_v0_34;
        if (temp_v1_33 < 0x13U) {
            FIELD(actor, u32 *, 0x3A0) = 0U;
        } else {
            FIELD(actor, u32 *, 0x3A0) = (u32) (temp_v1_33 - 0x12);
        }
        if (FIELD(actor, u8 *, 0x3D0) == 0) {
            func_8005BA30(actor, 0x26, 0xF);
            temp_v1_34 = FIELD(actor, s16 *, 0x3CC);
            switch (temp_v1_34) {                   /* switch 2; irregular */
            case 0x4:                               /* switch 2 */
                { register s32 state REG_BIND("$2") = 4;
                  MATCH_ASM("" : "=r"(state) : "0"(state));
                  FIELD(actor, s8 *, 0x396) = state; }
                var_v0_7 = 1;
                MATCH_ASM("" : "=r"(var_v0_7) : "0"(var_v0_7));
                FIELD(actor, s8 *, 0x3B1) = 0;
                FIELD(actor, s8 *, 0x3B0) = 0;
                FIELD(actor, s16 *, 0x3C2) = 0;
case21_store:
                FIELD(actor, u8 *, 0x397) = var_v0_7;
                goto block_209;
            case 0xFF:                              /* switch 2 */
                FIELD(actor, s8 *, 0x396) = 3;
                var_v0_7 = 2;
                goto case21_store;
            default:                                /* switch 2 */
                FIELD(actor, u8 *, 0x397) = 0U;
                FIELD(actor, s8 *, 0x396) = (s8) (u16) FIELD(actor, s16 *, 0x3CC);
                break;
            }
        }
        goto block_209;
    case 22:
        func_8005BD1C(actor);
        if (FIELD(actor, u8 *, 0x390) == 0) {
            func_8005BA30(actor, 4, 4);
            temp_v1_35 = FIELD(actor, s16 *, 0x3CC);
            switch (temp_v1_35) {                   /* switch 3; irregular */
            case 0x4:                               /* switch 3 */
                FIELD(actor, s8 *, 0x396) = 4;
                FIELD(actor, s8 *, 0x3B1) = 0;
                FIELD(actor, s8 *, 0x3B0) = 0;
                FIELD(actor, s16 *, 0x3C2) = 0;
                FIELD(actor, u8 *, 0x397) = 1U;
                break;
            case 0xFF:                              /* switch 3 */
                FIELD(actor, s8 *, 0x396) = 3;
                FIELD(actor, u8 *, 0x397) = 2U;
                break;
            default:                                /* switch 3 */
                FIELD(actor, u8 *, 0x397) = 0U;
                FIELD(actor, s8 *, 0x396) = (s8) (u16) FIELD(actor, s16 *, 0x3CC);
                break;
            }
        }
        firstB3 = FIELD(actor, u8 *, 0x3B3);
        MATCH_ASM("" : : "r"(firstB3) : "memory");
        temp_a0_14 = FIELD(actor, u8 *, 0x3B3);
        temp_v0_36 = FIELD(actor, u32 *, 0x3A0) + ((firstB3 / 6) & 0xFF);
        FIELD(actor, u32 *, 0x3A0) = temp_v0_36;
        if (temp_a0_14 < temp_v0_36) {
            FIELD(actor, u32 *, 0x3A0) = (u32) temp_a0_14;
        }
        goto block_208;
    default:
        goto common_tail;
    }
    goto common_tail;
block_208:
block_209:
    callActor = actor;
    var_a1 = 0xC;
block_210:
    func_80045504(callActor, var_a1);
common_tail:
    if (FIELD(scratch, u8 *, 0x2A9) == 0) {
        if (FIELD(actor, s16 *, 0x3C8) != 0) {
            func_800512B8(actor, 1);
        }
        if (FIELD(actor, u8 *, 0x39A) != 0) {
            temp_a0_15 = (u32)scratch + (FIELD(actor, u8 *, 0x399) * 2);
            temp_v1_36 = FIELD(temp_a0_15, u8 *, 0x31E);
            if (temp_v1_36 != FIELD(actor, u8 *, 0x38D)) {
                FIELD(temp_a0_15, u8 *, 0x31F) = temp_v1_36;
                { u8 *destination = scratch;
                  destination += FIELD(actor, u8 *, 0x399) * 2;
                  FIELD(destination, u8 *, 0x31E) = FIELD(actor, u8 *, 0x38D); }
            }
        }
    }
    if (FIELD(actor, s16 *, 0x3CC) == 4) {
        { register u32 sideIndex REG_BIND("$2") = FIELD(actor, u8 *, 0x398);
          register u32 maskValue = FIELD(actor, u16 *, 0x3D4);
          register u32 flags REG_BIND("$2");
          MATCH_ASM("" : : "r"(sideIndex), "r"(maskValue));
          flags = FIELD((sideIndex * 2 + (u32)scratch), u16 *, 0x12);
          MATCH_ASM("" : : "r"(flags), "r"(maskValue));
          if (flags & maskValue) {
            FIELD(actor, u16 *, 0x3C6) = (u16) (FIELD(actor, u16 *, 0x3C6) + 2);
          }
        }
        func_8002A83C(actor, FIELD(actor, u8 *, 0x3C6));
    }
    if (((FIELD(actor, s16 *, 0x3CC) != 0xFF) || (FIELD(actor, s16 *, 0x3CA) == 1)) && (FIELD(actor, u8 *, 0x3D1) == 1)) {
        FIELD(actor, u8 *, 0x3D1) = 2U;
    }
    func_8005B908(actor);
}
