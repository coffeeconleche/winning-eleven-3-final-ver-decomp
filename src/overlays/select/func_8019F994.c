#include "common.h"
/* SELECT state machine. The scratchpad is mapped at 0x1f800000.
 * The target-only empty constraints keep initialized values live in the
 * registers used by retail; they do not emit instructions. WE3_REG removes
 * register bindings for the reference C path. ABI aliases pass the same word
 * bits to helpers which narrow their arguments or results internally.
 * The largest call has 17 arguments (72 bytes of outgoing argument area).
 * GCC 2.7 reports a 152-byte variable area in the 256-byte frame. No encoded
 * instruction accesses that area, and its original source objects are not
 * known. The access views below describe the 32-bit target memory map rather
 * than complete C record types. Volatile byte views retain separate observed
 * scratchpad reads; they are not a claim about hardware volatility.
 *
 * DOS-compiler omission checks: removing the empty constraints as a group
 * produces 10136 code bytes and a 288-byte frame; removing register bindings
 * produces 10268 bytes and a 288-byte frame. Removing INDEX_ADDRESS changes
 * one code word. The other target-only address and ABI views are measured
 * separately in the local proof records.
 */
extern u8 D_800FF748[], D_8011BD54[], D_801D8DC0[], D_801DAD88[];
extern u8 D_8010A322, D_801D8038, D_801D803C, D_801D8A70, D_801D8A8E, D_801D8B17, D_801DA331;
extern u8 D_801D1F60, D_801D1F61, D_801D803B, D_801D8A8A, D_801D8A8B, D_801D8A8C, D_801D8A8D, D_801D8A8F, D_801DAE50;
extern s16 D_801D8A82, D_801D8A84, D_801D8A86, D_801D8A88;
extern u16 D_8010A5A4;
extern s32 D_801D8C6C, D_801DA058, D_801DA05C, D_801DA060, D_801DA064;
extern u8 *func_8001D004(u16);
extern s32 func_8001E6B8(s32), func_8006F0DC(s32,s32), func_801A29FC(void), func_801A2B3C(void), func_801A3FDC(void), func_801AB6E8(s32);
extern u32 func_801A2CA0(u32,u8);
extern s32 func_8018E720(u8,u32);
extern u8 func_801A24E4(void), func_801A49D4(u8);
#if defined(__GNUC__) && __GNUC__ == 2
extern u8 call_801A49D4_word(s32) __asm__("func_801A49D4");
#else
#define call_801A49D4_word func_801A49D4
#endif
extern u16 func_8018E5B8(u16,s32);
#if defined(__GNUC__) && __GNUC__ == 2
extern s32 call_8018E5B8(u32,s32) __asm__("func_8018E5B8");
#else
#define call_8018E5B8 func_8018E5B8
#endif
extern s32 func_8006FAA8(u8,u16);
#if defined(__GNUC__) && __GNUC__ == 2
extern s32 call_8006FAA8_word(s32,s32) __asm__("func_8006FAA8");
#else
#define call_8006FAA8_word func_8006FAA8
#endif
extern void func_8005C49C(void), func_80096050(void), func_800AB620(s32), func_8006FC08(s32,s32,s32);
extern void func_8018E4AC(u8,u8,u8), func_801A2198(s32), func_801A2610(void), func_801A2F90(u32,u32), func_801A30F4(s32,s32), func_801A346C(u8,u8), func_801A3588(void), func_801A372C(u8), func_801A3930(void), func_801A4C6C(void);
extern void func_80193FB4(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8);
#if defined(__GNUC__) && __GNUC__ == 2
extern void call_80193FB4(u8,u16,u32,s32,s32,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u8,u8) __asm__("func_80193FB4");
extern u8 *call_8001D004(s32) __asm__("func_8001D004");
#else
#define call_80193FB4 func_80193FB4
#define call_8001D004 func_8001D004
#endif
/* The retail target uses 32-bit wrapping addiu for these counters. */
#if defined(__GNUC__) && __GNUC__ == 2
#define WRAP_INC(v) ((s32)((u32)(v) + 1U))
#define WRAP_DEC(v) ((s32)((u32)(v) - 1U))
#else
static s32 reference_inc(s32 value) { return value == 2147483647 ? (-2147483647 - 1) : value + 1; }
static s32 reference_dec(s32 value) { return value == (-2147483647 - 1) ? 2147483647 : value - 1; }
#define WRAP_INC(v) reference_inc(v)
#define WRAP_DEC(v) reference_dec(v)
#endif
#if defined(__GNUC__) && __GNUC__ == 2
#define OFFSET_IN_V0(v) ({ register u32 offset __asm__("$2") = (v); __asm__("" : "=r"(offset) : "0"(offset)); offset; })
#define POINTER_IN_V0(v) ({ register u8 *pointer __asm__("$2") = (v); __asm__("" : "=r"(pointer) : "0"(pointer)); pointer; })
#define INDEX_ADDRESS(p,n) ((u8 *)((u32)(n) + (u32)(p)))
#else
#define OFFSET_IN_V0(v) (v)
#define POINTER_IN_V0(v) (v)
#define INDEX_ADDRESS(p,n) ((p) + (n))
#endif
#if defined(__GNUC__) && __GNUC__ == 2
#define WE3_REG(x) __asm__(x)
#else
#define WE3_REG(x)
#endif
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
s32 func_8019F994(void) {
    register u32 mode WE3_REG("$3") = D_8010A322;
    register u8 *base WE3_REG("$21") = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    register u8 *var_v0_4 WE3_REG("$2");
    s32 var_a0_10;
    s32 var_a0_11;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_7;
    s32 var_a0_9;
    s32 var_a1_3;
    s16 temp_a1_2;
    register s32 temp_v0_10 WE3_REG("$2");
    register s32 temp_v1_11 WE3_REG("$3");
    register s32 temp_a0 WE3_REG("$4");
    register s32 temp_a0_3 WE3_REG("$4");
    s32 temp_a0_8;
    s32 temp_a1;
    s32 temp_v0_12;
    register s32 temp_v0_14 WE3_REG("$3");
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v1_10;
    register s32 temp_v1_14 WE3_REG("$3");
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_8;
    register s32 var_a2_2 WE3_REG("$6");
    register s32 var_a2_4 WE3_REG("$6");
    register u32 var_v0_6 WE3_REG("$2");
    u32 temp_v0_11;
    u32 temp_a2_4;
    u8 temp_a0_2;
    u8 temp_a0_5;
    u8 temp_a0_7;
    register u8 temp_a1_3 WE3_REG("$5");
    register u8 temp_a1_4 WE3_REG("$5");
    register u32 temp_a2 WE3_REG("$6");
    register u32 temp_a2_2 WE3_REG("$6");
    register u32 temp_a2_3 WE3_REG("$6");
    register u32 temp_a2_5 WE3_REG("$6");
    register s32 temp_s0 WE3_REG("$16");
    u8 temp_t0;
    u8 temp_t0_2;
    u8 temp_v0;
    u8 temp_v0_13;
    u8 temp_v0_3;
    u8 temp_v0_5;
    u8 temp_v0_6;
    u8 temp_v0_7;
    u8 temp_v0_9;
    u8 temp_v1;
    u8 temp_v1_7;
    u8 var_a0_6;
    u8 var_a0_8;
    register u8 var_a1_2 WE3_REG("$5");
    register s32 var_a2_3 WE3_REG("$6");
    register u32 var_v0 WE3_REG("$2");
    u8 var_v0_3;
    register u32 var_v1 WE3_REG("$3");
    u8 *temp_a0_4;
    u8 *temp_a0_6;
    register u8 *temp_v1_12 WE3_REG("$3");
    register u8 *temp_v1_13 WE3_REG("$3");
    register u8 *temp_v1_15 WE3_REG("$3");
    register u8 *temp_v1_16 WE3_REG("$3");
    register u8 *temp_v1_5 WE3_REG("$3");

    switch (mode) {                           /* switch 1 */
    case 0x0:                                       /* switch 1 */
        D_801DAE50 = 0;
        D_801D8A70 = 0;
        D_801D8B17 = 1;
        D_801DA064 = 0;
        D_801DA060 = 0;
        D_801DA05C = 0;
        D_801DA058 = 0;
        temp_v1 = scratch[0x2DE];
        scratch[0x2DE] = 0xFF;
        D_801D8038 = temp_v1;
        func_801A2CA0(0, 0);
        func_801A3588();
        {
            register s32 index WE3_REG("$6") = 0;
            register u8 *row WE3_REG("$4");
            register s32 displacement = 0xAB80;
            register s32 empty WE3_REG("$5") = 0xFF;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(index), "=r"(displacement), "=r"(empty) : "0"(index), "1"(displacement), "2"(empty));
#endif
            row = base + index;
            do {
                register u8 *record WE3_REG("$2");
                row += displacement;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(row) : "0"(row));
#endif
                record = base + ((index & 0xFF) * 0x24);
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(record) : "0"(record));
#endif
                *row = index;
                B(record, 0x8F24) = empty;
                record = base + (*row * 0x24);
                index++;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(record) : "0"(record));
