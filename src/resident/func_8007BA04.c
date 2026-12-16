#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_REFERENCE)
#define MATCH_REG(r) __asm__(r)
#define MATCH_KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MATCH_KEEP2(v, w) __asm__("" : "=r"(v) : "0"(v), "r"(w))
register u32 incoming_reg0 __asm__("$16");
register u32 incoming_reg1 __asm__("$17");
register u32 incoming_reg2 __asm__("$18");
register u32 incoming_reg3 __asm__("$19");
register u32 incoming_reg4 __asm__("$20");
register u32 incoming_reg6 __asm__("$22");
register u32 incoming_reg7 __asm__("$23");
register u32 incoming_reg8 __asm__("$30");
register u32 incoming_reg9 __asm__("$31");
register u8 *incoming_saved_s5 __asm__("$21");
#else
#define MATCH_REG(r)
#define MATCH_KEEP(v) ((void)0)
#define MATCH_KEEP2(v, w) ((void)(w))
extern u32 incoming_reg0;
extern u32 incoming_reg1;
extern u32 incoming_reg2;
extern u32 incoming_reg3;
extern u32 incoming_reg4;
extern u32 incoming_reg6;
extern u32 incoming_reg7;
extern u32 incoming_reg8;
extern u32 incoming_reg9;
extern u8 *incoming_saved_s5;
#endif
extern u8 D_800FF748[];
extern u8 D_8010C32C[];
extern s32 func_8005CE14(u32 value);
extern s32 func_80054C54(u8 *record, s32 selector);

#define SCRATCH ((u8 *)0x1F800000U)
#define HALF(p) (*(s16 *)(p))
#define WORD(p) (*(u32 *)(p))
#define UHALF(p) (*(u16 *)(p))

/* The original reads the caller's s5 when no record is selected.  The target
 * register views expose that input and preserve all the callee-saved registers
 * and return address explicitly, because GCC otherwise treats s5 as fixed.
 * The reference build supplies these values as explicit external state.  Its
 * memory view requires the same mapped 32-bit addresses as the target. */
