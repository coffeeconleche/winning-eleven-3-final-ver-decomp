#include "common.h"

/* Measured view of the 176-byte sound record; other fields are unknown. */
typedef struct SoundRecord {
    u8 unknown00[0x48];
    s16 target;
    u16 current;
    s16 rate;
    u8 unknown4e[0x0a];
    u16 left, right;
    u16 current_left, current_right;
    u8 unknown60[0x38];
    u32 flags;
    u32 total_ticks;
    u32 ticks;
    u8 unknowna4[0x0c];
} SoundRecord;

extern SoundRecord *D_8010C2A8[];
/* Preserve the original call ABI, including the fourth register argument.
 * The C02B8 implementation only consumes the first three words.
 */
extern s32 func_800C02B8(s32, u32, u32, u32);
extern s32 func_800C083C(s32, u16 *, u16 *);

/* The volume helper can update the table slot before the flag write. */
#define CLEAR_FLAG_V0() do { \
    register SoundRecord *dest __asm__("$2") = (SoundRecord *)((u32)offset + (u32)*slot); \
    dest->flags &= ~0x20u; \
} while (0)
#define CLEAR_FLAG_V1() do { \
    register SoundRecord *dest __asm__("$3") = (SoundRecord *)((u32)offset + (u32)*slot); \
    dest->flags &= ~0x20u; \
} while (0)
/* Reindex from the signed halfword bank and row after the helper calls. */
#define RECOMPUTE_INTO(out) do { \
    s32 b = (s32)((u32)savedbank << 16) >> 14; \
    s32 r = (s16)savedrow; \
    s32 o = r * 11; \
    (out) = (SoundRecord *)((u8 *)(((u32)o << 4) + \
        (u32)*(SoundRecord **)((u32)D_8010C2A8 + (u32)b))); \
} while (0)

/* Advance a sound record and refresh its two output channel levels. */
void func_800BB7C8(s32 bank, s32 row)
{
    s32 inputbank = bank;
    register u32 shifted __asm__("$2") = (u32)inputbank << 16;
    register u8 *base __asm__("$3");
    register SoundRecord *volatile *slot __asm__("$19");
    register s32 offset __asm__("$18");
    register s32 off11 __asm__("$2");
    u32 rowbits;
    SoundRecord *bankbase;
    SoundRecord *record;
    register s32 savedbank __asm__("$21");
    register s32 savedrow __asm__("$20");
    s16 id;
    register SoundRecord *clear_record __asm__("$2");
    s32 remaining;
    s32 product;
    register u32 tagtemp __asm__("$2");
    register u32 finaltag __asm__("$4");
    u32 zero_right;
    register u32 volume_left __asm__("$5");
    u32 volume_right;
    register s32 volume_id __asm__("$4");
    u32 right_value;
    u32 zero_left;
    register u32 call_id __asm__("$4");
    register s32 step __asm__("$6");
    register u32 rawstep __asm__("$3");
    s32 nextstep;
    u16 left, right;

    base = (u8 *)D_8010C2A8;

    slot = (SoundRecord *volatile *)((u32)((s32)shifted >> 14) + (u32)base);
    __asm__("" : "=r"(slot) : "0"(slot));
    rowbits = (u32)row << 16;

    off11 = ((s32)rowbits >> 16) * 11;

    offset = (s32)((u32)off11 << 4);

    bankbase = *(SoundRecord **)slot;
    savedbank = inputbank;
    record = (SoundRecord *)((u8 *)bankbase + offset);
    remaining = (s32)(record->ticks - 1u);
    savedrow = row;

    record->ticks = (u32)remaining;
    if (remaining < 0) {
        clear_record = (SoundRecord *)((u8 *)((u32)offset + (u32)*slot));
        goto clear_end;
    }
    step = record->rate;
    rawstep = *(volatile u16 *)&record->rate;

    if (step > 0) {
        {
            s32 mod = remaining % step;

            if (mod != 0) {
                finaltag = (u32)savedrow << 8;
                goto finish_tag;
            }
        }
        record->current = (u16)(record->current - 1u);
        if ((s16)record->current < 0)
            goto mute;
        tagtemp = (u32)row << 8;

        tagtemp = (u32)inputbank | tagtemp;

        tagtemp <<= 16;

        id = (s32)tagtemp >> 16;
        func_800C083C(id, &left, &right);
        if ((s32)left - 1 < (s32)left - (s16)record->current &&
            (s32)right - 1 < (s32)right - (s16)record->current)
            goto check_finish;
        if (left == 0)
            goto clear_positive;
        right_value = right;

        if (right_value != 0)
            goto volume_positive;
clear_positive:
        clear_record = (SoundRecord *)((u8 *)((u32)offset + (u32)*slot));
        goto clear_check;
volume_positive:
        volume_id = id;
        volume_left = (u16)(left - 1);
        volume_right = right_value - 1;
        goto set_volume;
    } else if (step < 0) {
        record->current = (u16)(record->current + rawstep);
        if ((s16)record->current < 0)
            goto mute;
        tagtemp = (u32)row << 8;

        tagtemp = (u32)inputbank | tagtemp;

        tagtemp <<= 16;

        id = (s32)tagtemp >> 16;
        func_800C083C(id, &left, &right);
        {
            s32 first = left;

            nextstep = record->rate;
            if (first + nextstep <= 0 && (s32)right + nextstep <= 0) {
                call_id = id;

                zero_left = 0;
                __asm__("" : "=r"(zero_left) : "0"(zero_left));
                zero_right = 0;

                func_800C02B8(call_id, zero_left, zero_right, 1);
                CLEAR_FLAG_V0();
            }
        }
        {
            u32 elapsed = record->total_ticks;
            u32 ticks = record->ticks;
            s32 negstep;
            s32 threshold;
            s32 cmp;

            negstep = record->rate;

            product = (s32)((elapsed - ticks) * (u32)(-negstep));
            threshold = record->target;
            __asm__("" : "=r"(threshold) : "0"(threshold));
            rawstep = *(volatile u16 *)&record->rate;

            cmp = product < threshold;

            if (cmp) {
                if (left == 0)
                    goto clear_negative;
                right_value = right;

                volume_id = (u32)savedrow << 8;
                if (right_value != 0)
                    goto volume_negative;
clear_negative:
                RECOMPUTE_INTO(clear_record);
clear_check:
                clear_record->flags &= ~0x20u;
                goto check_finish;
volume_negative:
                volume_id = (s16)((u32)savedbank | (u32)volume_id);
                volume_left = (u16)(left + rawstep);
                volume_right = right_value + rawstep;
set_volume:
                func_800C02B8(volume_id, volume_left, (u16)volume_right, 1);
                goto check_finish;
            }
        }
    } else {
        goto finish;
    }
    goto check_finish;

mute:
    call_id = (u32)row << 8;

    call_id = (u32)inputbank | call_id;

    call_id = (s16)call_id;

    zero_left = 0;
    __asm__("" : "=r"(zero_left) : "0"(zero_left));
    zero_right = 0;

    func_800C02B8(call_id, zero_left, zero_right, 1);
    CLEAR_FLAG_V1();
check_finish:
    if (record->ticks == 0 || (s16)record->current <= 0) {
        RECOMPUTE_INTO(clear_record);
clear_end:
        clear_record->flags &= ~0x20u;
    }
finish:
    finaltag = (u32)savedrow << 8;

finish_tag:
    /* Cache the final levels on the original record. */
    func_800C083C((s16)((u32)savedbank | finaltag), &record->current_left, &record->current_right);
}