#include "common.h"

extern u8 D_800FF748[];
extern u32 func_80052654(u32);

#define BYTE(o, i) (*(u8 *)((u32)scratch + (i) + (o)))
#define U16(o) (*(u16 *)(scratch + (o)))
#define S16(o) (*(s16 *)(scratch + (o)))
#define S32(o) (*(s32 *)(scratch + (o)))
#define U32(o) (*(u32 *)(scratch + (o)))

static __inline__ u32 load_ax(u16 *address)
{
    register u32 value __asm__("$4") = *address;
    __asm__("" : "=r"(value) : "0"(value));
    return value;
}

static __inline__ u32 penalized_score(u32 score, u32 amount)
{
    register u32 increment __asm__("$2") = amount;

    return score + increment;
}

static __inline__ u32 byte_input(u8 *address)
{
    register u32 value __asm__("$2") = *address;
    __asm__("" : "=r"(value) : "0"(value));
    return value & 255;
}

static __inline__ u32 opposite_index(s32 side)
{
    u32 value = (u32)side ^ 1U;

    return value;
}

static __inline__ u32 paired_record_offset(u32 side)
{
    u32 value = side * 2U;

    return value;
}

static __inline__ u32 known_penalized_score(u32 score, u32 amount)
{
    u32 increment = amount;

    return score + increment;
}

/* Access views retain the existing PS1 scratch/roster storage and native
 * selector domain. Coordinate-cancellation paths set the actual request255;
 * only initialized coordinate paths enter the three request scans. A selected
 * pointer is consumed only after its guarded real score update. The empty
 * constraints retain initialized arithmetic/address values and their consumers.
 */
