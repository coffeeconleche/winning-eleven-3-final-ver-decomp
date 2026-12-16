#include "common.h"

/* The native caller also supplies s3. Selectors 10..15 retain that value
 * until a table case assigns a new one; the nonnative view takes it explicitly.
 * The two graphics slots and the global byte/word views are guest addresses.
 * A portable caller must provide guest memory, including surrounding stack
 * memory for the original unchecked indices. */
#define F(p,t,o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_800FF748[], D_800C8118[], D_800EF78A[];
extern u8 D_800C6B54[], D_800C6AE4[], D_800C6B68[];
extern u8 D_8010C328[], D_8010C32A[], D_8010C32C[], D_8010C330[];
extern u32 D_801B0000[], D_801C8000[];
extern volatile u8 D_8010865D;
extern u32 func_800526C8(u32), func_80052654(u32);

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define NATIVE 1
void func_80021F28(void)
#else
#define NATIVE 0
void func_80021F28(u32 incoming_s3)
#endif
{
    u32 *graphics[2];
#if NATIVE
    register u8 *scratch __asm__("$23") = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *flag = base + 0x3E8;
    s32 i = 0;
    register u8 *rec __asm__("$18");
    s32 side;
    register s32 team __asm__("$16");
    register s32 player __asm__("$5");
    u32 entry;
    u8 *formation;
    u8 *team_scratch;
    u32 roster_offset;
    register s32 division_sign __asm__("$2");
    register u8 *roster __asm__("$2");
    u32 formation_row;
    register u32 row_offset __asm__("$3");
    register u32 actor_id __asm__("$4");
    u32 helper_result;
    register u32 first_player __asm__("$2");
    register u32 first_group __asm__("$5");

    register u32 *graphics_row __asm__("$3");
    register u32 stat_player __asm__("$2");
    register u32 stat_group __asm__("$5");
    register u32 stat_index __asm__("$3");
    register u32 stat_half __asm__("$2");
    register u32 height_addr __asm__("$6");
    register u32 height_byte __asm__("$5");
    register u32 output_width __asm__("$3");
    register u32 width_byte __asm__("$2");
    register u32 next_player __asm__("$4");
    register u32 *graphics_address __asm__("$2");
    register u32 graphics_value __asm__("$2");
    register u32 group_scale __asm__("$4");
    register u32 group_264 __asm__("$2");
    register u32 next_group __asm__("$4");
    register u32 word_stat __asm__("$2");
    register u32 color_byte __asm__("$3");
    register u32 div_stat __asm__("$3");
    register s32 div_arg __asm__("$2");
    register s32 quotient __asm__("$3");
    register s32 signed_value __asm__("$3");
    register u32 final_magnitude __asm__("$4");
    register u32 flag_team __asm__("$3");
    register u32 flag_player __asm__("$4");
    register u32 flag_offset __asm__("$3");
    register u32 flag_index __asm__("$2");
    u8 *formation_address;
#else
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *rec = base + 0x77A;
    u8 *flag = base + 0x3E8;
    s32 i = 0;
    s32 side, team, player;
    u32 entry, roster_offset, formation_row, row_offset, actor_id, helper_result;
    u8 *formation, *team_scratch, *roster, *formation_address;
    u32 first_player, first_group, *graphics_row;
    u32 stat_player, stat_group, stat_index, stat_half, height_addr, height_byte;
    u32 output_width, width_byte, next_player, graphics_value, group_scale, group_264;
    u32 next_group, word_stat, color_byte, div_stat;
    s32 div_arg, quotient, signed_value;
    u32 final_magnitude, flag_team, flag_player, flag_offset, flag_index;
    u32 *graphics_address;
#endif
    s32 index;
#if NATIVE
    register s32 value __asm__("$6");
#else
    s32 value;
#endif
    u32 nibble, stat, player_id, team_id;
#if NATIVE
    register s32 grade __asm__("$19");
    register u32 initial_mode __asm__("$2");
#else
    s32 grade = (s32)incoming_s3;
    u32 initial_mode;
#endif
#if NATIVE
    __asm__("" : "=r"(scratch) : "0"(scratch));
#endif
    initial_mode = D_8010865D;
#if NATIVE
    rec = base + 0x77A;
    __asm__("" : "=r"(grade), "=r"(initial_mode) : "1"(initial_mode));
#endif
    graphics[initial_mode] = D_801B0000;
#if NATIVE
    __asm__("" : : : "memory");
#endif
    graphics[D_8010865D ^ 1] = D_801C8000;
    do {
        side = i / 11;
#if NATIVE
        /* GCC uses this initialized sign correction for the signed i / 11.
         * Keeping it live through the scratch-byte load preserves the native
         * order of the correction and roster-offset setup. The loop itself
         * visits i = 0..21, so this shift is defined in the reference view. */
        division_sign = i >> 31;
#endif
        team = scratch[0x2E0];
        roster_offset = 0x8E9C;
#if NATIVE
        __asm__("" : "=r"(team), "=r"(roster_offset) : "0"(team), "1"(roster_offset), "r"(division_sign));
#endif
        team = (team ^ side) & 0xFF;
        roster = (u8 *)((u32)(team * 22) + (u32)base + roster_offset);
        player = i % 11;
        entry = roster[player];
        team_scratch = scratch + team;
        rec[0] = entry;
        row_offset = *(volatile u8 *)(team_scratch + 0x2DD);
        actor_id = *(volatile u8 *)(rec - 5);
#if NATIVE
        __asm__("" : "=r"(row_offset), "=r"(actor_id) : "0"(row_offset), "1"(actor_id));
#endif
        entry = entry + row_offset * 22;
        F(rec,s16,2) = entry;
        formation_row = team_scratch[0x2FD];
#if NATIVE
        __asm__("" : "=r"(formation_row) : "0"(formation_row) : "memory");
#endif
        formation = D_800C8118;
        formation_address = (u8 *)((u32)(formation_row * 11) + (u32)formation);
        rec[-1] = formation_address[player];
        rec[6] = func_800526C8(actor_id) ^ 1;
        helper_result = func_80052654(rec[-5]);
        team = (u32)team << 2;
#if NATIVE
        __asm__("" : "=r"(team), "=r"(helper_result) : "0"(team), "1"(helper_result));
#endif
        rec[8] = helper_result;
#if NATIVE
        __asm__("" : : : "memory");
#endif
        first_player = *(volatile u8 *)(rec + 0);
#if NATIVE
        __asm__("" : "=r"(first_player) : "0"(first_player) : "memory");
#endif
        rec[7] = side;
        graphics_row = *(u32 **)((u8 *)graphics + team);
#if NATIVE
        __asm__("" : "=r"(graphics_row), "=r"(team) : "0"(graphics_row), "1"(team) : "memory");
#endif
        first_group = *(volatile u8 *)(rec + 6);
#if NATIVE
        __asm__("" : "=r"(first_group), "=r"(first_player) : "0"(first_group), "1"(first_player));
#endif
        graphics_address = (u32 *)((u32)(first_player * 4) + (u32)graphics_row);
        group_scale = first_group * 12;
#if NATIVE
        __asm__("" : "=r"(graphics_address), "=r"(group_scale), "=r"(first_group) : "0"(graphics_address), "1"(group_scale), "2"(first_group));
#endif
        graphics_value = *graphics_address;
#if NATIVE
        __asm__("" : "=r"(graphics_value) : "0"(graphics_value) : "memory");
#endif
        group_scale -= first_group;
#if NATIVE
        __asm__("" : "=r"(graphics_value), "=r"(group_scale) : "0"(graphics_value), "1"(group_scale));
#endif
        F(rec,u32,-0x372) = graphics_value;
#if NATIVE
        __asm__("" : : : "memory");
#endif
        stat_player = *(volatile u8 *)(rec + 0);
        stat_group = first_group;
#if NATIVE
        __asm__("" : "=r"(stat_player), "=r"(stat_group) : "0"(stat_player), "1"(stat_group));
#endif
        group_scale *= 8;
        height_addr = stat_player * 4;
#if NATIVE
        __asm__("" : "=r"(group_scale), "=r"(height_addr), "=r"(stat_player), "=r"(stat_group) : "0"(group_scale), "1"(height_addr), "2"(stat_player), "3"(stat_group));
#endif
        stat_index = stat_player * 12;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(stat_group) : "0"(stat_index), "1"(stat_group));
#endif
        group_264 = stat_group * 264;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(group_264) : "0"(stat_index), "1"(group_264));