#endif
                B(record, 0x8F25) = empty;
                row = base + index;
            } while (index < 0x20);
        }
        func_801A2610();
        scratch[0x2A2] = 2;
        D_801D803B = 0;
        D_801D803C = 0;
        scratch[0x1EC] = 0;
        func_80096050();
        func_8005C49C();
        H(base, 0xAC28) = -0x69;
        H(base, 0xAC2A) = 0x69;
        H(base, 0xAC2E) = -0x1E;
        H(base, 0xAC2C) = -0x1E;
        H(base, 0xAC32) = 0x300;
        H(base, 0xAC30) = 0x300;
        H(base, 0xAC3C) = -0x20;
        H(base, 0xAC34) = -0x20;
        B(base, 0xAC21) = 0;
        B(base, 0xAC20) = 0;
        D_801D8A8C = 0x80;
        D_801D8A82 = 0;
        D_801D8A84 = 0;
        D_801D8A86 = 0;
        D_801D8A88 = 0;
        D_801D8A8F = 0;
        D_801D8A8A = 0;
        D_801D8A8B = 0;
        D_801D8A8D = 0x60;
        {
            register u32 counter WE3_REG("$3") = B(base, 0xABDA);
            register u32 flags WE3_REG("$2") = D_801D8A8E;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(counter), "=r"(flags) : "0"(counter), "1"(flags));
#endif
            counter++;
            flags &= 0x40;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
            D_801D8A8E = flags;
            B(base, 0xABDA) = counter;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : : "r"(counter) : "memory");
#endif
        }
        return 0;
    case 0x1:                                       /* switch 1 */
        if (func_801A29FC() == 0) return 0;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("");
#endif
        goto block_195_direct;
    case 0x2:                                       /* switch 1 */
        temp_t0 = scratch[0x2DD];
        call_80193FB4(3, 0x306C, 0, (((temp_t0 & 0xFF) % 11) & 0xFF) * 0x1F, (((temp_t0 & 0xFF) / 11) & 0xFF) * 0x16, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        temp_t0_2 = scratch[0x2DD];
        call_80193FB4(4, 0x306C, 0, (((temp_t0_2 & 0xFF) % 11) & 0xFF) * 0x1F, (((temp_t0_2 & 0xFF) / 11) & 0xFF) * 0x16, 0x1A, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 0);
#if defined(__GNUC__) && __GNUC__ == 2
        {
            u32 address;
            var_a2_2 = 0x2B;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(var_a2_2) : "0"(var_a2_2));
#endif
            address = (u32)(D_801D8DC0 + 43);
            do {
                *(u8 *)address = 0;
                var_a2_2 -= 1;
                address -= 1;
            } while (var_a2_2 >= 0);
        }
#else
        var_a2_2 = 0x2B;
        do {
            D_801D8DC0[var_a2_2] = 0;
            var_a2_2 -= 1;
        } while (var_a2_2 >= 0);
#endif
        if (!(B(base, 0x8F1F) & 0xF)) {
            call_80193FB4(0x11, 0x3074, 0, 0, 0, 0x1C, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
            D_801DA058 = 0x190;
        } else {
            call_80193FB4(0x11, 0x3073, 0, 0, 0, 0x1C, 0, 0x1000, 0x1000, 0, 0, 0x80, 0x80, 0x80, 0, 2, 1);
        }
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(1, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        D_801D8A8F = 1;
        func_801A4C6C();
        {
            register u32 next WE3_REG("$2") = 0xA;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(next) : "0"(next));
#endif
            D_801D803B = 1;
            D_801DA331 = 0;
            B(base, 0xABDA) = next;
        }
        return 0;
    case 0xA:                                       /* switch 1 */
        var_a0_2 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_2 = 1;
        }
        func_801A2CA0(var_a0_2, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        {
            register u8 *flags WE3_REG("$3") = &D_801D8A8E;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
            *flags &= 0xF0;
        }
        func_801A4C6C();
        if (!(B(base, 0x8F1F) & 0xF)) {
            temp_a0 = WRAP_INC(D_801DA058);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(temp_a0) : "0"(temp_a0));
#endif
            temp_a0 %= 400;
            D_801DA058 = temp_a0;
            temp_v1_2 = temp_a0 / 200;
            if (temp_a0 == (temp_v1_2 * 0xC8)) {
                P(base, 0x6074) = call_8001D004(temp_v1_2 + 0x3073);
            }
        }
        {
            u32 first = scratch[0x2DD];
            u32 active;
            u32 second;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(first) : "0"(first));
