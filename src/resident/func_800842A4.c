#include "common.h"
extern s32 func_8001E6B8(s32);
extern u32 func_800489A8(void);
extern void func_80049A94(u8 *,u32,u32,s32,s32);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern void func_8004B278(void);
extern void func_800512B8(u8 *,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005BD1C(u8 *);
extern void func_8005C7EC(u8 *);
extern void func_80076D44(void);
extern void func_80079BA0(u8 *);
extern void func_800AB620(s32);
extern s32 D_800E7658;

/* Partial aligned access views of existing record/scratch storage only.
 * No complete layouts, selector limits or pointer non-aliasing are assumed.
 * The caller ignores the final helper's result residue; this is a void view.
 * Counters and indexed button masks retain their native unsigned widths.
 * Random results use signed remainder, not an assumed nonnegative domain;
 * additions destined for helper words wrap modulo 2^32 explicitly. */
void func_800842A4(u8 *record) {
    u8 *scratch = (u8 *)0x1F800000;
    s32 amount;
    /* Allocation aid for the actual captured unsigned halfword mask. */
    register u32 mask __asm__("a0");
    u32 distance;
    u8 state;
    u8 *point;
    u8 *buttons;

    state = record[0x397];
    switch (state) {
    case 0:
        *(u32 *)(record+0x3A0) = 0;
        if (record[0x38D] == scratch[0x2AC] && *(s32 *)(scratch+0x2B0) == 4 && func_8001E6B8(2) != 0) {
            func_8005BA30(record,0x38,0);
            record[0x396] = 0x2C;
            record[0x397] = 1;
        } else if (record[0x38D] == scratch[0x2AE]) {
            if (*(u16 *)(record+0x38E) != 1) {
                func_8005BA30(record,1,func_8001E6B8(0x15)&0xFF);
            }
            func_8005BD1C(record);
            if (scratch[0x29A] == 1) {
                record[0x396] = 1;
                record[0x397] = 0;
            }
        } else {
            if (scratch[0x29B] == 0) {
                if (*(u16 *)(record+0x38E) != 1) {
                    func_8005BA30(record,1,func_8001E6B8(0x15)&0xFF);
                }
                func_8005BD1C(record);
                record[0x3AA] = func_8005B7CC(func_8005B36C(*(s16 *)(record+2),*(s16 *)(record+6),*(s16 *)(*(u8 **)(scratch+0x2F4)+2),*(s16 *)(*(u8 **)(scratch+0x2F4)+6))&0xFF,record[0x3AA],0x10);
                distance = *(u32 *)(record+0x3A0);
                if (distance < 0x13U) {
                    *(u32 *)(record+0x3A0) = 0;
                } else {
                    *(u32 *)(record+0x3A0) = distance - 0x12;
                }
            } else {
                record[0x396] = 1;
                record[0x397] = 0;
            }
            func_8005B908(record);
        }
        break;
    case 1:
        func_800512B8(record,4);
        if (D_800E7658 < 0x10) {
            *(u16 *)(scratch+0x294) = 0;
        } else {
            *(u16 *)(scratch+0x294) += 1;
            func_8005C7EC(record);
            if (*(u16 *)(record+0x3D4)&0x8000) {
                point = *(u8 **)(scratch+0x2F4);
                point[0x3A4] += 1;
            }
            if (*(u16 *)(record+0x3D4)&0x2000) {
                point = *(u8 **)(scratch+0x2F4);
                point[0x3A4] -= 1;
            }
            (*(u8 **)(scratch+0x2F4))[0x3A4] = func_8005B7CC((*(u8 **)(scratch+0x2F4))[0x3A4],record[0x3AB],0x10);
            if (record[0x39A] != 0 && *(u16 *)(scratch+0x294) >= 0x1FU) {
                if (func_8001E6B8(2) != 0) {
                    *(u16 *)(record+0x3D6) = *(u16 *)(scratch + record[0x398]*2+0x16);
                } else {
                    *(u16 *)(record+0x3D6) = *(u16 *)(scratch + record[0x398]*2+0x1A);
                }
            }
            buttons = (u8 *)(record[0x398]*2+(u32)scratch);
            mask = *(u16 *)(record+0x3D6);
            if (*(u16 *)(buttons+0x1A) & mask) {
                scratch[0x309] = 2;
                scratch[0x2C0] = 1;
                func_8005BA30(record,0xF,0);
                record[0x397] += 1;
            } else if (*(u16 *)(buttons+0x16) & mask) {
                *(u16 *)(record+0x3C4) = 0;
                *(u8 *)((u32)scratch+record[0x398]+0x2CF) = 0;
                *(u32 *)(scratch+0x2B0) = 1;
                record[0x396] = 0x30;
                record[0x397] = 2;
            }
        }
        break;
    case 2:
        func_8005BD1C(record);
        func_80079BA0(record);
        if (record[0x390] == 0x1A) {
            amount = (u32)func_8001E6B8(0x18)+0xB4;
            func_8004B0F0(record,(*(u8 **)(scratch+0x2F4))[0x3A4],amount,(u32)func_8001E6B8(4)+0x24);
            *(u16 *)(*(u8 **)(scratch+0x2F4)+0x3BC) = 1;
            func_800AB620(0x507);
            *(u32 *)(scratch+0x2B0) = 7;
            func_8004B278();
            *(s16 *)(scratch+0xF2) = -0x200;
            func_800489A8();
            func_80049A94(record,1,1,*(s16 *)(scratch+0xF8),*(s16 *)(scratch+0xFC));
            func_80076D44();
            scratch[0x2F2] = 1;
            *(u16 *)(record+0x3C6) = 0;
            record[0x396] = 4;
            record[0x397] = 4;
            record[0x3AB] = record[0x3AA];
        }
        break;
    }
    func_8005B908(record);
}