#endif
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(height_addr), "=r"(stat_index), "=r"(group_scale) : "0"(height_addr), "1"(stat_index), "2"(group_scale));
#endif
        height_addr += group_scale;
        stat_half = *(u16 *)(D_8010C32A + stat_index);
        output_width = 0x30;
#if NATIVE
        __asm__("" : "=r"(stat_half), "=r"(output_width) : "0"(stat_half), "1"(output_width) : "memory");
#endif
        height_byte = D_800EF78A[height_addr];
#if NATIVE
        __asm__("" : "=r"(height_byte), "=r"(stat_half) : "0"(height_byte), "1"(stat_half) : "memory");
#endif
        next_player = *(volatile u8 *)(rec + 0);
#if NATIVE
        __asm__("" : "=r"(next_player), "=r"(stat_half) : "0"(next_player), "1"(stat_half) : "memory");
#endif
        width_byte = D_800C6B54[(stat_half & 0xF) * 2];
#if NATIVE
        __asm__("" : "=r"(width_byte), "=r"(output_width), "=r"(height_byte), "=r"(next_player) : "0"(width_byte), "1"(output_width), "2"(height_byte), "3"(next_player));
#endif
        value = height_byte - 2;
        output_width -= width_byte;
#if NATIVE
        __asm__("" : "=r"(output_width) : "0"(output_width));