#endif
            B(base, 0x5E64) = 0;
            active = D_801D8B17;
            second = scratch[0x2DD];
            B(base, 0x5E3C) = (s8)(active != 0);
            temp_a1 = (first % 11) & 0xFF;
            H(base, 0x5E48) = (s16)(temp_a1 * 0x1F);
            H(base, 0x5E4A) = (s16)(((second / 11) & 0xFF) * 0x16);
        }
        temp_v0 = func_801A49D4(0U);
        D_801DA331 = temp_v0;
        if (!(temp_v0 & 0xC0)) {
            func_8006FAA8(3, 0x306C);
            func_8006FC08(0x54, 1, 0xD);
            D_801D8A8A = 0x10;
            D_801D8A8B = 0x60;
            D_801D8A8C = 0x80;
        } else {
            func_8006FAA8(3, 0x306D);
            func_8006FC08(0x56, 1, 0xD);
            D_801D8A8A = 0x80;
            D_801D8A8B = 0x80;
            D_801D8A8C = 0;
        }
        temp_v0_2 = func_801A3FDC();
        D_801D8C6C = temp_v0_2;
        if (temp_v0_2 == 0x20) {
            switch (D_801D8B17) {                   /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                if ((B((base + OFFSET_IN_V0(B(base + OFFSET_IN_V0(D_801D8A70), 0xAB80) * 0x24)), 0x8F24) & 0xC0) != 0xC0) {
                    register u32 displacement WE3_REG("$16") = 0xAB80;
                    register u32 cursor;
                    u8 chosen;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : "=r"(displacement) : "0"(displacement));
#endif
                    func_800AB620(0x527);
                    cursor = D_801D8A70;
                    D_801D803C = cursor;
                    chosen = B(base + OFFSET_IN_V0(B(INDEX_ADDRESS(base, cursor), displacement) * 0x24), 0x8F25);
                    B(base, 0xABDA) = 0x28U;
                    scratch[0x2DE] = chosen;
                }
                break;
            case 1:                                 /* switch 2 */
                if (D_801DA05C < (s32) B(base, 0x8F20)) {
                    temp_v1_3 = scratch[0x2DD] & 0xFF;
                    if ((*(D_801D8DC0 + temp_v1_3) == D_801D8B17) || (*(D_801DAD88 + temp_v1_3) != 0)) {
                        func_800AB620(0x512);
                    } else {
                        func_800AB620(0x528);
                        temp_v0_3 = scratch[0x2DD];
                        scratch[0x2DE] = temp_v0_3;
                        func_801A2198(temp_v0_3);
                        D_801D8B17 = 0;
                        var_v0_3 = 0x14;
                        goto block_33;
                    }
                } else {
                    func_800AB620(0x528);
                    D_801DAE50 = 2;
                    var_v0_3 = 0x32;
block_33:
                    B(base, 0xABDA) = var_v0_3;
                }
                break;
            }
        }
        temp_v1_4 = D_801D8C6C;
        if (temp_v1_4 == 0x40) {
            register s32 count WE3_REG("$5");
            register s32 limit WE3_REG("$3");
            register u32 displacement;
            register u32 selected WE3_REG("$4");
            register u8 *slot WE3_REG("$7");
            switch (D_801D8B17) {
            case 0:
                if (D_801DA05C != 0) {
                    {
                    register u32 flags WE3_REG("$2") = B(POINTER_IN_V0(base + OFFSET_IN_V0(B(base + OFFSET_IN_V0(D_801D8A70), 0xAB80) * 0x24)), 0x8F24);
                    register u32 mask WE3_REG("$6");
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(flags) : "0"(flags));
#endif
                    mask = flags & 0xC0;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(mask) : "0"(mask));
#endif
                    if (mask != 0xC0) {
                        register u32 displacement WE3_REG("$16") = 0xAB80;
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__ volatile("" : "=r"(displacement) : "0"(displacement));
#endif
                        func_800AB620(0x529);
                        temp_a2 = B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F25);
                        *(D_801D8DC0 + temp_a2) = 0;
                        *(D_801DAD88 + temp_a2) = 0;
                        B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F24) = 0xFF;
                        B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F25) = 0xFF;
                        {
                            register s32 count WE3_REG("$2") = D_801DA05C;
                            register u32 argument WE3_REG("$4");
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
#endif
                            argument = temp_a2;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__("" : "=r"(argument) : "0"(argument));
#endif
                            scratch[0x2DD] = argument;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__ volatile("" : "=r"(count), "=r"(argument) : "0"(count), "1"(argument) : "memory");
#endif
                            D_801DA05C = WRAP_DEC(count);
                            D_801DA331 = call_801A49D4_word(argument);
                        }
                        goto block_43;
                    }
                    }
                    if ((scratch[0x2DE] & 0xFF) != 0xFF) {
                        func_800AB620(0x529);
                        scratch[0x2DD] = scratch[0x2DE];
block_43:
                        D_801D8B17 = 1;
                    }
                } else {
                    goto block_45;
                }
                goto case_0a_after_40;
            case 1:
                if (D_801DA05C != 0) goto case_0a_owned;
block_45:
                func_800AB620(0x529);
                B(base, 0xABDA) = 0x46;
                goto case_0a_after_40;
case_0a_found:
                temp_a0_2 = B(temp_v1_5, 0x8F24);
                B(temp_v1_5, 0x8F24) = 0xFF;
                B(base + OFFSET_IN_V0(*slot * 0x24), 0x8F25) = 0xFF;
                D_801D8A70 = var_a2_3;
                D_801DA331 = func_801A49D4(temp_a0_2 & 0xC0);
                goto case_0a_after_40;
case_0a_owned:
                if (*(D_801DAD88 + (scratch[0x2DD] & 0xFF)) != D_801D8B17) goto case_0a_after_40;
                func_800AB620(0x529);
                {
                    register s32 current WE3_REG("$2") = D_801DA05C;
                    register u32 owner WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : "=r"(current) : "0"(current) : "memory");
