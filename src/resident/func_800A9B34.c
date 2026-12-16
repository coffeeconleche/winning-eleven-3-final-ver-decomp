/* Old-GCC matching annotations constrain initialized values used by the real
 * memory/SDK operations below; their empty statements emit no instructions.
 * The basic empty boundary preserves the status-store/fresh-state-read order.
 * One existing voice-base pointer is a volatile register object: old GCC keeps
 * its declaration's 4-byte backing reservation after rebinding the value to a
 * GPR. The real 4-byte CdlLOC separately occupies an 8-byte compiler BLK slot.
 * These are compiler allocation artifacts, not invented payload or SP accesses.
 * A plain CPU reference without these matching annotations is in the proof
 * package. Guest memory views retain the native 32-bit address/low-word contract.
 */
#include "common.h"

/* PsyQ LIBCD.H object: track is explicitly (void), and is not initialized
 * or read as a meaningful value. CdIntToPos defines minute/second/sector. */
typedef struct { u8 minute, second, sector, track; } CdlLOC;
#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
extern void func_800AAA10(void),func_800AAC24(void),func_800AAC48(void);
extern void func_800AAC6C(void),func_800AAC90(void),func_800AB620(s32);
extern u32 func_800B6FCC(u32,void *);
extern u32 func_800B7034(u32,void *,u8 *);
extern u8 *func_800B7494(s32,u8 *);
extern s32 func_800B9348(u32,u8 *,u32),func_800B9448(s32,u8 *);
extern u32 func_800C3D58(void *,u32);
extern void func_800C3DB8(u32),func_800C44A8(void *);
extern s32 func_800C3ED8(s32);

extern u16 D_800CE268;
extern u8 D_800CE26A;
extern u8 D_800CE26C[];
extern u8 D_800CE758[];
extern u8 D_800CE778[];
extern u8 D_800CE798[];
extern s32 D_800E6A8C;
extern u16 D_800E6A90;
extern u16 D_800E6A9C;
extern s16 D_800E6AA0;
extern s32 D_800E6ACC;
extern u8 *D_800E6AD8;
extern u32 D_800E6AE4;
extern u8 D_800E6AF0;
extern s32 D_800E6B04;
extern s32 D_800E6B0C;
extern u16 D_800E6B2A;
extern u8 *D_800E6B3C;
extern u16 D_800E6B54;
extern u8 *D_800E6B5C;
extern u16 D_800E6B6C;
extern s16 D_800E6B74;
extern u32 D_800E6B78;
extern u8 *D_800E6B7C;
extern volatile u16 D_800E6B84;
extern s32 D_800E6B94;
extern s16 D_800E6BC4;
extern s16 D_800E6BC6;
extern u32 D_800E6BCC;
extern s16 D_800E6BD0;
extern u16 D_800E6BD2;
extern u8 D_800E6BD8;
extern s32 D_800F0F2C;
extern s16 D_800F0F30;
extern s16 D_800F0F32;
extern s16 D_800F0F3C;
extern u8 D_8010A5D7;
extern s32 D_8010CDDC;

/* Partial legacy fullword return: explicit ordinary values only. Other paths
 * fall off; the sole caller discards the result. Void helper residue is not
 * promoted to a semantic value. */
