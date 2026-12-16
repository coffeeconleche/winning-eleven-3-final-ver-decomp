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
/* Preserve the original call ABI, including the fourth argument.
 * The C02B8 implementation only consumes the first three words.
 */
extern s32 func_800C02B8(s32, u32, u32, u32);
extern s32 func_800C083C(s32, u16 *, u16 *);

/* The volume helper can update the table slot before the flag write. */
#define CLEAR_FLAG_V0() do { \
    SoundRecord *dest = (SoundRecord *)((u32)offset + (u32)*slot); \
    dest->flags &= ~0x10u; \
} while (0)
#define CLEAR_FLAG_V1() do { \
    register SoundRecord *dest __asm__("$3") = (SoundRecord *)((u32)offset + (u32)*slot); \
    dest->flags &= ~0x10u; \
} while (0)
/* Reindex from the signed halfword bank and row after the helper calls. */
#define RECOMPUTE_INTO(out) do { \
    s32 b = (s32)((u32)savedbank << 16) >> 14; \
    s32 r = (s16)savedrow; \
    s32 o = r * 11; \
    (out) = (SoundRecord *)((u8 *)(((u32)o << 4) + \
        (u32)*(SoundRecord **)((u32)D_8010C2A8 + (u32)b))); \
} while (0)

/* Advance a sound record and refresh its two output channel levels.
 * Fixed registers and empty identities retain the measured allocation and
 * scheduling; their inputs are initialized values, not extra game arguments.
 * The reference behavior is documented with the verification evidence. */
void func_800BB4B8(s32 bank, s32 row)
{
    s32 inputbank = bank;
    register u32 shifted __asm__("$2") = (u32)inputbank << 16;
    register u8 *base __asm__("$3");
    register SoundRecord *volatile *slot __asm__("$19");
    s32 offset;
    s32 off11;
    u32 rowbits;
    SoundRecord *bankbase;
    SoundRecord *record;
    register s32 savedbank __asm__("$21");
    register s32 savedrow __asm__("$20");
    s32 id;
    register SoundRecord *clear_record __asm__("$2");
    s32 remaining;
    s32 product;
    register u32 tagtemp __asm__("$2");
    register u32 finaltag __asm__("$4");
    u32 max_right;
    register u32 volume_left __asm__("$5");
    register u32 volume_right __asm__("$6");
    register s32 volume_id __asm__("$4");
    u32 max_left;
    register u32 call_id __asm__("$4");
    register s32 step __asm__("$6");
    register u32 rawstep __asm__("$3");
    s32 nextstep;
    u32 unity;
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
    __asm__("" : : "r"(step));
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
        {
            u32 actual_left = left;
            volume_left = actual_left + 1;
            if ((s32)actual_left + (s16)record->current < (s32)volume_left)
                goto check_finish;
        }
        volume_id = id;
        volume_left = (u16)volume_left;
        volume_right = right;
        unity=1;
        volume_right += 1;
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
            if (first - nextstep >= 127 && (s32)right - nextstep >= 127) {
                call_id = id;

                max_left = 127;
                max_right = 127;

                func_800C02B8(call_id, max_left, max_right, 1);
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
                volume_id = (u32)savedrow << 8;
                volume_id = (s16)((u32)savedbank | volume_id);
                unity=1;
                volume_left = (u16)(left - rawstep);
                volume_right = right - rawstep;
set_volume:
                func_800C02B8(volume_id, volume_left, (u16)volume_right, unity);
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

    max_left = 127;
    max_right = 127;

    func_800C02B8(call_id, max_left, max_right, 1);
    CLEAR_FLAG_V1();
check_finish:
    if (record->ticks == 0 || (s16)record->current <= 0) {
        RECOMPUTE_INTO(clear_record);
clear_end:
        clear_record->flags &= ~0x10u;
    }
finish:
    finaltag = (u32)savedrow << 8;

finish_tag:
    /* Cache the final levels on the original record. */
    func_800C083C((s16)((u32)savedbank | finaltag), &record->current_left, &record->current_right);
}