#endif
                    owner = scratch[0x2DD];
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(current), "=r"(owner) : "0"(current), "1"(owner));
#endif
                    D_801DA05C = WRAP_DEC(current);
                    *(D_801DAD88 + (owner & 0xFF)) = 0;
                }
                *(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) = 0;
                limit = B(base, 0x8F20);
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(limit) : "0"(limit) : "$6");
#endif
                var_a2_3 = 0;
                if (limit <= 0) goto case_0a_after_40;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(var_a2_3) : "0"(var_a2_3));
#endif
                displacement = 0xAB80;
                {
                    register u32 choice WE3_REG("$2") = scratch[0x2DD];
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(choice) : "0"(choice));
#endif
                    selected = choice & 0xFF;
                }
                count = limit;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(displacement), "=r"(selected) : "0"(displacement), "1"(selected));
#endif
                var_v0_4 = base + var_a2_3;
loop_50:
                slot = var_v0_4 + displacement;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(slot) : "0"(slot));
#endif
                {
                    register u32 entry WE3_REG("$3") = *slot;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(entry) : "0"(entry));
#endif
                    temp_v1_5 = base + (entry * 0x24);
                }
                if (B(temp_v1_5, 0x8F25) == selected) goto case_0a_found;
                var_a2_3 += 1;
                {
                    register s32 more WE3_REG("$2") = var_a2_3 < count;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(more) : "0"(more));
#endif
                    if (more) {
                        var_v0_4 = base + var_a2_3;
                        goto loop_50;
                    }
                }
                break;
            }
        }
case_0a_after_40:
        temp_v1_4 = D_801D8C6C;
        if ((temp_v1_4 == 0x10) || (!(B(base, 0x8F1F) & 0xF) && (temp_v1_4 == 0x80))) {
            {
                register u32 capacity WE3_REG("$4") = B(base, 0x8F20);
                register s32 current WE3_REG("$3") = D_801DA05C;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(capacity), "=r"(current) : "0"(capacity), "1"(current));
#endif
                D_801D8B17 = 1;
                if (current == capacity) {
                    func_800AB620(0x528);
                    goto block_143;
                }
                B(base, 0xABDA) = 0x1E;
                return 0;
            }
        }
        return 0;
    case 0x14:                                      /* switch 1 */
        var_a0_3 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_3 = 1;
        }
        func_801A2CA0(var_a0_3, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        {
            register u8 *flags WE3_REG("$3") = &D_801D8A8E;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
            *flags &= 0xF0;
        }
        func_801A4C6C();
        if (!(B(base, 0x8F1F) & 0xF)) {
            temp_a0_3 = WRAP_INC(D_801DA058);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(temp_a0_3) : "0"(temp_a0_3));
#endif
            temp_a0_3 %= 400;
            D_801DA058 = temp_a0_3;
            temp_v1_6 = temp_a0_3 / 200;
            if (temp_a0_3 == (temp_v1_6 * 0xC8)) {
                P(base, 0x6074) = call_8001D004(temp_v1_6 + 0x3073);
            }
        }
        {
            u32 color;
            u32 first = scratch[0x2DE];
            u32 active;
            u32 second;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(first) : "0"(first));
#endif
            B(base, 0x5E3C) = 0;
            active = *(u32 *)(scratch + 0x290);
            second = scratch[0x2DE];
            B(base, 0x5E64) = active & 0x10;
            H(base, 0x5E70) = (s16)(((first % 11) & 0xFF) * 0x1F);
            color = D_801DA331;
            H(base, 0x5E72) = (s16)(((second / 11) & 0xFF) * 0x16);
        if (!(color & 0xC0)) {
            func_8006FC08(0x54, 1, 0xD);
            D_801D8A8A = 0x10;
            D_801D8A8B = 0x60;
            D_801D8A8C = 0x80;
        } else {
            func_8006FC08(0x56, 1, 0xD);
            D_801D8A8A = 0x80;
            D_801D8A8B = 0x80;
            D_801D8A8C = 0;
        }
        }
        temp_v0_4 = func_801A3FDC();
        D_801D8C6C = temp_v0_4;
        if (temp_v0_4 == 0x20) {
            switch (D_801D8B17) {                   /* switch 4; irregular */
            case 0:                                 /* switch 4 */
                if ((u8) D_801D8A70 < (u8) B(base, 0x8F20)) {
                    func_800AB620(0x528);
                    {
                    register s32 count WE3_REG("$2") = D_801DA05C;
                    register u32 cursor WE3_REG("$3");
                    register u32 displacement WE3_REG("$5");
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
#endif
                    cursor = D_801D8A70;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(cursor) : "0"(cursor));
#endif
                    D_801DA05C = WRAP_INC(count);
                    temp_a0_4 = base + OFFSET_IN_V0(B(base + cursor, 0xAB80) * 0x24);
                    if ((B(temp_a0_4, 0x8F24) & 0xC0) != 0xC0) {
                        temp_a2_2 = B(temp_a0_4, 0x8F25);
                        *(D_801D8DC0 + temp_a2_2) = 0;
                        *(D_801DAD88 + temp_a2_2) = 0;
                        D_801DA05C = WRAP_DEC(D_801DA05C);
                    }
                    displacement = 0xAB80;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : "=r"(displacement) : "0"(displacement));
#endif
                    B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F24) = (u8) D_801DA331;
                    B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F25) = (u8) scratch[0x2DE];
                    }
                    *(D_801DAD88 + (scratch[0x2DE] & 0xFF)) = 1;
                    *(D_801D8DC0 + (scratch[0x2DE] & 0xFF)) = 1;
                    {
                        register u32 capacity WE3_REG("$2") = B(base, 0x8F20);
                        register s32 count WE3_REG("$4") = D_801DA05C;
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__("" : "=r"(capacity), "=r"(count) : "0"(capacity), "1"(count));
#endif
                        D_801D8B17 = 1;
                        if (count == capacity) {
                            register u32 cursor WE3_REG("$3") = D_801D8A70;
                            register u32 less WE3_REG("$2") = cursor < (u32)count;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__("" : "=r"(less) : "0"(less));
#endif
                            if (!less) {
                                D_801D8A70 = OFFSET_IN_V0(cursor - 1);
                            }
                            D_801DAE50 = 2;
                            B(base, 0xABDA) = 0x32U;
                            func_801A3588();
                            return 0;
                        }
                    }
                    goto block_156;
                }
                goto block_81;
            case 1:                                 /* switch 4 */
                if (D_801DA05C < (s32) B(base, 0x8F20)) {
                    temp_v1_7 = scratch[0x2DD];
                    temp_a0_5 = temp_v1_7 & 0xFF;
                    if ((*(D_801D8DC0 + temp_a0_5) == D_801D8B17) || (*(D_801DAD88 + temp_a0_5) != 0)) {
block_81:
                        func_800AB620(0x512);
                        return 0;
                    }
                    scratch[0x2DE] = temp_v1_7;
                    func_801A2198(temp_a0_5);
                    D_801D8B17 = 0;
                    func_800AB620(0x528);
                    return 0;
                }
                        return 0;
            default:                                /* switch 4 */
                return 0;
            }
        } else if (D_8010A5A4 == 0x40) {
            func_800AB620(0x529);
            switch (D_801D8B17) {                   /* switch 5; irregular */
            case 0:                                 /* switch 5 */
                if (D_801DA05C != 0) {
                    func_800AB620(0x529);
                    temp_a0_6 = base + OFFSET_IN_V0(B((base + D_801D8A70), 0xAB80) * 0x24);
                    if ((B(temp_a0_6, 0x8F24) & 0xC0) != 0xC0) {
                        register u32 displacement WE3_REG("$5") = 0xAB80;
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__ volatile("" : "=r"(displacement) : "0"(displacement));
#endif
                        temp_a2_3 = B(temp_a0_6, 0x8F25);
                        *(D_801D8DC0 + temp_a2_3) = 0;
                        *(D_801DAD88 + temp_a2_3) = 0;
                        B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F24) = 0xFF;
                        B((base + OFFSET_IN_V0(B(base + D_801D8A70, displacement) * 0x24)), 0x8F25) = 0xFF;
                        {
                            register s32 count WE3_REG("$2") = D_801DA05C;
                            register u32 argument WE3_REG("$4");
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
#endif
                            argument = temp_a2_3;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__("" : "=r"(argument) : "0"(argument));
#endif
                            scratch[0x2DD] = argument;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__ volatile("" : "=r"(count), "=r"(argument) : "0"(count), "1"(argument) : "memory");
#endif
                            D_801DA05C = WRAP_DEC(count);
                            D_801DA331 = call_801A49D4_word(argument);
                        }
                    } else {
                        scratch[0x2DD] = scratch[0x2DE];
                    }
                }
                D_801D8B17 = 1;
                goto block_156;
            case 1:                                 /* switch 5 */
                func_800AB620(0x529);
                {
                    register u32 selected WE3_REG("$3") = scratch[0x2DE];
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : "=r"(selected) : "0"(selected) : "memory");
#endif
                    B(base, 0xABDA) = 0xAU;
                    scratch[0x2DD] = selected;
                }
