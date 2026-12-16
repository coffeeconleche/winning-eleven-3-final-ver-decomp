#include "common.h"

/*
 * The reference build keeps the same operations and volatile score writes
 * without compiler constraints.  The native build uses identity constraints
 * (empty templates, no instructions) to retain the measured register lives
 * and address calculations of the original gcc 2.7.2 output.  Address casts
 * use the target's 32-bit MIPS address space.  D_8010A322 is the byte at
 * D_800FF748 + 0xABDA; D_801D8768 follows D_801D8748 by 0x20 bytes.
 */
#ifdef WE3_FUNC_801B2084_REFERENCE
#define MATCH_KEEP(x) ((void)0)
#define MATCH_MEMORY(x) ((void)0)
#define MATCH_BARRIER() ((void)0)
#define SCORE_VOLATILE volatile
#define func_801B2084 func_801B2084_reference
#else
#define MATCH_KEEP(x) __asm__("" : "=r" (x) : "0" (x))
#define MATCH_MEMORY(x) __asm__("" : "=r" (x) : "0" (x) : "memory")
#define MATCH_BARRIER() __asm__("" : : : "memory")
#define SCORE_VOLATILE
#endif
extern u8 D_800FF748[];
extern u8 D_801D8A8B;
extern u8 D_8010A322, D_801D8B18, D_801D8A8E;
extern u8 D_801D8748[], D_801D8768[];
extern u8 *D_801D873C;
extern s8 D_801D8A51, D_801D8A8A, D_801D8A8C, D_801D8A8D, D_801D8A8F;
extern s8 D_801DA068, D_801DA069, D_801DA06A, D_801DA06B, D_801DA2F0, D_801DAD84, D_801DAD85;
extern s16 D_800AD638, D_801D8A82, D_801D8A84, D_801D8A86, D_801D8A88;
extern s16 D_801DA5D0;
extern s16 D_801DA5D2, D_801DA5D4, D_801DA5D6;
extern s32 D_801DA058;
extern void func_800171C4(s32), func_800171FC(s32), func_8018E538(s32);
extern void func_801AB510(u8 *, s32), func_801B30FC(void), func_801B38E0(s32, s32), func_801B5A7C(void);
extern s32 func_8006F07C(s32), func_8006F0DC(s32, s32), func_801AB6E8(s32), func_801ACE2C(s32), func_801AE294(s32), func_801B190C(void), func_801B1B0C(s32);
extern u8 *func_801B4C84(s32);
typedef struct { u8 pad[0x8f37]; u8 value; } Field8F37;
typedef struct { u8 pad[0x8f24]; u8 value; } Field8F24;