void func_800508C8(void)
{
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record;
    u8 *selected;
    register s32 side __asm__("$12");
    register s32 x __asm__("$17");
    register s32 z __asm__("$18");
    u32 best;
    s32 n;
    u32 mode;
    u8 *slot;

    if ((U16(0x234) & U16(0x2E)) == U16(0x2E) &&
        !(func_80052654(scratch[0x244]) & 255)) {
        scratch[0x246] = 0;
        scratch[0x242] = 2;
    }
    if ((U16(0x23C) & U16(0x30)) == U16(0x30) &&
        !(func_80052654(scratch[0x245]) & 255)) {
        scratch[0x247] = 0;
        scratch[0x243] = 2;
    }
    {
        s32 remainder = S32(0x290) % 2;
        __asm__("" : : "r"(remainder));
        side = remainder;
    }
    if (BYTE(0x246, side)) {
        BYTE(0x246, side)--;
        BYTE(0x242, side) = 255;
    }
    {
        u32 record_offset = (u8)(BYTE(0x244, side) % 24U) * 1000;

        record = base + record_offset;
    }
    mode = U32(0x2B0);
    switch (mode) {
    case 2:
    case 8:
    case 10:
        if ((S16(0x2B8) == 0x7FFF && BYTE(0x2CF, record[0x398])) ||
            BYTE(0x242, side)) {
            u32 loaded_x = load_ax((u16 *)(scratch + 0x2B4));
            if ((s16)loaded_x != 0x7FFF) { x = loaded_x; z = U16(0x2B6); }
            else { x = U16(0x4A); z = U16(0x7A); }
            if (BYTE(0x2CF, record[0x398]) == 1) {
                u32 shifted_x = (u32)x << 16;
                register s32 adjustment __asm__("$2");
                u32 orientation;

                orientation = record[0x399];
                adjustment = (s32)shifted_x >> 16;
                if (!orientation) x = adjustment - 256;
                else x = adjustment + 256;
            }
        } else BYTE(0x242, side) = 255;
        break;
    case 1:
        if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 0x3CC) >= 2) {
            x = U16(0xFE); z = U16(0x100);
        } else { x = U16(0x36); z = U16(0x66); }
        break;
    case 3:
        if (S16(0x2B8) != 0x7FFF && !BYTE(0x242, side))
            BYTE(0x242, side) = 255;
        else { x = U16(0x4A); z = U16(0x7A); }
        break;
    default:
        {
            u32 loaded_x = load_ax((u16 *)(scratch + 0x2B4));
            if ((s16)loaded_x != 0x7FFF) { x = loaded_x; z = U16(0x2B6); }
            else { x = U16(0x36); z = U16(0x66); }
        }
        break;
    }
    slot = (u8 *)((u32)scratch + side);
    switch (slot[0x242]) {
    case 0: {
        register u8 *fields __asm__("$6");
        u8 *current;
        u8 *opposite;
        register s32 signed_x __asm__("$11");
        s32 signed_z;
        register u32 coordinate_shift __asm__("$2");
        u32 mode_byte;
        register s32 window_limit __asm__("$3");
        {
            u32 locked;
            if (scratch[0x2E2] == 2) locked = byte_input(scratch + 0x307);
            else locked = slot[0x307];
            mode_byte = byte_input(scratch + 0x29A);
            if (mode_byte != 1 || locked) break;
        }
        window_limit = 0x7FFF;
        if (record[0x39A] == mode_byte) {
            u32 immediate_selection = BYTE(0x31E, paired_record_offset(record[0x399]));

            BYTE(0x240, side) = immediate_selection;
            break;
        }

        if (S16(0x2B8) != window_limit) break;

        n = 0;
        best = 0xFFFFFFFF;
        opposite = (u8 *)((u32)scratch + opposite_index(side));
        coordinate_shift = (u32)x << 16;

        signed_x = (s32)coordinate_shift >> 16;
        coordinate_shift = (u32)z << 16;

        signed_z = (s32)coordinate_shift >> 16;
        current = (u8 *)((u32)scratch + side);
        fields = record + 0x3d2;
        for (; n < 10; n++, fields += 1000, record += 1000) {
            u32 id;
            u32 extra_penalty;
            u32 improves;
            s32 action;
            register u32 score __asm__("$5");
            register s32 dx __asm__("$2");
            register s32 dz __asm__("$2");
            register u32 square_x __asm__("$4");
            if (!record[0]) continue;
            id = fields[-0x45];
            if (id == opposite[0x240]) continue;
            action = fields[-0x3C];
            if (action == 17 || action == 20) continue;
            if (id == scratch[0x2A9]) { best = 0; selected = record; break; }
            dx = *(s16 *)(fields - 0x3D0) - signed_x;

            square_x = (u32)dx * (u32)dx;
            dz = *(s16 *)(fields - 0x3CC) - signed_z;

            score = (u32)dz * (u32)dz;

            score = square_x + score;
            if (id == current[0x240]) {
                if (score <= 0xFFFFF) { best = 0; selected = record; break; }
                switch (action) {
                case 11:
                case 27: best = 0; selected = record; break;
                case 3:
                case 15: score -= 0x80000; break;
                }
            } else score += 0x100000;
            if (BYTE(0x2CF, fields[-0x3A]) == 1) {
                if (fields[-0x45] == current[0x240]) {
                    if (scratch[0x2A9] || U32(0x2B0) == 1) {
                        s32 difference = *(s16 *)(fields - 0x3CC) - signed_z;
                        s32 threshold;
                        if (difference < 0) difference = -difference;
                        if (difference >= 0xC01) { extra_penalty = 0x900000; goto add_first_penalty; }
                        else {
                            s32 position = *(s16 *)(fields - 0x3D0);
                            if (fields[-0x39]) threshold = -signed_x + 256;
                            else threshold = signed_x + 256;
                            if (fields[-0x39]) {
                                if (threshold < -position) {
                                    extra_penalty = 0x900000;
                                    goto add_first_penalty;
                                }
                                __asm__("");
                                improves = score < best;
                                goto decide_first_score;
                            } else if (threshold < position)
                                score = known_penalized_score(score, 0x900000);
                        }
                    }
                } else if (scratch[0x2A9] || U32(0x2B0) == 1) {
                    s32 difference = *(s16 *)(fields - 0x3CC) - signed_z;
                    s32 threshold;
                    if (difference < 0) difference = -difference;
                    if (difference >= 0xA01) { extra_penalty = 0x1440000; goto add_first_penalty; }
                    else {
                        s32 position = *(s16 *)(fields - 0x3D0);
                        if (fields[-0x39]) threshold = -signed_x + 256;
                        else threshold = signed_x + 256;
                        if (fields[-0x39]) {
                            if (threshold < -position) {
                                extra_penalty = 0x1440000;
                                goto add_first_penalty;
                            }
                            __asm__("" : : "r"(best));
                            improves = score < best;
                            goto decide_first_score;
                        } else if (threshold < position)
                            score = known_penalized_score(score, 0x1440000);
                    }
                }
            } else if (fields[0]) { extra_penalty = 0x9000000; goto add_first_penalty; }
            goto compare_first_score;
add_first_penalty:
            score = penalized_score(score, extra_penalty);
compare_first_score:
            improves = score < best;
decide_first_score:
            if (improves) { best = score; selected = record; }
        }
        if (best != 0xFFFFFFFF && selected[0x38D] != BYTE(0x240, side))
            BYTE(0x240, side) = selected[0x38D];
        BYTE(0x246, side) = 2;
        break;
    }
    case 1: {
        register u8 *fields __asm__("$4");
        u8 *opposite;
        s32 signed_x;
        s32 signed_z;
        register u32 coordinate_shift __asm__("$2");
        if (record[0x39A] == 1) goto use_side_record;
        {
            register u32 locked __asm__("$3");
            if (scratch[0x2E2] == 2) locked = byte_input(scratch + 0x307);
            else locked = slot[0x307];
            if (locked) break;
        }

        /* The matching literal input initializes this real counter to0. */
        __asm__("" : "=r"(n) : "0"(0));
        best = 0xFFFFFFFF;
        opposite = (u8 *)((u32)scratch + opposite_index(side));
        coordinate_shift = (u32)x << 16;

        signed_x = (s32)coordinate_shift >> 16;
        coordinate_shift = (u32)z << 16;

        signed_z = (s32)coordinate_shift >> 16;
        fields = record + 0x399;
        do {
            u32 id;
            register u32 score __asm__("$5");
            register s32 dx __asm__("$2");
            register s32 dz __asm__("$2");
            u32 square_x;
            if (!record[0]) goto next_second_candidate;
            id = fields[-0xC];
            if (id == opposite[0x240]) goto next_second_candidate;
            dx = *(s16 *)(fields - 0x397) - signed_x;

            square_x = (u32)dx * (u32)dx;
            dz = *(s16 *)(fields - 0x393) - signed_z;

            score = (u32)dz * (u32)dz;
            __asm__("" : : "r"(square_x));
            score = square_x + score;
            if (id == BYTE(0x240, side)) {
                if (score <= 0xFFFFF) { best = 0; selected = record; break; }
            } else score += 0x100000;
            if (scratch[0x2F2] != 1 && fields[0x39]) {
                s32 difference = *(s16 *)(fields - 0x393) - signed_z;
                s32 threshold;
                if (difference < 0) difference = -difference;
                if (difference >= 0xA01) score = penalized_score(score, 0x2400000);
                else {
                    s32 position = *(s16 *)(fields - 0x397);
                    if (fields[0]) threshold = -signed_x + 256;
                    else threshold = signed_x + 256;
                    if (fields[0] ? threshold < -position : threshold < position)
                        score = penalized_score(score, 0x2400000);
                }
            }
            if (score < best) { best = score; selected = record; }
next_second_candidate:
            n++;
            fields += 1000;
            record += 1000;
        } while (n < 10);
        if (best != 0xFFFFFFFF && BYTE(0x240, side) != selected[0x38D])
            BYTE(0x240, side) = selected[0x38D];
        BYTE(0x246, side) = 10;
        break;
    }
    case 2: {
        u8 *fields;
        u8 *opposite;
        s32 signed_x;
        s32 signed_z;
        register u32 coordinate_shift __asm__("$2");
        s32 negative_x;
        u32 cached_id;
        n = 0;
        if (record[0x39A] == 1) {
use_side_record:
            slot[0x240] = BYTE(0x31E, paired_record_offset(record[0x399]));
            break;
        }

        best = 0xFFFFFFFF;
        opposite = (u8 *)((u32)scratch + opposite_index(side));
        coordinate_shift = (u32)z << 16;

        signed_z = (s32)coordinate_shift >> 16;
        coordinate_shift = (u32)x << 16;

        signed_x = (s32)coordinate_shift >> 16;
        negative_x = -signed_x;
        cached_id = byte_input(scratch + 0x2A9);
        fields = record + 0x0;
        for (; n < 10; n++, fields += 1000, record += 1000) {
            u32 id = fields[0x38D];
            register u32 score __asm__("$5");
            register s32 dx __asm__("$2");
            register s32 dz __asm__("$2");
            u32 square_x;

            if (id == cached_id && id != opposite[0x240]) {
                best = 0; selected = record; break;
            }
            if (!record[0] || id == scratch[0x240] || id == scratch[0x241]) continue;
            dx = *(s16 *)(fields + 2) - signed_x;

            square_x = (u32)dx * (u32)dx;
            dz = *(s16 *)(fields + 6) - signed_z;

            score = (u32)dz * (u32)dz;
            __asm__("" : : "r"(square_x));
            score = square_x + score;
            if (BYTE(0x2CF, fields[0x398]) == 1 && *(u8 *)(scratch + 0x2A9)) {
                s32 threshold;
                s32 position = *(s16 *)(fields + 2);
                if (fields[0x399]) threshold = negative_x + 256;
                else threshold = signed_x + 256;
                if (fields[0x399] ? threshold < -position : threshold < position)
                    score = penalized_score(score, 0x900000);
            }
            if (score < best) { best = score; selected = fields; }
        }
        if (best != 0xFFFFFFFF) BYTE(0x240, side) = selected[0x38D];
        BYTE(0x246, side) = 20;
        break;
    }
    }
    {
        register u8 *finished_slot __asm__("$2") = (u8 *)((u32)scratch + side);

        finished_slot[0x242] = 0;
    }
}