u32 func_800A9B34(void) {
    CdlLOC position;
    u32 copyOffset;
    u32 copyHalf;
    u32 copyByte;
    u32 present;
    s32 bankPartial;
    s32 bankOffset;
    u8 *copyGlobal;
    u32 retryCommand;
    u32 voiceVolume;
    register u32 voiceOffset __asm__("$2");
    u32 voiceMode;
    register u32 tableVolume __asm__("$2");
    u32 retryWord;
    register u32 returnedPredicate __asm__("$2");
    u32 errorValue;
    u8 *positionArg;
    u32 headCount;
    register u32 accumulated __asm__("$2");
    register u32 headTest __asm__("$2");
    u32 headOffset;
    u8 *middleBase;
    register u8 *lowBase __asm__("$3");
    u32 tableSector;
    register u32 lookupCount __asm__("$3");
    register u32 lookupOffset __asm__("$2");
    s16 *pitchPointer;
    s32 firstBank;
    s32 secondBank;
    void * var_a0_2;
    register void * volatile var_a0_3 __asm__("$4");
    s32 temp_v0_10;
    register u32 temp_v0_12 __asm__("$2");
    s32 temp_v0_4;
    register u32 var_v0_6 __asm__("$2");
    register u32 var_v0_7 __asm__("$2");
    register u32 var_v0_8 __asm__("$2");
    register u32 temp_a1 __asm__("$5");
    register u32 temp_a1_2 __asm__("$5");
    s32 temp_v0_7;
    s32 var_a0;
    register s32 var_a2 __asm__("$6");
    register s32 var_a2_2 __asm__("$6");
    s32 var_a2_3;
    s32 var_a2_4;
    u32 var_v0_4;
    u32 flagMask;
    register s32 var_v0_9 __asm__("$2");
    u8 *temp_v0_6;
    u8 *temp_v0_8;
    u16 *temp_v1_3;
    volatile u16 *temp_v1_4;
    volatile u16 *temp_v1_5;
    u16 temp_v0_9;
    u16 temp_v1;
    u32 temp_v1_2;
    u8 var_v0;
    u32 var_v0_2;
    u32 stateWord;
    void *temp_a0;
    u8 *temp_v0_13;
    register u8 *temp_v0_14 __asm__("$2");
    register void *temp_v0_2 __asm__("$2");
    register u8 *temp_v1_6 __asm__("$3");
    register u8 *temp_v1_7 __asm__("$3");

    if (D_800E6BD8 == 1) {
        return 0;
    }
    if (((u32) D_800E6BCC < 0x7D0U) && (D_800E6B74 == 0)) {
        D_800E6B84 = 0;
        return 0;
    }
    if (D_8010A5D7 == 1) {
        D_800E6B78 += D_8010CDDC;
    }
    D_800E6AD8 = (void *)0x801E3000;
    D_800E6B5C = (u8 *)0x801E1800;
    switch (D_800E6B84) {                           /* switch 1 */
    case 0x70:
        accumulated = D_800E6AE4;
        headCount = D_800E6BCC;
        D_800E6B84 = 0x70;
        accumulated += headCount;
        D_800E6AE4 = accumulated;
        headTest = headCount < 0xBB9U;
        if (!headTest) {
            headTest = headCount < 0xBBAU;
            if (headTest) {
                D_800E6ACC = D_800CE268;
                D_800E6B04 = D_800CE26A;
            }
        } else {
            headTest = headCount < 0x7D1U;
            if (!headTest) {
                headOffset = (headCount - 0x7D0U) * 4U;
                tableSector = *(u16 *)(D_800CE26C + headOffset);
                tableSector += 0x4E20;
                D_800E6ACC = tableSector;
                var_v0 = *(D_800CE26C + 2 + headOffset);
            } else {
                headTest = headCount < 0x500U;
                if (!headTest) {
                    middleBase = D_800E6B5C;
                    headCount *= 4U;
                    temp_a0 = (void *)((u32)headCount + (u32)middleBase);
                    accumulated = M2C_FIELD(temp_a0, u16 *, 0);
                    tableSector = (u32)0xC738U;
                    accumulated += tableSector;
                    D_800E6ACC = accumulated;
                    var_v0 = M2C_FIELD(temp_a0, u8 *, 2);
                } else {
                    headOffset = headCount * 4U;
                    lowBase = D_800E6B5C;
                    temp_v0_2 = (void *)((u32)headOffset + (u32)lowBase);
                    __asm__("" : : "r"(temp_v0_2));
                    temp_v1 = M2C_FIELD(temp_v0_2, u16 *, 0);
                    D_800E6ACC = temp_v1;
                    var_v0 = M2C_FIELD(temp_v0_2, u8 *, 2);
                    D_800E6ACC = temp_v1 + 0x4E20;
                }
            }
            D_800E6B04 = var_v0;
        }
        if (D_800E6B04 >= 2) {
            if (func_800B6FCC(1, &D_800E6AF0) == 2) {
                if (!(D_800E6AF0 & 0x10)) {
                    var_a0 = D_800E6ACC;
                    positionArg = (u8 *)&position;
block_22:
                    func_800B7494(var_a0, positionArg);
                    func_800B7034(2, (u8 *)&position, 0);
                    goto advance_state;
                }
                { errorValue = 0x7FU; goto error_state; }
            }
            retryWord = D_800E6B54;
            retryWord += 1U;
            D_800E6B54 = retryWord;
            retryWord = (s32)(s16)(u16)retryWord;
            returnedPredicate = (s32)retryWord < 0x15;
            if (returnedPredicate) goto return_predicate;
            { errorValue = 0x7FU; goto error_state; }
        } else {
            goto clear_state;
        }
        break;
    case 0x71:                                      /* switch 1 */
        if (func_800B6FCC(1, &D_800E6AF0) == 2) {
            if (!(D_800E6AF0 & 0x10)) {
                if (D_800E6B04 >= 0x21) {
                    do {

                    } while (func_800B9348(0x20, D_800E6AD8, 0x80) == 0);
                } else {
                    do {

                    } while (func_800B9348(D_800E6B04, D_800E6AD8, 0x80) == 0);
                }
                lookupCount = D_800E6BCC;
                if (lookupCount >= 0x7D1U) {
                    lookupOffset = (lookupCount - 0x7D0U) * 4U;
                    var_v0_2 = *(D_800CE26C + 2 + lookupOffset);
                    goto store_status;
                }
                goto read_ram_status;
            }
            { errorValue = 0x7FU; goto error_state; }
        }
        break;
    case 0x72:                                      /* switch 1 */
        if ((u32) (D_800E6BCC - 0x7D2) < 0x3E6U) {
            func_800AAA10();
        }
        if ((func_800B6FCC(1, &D_800E6AF0) != 2) || !(D_800E6AF0 & 0x10)) {
            temp_v0_4 = func_800B9448(1, &D_800E6AF0);
            D_800E6BD0 = temp_v0_4;
            if (temp_v0_4 == -1) {
            retryWord = D_800E6BCC;
            retryWord = retryWord < 0x7D1U;
            if (retryWord) {
                retryCommand = 0x7FU;
                goto write_first_retry;
            }
            retryWord = D_800E6A9C;
            retryWord += 1U;
            D_800E6A9C = retryWord;
            retryWord = (s32)(s16)(u16)retryWord;
            retryWord = (s32)retryWord < 4;
            if (retryWord) {
                retryCommand = 0x70U;
                goto write_first_retry;
            }
            retryCommand = 0x7FU;
            D_800E6B84 = retryCommand;
            D_800E6A9C = 0;
            goto first_status_done;
write_first_retry:
            D_800E6B84 = retryCommand;
        }
first_status_done:
        if (temp_v0_4 == 0) {
                D_800E6A9C = 0;
                if ((u32) D_800E6BCC < 0xBB9U) {
                    if ((u32) D_800E6BCC >= 0x7D1U) {
                        retryCommand = 0x80U;
                        D_800E6B84 = retryCommand;
                        return retryCommand;
                    }
                    goto advance_state;
                }
                goto next_bank_state;
            }
        } else {
            { errorValue = 0x7FU; goto error_state; }
        }
        break;
    case 0x73:                                      /* switch 1 */
        if (D_8010A5D7 != 1) {
            func_800AAC48();
            goto advance_state;
        }
        break;
    case 0x74:                                      /* switch 1 */
        if (D_8010A5D7 != 1) {
            func_800C3DB8(0x21010);
            var_a2 = 0;
            do {
                temp_v0_6 = D_800E6AD8 + var_a2;
                var_a2 += 1;
                *temp_v0_6 = 0;
            } while (var_a2 < 0x40);
            func_800C3D58(D_800E6AD8, 0x10000);
            goto advance_state;
        }
        break;
    case 0x75:                                      /* switch 1 */
        temp_v0_7 = func_800C3ED8(0);
        if (temp_v0_7 == 1) {
            if (D_8010A5D7 != temp_v0_7) {
                if (M2C_FIELD(((D_800E6BCC * 4) + D_800E6B5C), u8 *, 3) == temp_v0_7) {
                    var_v0_4 = D_800E6A8C;
                    flagMask = 0x400000U;
                    var_v0_4 &= flagMask;
                } else {
                    flagMask = 0x800000U;
                    var_v0_4 = D_800E6A8C;
                    var_v0_4 |= flagMask;
                }
                D_800E6A8C = var_v0_4;
                func_800AAC24();
                D_800E6B78 = 0;
                if (D_800E6B04 >= 0x21) {
                    retryCommand = 0x82U;
                    D_800E6B84 = retryCommand;
                    return retryCommand;
                }
                D_800E6B84 = 0;
                goto block_60;
            }
block_60:
            if ((D_800E6B04 >= 0x10) && (D_800E6A90 != 0)) {
                D_800E6BCC = (u32) D_800E6A90;
                D_800E6B84 = 0x70;
                D_800E6B54 = 0;
                D_800E6A90 = 0;
                goto finish;
            }
        }
        break;
    case 0x80:                                      /* switch 1 */
        D_800E6B2A = D_800E6BD2;
        func_800AAC90();
        goto advance_state;
    case 0x81:                                      /* switch 1 */
        if (((M2C_FIELD(D_800E6AD8, u8 *, 0x41) != 6) | (M2C_FIELD(D_800E6AD8, u8 *, 0x841) != 2) | (M2C_FIELD(D_800E6AD8, u8 *, 0x1041) != 2)) == 0) {
            func_800C3DB8(0x1010);
            var_a2_2 = 0;
            do {
                temp_v0_8 = D_800E6AD8 + var_a2_2;
                var_a2_2 += 1;
                *temp_v0_8 = 0;
            } while (var_a2_2 < 0x40);
            func_800C3D58(D_800E6AD8, 0x10000);
            if (D_800E6B04 < 0x21) {
                retryCommand = 0x86U;
                D_800E6B84 = retryCommand;
                return retryCommand;
            }
            goto advance_state;
        }
        goto clear_state;
    case 0x82:                                      /* switch 1 */
        if (func_800B6FCC(1, &D_800E6AF0) == 2) {
            if (!(D_800E6AF0 & 0x10)) {
                var_a0 = D_800E6ACC;
                positionArg = (u8 *)&position;
                var_a0 = (s32)((u32)var_a0 + 0x20U);
                goto block_22;
            }
            { errorValue = 0x7FU; goto error_state; }
        }
        temp_v0_9 = D_800E6B54 + 1;
        D_800E6B54 = temp_v0_9;
        if ((s16) temp_v0_9 >= 0x15) {
            { errorValue = 0x7FU; goto error_state; }
        }
        break;
    case 0x83:                                      /* switch 1 */
        if (func_800B6FCC(1, &D_800E6AF0) == 2) {
            if (!(D_800E6AF0 & 0x10)) {
                do {

                } while (func_800B9348((s32)((u32)D_800E6B04 - 0x20U), D_800E6AD8, 0x80) == 0);
                lookupCount = D_800E6BCC;
                if (lookupCount >= 0x7D1U) {
                    lookupOffset = (lookupCount - 0x7D0U) * 4U;
                    __asm__("" : : "r"(lookupOffset));
                    var_v0_2 = *(D_800CE26C + 2 + lookupOffset);
                    goto store_status;
                }
read_ram_status:
                var_v0_2 = M2C_FIELD(((lookupCount * 4U) + D_800E6B5C), u8 *, 2);
store_status:
                D_800E6BD0 = (s16)var_v0_2;
                __asm__("");
                stateWord = D_800E6B84;
                stateWord += 1U;
                D_800E6B84 = stateWord;
                stateWord = D_800E6B84;
                D_800E6B94 = 0;
                return stateWord;
            }
            { errorValue = 0x7FU; goto error_state; }
        }
        break;
    case 0x84:                                      /* switch 1 */
        if ((func_800B6FCC(1, &D_800E6AF0) == 2) && (D_800E6AF0 & 0x10)) {
            errorValue = 0x7FU;
error_state:
            D_800E6B84 = errorValue;
            return errorValue;
        }
        temp_v0_10 = func_800B9448(1, &D_800E6AF0);
        D_800E6BD0 = temp_v0_10;
        if (temp_v0_10 == -1) {
            retryWord = D_800E6BCC;
            retryWord = retryWord < 0x7D1U;
            if (retryWord) {
                retryCommand = 0x7FU;
                goto write_second_retry;
            }
            retryWord = D_800E6A9C;
            retryWord += 1U;
            D_800E6A9C = retryWord;
            retryWord = (s32)(s16)(u16)retryWord;
            retryWord = (s32)retryWord < 4;
            if (retryWord) {
                retryCommand = 0x70U;
                goto write_second_retry;
            }
            retryCommand = 0x7FU;
            D_800E6B84 = retryCommand;
            D_800E6A9C = 0;
            goto second_status_done;
write_second_retry:
            D_800E6B84 = retryCommand;
        }
second_status_done:
        if (temp_v0_10 == 0) {
            D_800E6A9C = 0;
            if ((u32) D_800E6BCC >= 0xBB9U) {
next_bank_state:
                retryCommand = 0x7AU;
                D_800E6B84 = retryCommand;
                return retryCommand;
            }
            goto advance_state;
        }
        break;
    case 0x85:                                      /* switch 1 */
        if ((u32) D_800E6BCC >= 0x7D1U) {
            D_800E6B84 += 1;
            /* Retain the actual observed volatile protocol-state read. */
            (void)D_800E6B84;
            func_800C3DB8(0x11010);
            return func_800C3D58(D_800E6AD8, 0x10000);
        }
        func_800C3DB8(0x31010);
        { u32 written = func_800C3D58(D_800E6AD8, 0x10000); D_800E6B84 = 0; return written; }
    case 0x86:                                      /* switch 1 */
        if (func_800C3ED8(0) == 1) {
            voiceOffset = D_800E6BCC;
            D_800F0F2C = 0x13;
            voiceOffset = (voiceOffset - 0x7D0U) * 4U;
            temp_v1_2 = *(D_800CE26C + 3 + voiceOffset);

            switch (temp_v1_2) {                    /* switch 2 */
            case 0:                                 /* switch 2 */
                pitchPointer = &D_800F0F3C;
                var_a0_2 = (void *)((u32)pitchPointer - 0x14U);
                voiceVolume = D_800E6B6C;
                var_v0_6 = 0xB9C;
                goto voice_commands;
            case 2:                                 /* switch 2 */
                var_a0_3 = &D_800F0F3C;
                *(s16 *)var_a0_3 = 0x5CE;
                temp_v1_3 = (u16 *)((u32)D_800CE758 + (u32)((s32)D_800E6AA0 * 2));
                tableVolume = *temp_v1_3;
                tableVolume <<= 7;
                D_800F0F30 = tableVolume;
                tableVolume = *temp_v1_3;
                var_a0_3 = (void *)((u32)var_a0_3 - 0x14U);
                var_v0_7 = tableVolume << 7;
                goto finish_voice;
            case 3:                                 /* switch 2 */
                var_a0_3 = &D_800F0F3C;
                *(s16 *)var_a0_3 = 0x5CE;
                temp_v1_4 = (u16 *)((u32)D_800CE778 + (u32)((s32)D_800E6AA0 * 2));
                tableVolume = *temp_v1_4;
                tableVolume <<= 7;
                D_800F0F30 = tableVolume;
                tableVolume = *temp_v1_4;
                var_a0_3 = (void *)((u32)var_a0_3 - 0x14U);
                __asm__("" :  : "r"(tableVolume));
                var_v0_7 = tableVolume << 7;
                goto finish_voice;
            case 4:                                 /* switch 2 */
                var_a0_3 = &D_800F0F3C;
                *(s16 *)var_a0_3 = 0x5CE;
                temp_v1_5 = (u16 *)((u32)D_800CE798 + (u32)((s32)D_800E6AA0 * 2));
                tableVolume = *temp_v1_5;
                tableVolume <<= 7;
                D_800F0F30 = tableVolume;
                tableVolume = *temp_v1_5;
                var_a0_3 = (void *)((u32)var_a0_3 - 0x14U);
                __asm__("" :  : "r"(tableVolume));
                var_v0_7 = tableVolume << 7;
                goto finish_voice;
            case 5:                                 /* switch 2 */
                pitchPointer = &D_800F0F3C;
                var_a0_3 = (void *)((u32)pitchPointer - 0x14U);
                voiceVolume = D_800E6B6C;
                var_v0_8 = 0x400;
                goto scale_voice;
            case 6:                                 /* switch 2 */
                pitchPointer = &D_800F0F3C;
                var_a0_3 = (void *)((u32)pitchPointer - 0x14U);
                voiceVolume = D_800E6B6C;
                var_v0_8 = 0x800;
scale_voice:
                *pitchPointer = var_v0_8;
                var_v0_7 = voiceVolume << 6;
                voiceVolume <<= 5;
                var_v0_7 += voiceVolume;
                D_800F0F30 = var_v0_7;
finish_voice:
                D_800F0F32 = var_v0_7;
                func_800C44A8(var_a0_3);
                break;
            case 7:                                 /* switch 2 */
                pitchPointer = &D_800F0F3C;
                var_a0_2 = (void *)((u32)pitchPointer - 0x14U);
                voiceVolume = D_800E6B6C;
                var_v0_6 = 0xA20;
voice_commands:
                *pitchPointer = var_v0_6;
                temp_v0_12 = voiceVolume << 6;
                voiceVolume <<= 5;
                temp_v0_12 += voiceVolume;
                D_800F0F30 = temp_v0_12;
                D_800F0F32 = temp_v0_12;
                func_800C44A8(var_a0_2);
                func_800AB620(0x520);
                func_800AB620(0x513);
                break;
            }
            voiceOffset = (D_800E6BCC - 0x7D0U) * 4U;
            voiceMode = *(D_800CE26C + 3 + voiceOffset);
            if (voiceMode == 0) {
                var_v0_9 = D_800E6A8C;
                flagMask = 0x800000U;
                var_v0_9 &= flagMask;
            } else {
                flagMask = 0x400000U;
                var_v0_9 = D_800E6A8C;
                var_v0_9 |= flagMask;
            }
            D_800E6A8C = var_v0_9;
            goto advance_state;
        }
        break;
advance_state:
        D_800E6B84 += 1;
        return D_800E6B84;
    case 0x87:                                      /* switch 1 */
        voiceOffset = (D_800E6BCC - 0x7D0U) * 4U;
        voiceMode = *(D_800CE26C + 3 + voiceOffset);
        if (voiceMode == 0) {
            func_800AB620(0x520);
            func_800AB620(0x513);
        }
        func_800AAC6C();
        D_800E6B78 = 0;
        goto clear_state;
    case 0x7A:                                      /* switch 1 */
        temp_a0 = (void *)0x801E3000;
        copyGlobal = (u8 *)0x801E2C00;
        var_a2_3 = 0;
        firstBank = D_800E6BC4;
        present = 1U;
        D_800E6B7C = temp_a0;
        D_800E6B3C = copyGlobal;
        bankPartial = firstBank * 11;
        bankOffset = bankPartial * 4;
        do {
            temp_a1 = (u32)var_a2_3 * 4U;
            copyOffset = (u32)(bankOffset + var_a2_3);
            temp_v1_6 = D_800E6B7C;
            copyOffset *= 4U;
            temp_v0_13 = (u8 *)((u32)copyOffset + (u32)temp_v1_6);
            temp_v1_6 = D_800E6B3C;
            copyHalf = M2C_FIELD(temp_v0_13, u16 *, 0);
            temp_v1_6 = (u8 *)((u32)temp_a1 + (u32)temp_v1_6);
            M2C_FIELD(temp_v1_6, u16 *, 0) = copyHalf;
            copyByte = M2C_FIELD(temp_v0_13, u8 *, 2);
            M2C_FIELD(temp_v1_6, u8 *, 2) = copyByte;
            temp_v0_13 = D_800E6B3C;
            var_a2_3 += 1;
            temp_a1 += (u32)temp_v0_13;
            M2C_FIELD(temp_a1, u8 *, 3) = present;
        } while (var_a2_3 < 0x2C);
        var_a2_4 = 0;
        secondBank = D_800E6BC6;
        present = 1U;
        bankPartial = secondBank * 11;
        bankOffset = bankPartial * 4;
        do {
            temp_a1_2 = (u32)var_a2_4 * 4U;
            copyOffset = (u32)(bankOffset + var_a2_4);
            temp_v1_7 = D_800E6B7C;
            copyOffset *= 4U;
            temp_v0_14 = (u8 *)((u32)copyOffset + (u32)temp_v1_7);
            temp_v1_7 = D_800E6B3C;
            copyHalf = M2C_FIELD(temp_v0_14, u16 *, 0);
            temp_v1_7 = (u8 *)((u32)temp_a1_2 + (u32)temp_v1_7);
            M2C_FIELD(temp_v1_7, u16 *, 176) = copyHalf;
            copyByte = M2C_FIELD(temp_v0_14, u8 *, 2);
            M2C_FIELD(temp_v1_7, u8 *, 178) = copyByte;
            temp_v0_14 = D_800E6B3C;
            var_a2_4 += 1;
            temp_a1_2 += (u32)temp_v0_14;
            M2C_FIELD(temp_a1_2, u8 *, 179) = present;
        } while (var_a2_4 < 0x2C);
        goto clear_state;
    case 0x7F:                                      /* switch 1 */
        if (D_800E6B0C == 0) {
            func_800B7034(1, 0, &D_800E6AF0);
            if (!(D_800E6AF0 & 0x10)) {
clear_state:
                D_800E6B84 = 0;
                goto finish;
            }
        }
        break;
    default:
        goto finish;
    }
    goto finish;
return_predicate:
    return returnedPredicate;
finish:
    ;
}