void func_801B2084(void) {
    u8 *var_v1;
    u8 *var_v1_2;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    u8 *loaded;
    s32 temp_v0_7;
    s32 var_a1;
    s32 var_s0;
    s32 var_s3;
    s32 var_v0_2;
    u8 *var_s5;
    u8 *var_t8;
    u8 *var_t9;
    u8 *slots;
    s32 four;
    u8 *source_slots;
    u8 *ordered;
    u32 scaled;
    u32 scaled3;
    s32 zero;
    s32 four_a;
    u32 offset;
    u8 temp_v0_5;
    u8 temp_v0_6;
    s32 temp_v1;
    u8 var_v0;

    u8 *base = D_800FF748;
    SCORE_VOLATILE s16 *score;
    u8 *scratch = (u8 *)0x1F800000;
    switch (D_8010A322) {
    case 0x0:
        score = &D_801DA5D0;
        D_801D8A8A = 0x5F;
        D_801D8A8B = 0xFF;
        D_801D8A82 = 0;
        D_801D8A84 = 0;
        D_801D8A86 = 0;
        D_801D8A88 = 0;
        D_801D8A8F = 0;
        D_801D8A8C = 0;
        D_801D8A8D = 0x60;
        score[0] = 0;
        D_800AD638 = 0;
        D_801DA06B = 0;
        D_801DA069 = 0;
        D_801DA06A = 0;
        D_801DA068 = 0;
        D_801DA5D2 = 0;
        D_801DA5D4 = 1;
        D_801DA5D6 = 9;
        D_801D8A8E = (D_801D8A8E & 0x61) | 0x21;
        func_801B30FC();
        zero = 0;
        scaled = base[0xABA0] * 0x24;
        temp_v1 = *(u8 *)((u32)base + scaled + 0x8F27);
        base[0x8F22] = 0;
        base[0x8F23] = 0;
        base[0xABA8] = 0;
        D_801DA2F0 = 0;
        D_801DAD85 = 1;
        D_801D8B18 = 0;
        base[0xABA1] = 0;
        base[0xABA0] = 0U;
        base[0xABA3] = 0;
        base[0xABA2] = 0;
        base[0xABA6] = 0;
        base[0xABA4] = 0;
        base[0xABA7] = 0;
        base[0xABA5] = 0;
        D_800AD638 = 0;
        D_801DAD84 = 4;
        D_801D8A51 = 0;
        D_801DA5D2 = 0;
        D_801DA5D4 = 1;
        D_801DA5D6 = 9;
        score[0] = (s16) temp_v1;
        /* Preserve both halfword writes; the reference uses a volatile pointer. */
        MATCH_BARRIER();
        score[0] = 0;
        func_8018E538(zero);
        scratch[0x2A2] = 4;
        func_801B30FC();
        func_801B38E0(0, 0);
        func_801AB6E8(0x5B);
        goto block_64;
    case 0x1:
        var_v0_2 = func_8006F07C(0x10);
        goto block_63;
    case 0x2:
        if (func_801AB6E8(0x5B) != 0) {
            D_801D8A8F = 1;
            D_801DA2F0 = 1;
            base[0xABD8] = 0x14;
            base[0xABDA] = 0xBU;
            return;
        }
        break;
    case 0xA:
        base[0xABD8] = 0;
        var_v0 = base[0xABDA] + 1;
        goto block_65;
    case 0xC:
        if (func_801B190C() != 2) break;
        goto block_19;
    case 0x14:
        base[0xABD8] = 0;
        var_v0 = base[0xABDA] + 1;
        goto block_65;
    case 0x15:
        temp_v0 = func_801B1B0C(0);
        switch (temp_v0) {
        case 2:
            goto block_25;
        case 1:
            base[0xABDA] = 0xAU;
            return;
        }
        break;
    case 0x1E:
        base[0xABD8] = 0;
        var_v0 = base[0xABDA] + 1;
        goto block_65;
    case 0x1F:
        temp_v0_2 = func_801AE294(0);
        switch (temp_v0_2) {
        case 2:
            goto block_61;
        case 1:
block_19:
            base[0xABDA] = 0x14U;
            return;
        }
        break;
    case 0x28:
        base[0xABD8] = 0;
        var_v0 = base[0xABDA] + 1;
        goto block_65;
    case 0x29:
        temp_v0_3 = func_801AE294(1);
        switch (temp_v0_3) {
        case 2:
            base[0xABDA] = 0x32U;
            return;
        case 1:
block_25:
            base[0xABDA] = 0x1EU;
            return;
        }
        break;
    case 0x32:
        var_s3 = 0;
        if (D_801D8B18 != 1) {
            var_s0 = 0;
            slots = D_801D8748;
            four = 4;
            do {
                D_801D873C = func_801B4C84(var_s0 & 0xFF);
                var_a1 = 0;
loop_29:
                temp_a0 = var_s3 + var_a1;
                temp_v0_4 = var_a1 * 2;
                loaded = D_801D873C;
                var_a1 += 1;
                *(u8 *)((u32)temp_a0 + (u32)slots) = *(u8 *)((u32)temp_v0_4 + (u32)loaded);
                /* Keep this byte write ahead of the record address calculation. */
                MATCH_MEMORY(temp_a0);
                scaled = temp_a0 * 0x24;
                ((Field8F37 *)((u32)base + scaled))->value = four;
                if (var_a1 < 4) {
                    goto loop_29;
                }
                var_s3 += 4;
                var_s0 += 1;
            } while (var_s3 < 0x20);
            var_s3 = 0;
            source_slots = D_801D8748;
            var_s5 = source_slots + 3;
            var_t9 = source_slots + 2;
            ordered = D_801D8768;
            var_t8 = ordered + 0x10;
            ordered[0] = source_slots[0];
            D_801D8768[1] = D_801D8748[5];
            D_801D8768[3] = D_801D8748[12];
            D_801D8768[2] = D_801D8748[9];
            D_801D8768[4] = D_801D8748[16];
            D_801D8768[5] = D_801D8748[21];
            D_801D8768[6] = D_801D8748[25];
            D_801D8768[7] = D_801D8748[28];
            D_801D8768[8] = D_801D8748[4];
            D_801D8768[9] = D_801D8748[1];
            D_801D8768[10] = D_801D8748[13];
            D_801D8768[11] = D_801D8748[8];
            D_801D8768[12] = D_801D8748[20];
            D_801D8768[13] = D_801D8748[17];
            D_801D8768[14] = D_801D8748[29];
            D_801D8768[15] = D_801D8748[24];
            do {
                temp_v0_5 = *var_t9;
                var_t9 += 4;
                var_s3 += 1;
                *var_t8++ = temp_v0_5;
                temp_v0_6 = *var_s5;
                var_s5 += 4;
                *var_t8++ = temp_v0_6;
            } while (var_s3 < 8);
            var_s3 = 0;
            base[0x8F21] = 0x10U;
            do {
                scaled3 = D_801D8768[var_s3] * 0x24;
                if ((((Field8F24 *)((u32)base + scaled3))->value & 0xC0) == 0x40) {
                    base[0x8F21] = (u8) (base[0x8F21] - 1);
                }
                var_s3 += 1;
            } while (var_s3 < 0x10);
            if (base[0x8F21] == 0) {
                D_801D8B18 = 1;
                goto block_39;
            }
            goto block_64;
        }
block_39:
        base[0xABDA] = 0xC8U;
        return;
    case 0x33:
        if (func_801AB6E8(0x5C) != 2) {
            return;
        }
        goto block_64;
    case 0x34:
        if (func_8006F0DC(0x10, 0) != 0) {
            base[0xABDA] = 0x3CU;
            return;
        }
        break;
    case 0x3C:
        base[0x8F1F] = 0x60;
        base[0x8F20] = 0x10;
        func_800171C4(0x22);
        func_800171FC(0);
        var_s3 = 0;
        offset = 0xAB80;
        four_a = 4;
        base[0xABDA] = 1U;
        var_v1 = base;
        do {
            /* Retain the 36-byte cursor and the original large field offset. */
            MATCH_KEEP(var_v1);
            *(u8 *)((u32)base + var_s3 + offset) = var_s3;
            if (var_s3 < 0x10) {
                ((Field8F37 *)var_v1)->value = 0;
                var_s3 += 1;
            } else {
                ((Field8F37 *)var_v1)->value = four_a;
                var_s3 += 1;
            }
            var_v1 += 0x24;
        } while (var_s3 < 0x20);
        goto block_71;
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCC:
        func_801B5A7C();
        return;
    case 0xCB:
        temp_v0_7 = func_801ACE2C(1);
        switch (temp_v0_7) {
        case 2:
            base[0xABDA] = 0xD2U;
            return;
        case 1:
            D_801DA058 = 0;
            var_v0 = base[0xABDA] + 1;
            goto block_65;
        case 3:
            scratch[0x29F] = 0;
            func_800171C4(0xFF);
            return;
        }
        break;
    case 0xCD:
block_61:
        base[0xABDA] = 0x28U;
        return;
    case 0xD2:
        var_v0_2 = func_8006F0DC(0x10, 0);
block_63:
        if (var_v0_2 == 0) return;
    case 0xB:
block_64:
        var_v0 = base[0xABDA] + 1;
block_65:
        base[0xABDA] = var_v0;
        return;
    case 0xD3:
        base[0x8F1F] = 0x60;
        base[0x8F20] = 0x10;
        func_800171C4(0x22);
        func_800171FC(2);
        var_s3 = 0;
        offset = 0xAB80;
        four_a = 4;
        base[0xABDA] = 0U;
        var_v1_2 = base;
        do {
            /* Same cursor constraint as the state 0x3C path. */
            MATCH_KEEP(var_v1_2);
            *(u8 *)((u32)base + var_s3 + offset) = var_s3;
            if (var_s3 < 0x10) {
                ((Field8F37 *)var_v1_2)->value = 0;
                var_s3 += 1;
            } else {
                ((Field8F37 *)var_v1_2)->value = four_a;
                var_s3 += 1;
            }
            var_v1_2 += 0x24;
        } while (var_s3 < 0x20);
block_71:
        func_801AB510(D_801D8768, offset);
        scratch[0x2A2] = 0;
        break;
    }
}
