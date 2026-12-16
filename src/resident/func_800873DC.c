#include "common.h"

/* Access view of existing external storage, not a locally allocated object. */
typedef struct EntryView { u8 prefix[0x88FD]; u8 first; u8 second; u8 timer; } EntryView;
extern u8 D_800F0FFA[];
extern u8 D_800FF748[];
extern u8 *func_8001D004(u16 selector);
extern s32 func_8006FA84(u32 selector, u32 value);

#define COUNT(t) (*(u16 *)(D_800F0FFA + (u8)(t) * 18))
#define ENTRY(i) ((EntryView *)(base + (row + (u8)(i) * 3)))

void func_800873DC(u32 arg0, u32 arg1) {
    u32 index;
    u32 team = arg0;
    register u8 *base __asm__("$22");
    u32 absent;
    u32 row;
    u32 page;
    u32 team8;
    u32 initial_count;
    u32 tail_count;
    u32 loop_count;
    register u32 item __asm__("$19");
    s32 start;
    register u32 loop_current __asm__("$4");
    u32 id_byte;
    u32 id94;
    u32 id96;
    u8 *gfx;
    u8 *p;
    u32 timer;
    u32 hundreds;
    u32 lower100;
    u32 tens;
    u32 ones;
    u32 tens_low;
    u32 ones_low;

    base = D_800FF748;
    initial_count = COUNT(team);
    if (!initial_count) {
        func_8006FA84((u8)team + 9, 0);
        func_8006FA84((u8)team + 11, 0);
        func_8006FA84((u8)team + 14, 0);
    } else {
        index = arg1;
        item = 0;
        /* Persistent start and transient loop-current views have real consumers:
         * the bounds/displacements and every loop test, respectively. */
        start = (u8)index;

        loop_current = start; __asm__("" : : "r"(loop_current));
        /* These byte snapshots feed count/entry addressing and real selectors.
         * Input captures retain their established zero-extension range. */
        team8 = (u8)team;
        __asm__("" : : "r"(team8));
        __asm__("" : "=r"(team) : "0"(team));
        id_byte = (u8)team;
        id94 = id_byte + 0x94;
        __asm__("" : : "r"(id94));
        row = team8 * 96;
        absent = 255;
        __asm__("" : "=r"(absent) : "0"(absent));
        page = team8 << 7;
        __asm__("" : "=r"(page) : "0"(page));
        id96 = id_byte + 0x96;
        /* A condition-local count web lets GCC duplicate the initial test.
         * Keep this a comma expression, not a scoped statement expression. */
        while ((loop_count = (*(u16 *)(D_800F0FFA + team8 * 18U))), (s32)loop_current < (s32)(loop_count < 5 ? start + loop_count : start + 5)) {
            {
            register u8 *gfx __asm__("$6") = ({ u16 selector = (u16)id94; __asm__("" : : "r"(selector)); func_8001D004(selector); });
            u32 current = (u8)index;
            u32 entry_offset = current * 3 + row;
            EntryView *entry = (EntryView *)(base + entry_offset);
            if (entry->first == absent) {
                gfx[(u8)item * 24 + 0x1C] = 240;
                gfx[(u8)item * 24 + 0x27] = 128;
                gfx[(u8)item * 24 + 0x1B] = 0;
                gfx[(u8)item * 24 + 0x28] = 208;
            } else {
                gfx[(u8)item * 24 + 0x1B] = ((u32)entry->first / 11U) * 64 + page;
                {
                    u32 remainder = entry->first % 11U;
                    u32 low = (u8)remainder;
                    gfx[(u8)item * 24 + 0x1C] = low << 4;
                }
                if (entry->second != absent) {
                    gfx[(u8)item * 24 + 0x27] = ((u32)entry->second / 11U) * 64 + page;
                    {
                        u32 remainder = entry->second % 11U;
                        u32 low = (u8)remainder;
                        gfx[(u8)item * 24 + 0x28] = low << 4;
                    }
                } else {
                    gfx[(u8)item * 24 + 0x27] = 128;
                    gfx[(u8)item * 24 + 0x28] = 208;
                }
            }
            }
            {
                u32 timer_check;
                {
                    u32 timer_current = (u8)index;
                    u32 timer_offset = timer_current * 3 + row;
                    timer_check = (u32)(base + timer_offset);

                    timer_check = ((EntryView *)timer_check)->timer;
                }
                if (timer_check == 45 || timer_check == 90 || timer_check == 105 || timer_check == 120) {
                    register u32 timer_current __asm__("$2") = (u8)index;
                    u32 timer_offset = ({ __asm__("" : "=r"(timer_current) : "0"(timer_current)); timer_current * 3 + row; });
                    EntryView *timer_entry = (EntryView *)(base + timer_offset);
                    timer_entry->timer--;
                }
            }
            gfx = ({ u16 selector = (u16)id96; __asm__("" : : "r"(selector)); func_8001D004(selector); });
            timer = ENTRY(index)->timer;
            hundreds = (u8)(timer / 100U);
            ones = timer - timer / 10U * 10U;
            lower100 = (u8)(timer % 100U);
            tens = lower100 / 10U;
            if (!hundreds) {
                ((u8 *)((((u32)(u8)index - (u32)start) * 48) + (u32)gfx))[0xA] = 0x5B;
            } else {
                ((u8 *)((((u32)(u8)index - (u32)start) * 48) + (u32)gfx))[0xA] = 0x9C;
                ((u8 *)((((u32)(u8)index - (u32)start) * 48) + (u32)gfx))[3] = hundreds << 3;
            }
            p = (u8 *)((((u32)(u8)index - (u32)start) * 48) + (u32)gfx);
            index++;
            item++;
            tens_low = (u8)tens;
            p[0xF] = tens_low << 3;
            ones_low = (u8)ones;
            p[0x1B] = ones_low << 3;
            /* Every body path refreshes the value used by the next test. */
            loop_current = (u8)index;
        }
        tail_count = COUNT(team);
        if (tail_count) {
            row = tail_count < 5 ? tail_count * 2 - 1 : 9;
            gfx = func_8001D004((u8)team + 0x94);
            gfx[(u8)row * 12 + 0x18] = 255;
            tail_count = COUNT(team);
            row = tail_count < 5 ? tail_count * 4 - 1 : 19;
            gfx = func_8001D004((u8)team + 0x9C);
            gfx[(u8)row * 12] = 255;
            tail_count = COUNT(team);
            row = tail_count < 5 ? tail_count * 4 - 1 : 19;
            gfx = func_8001D004((u8)team + 0x96);
            gfx[(u8)row * 12] = 255;
        }
    }
}
