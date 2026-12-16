#include "common.h"

extern u8 D_801D1AAC[],D_801D1ABC[],D_801D1A98[],D_801D1A99[],D_801D1AA4[],D_801D1AB4[],D_801D1AC4[];
/* The halfword fields use an eight-byte record stride. */
extern s16 D_801D1A68[],D_801D1A6A[],D_801D1A6C[],D_801D1A6E[];
extern u8 D_800FF748[],D_8010A320,D_801D92DB,D_801D8FA0,D_801DAE50;
extern u16 D_800AD638,D_8010A5A4;
extern u8 *D_8011D5F4[];
extern void func_8006FCFC(u32), func_800AB620(s32);
extern u32 func_8006EC80(u32);
/* Caller-word ABI views preserve the observed argument registers and stack. */
extern void func_801940EC(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_801942E0(s32,void*,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_80193FB4(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);

u32 func_8018ECB0(u32 input) {
    u32 center;
    s16 first;
    u8 key;
    u8 color;
    s16 second;
    u8 blocked;
    u32 index = (u8)input;
    register u32 twice = index*2;
    s32 width,x;
    register s32 y;
    register s32 height;
    register u32 count;
    s32 step;
    register u8 *base __asm__("$20");
    register u32 mode __asm__("$3");
    u8 rawKey;
    u32 value;
    u32 newState;
    /* Capture both signed bytes before any helper call. */
    {
        register u32 firstCapture = D_801D1AAC[index];
        u32 secondCapture;
        secondCapture = D_801D1ABC[index];
        first = (s8)firstCapture;
        second = (s8)secondCapture;
    }
    width = D_801D1A6E[index*4];
    x = D_801D1A6A[index*4];
    center = x+((u32)width>>1);
    rawKey = D_801D1A98[twice];
    y = D_801D1A68[index*4];
    height = D_801D1A6C[index*4];
    count = D_801D1AA4[index];

    key = rawKey;
    color = D_801D1A99[twice];
    step = 24;
    blocked = D_801D1AC4[index];
    func_8006FCFC(54);
    base = D_800FF748;
    if (index==5) step = 22;
    /* The state is read after the callback. */
    mode = D_8010A320;
    switch ((u8)mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        {
            register u32 left __asm__("$7");
            register u32 part __asm__("$2")=(u32)width>>4;
            mode++;
            left = part*mode;
            mode = ((u32)width>>3)*mode;
            func_801940EC(2, 0, y, center-left,
                height, mode, 0, 48,
                128, 1, 1);
        }
        value = base[0xABD8];
        D_800AD638 = 0;
        value++;
        goto advance;
    case 8:
        func_801940EC(2, 0, y, x,
            height, width, 0, 48,
            128, 0, 1);
        func_801942E0(0, D_8011D5F4[key], *(s8 *)&D_801D1AB4[(u8)input], second,
            180, 3, 1, 0,
            0, color, 0, 1);
        func_80193FB4(3, 0x3076, 0, 0,
            first+step*D_800AD638, 24, 0, 4096,
            4096, 0, 0, 128,
            128, 128, 0, 0,
            1);
        value = base[0xABD8]+1;
        goto advance;
    case 9:
        D_8010A5A4 = func_8006EC80(0);
        if (D_8010A5A4==0x1000 || D_8010A5A4==0x4000) {
            u32 position,next;
            register u32 last;
            func_800AB620(0x50D);
            position = D_800AD638;
            last = count-1;
            /* The sound callback can change the stored button state. */
            switch (D_8010A5A4) {
            case 0x4000:
                next = 0;
                if (position!=last) next = position+1;
                position = next;
                break;
            case 0x1000:
                next = position-1;
                if (position==0) next = last;
                position = next;
                break;
            }
            D_800AD638 = position;
        }
        if (D_8010A5A4==32) {
            func_800AB620(0x528);
            value = base[0xABD8];
            newState = 2;
            goto selected;
        } else if (D_8010A5A4==64) {
            if (blocked) return 0;
            func_800AB620(0x529);
            value = base[0xABD8];
            newState = 1;
selected:
            D_801DAE50 = newState;
            value++;
advance:
            base[0xABD8] = value;
            return 0;
        }
        func_80193FB4(3, 0x3076, 0, 0,
            first+step*D_800AD638, 24, 0, 4096,
            4096, 0, 0, 128,
            128, 128, 0, 0,
            1);
        return 0;
    case 10:
        base[0x5E3C] = 0;
        if (!((u8)input<2 || (u8)(input-3)<2)) {
            D_801D92DB = 0;
            D_801D8FA0 = 0;
        }
        value = D_801DAE50;
        base[0xABD8] = 0;
        return value;
    default:
        return 0;
    }
}