block_203:
                        return 0;
            default:                                /* switch 5 */
                return 0;
            }
        } else {
                return 0;
        }
        break;
    case 0x1E:                                      /* switch 1 */
        var_a0_4 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_4 = 1;
        }
        func_801A2CA0(var_a0_4, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        temp_a0_7 = scratch[0x2DD] & 0xFF;
        D_801DA060 = 0;
        D_801DA064 = 0;
        if ((*(D_801D8DC0 + temp_a0_7) == 0) && (*(D_801DAD88 + temp_a0_7) == 0)) {
            func_801A2198(temp_a0_7);
            D_801D8A8F = 1;
            temp_v0_5 = func_801A49D4(0U);
            D_801DA331 = temp_v0_5;
            if (!(temp_v0_5 & 0xC0)) {
                D_801D8A8A = 0x10;
                D_801D8A8B = 0x60;
                D_801D8A8C = 0x80;
            } else {
                D_801D8A8A = 0x80;
                D_801D8A8B = 0x80;
                D_801D8A8C = 0;
            }
            func_800AB620(0x528);
            {
                register s32 count WE3_REG("$2") = D_801DA05C;
                register u32 cursor WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
#endif
                cursor = D_801D8A70;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(cursor) : "0"(cursor));
#endif
                D_801DA05C = WRAP_INC(count);
                B((base + OFFSET_IN_V0(B((base + cursor), 0xAB80) * 0x24)), 0x8F24) = (u8) D_801DA331;
            }
            {
                register u32 offset WE3_REG("$2") = B((base + D_801D8A70), 0xAB80) * 0x24;
                register u32 selected WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(offset) : "0"(offset) : "memory");
#endif
                selected = scratch[0x2DD];
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(offset), "=r"(selected) : "0"(offset), "1"(selected));
#endif
                B(base + offset, 0x8F25) = (u8) selected;
            }
            {
                register u32 index WE3_REG("$2") = scratch[0x2DD];
                register u32 occupied WE3_REG("$3") = 1;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(index), "=r"(occupied) : "0"(index), "1"(occupied));
#endif
                *(D_801DAD88 + (index & 0xFF)) = occupied;
                *(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) = occupied;
            }
            if (D_801DA05C != B(base, 0x8F20)) {
                var_a0_5 = 0;
                if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("");
#endif
            var_a0_5 = 1;
                }
                func_801A2CA0(var_a0_5, 0);
                func_801A2F90(1, 0);
                {
                    u32 mode = B(base, 0x8F1F);
                    D_801DA064 = 8;
                    D_801DA060 = 8;
                    func_801A30F4((mode & 0xF) != 0, 0);
                }
                func_801A346C(0, 0);
                {
                    register u32 enabled WE3_REG("$2") = 1;
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__("" : "=r"(enabled) : "0"(enabled));
#endif
                    D_801D1F60 = enabled;
                    D_801D1F61 = 0;
                }
                goto block_104;
            }
            goto block_143;
        }
block_104:
        if (!(B(base, 0x8F1F) & 0xF)) {
            if (D_801D8C6C != 0x80) {
                goto block_181;
            }
            goto block_195;
        }
        goto block_181;
    case 0x1F:                                      /* switch 1 */
        D_801D8A8F = 1;
        temp_v1_8 = func_8001E6B8(2) & 0xFF;
        if ((temp_v1_8 == 0) || (var_a0_6 = 0x40, (temp_v1_8 != 1))) {
            var_a0_6 = 0;
        }
        D_801DA331 = func_801A49D4(var_a0_6);
        {
            u32 first = B(base, 0xAB80);
            D_801D8A70 = 0;
            if ((B(base + OFFSET_IN_V0(first * 0x24), 0x8F24) & 0xC0) != 0xC0) {
                register u32 displacement WE3_REG("$5") = 0xAB80;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(displacement) : "0"(displacement));
#endif
                do {
                    temp_v0_6 = D_801D8A70 + 1;
                    D_801D8A70 = temp_v0_6;
                } while ((B(POINTER_IN_V0(base + OFFSET_IN_V0(B(base + (temp_v0_6 & 0xFF), displacement) * 0x24)), 0x8F24) & 0xC0) != 0xC0);
            }
        }
        temp_v0_7 = *(D_8011BD54 + D_801D8A70);
        scratch[0x2DD] = temp_v0_7;
        if (*(D_801D8DC0 + (temp_v0_7 & 0xFF)) == 1) {
            register u32 displacement WE3_REG("$4") = 0xAB80;
            register u32 occupied WE3_REG("$5") = 1;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(displacement), "=r"(occupied) : "0"(displacement), "1"(occupied));