#endif
        rec[0x21] = output_width;
#if NATIVE
        __asm__("" : "=r"(value), "=r"(next_player) : "0"(value), "1"(next_player) : "memory");
#endif
        stat_index = next_player * 3;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index) : "memory");
#endif
        next_group = *(volatile u8 *)(rec + 6);
        stat_index *= 4;
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index) : "memory");
#endif
        word_stat = *(volatile u32 *)(D_8010C328 + stat_index);
        next_group = *(volatile u8 *)(rec + 6);
#if NATIVE
        __asm__("" : "=r"(word_stat), "=r"(next_group) : "0"(word_stat), "1"(next_group));
#endif
        color_byte = D_800C6AE4[(word_stat >> 20) & 0xF];
        rec[0x23] = 0x12;
#if NATIVE
        __asm__("" : "=r"(color_byte), "=r"(next_group) : "0"(color_byte), "1"(next_group) : "memory");
#endif
        first_player = *(volatile u8 *)(rec + 0);
        color_byte += 0x35;
        rec[0x22] = color_byte;
#if NATIVE
        __asm__("" : "=r"(first_player), "=r"(next_group) : "0"(first_player), "1"(next_group) : "memory");
#endif
        stat_index = first_player * 12;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group));
#endif
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index));
#endif
        word_stat = *(volatile u32 *)(D_8010C32C + stat_index);
        next_player = *(volatile u8 *)(rec + 0);
        word_stat &= 0xF;
#if NATIVE
        __asm__("" : "=r"(next_player), "=r"(word_stat) : "0"(next_player), "1"(word_stat));
#endif
        stat_index = next_player * 3;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(word_stat) : "0"(stat_index), "1"(word_stat));
#endif
        width_byte = *(volatile u8 *)(D_800C6B68 + word_stat);
        next_group = *(volatile u8 *)(rec + 6);
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group));
#endif
        stat_index *= 4;
        F(rec,s16,0x24) = width_byte;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group) : "memory");
#endif
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index));
#endif
        word_stat = *(volatile u32 *)(D_8010C328 + stat_index);
        next_player = *(volatile u8 *)(rec + 0);
        word_stat = value + ((word_stat >> 12) & 0xF);
        stat_index = next_player << 1;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_player) : "0"(stat_index), "1"(next_player));
#endif
        stat_index += next_player;
#if NATIVE
        __asm__("" : "=r"(word_stat), "=r"(stat_index) : "0"(word_stat), "1"(stat_index) : "memory");
#endif
        next_group = *(volatile u8 *)(rec + 6);
        stat_index *= 4;
        rec[0x28] = word_stat;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group) : "memory");
