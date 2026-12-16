#include "types.h"

typedef struct { u32 words[8]; } Resident975A0Words;
extern u8 D_800FF748[];
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern void func_80051A84(u32 *);
extern u8 *scratch2F4 __asm__("0x1F8002F4");

void func_800975A0(void)
{
    u8 *records = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record;
    register u8 *p1;
    register u8 *p2;
    register u8 *p3 __asm__("$5");
    register u8 *p4;
    register u8 *p5 __asm__("$5");
    u32 component, position;
    register u32 z1;
    register u32 z2;
    s32 component2, component3;
    s32 xNear, xFar, xDefault, xSelected;
    register u32 phase;
    register s32 amplitude __asm__("$5");

    if (*(u8 *)0x1F8002F2 == 3) {
        *(u8 *)0x1F8002F0 = 255;
        return;
    }
    record = records + (u8)(*(u8 *)0x1F8002AD % 24U) * 1000;
    switch (*(u8 *)0x1F800309) {
    case 1:
        if (*(s16 *)(record + 0x3C8) != 0) {
            component = func_8001E694(scratch2F4[0x3A4], 0x800);
            p1 = scratch2F4;
            xNear = *(s16 *)(p1 + 2);
            *(u32 *)0x1F800200 = (u32)-0x1C0;
            *(u32 *)0x1F8001FC = (u32)xNear - component;
            component = func_8001E5A4(p1[0x3A4], 0x800);
            p2 = scratch2F4;
            z1 = (u32)*(s16 *)(p2 + 6) - component;
            *(u32 *)0x1F800204 = z1;
            component2 = func_8001E694(p2[0x3A4], 0x2400);
            p3 = scratch2F4;
            xFar = *(s16 *)(p3 + 2);
            *(u32 *)0x1F8001F4 = (u32)-0x600;
            *(u32 *)0x1F8001F0 = (u32)xFar - (u32)component2;
            phase = p3[0x3A4];
            amplitude = 0x2400;
            goto finish_phase;
        } else {
            p4 = scratch2F4;
            xDefault = *(s16 *)(p4 + 2);
            *(u32 *)0x1F800200 = (u32)-0x1C0;
            *(u32 *)0x1F8001FC = xDefault;
            *(u32 *)0x1F800204 = *(s16 *)(p4 + 6);
            component3 = func_8001E694(p4[0x3A4], 0x1C00);
            p5 = scratch2F4;
            xSelected = *(s16 *)(p5 + 2);
            *(u32 *)0x1F8001F4 = (u32)-0x500;
            *(u32 *)0x1F8001F0 = (u32)xSelected - (u32)component3;
            phase = p5[0x3A4];
            amplitude = 0x1C00;
finish_phase:
        component = func_8001E5A4(phase, amplitude);
        z2 = (u32)*(s16 *)(scratch2F4 + 6) - component;
        *(u32 *)0x1F8001F8 = z2;
        }
        break;
    case 2:
        if (*(s16 *)(record + 0x3C8) != 0) {
            position = *(s16 *)(record + 2);
            *(u32 *)0x1F800200 = (u32)-0x100;
            *(u32 *)0x1F8001FC = position;
            *(u32 *)0x1F800204 = *(s16 *)(record + 6);
            position = *(s16 *)(record + 2);
            *(u32 *)0x1F8001F4 = (u32)-0x700;
            *(u32 *)0x1F8001F0 = position;
            *(u32 *)0x1F8001F8 = *(s16 *)(record + 6) - 0x2000;
            break;
        }
    case 3:
        scratch[0x2F2] = 3;
        func_80051A84((u32 *)(scratch + 0x1F0));
        break;
    }
    *(Resident975A0Words *)(scratch + 0x210) = *(Resident975A0Words *)(scratch + 0x1F0);
}