#endif
            do {
                var_a2_4 = 0;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(var_a2_4) : "0"(var_a2_4));
#endif
                do {
                    if (B((POINTER_IN_V0(base + OFFSET_IN_V0(B(base + var_a2_4, displacement) * 0x24))), 0x8F25) == scratch[0x2DD]) {
                        scratch[0x2DD] = *(D_8011BD54 + var_a2_4);
                        break;
                    }
                    var_a2_4 += 1;
                } while (var_a2_4 < 0x20);
            } while (*(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) == occupied);
        }
        var_a0_7 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_7 = 1;
        }
        func_801A2CA0(var_a0_7, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        {
            register u32 first WE3_REG("$3") = *(volatile u8 *)(scratch + 0x2DD);
            register u32 second WE3_REG("$2");
            u32 side;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(first) : "0"(first));
#endif
            second = *(volatile u8 *)(scratch + 0x2DD);
            B(base, 0x5E3C) = 1;
            H(base, 0x5E48) = (s16)((((first & 0xFF) % 11) & 0xFF) * 0x1F);
            side = D_801DA331;
            H(base, 0x5E4A) = (s16)(((second / 11) & 0xFF) * 0x16);
        if (!(side & 0xC0)) {
            func_8006FAA8(3, 0x306C);
            D_801D8A8A = 0x10;
            D_801D8A8B = 0x60;
            D_801D8A8C = 0x80;
        } else {
            func_8006FAA8(3, 0x306D);
            D_801D8A8A = 0x80;
            D_801D8A8B = 0x80;
            D_801D8A8C = 0;
        }
        }
        {
        register u8 *flags WE3_REG("$3") = &D_801D8A8E;
        register u32 value WE3_REG("$2");
        register u32 cursor WE3_REG("$5");
        register u32 low WE3_REG("$2");
        register u32 xpos WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(flags) : "0"(flags));
#endif
        value = *flags;
        cursor = D_801D8A70;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(value), "=r"(cursor) : "0"(value), "1"(cursor));
#endif
        *flags = value | 0x10;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("" : : : "memory");
#endif
        low = cursor & 0xF;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(low) : "0"(low));
#endif
        xpos = low * 0x15;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(xpos), "=r"(low) : "0"(xpos), "1"(low));
#endif
        low = ((low >> 2) * 2) - 0xA6;
        xpos += low;
        temp_a1_2 = ((cursor >> 4) << 5) - 0x35;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(xpos) : "0"(xpos));
#endif
        D_801D8A82 = xpos;
        D_801D8A84 = temp_a1_2;
        D_801D8A86 = xpos;
        D_801D8A88 = temp_a1_2;
        }
        goto block_141;
    case 0x20:                                      /* switch 1 */
        {
        u32 initial = func_801A49D4(0U);
        u32 first = B(base, 0xAB80);
        D_801DA331 = initial;
        D_801D8A70 = 0;
        if ((B(base + OFFSET_IN_V0(first * 0x24), 0x8F24) & 0xC0) != 0xC0) {
            register u32 displacement WE3_REG("$5") = 0xAB80;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(displacement) : "0"(displacement));
#endif
            do {
                temp_v0_9 = D_801D8A70 + 1;
                D_801D8A70 = temp_v0_9;
            } while ((B(POINTER_IN_V0(base + OFFSET_IN_V0(B(base + (temp_v0_9 & 0xFF), displacement) * 0x24)), 0x8F24) & 0xC0) != 0xC0);
        }
        }
        scratch[0x2DD] = func_801A24E4();
        temp_v1_10 = func_8001E6B8(2) & 0xFF;
        if ((temp_v1_10 == 0) || (temp_v1_10 != 1)) {
            var_a0_8 = 0;
        } else {
            var_a0_8 = 0x40;
        }
        D_801DA331 = func_801A49D4(var_a0_8);
        var_a0_9 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_9 = 1;
        }
        func_801A2CA0(var_a0_9, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        {
            register u32 first WE3_REG("$4") = *(volatile u8 *)(scratch + 0x2DD);
            register u32 second WE3_REG("$2");
            u32 side;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(first) : "0"(first));
#endif
            second = *(volatile u8 *)(scratch + 0x2DD);
            D_801DA060 = 0;
            D_801DA064 = 0;
            B(base, 0x5E3C) = 1;
            H(base, 0x5E48) = (s16)((((first & 0xFF) % 11) & 0xFF) * 0x1F);
            side = D_801DA331;
            H(base, 0x5E4A) = (s16)(((second / 11) & 0xFF) * 0x16);
        {
            register u32 kind WE3_REG("$4");
            register u32 key WE3_REG("$5");
            if (!(side & 0xC0)) {
                kind = 3;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(kind) : "0"(kind));
#endif
                key = 0x306C;
            } else {
                kind = 3;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(kind) : "0"(kind));
#endif
                key = 0x306D;
            }
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(key) : "0"(key));
#endif
            call_8006FAA8_word(kind, key);
        }
        }
        {
        register u32 range WE3_REG("$4") = 0x80;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("" : "=r"(range) : "0"(range) : "memory");
#endif
        {
        register u8 *flags WE3_REG("$3") = &D_801D8A8E;
        register u32 cursor WE3_REG("$6");
        u32 value;
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__("" : "=r"(flags) : "0"(flags));
#endif
        value = *flags;
        cursor = D_801D8A70;
        *flags = value | 0x10;
        temp_v1_11 = ((cursor & 7) * 0x15) + 7;
        temp_a2_4 = cursor >> 3;
        temp_v0_10 = (temp_a2_4 * 0x1A) - 0x30;
        D_801D8A82 = temp_v1_11;
        D_801D8A84 = temp_v0_10;
        D_801D8A86 = temp_v1_11;
        D_801D8A88 = temp_v0_10;
        }
        temp_a0_8 = call_8018E5B8(range, 1);
        }
        if (!(D_801DA331 & 0xC0)) {
            {
                register u32 green WE3_REG("$2") = 0x60;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__("" : "=r"(green) : "0"(green));
#endif
                D_801D8A8B = green;
            }
            {
                register u32 adjusted WE3_REG("$2") = temp_a0_8 + 0x80;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(adjusted) : "0"(adjusted) : "memory");
#endif
                D_801D8A8A = 0;
                D_801D8A8C = adjusted;
            }
        } else {
            temp_v0_11 = temp_a0_8 + 0x80;
            D_801D8A8A = temp_v0_11;
            D_801D8A8B = temp_v0_11;
            D_801D8A8C = 0;
        }