#endif
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index));
#endif
        nibble = (*(u32 *)(D_8010C328 + stat_index) >> 4) & 0xF;
        switch (nibble) {
        case 0: grade = 0xE6; break;
        case 1: grade = 0xDC; break;
        case 2: grade = 0xD2; break;
        case 3: grade = 0xC8; break;
        case 4: grade = 0xC3; break;
        case 5: grade = 0xBE; break;
        case 6: grade = 0xB9; break;
        case 7: grade = 0xB4; break;
        case 8: grade = 0xAF; break;
        case 9: grade = 0xAA; break;
        }
        stat_player = *(volatile u8 *)(rec + 0);
        next_group = *(volatile u8 *)(rec + 6);
        stat_index = stat_player * 12;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group));
#endif
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index));
#endif
        div_arg = grade & 0xFFFF;
#if NATIVE
        __asm__("" : "=r"(div_arg) : "0"(div_arg));
#endif
        div_stat = *(volatile u32 *)(D_8010C330 + stat_index);
        div_arg += 10;
        quotient = (s32)((((div_stat >> 11) & 0x7F) + 100) << 12) / div_arg;
#if NATIVE
        __asm__("" : "=r"(quotient) : "0"(quotient) : "memory");
#endif
        next_group = *(volatile u8 *)(rec + 6);
        first_player = *(volatile u8 *)(rec + 0);
        F(rec,s32,-0x35E) = quotient;
        F(rec,s32,-0x366) = quotient;
#if NATIVE
        __asm__("" : "=r"(first_player), "=r"(next_group) : "0"(first_player), "1"(next_group) : "memory");
#endif
        stat_index = first_player * 12;
#if NATIVE
        __asm__("" : "=r"(stat_index), "=r"(next_group) : "0"(stat_index), "1"(next_group));
#endif
        group_264 = next_group * 264;
        stat_index += group_264;
#if NATIVE
        __asm__("" : "=r"(stat_index) : "0"(stat_index));
#endif
        stat = *(u32 *)(D_8010C330 + stat_index);
        player_id = *(volatile u8 *)(rec + 0);
        F(rec,s32,-0x362) = (s32)((((stat >> 11) & 0x7F) + 100) << 12) / 180;
        team_id = *(volatile u8 *)(rec + 6);
        index = player_id * 12 + team_id * 264;
        word_stat = *(volatile u32 *)(D_8010C328 + index);
#if NATIVE
        __asm__("" : "=r"(word_stat), "=r"(value) : "0"(word_stat), "1"(value));
#endif
        signed_value = (s16)value;
#if NATIVE
        __asm__("" : "=r"(word_stat), "=r"(signed_value) : "0"(word_stat), "1"(signed_value));
#endif
        final_magnitude = (word_stat >> 28) * 10;
        word_stat = signed_value * 5;
        final_magnitude += word_stat;
#if NATIVE
        __asm__("" : "=r"(final_magnitude) : "0"(final_magnitude));
#endif
        rec[0x27] = final_magnitude;
        if ((u8)final_magnitude >= 101) rec[0x27] = 100;
        flag_team = *(volatile u8 *)(rec + 6);
        flag_player = *(volatile u8 *)(rec + 0);
#if NATIVE
        __asm__("" : "=r"(flag_team), "=r"(flag_player) : "0"(flag_team), "1"(flag_player));
#endif
        flag_index = flag_team * 22;
        flag_index += (u32)base;
        flag_offset = 0x88A5;
#if NATIVE
        __asm__("" : "=r"(flag_index), "=r"(flag_offset), "=r"(flag_player) : "0"(flag_index), "1"(flag_offset), "2"(flag_player));
#endif
        flag_index += flag_offset;
        flag_index += flag_player;
        if (*(u8 *)flag_index < 2) {
            word_stat = 1;
#if NATIVE
            __asm__("" : "=r"(word_stat) : "0"(word_stat));
#endif
            *flag = word_stat;
        } else {
            *flag = 0;
        }
#if NATIVE
        __asm__("" : "=r"(i) : "0"(i) : "memory");
#endif
        i++;
        rec += 1000;
        flag += 1000;
    } while (i < 22);
}
