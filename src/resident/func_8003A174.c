#include "common.h"

/* Partial actor view and the observed native three-word call-site ABI.
 * The recovered callee uses only its first two inputs; the original
 * callers consistently prepare the third. See the reference in the
 * handoff for the two-input behavior and the ABI uncertainty. */

typedef struct {
    u8 unknown0[0x392];
    u8 byte392;
    u8 unknown393[5];
    u8 byte398;
    u8 unknown399[2];
    u8 byte39B;
    u8 unknown39C[8];
    u8 byte3A4;
    u8 unknown3A5[7];
    u8 byte3AC;
} Resident3D99CView;

extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8003D274(u8 *, u32, u32);
extern u32 func_8003D99C(Resident3D99CView *, u32, u32);
extern s32 func_8001E6B8(s32);
extern void func_800AB620(s32);
extern void func_8004B0F0(u8 *, u32, u32, u32);
extern void func_8002B5A4(u8 *, u32);
extern void func_800570F0(u8 *);

void func_8003A174(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 state = record[0x397];
    register u32 angle __asm__("$2");
    register u32 next __asm__("$2");
    register s32 phase;

    switch (state) {
    case 0:
        func_8005BD1C(record);
        angle = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
        phase = 448 - (s32)(angle & 255);
        record[0x3AA] = angle;
        {
            register s32 adjusted=phase;
            register s32 remainder;
            if (phase<0) adjusted=phase+255;
            remainder=adjusted>>8;
            remainder=phase-(remainder*256);
            *(u16 *)(record + 0x26)=remainder*16;
        }
        if (record[0x390] != 0) {
            next = record[0x397] + 1;
            goto store;
        }
        break;
    case 1:
        func_8005BD1C(record);
        angle = func_8005B7CC(record[0x3AB], record[0x3AA], 12);
        phase = 448 - (s32)(angle & 255);
        record[0x3AA] = angle;
        {
            register s32 adjusted=phase;
            register s32 remainder;
            if (phase<0) adjusted=phase+255;
            remainder=adjusted>>8;
            remainder=phase-(remainder*256);
            *(u16 *)(record + 0x26)=remainder*16;
        }
        *(u16 *)(record + 2) = *(u16 *)(record + 2) + *(u16 *)(record + 0x3CA);
        *(u16 *)(record + 4) = *(u16 *)(record + 4) + *(u16 *)(record + 0x3CC);
        *(u16 *)(record + 6) = *(u16 *)(record + 6) + *(u16 *)(record + 0x3CE);
        if (record[0x390] >= 8) {
            if ((u8)func_8003D274(record, 1, 1) != 0) {
                u32 direction = func_8003D99C((Resident3D99CView *)record,
                    (record[0x3AB] + 128U) & 255, 0);
                s32 speed;
                s32 height;
                s32 random;
                u8 *ball;
                if (func_8001E6B8(2) != 0) {
                    speed = func_8001E6B8(8) + 132;
                    height = func_8001E6B8(12) + 2;
                } else {
                    speed = func_8001E6B8(8) + 140;
                    height = func_8001E6B8(4) - 13;
                }
                func_800AB620(0x507);
                func_8004B0F0(record, direction & 255, (u32)speed, (u32)height);
                (*(u8 **)(scratch + 0x2F4))[0x396] = 4;
                random = func_8001E6B8(2);
                *(u16 *)(*(u8 **)(scratch + 0x2F4) + 0x3CA) = random;
                random = func_8001E6B8(3);
                ball = *(u8 **)(scratch + 0x2F4);
                *(u16 *)(ball + 0x3C8) = 9 - random;
                func_8002B5A4(record, 3);
                func_800570F0(record);
            }
            next = record[0x397];
            record[0x3D1] = 3;
            goto increment;
        }
        break;
    case 2:
        func_8005BD1C(record);
        *(u16 *)(record + 2) = *(u16 *)(record + 2) + *(u16 *)(record + 0x3CA);
        *(u16 *)(record + 6) = *(u16 *)(record + 6) + *(u16 *)(record + 0x3CE);
        *(u16 *)(record + 4) = (*(s16 *)(record + 4) * 8) / 10;
        *(u16 *)(record + 0x3CA) = (*(s16 *)(record + 0x3CA) * 9) / 10;
        *(u16 *)(record + 0x3CE) = (*(s16 *)(record + 0x3CE) * 9) / 10;
        if (record[0x390] == 14) {
            next = record[0x397];
            *(u16 *)(record + 4) = 0;
increment:
            next += 1;
store:
            record[0x397] = next;
        }
        break;
    case 3:
        func_8005BD1C(record);
        if (record[0x390] == 46) {
            record[0x396] = 0;
            record[0x397] = 0;
        }
        break;
    }
    return;
}