block_141:
        {
            register u32 sound WE3_REG("$4") = 0x528;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(sound) : "0"(sound));
#endif
            func_800AB620(sound);
        }
        {
            register s32 count WE3_REG("$2") = D_801DA05C;
            register u32 cursor WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(count) : "0"(count) : "memory");
#endif
            cursor = D_801D8A70;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(cursor) : "0"(cursor));
#endif
            D_801DA05C = WRAP_INC(count);
            B((base + OFFSET_IN_V0(B((base + cursor), 0xAB80) * 0x24)), 0x8F24) = (u8) D_801DA331;
        }
        B((base + OFFSET_IN_V0(B((base + D_801D8A70), 0xAB80) * 0x24)), 0x8F25) = (u8) scratch[0x2DD];
        *(D_801DAD88 + (scratch[0x2DD] & 0xFF)) = 1;
        *(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) = 1;
        if (D_801DA05C != B(base, 0x8F20)) return 0;
block_143:
        {
            register u32 mode WE3_REG("$2") = 2;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(mode) : "0"(mode));
#endif
            D_801DAE50 = mode;
        }
        {
            register u32 state WE3_REG("$2") = 0x32;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(state) : "0"(state));
#endif
            B(base, 0xABDA) = state;
        }
        return 0;
    case 0x28:                                      /* switch 1 */
        var_a0_10 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_10 = 1;
        }
        func_801A2CA0(var_a0_10, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        D_801D1F60 = 1;
        D_801D1F61 = 0;
        func_801A3588();
        {
            register u32 intensity WE3_REG("$2") = 0x80;
            register u8 *flags WE3_REG("$4") = &D_801D8A8E;
            u32 value;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(intensity) : "0"(intensity));
#endif
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
            B(base, 0x5E3C) = 0;
            B(base, 0x5E64) = 0;
            D_801D8A8A = intensity;
            value = *flags;
            D_801D8A8B = 0x10;
            D_801D8A8C = 0x10;
            *flags = (value & 0xF0) | 2;
        }
        func_801A4C6C();
        temp_v0_12 = func_801A3FDC();
        D_801D8C6C = temp_v0_12;
        if (temp_v0_12 == 0x20) {
            switch (D_801D8B17) {                   /* switch 6; irregular */
            case 0:
                if ((u8) D_801D8A70 < (u8) B(base, 0x8F20)) {
                    func_800AB620(0x527);
                    B(base, 0xABDA) = (u8) (B(base, 0xABDA) + 1);
                } else {
                    func_800AB620(0x512);
                }
                break;
            case 1:
                B(base, 0xABDA) = (u8) (B(base, 0xABDA) + 1);
                break;
            }
        }
        if (D_801D8C6C == 0x40) {
            func_800AB620(0x529);
            goto block_156;
        }
        return 0;
block_156:
        B(base, 0xABDA) = 0xA;
        return 0;
    case 0x29:                                      /* switch 1 */
        switch (D_801D8B17) {                       /* switch 7; irregular */
        case 0:                                     /* switch 7 */
            {
            u32 row = B((base + D_801D8A70), 0xAB80);
            register u32 offset WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(row) : "0"(row));
#endif
            offset = row * 0x24;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(offset) : "0"(offset));
#endif
            temp_a1_3 = B(base + offset, 0x8F24);
            temp_v1_12 = base + offset;
            }
            B(temp_v1_12, 0x8F24) = (u8) B(base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24), 0x8F24);
            B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F24) = temp_a1_3;
            temp_v1_13 = base + (B((base + D_801D8A70), 0xAB80) * 0x24);
            var_a1_2 = B(temp_v1_13, 0x8F25);
            B(temp_v1_13, 0x8F25) = (u8) B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F25);
            var_v1 = B((base + D_801D803C), 0xAB80);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(var_v1) : "0"(var_v1));
#endif
            var_v0_6 = var_v1 * 8;
            goto block_172;
        case 1:                                     /* switch 7 */
            temp_s0 = *(D_801DAD88 + (scratch[0x2DD] & 0xFF));
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(temp_s0) : "0"(temp_s0));
#endif
            if (temp_s0 != D_801D8B17) {
                if ((s32) temp_s0 < 2) {
                    if (temp_s0 == 0) goto case_29_zero;
                } else if ((s32) temp_s0 < 4) {
#if defined(__GNUC__) && __GNUC__ == 2
                    __asm__ volatile("" : : "r"(temp_s0));
#endif
                    func_800AB620(0x512);
                    D_801D8B17 = 0;
                    D_801D8A70 = D_801D803C;
                }
            } else {
                func_800AB620(0x527);
                if (*(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) == temp_s0) {
                    {
                        u32 first = B(base, 0xAB80);
                        register u8 *record WE3_REG("$2");
                        D_801D8A70 = 0;
                        record = base + (first * 0x24);
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__("" : "=r"(record) : "0"(record));
#endif
                        temp_v1_14 = scratch[0x2DD];
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__("" : "=r"(temp_v1_14) : "0"(temp_v1_14));
#endif
                        temp_v1_14 &= 0xFF;
                        if (B(record, 0x8F25) != temp_v1_14) {
                            register u32 displacement WE3_REG("$5") = 0xAB80;
                            register u32 selected WE3_REG("$4") = temp_v1_14;
#if defined(__GNUC__) && __GNUC__ == 2
                            __asm__("" : "=r"(displacement), "=r"(selected) : "0"(displacement), "1"(selected));
#endif
                            do {
                                temp_v0_13 = D_801D8A70 + 1;
                                D_801D8A70 = temp_v0_13;
                                record = base + (B(base + (temp_v0_13 & 0xFF), displacement) * 0x24);
#if defined(__GNUC__) && __GNUC__ == 2
                                __asm__("" : "=r"(record) : "0"(record));
#endif
                            } while (B(record, 0x8F25) != selected);
                        }
                    }
                    {
                        u32 row = B((base + D_801D8A70), 0xAB80);
                        register u32 offset WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__("" : "=r"(row) : "0"(row));
#endif
                        offset = row * 0x24;
#if defined(__GNUC__) && __GNUC__ == 2
                        __asm__("" : "=r"(offset) : "0"(offset));
#endif
                        temp_a1_4 = B(base + offset, 0x8F24);
                        temp_v1_15 = base + offset;
                    }
                    B(temp_v1_15, 0x8F24) = (u8) B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F24);
                    B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F24) = temp_a1_4;
                    temp_v1_16 = base + (B((base + D_801D8A70), 0xAB80) * 0x24);
                    var_a1_2 = B(temp_v1_16, 0x8F25);
                    B(temp_v1_16, 0x8F25) = (u8) B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F25);
                    var_v1 = B((base + D_801D803C), 0xAB80);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(var_v1) : "0"(var_v1));
