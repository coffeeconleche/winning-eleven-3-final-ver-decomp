#include "common.h"
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *, u32);
extern s32 func_8001E6B8(s32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_80095090(u8 *), func_80094FF4(u8 *), func_8005778C(void *), func_800954E8(u8 *);

/* Phase 0x88; helper calls may update the record and scratch reference. */
void func_8008EFA4(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    register u8 heading __asm__("$2"); s32 frame;
    s32 turn;
    switch (record[0x397]) {
    case 0: {
        func_8005BA30(record, 0x60, 0);
        heading = func_8005B7CC(record[0x3AB], record[0x3AA], 0x40);
        turn = 0x1C0 - (heading & 255);
        record[0x3AA] = heading;
        *(u16 *)(record + 0x26) = (turn % 256) * 16;
        *(u16 *)(record + 2) += *(u32 *)(record + 8);
        *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
        record[0x397]++;
        return;
    }
    case 1: {
        if (record[0x390] == 20) {
            record[0x3B0]++;
            if (record[0x3B0] < 16) return;
        }
        func_8005BD1C(record);
        frame = record[0x390];
        if (frame == 0) goto tail_with_frame;
        if (frame < 6) goto move_frame;
        if (frame == 6) goto six_frame;
        goto common_tail;
move_frame: {
            heading = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
            turn = 0x1C0 - (heading & 255);
            record[0x3AA] = heading;
            *(u16 *)(record + 0x26) = (turn % 256) * 16;
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            goto common_tail;
        }
six_frame: {
            heading = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
            turn = 0x1C0 - (heading & 255);
            record[0x3AA] = heading;
            *(u16 *)(record + 0x26) = (turn % 256) * 16;
            *(u16 *)(record + 2) += *(u32 *)(record + 8);
            *(u16 *)(record + 6) += *(u32 *)(record + 0x10);
            if (func_80094EEC(record, 0x100)) {
                if (*(u32 *)(*(u8 **)(scratch + 0x2F4) + 0x3A0) > 0x7800 && *(s16 *)(scratch + 0x31C) < 45) {
                    if (func_8001E6B8(3)) {
                        *(u16 *)(record + 0x3CC) = 35;
                        goto action;
                    }
                    { s32 choice = func_8001E6B8(6);
                      func_8004B0F0(record, record[0x3AA], (u32)choice + 28U, 1); }
                    func_80095090(record);
                    *((u8 *)((u32)scratch + (u32)record[0x398]) + 0x2CF) = 0;
                    *(u32 *)(scratch + 0x2B0) = 0;
                } else {
                    if (*(s16 *)(scratch + 0x31C) < 29) *(u16 *)(record + 0x3CC) = 35;
action:
                    func_80094FF4(record);
                    func_8005778C(record);
                }
            }
        }
    }
    }
common_tail:
    frame = record[0x390];
tail_with_frame:
    if ((s32)frame == *(s16 *)(record + 0x3CC)) {
        if (frame == 35) func_8005BA30(record, 0x5D, 4);
        record[0x396] = 0x85;
        record[0x397] = 0;
    }
    if (scratch[0x2A9] && *((u8 *)((u32)scratch + (u32)record[0x398]) + 0x2CF) == 1) {
        record[0x396] = 0x82;
        record[0x397] = 0;
    }
    func_800954E8(record);
}
