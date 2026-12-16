#include "common.h"

extern s32 func_8004FBC4(u32);
extern void func_800B53D8(u32), func_8001F53C(void), func_8004FD14(u32);
extern void func_8001D14C(u32, u32, u32, u32, s32, u32, u32, u32, u32, u32);
extern void func_80081DEC(void), func_800171DC(void);

extern u8 D_8010A322, D_8010A369, D_8010A368, D_8010A400, D_800FB5AB, D_800FB5AA;
extern u8 D_800E7660[], D_800FF748[], D_8010A5D8[];
extern u16 D_8010A5A2;
extern u32 reset_word __asm__("0x1F80032C");
extern u16 counts __asm__("0x1F800334");
extern u8 reset_flag __asm__("0x1F8002C2");
extern u8 reset_status __asm__("0x1F8002A1");

void func_80081C30(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u16 count_word;
    s32 group;

    if (!func_8004FBC4(0))
        return;
    reset_word = 0x400;
    func_800B53D8(0x400);
    count_word = counts;
    D_8010A322 = 0;
    D_8010A369 = 0;
    D_8010A368 = 0;
    reset_flag = 0;
    reset_status = 0;
    /* Two count bytes select mappings for two eleven-entry ID lists. */
    group = 0;
    if (count_word) {
        s32 team_offset = 0x8E9C;
        u8 *to = D_800E7660;
        register u8 *group_count __asm__("$9") = (u8 *)0x1F800000;
        register u8 *team __asm__("$10") = D_800FF748;
        u8 *from = D_8010A5D8;
        s32 to_offset = 0;
        do {
            s32 i;
            register s32 limit __asm__("$2") = group_count[0x334];
            /* Keep the signed comparison ahead of the two cursor copies. */
            __asm__("" : "=r"(limit) : "0"(limit));
            i = 0;
            if (i < limit) {
                register s32 table_offset __asm__("$12") = to_offset;
                u8 *lookup = from;
                do {
                    register u8 *key __asm__("$8") = lookup + i;
                    u32 table_base = (u32)table_offset + (u32)to;
                    u8 *new_id = (u8 *)(table_base + (u32)i);
                    u8 *player_id = team + team_offset;
                    u8 *end = player_id + 11;

                    do {
                        if (*key == *player_id)
                            *player_id = *new_id;
                        player_id++;
                    } while ((s32)player_id < (s32)end);
                    i++;
                } while (i < group_count[0x334]);
            }
            group_count++;
            team += 22;
            from += 3;
            group++;
            to_offset += 3;
        } while (group < 2);
    }
    func_8001F53C();
    func_8004FD14(1);
    func_8001D14C(0x17, 0x41, 0x35, (u32)-0x26F0, -0x800, 0x48, 0xE0C, 0x1000, 0xE0C, 1);
    D_8010A400 = 0;
    func_80081DEC();
    scratch[0x1EC] = 0;
    scratch[0x1E8] = 0;
    scratch[0x2CE] = 1;
    D_8010A5A2 = 0;
    D_800FB5AB = 0;
    D_800FB5AA = 0;
    scratch[0x2E7] = 0;
    func_800171DC();
}