#endif
                    var_v0_6 = var_v1 * 8;
                    goto block_172;
                }
            }
            break;
        }
        goto case_29_finish;
block_172:
        B(base + OFFSET_IN_V0((var_v0_6 + var_v1) * 4), 0x8F25) = var_a1_2;
        goto case_29_finish;
case_29_zero:
                        func_800AB620(0x527);
                        temp_a2_5 = B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F25);
                        *(D_801D8DC0 + temp_a2_5) = 0;
                        *(D_801DAD88 + temp_a2_5) = 0;
                        B((base + OFFSET_IN_V0(B(base + D_801D803C, 0xAB80) * 0x24)), 0x8F25) = (u8) scratch[0x2DD];
                        *(D_801DAD88 + (scratch[0x2DD] & 0xFF)) = 1;
                        *(D_801D8DC0 + (scratch[0x2DD] & 0xFF)) = 1;
case_29_finish:
        {
            register u32 next WE3_REG("$2") = 0xA;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(next) : "0"(next));
#endif
            D_801D803C = 0;
            B(base, 0xABDA) = next;
        }
        return 0;
    case 0x32:                                      /* switch 1 */
        var_a0_11 = 0;
        if (B(base, 0x8F1F) & 0xF) {
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            var_a0_11 = 1;
        }
        func_801A2CA0(var_a0_11, 0);
        func_801A2F90(1, 0);
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        func_801A346C(0, 0);
        {
            register u32 state WE3_REG("$3") = B(base, 0xABDA);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
            D_801D1F60 = 1;
            D_801D1F61 = 0;
            D_801D8A8F = 0;
            B(base, 0x5E3C) = 0;
            B(base, 0x5E64) = 0;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state) : "memory");
#endif
            state += 1;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
            B(base, 0xABDA) = state;
        }
        return 0;
    case 0x33:                                      /* switch 1 */
        if (B(base, 0x8F1F) & 0xF) {
            func_801A30F4(1, 0);
            if (D_801DA060 < 8) return 0;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("");
#endif
            goto block_195;
        }
block_181:
        {
            register u32 state WE3_REG("$2") = B(base, 0xABDA);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
            state += 2;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
            B(base, 0xABDA) = state;
        }
        return 0;
    case 0x34:                                      /* switch 1 */
        func_801A30F4((B(base, 0x8F1F) & 0xF) != 0, 0);
        goto block_195;
    case 0x35:
        temp_v0_14 = func_801AB6E8(0x4D);
        switch (temp_v0_14) {
        case 2:
            B(base, 0xABDA) = 0x3C;
            return 0;
        case 1:
            {
                register u8 flags WE3_REG("$2") = 1;
                register u32 state WE3_REG("$3");
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
                D_801D8A8F = flags;
                flags = D_801D8A8E;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : : "r"(temp_v0_14) : "memory");
#endif
                state = 0xA;
                D_801D8B17 = 0;
                B(base, 0xABDA) = state;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(flags) : "0"(flags) : "memory");
#endif
                flags &= 0xEF;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(flags) : "0"(flags));
#endif
                D_801D8A8E = flags;
            }
            return 0;
        case 3:
            D_801D8A8F = 1;
            D_801D8A8E &= 0xEF;
            func_801A3930();
            func_801A372C(B(base, 0x8F1F) & 0xF);
            {
                register u32 state WE3_REG("$2") = 2;
#if defined(__GNUC__) && __GNUC__ == 2
                __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
                D_801D8A70 = 0;
                D_801DA05C = 0;
                D_801D8B17 = 1;
                B(base, 0xABDA) = state;
            }
            return 0;
        default:
            return 0;
        }
    case 0x3C:                                      /* switch 1 */
    case 0x46:                                      /* switch 1 */
        B(base, 0x5E3C) = 0;
        B(base, 0x5E64) = 0;
        func_801A2F90(0, 0);
        func_801A30F4(0, 0);
        func_801A346C(0, 0);
        {
            register u32 state WE3_REG("$2") = B(base, 0xABDA);
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(state) : "0"(state));
#endif
            D_801D1F60 = 0;
            D_801D1F61 = 0;
            D_801D8A8F = 0;
            D_801D803B = 0;
            B(base, 0x606C) = 0;
            B(base, 0xAC21) = 0;
            B(base, 0xAC20) = 0;
            var_v0 = state + 1;
        }
        goto block_196;
    case 0x3D:                                      /* switch 1 */
        if (func_801A2B3C() != 0) {
            func_800AB620(7);
            goto block_195;
        }
        return 0;
block_195:
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("" : : : "memory");
#endif
block_195_direct:
        var_v0 = B(base, 0xABDA);
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("" : "=r"(var_v0) : "0"(var_v0));
#endif
        var_v0 += 1;
block_196:
#if defined(__GNUC__) && __GNUC__ == 2
        __asm__ volatile("" : "=r"(var_v0) : "0"(var_v0));
#endif
        B(base, 0xABDA) = var_v0;
        return 0;
    case 0x3E:                                      /* switch 1 */
        if (func_8006F0DC(0x10, 1) != 0) {
            scratch[0x2A2] = 0;
            return 2;
        }
        goto block_203;
    case 0x47:                                      /* switch 1 */
        {
        s32 ready = func_801A2B3C();
        var_a1_3 = 0x39;
        if (ready != 0) {
            register u32 choice WE3_REG("$3") = scratch[0x2E1];
            register u32 one WE3_REG("$2") = 1;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__("" : "=r"(choice), "=r"(one) : "0"(choice), "1"(one));
#endif
            choice &= 0xFF;
#if defined(__GNUC__) && __GNUC__ == 2
            __asm__ volatile("" : "=r"(choice) : "0"(choice) : "memory");
#endif
            scratch[0x2A2] = 0;
            if (choice == one) {
                var_a1_3 = 0x28;
            }
            func_8018E720(0, var_a1_3);
            func_8018E4AC(3, 0xF, 0);
            scratch[0x2DE] = D_801D8038;
            return 1;
        }
        goto block_203;
        }
    }
    return 0;
}