u32 func_8007BA04(u8 *input)
{
    volatile u32 saved_reg0;
    volatile u32 saved_reg1;
    volatile u32 saved_reg2;
    volatile u32 saved_reg3;
    volatile u32 saved_reg4;
    volatile u32 saved_reg5;
    volatile u32 saved_reg6;
    volatile u32 saved_reg7;
    volatile u32 saved_reg8;
    volatile u32 saved_reg9;
    register u32 returned ;
    register u8 *scratch MATCH_REG("$19");
    register s32 i MATCH_REG("$23");
    register s32 best_score MATCH_REG("$18");
    register s32 two MATCH_REG("$30");
    register s32 sentinel MATCH_REG("$22");
    register u8 *base MATCH_REG("$20");
    register u8 *best MATCH_REG("$21") = incoming_saved_s5;
    register u8 *record MATCH_REG("$17");
    register u8 *slot MATCH_REG("$16");
    register u32 offset;
    register u32 index;
    saved_reg3 = incoming_reg3;
    scratch = SCRATCH;
    saved_reg7 = incoming_reg7;
    i = 0;
    saved_reg2 = incoming_reg2;
    best_score = 255;
    saved_reg8 = incoming_reg8;
    two = 2;
    saved_reg9 = incoming_reg9;
    saved_reg6 = incoming_reg6;
    saved_reg5 = (u32)incoming_saved_s5;
    saved_reg4 = incoming_reg4;
    saved_reg1 = incoming_reg1;
    saved_reg0 = incoming_reg0;
    sentinel = 255;
    index = (u8)func_8005CE14(input[0x38D]);
    base = D_800FF748;
    offset = index * 1000 + 1000;
    record = (u8 *)((u32)offset + (u32)base);
    slot = record + 0x398;
    do {
        s32 selector, score;
        register s32 result MATCH_REG("$5");
        u32 team, map;
        register u8 *field = record;
        if (!field[0]) goto next_record;
        {
        register u32 raw = scratch[0x29A];
        register u32 mode;
        MATCH_KEEP(raw);
        mode = (u8)raw;

        if (mode != two && mode == 4) {
            register s32 side MATCH_REG("$5");
            {
            register u32 five MATCH_REG("$3") = 5;
            register u32 raw_mode = scratch[0x2E1];
            MATCH_KEEP(raw_mode);
            raw_mode = (u8)raw_mode;
            if (raw_mode == five && base[0xABDE] == two) {
                {
                    register u32 raw MATCH_REG("$2") = base[0xABDF];
                    side = raw >> 1;
                }
            } else {
                register u32 raw_position = UHALF(scratch + 0x2BE);
                register u32 side_byte = slot[1];
                s32 position;
                MATCH_KEEP2(raw_position, side_byte);
#if !defined(_PSYQ) || !defined(__mips__) || __GNUC__ != 2 || defined(WE3_PORTABLE_REFERENCE)
                position = raw_position < 0x8000U ? (s32)raw_position : (s32)raw_position - 65536;
#else
                position = (s16)raw_position;
#endif
                if (side_byte) { if (position <= 0) { side = 1; } else { side = 0; MATCH_KEEP(side); } } else { if (position < 0) { side = 0; MATCH_KEEP(side); } else { side = 1; MATCH_KEEP(side); } }
            }

            }
            if (side == 0) {
                selector = *(u8 *)((u32)base + *(u8 *)((u32)scratch + slot[0] + 0x2DD) + 0x8A3E);
            } else {
                selector = *(u8 *)((u32)base + *(u8 *)((u32)scratch + slot[0] + 0x2DD) + 0x8A13);
            }
            result = func_80054C54(record, selector);

            if (result != 0) { returned = (u8)result; goto restore_state; }
            team = slot[0];
            {
                register u32 idx = (u32)slot[-6] * 12 + team * 264;
                {
                    register s32 nine MATCH_REG("$3") = 9;
                    register u32 bits = UHALF((u8 *)((u32)D_8010C32C) + idx + 2);
                    score = nine - (s32)(bits & 15);
                }
            }
            if (score < best_score || best_score == sentinel) {
                best_score = score;
                best = record;
            }
        } else if (base[0x88A4] == 3) {
            selector = *(u8 *)((u32)base + *(u8 *)((u32)scratch + slot[0] + 0x2DD) + 0x8A69);
            result = func_80054C54(record, selector);

            if (result != 0) { returned = (u8)result; goto restore_state; }
            team = slot[0];
            {
                register u32 idx = (u32)slot[-6] * 12 + team * 264;
                {
                    register s32 nine MATCH_REG("$3") = 9;
                    register u32 bits = (WORD((u8 *)((u32)D_8010C32C) + idx) >> 4);
                    score = nine - (s32)(bits & 15);
                }
            }
            if (score < best_score || best_score == sentinel) {
                best_score = score;
                best = record;
            }
        } else {
            u8 *ball = *(u8 **)(scratch + 0x2F4);
            register s32 delta = HALF(ball + 2);
            if (slot[1] == 0) delta -= 0x3320;
            else delta += 0x3320;

            if (delta < 0) delta = -delta;
            MATCH_KEEP(delta);
            { s32 square = delta * delta;
            if (square <= 0x3FFFFFF) {
                if (slot[-7] < 6) goto next_record;
                map = *(u8 *)((u32)scratch + slot[0] + 0x2DD);
                selector = *(u8 *)((u32)base + map + 0x8ABF);
                if (selector == sentinel && (map == 34 || map == 40)) selector = 0;
                result = func_80054C54(record, selector);

                if (result != 0) { returned = (u8)result; goto restore_state; }
                team = slot[0];
                {
                    register u32 idx = (u32)slot[-6] * 12 + team * 264;
                    {
                        register s32 nine = 9;
                        register u32 bits = (WORD((u8 *)((u32)D_8010C32C) + idx) >> 4);
                        score = nine - (s32)(bits & 15);
                    }
                }
                if (score < best_score || best_score == sentinel) {
                    best_score = score;
                    best = record;
                }
            } else {
                selector = *(u8 *)((u32)base + *(u8 *)((u32)scratch + slot[0] + 0x2DD) + 0x8A94);
                result = func_80054C54(record, selector);

                if (result != 0) { returned = (u8)result; goto restore_state; }
                team = slot[0];
                {
                    register u32 idx = (u32)slot[-6] * 12 + team * 264;
                    score = WORD((u8 *)((u32)D_8010C32C) + idx) & 15;
                }
                if (best_score < score || best_score == sentinel) {
                    best_score = score;
                    best = record;
                }
            }
        }
        }
        }
next_record:
        i++;
        slot += 1000;
        record += 1000;
    } while (i < 10);
    returned = best[0x38D];
restore_state:
    incoming_reg9 = saved_reg9;
    incoming_reg8 = saved_reg8;
    incoming_reg7 = saved_reg7;
    incoming_reg6 = saved_reg6;
    incoming_saved_s5 = (u8 *)saved_reg5;
    incoming_reg4 = saved_reg4;
    incoming_reg3 = saved_reg3;
    incoming_reg2 = saved_reg2;
    incoming_reg1 = saved_reg1;
    incoming_reg0 = saved_reg0;
    return returned;
}
