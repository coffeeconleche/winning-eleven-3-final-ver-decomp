#include "common.h"

/* Native resident record, packed-player-data and scratchpad access views. */
extern u8 D_8010C330[];
extern void func_8006EC5C(void *);
extern void func_8005BA30(void *, u8, u8);
extern void func_8005BD1C(void *);
extern s32 func_8005B7CC(u8, u8, u8);
extern s32 func_8005B36C(s16, s16, s16, s16);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u8, s32);
extern s32 func_8001E5A4(u8, s32);
extern s32 func_8001E6B8(s32);
extern u8 func_8009462C(void *, u8, s32, s32, s32);
extern void func_80057A14(void *);
extern void func_800954E8(void *);

#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))

void func_8008CDEC(u8 *record)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 direction;
    u8 angle0;
    u8 angle1;
    u8 angle2;
    s32 orientation;
    s32 dx;
    s32 dy;
    u32 distance;
    s32 spread;
    u32 packed;
    s32 difference;
    s32 heading;
    s32 spreadByte;
    s32 commonBase;
    s32 playerOffset;
    s32 teamOffset;
    u8 nextState;

    switch (B(record,0x397)) {
    case 0:
        if (H(scratch,0x31C) < 14 - ((B(record,0x3B9)/10)&255) &&
            B(record,0x38D) != B(scratch,0x2AC)) {
            func_8006EC5C(record);
        } else {
            func_8005BA30(record,116,0);
            angle0 = func_8005B7CC(B(record,0x3AB),B(record,0x3AA),12);
            B(record,0x3AA) = angle0;
            orientation = 448 - angle0;
            H(record,0x26) = (orientation % 256)*16;
            direction = func_8005B36C(H(record,2),H(record,6),H(record,0x3C2),H(record,0x3C6));
            /* Reload after the helper; squares and sum retain their low words. */
            dx = H(record,2)-H(record,0x3C2);
            dy = H(record,6)-H(record,0x3C6);
            distance = func_800B1128((u32)dx*(u32)dx+(u32)dy*(u32)dy);
            if (distance >= 64U) {
                distance -= 64;
                distance /= 5;
                if (distance >= 32U) distance = 32;
                W(record,8) = func_8001E694((u8)direction,distance);
                W(record,0x10) = func_8001E5A4((u8)direction,distance);
                U(record,2) = U(record,2)+W(record,8);
                U(record,6) = U(record,6)+W(record,0x10);
            } else {
                W(record,8) = 0;
                W(record,0x10) = 0;
            }
            nextState = B(record,0x397)+1;
            goto advance;
        }
        break;
    case 1:
        func_8005BD1C(record);
        angle1 = func_8005B7CC(B(record,0x3AB),B(record,0x3AA),12);
        B(record,0x3AA) = angle1;
        orientation = 448 - angle1;
        H(record,0x26) = (orientation % 256)*16;
        U(record,2) = U(record,2)+W(record,8);
        U(record,6) = U(record,6)+W(record,0x10);
        if (B(record,0x390) >= 5U) {
            /* Interpret each wrapped low-word product as native signed32. */
            W(record,8) = (s32)(W(record,8)*9U)/10;
            W(record,0x10) = (s32)(W(record,0x10)*9U)/10;
        }
        if (B(record,0x390)) goto common;
        func_8005BA30(record,44,26);
        B(record,0x3B0) = 0;
        W(record,0x3A0) = 0;
        nextState = B(record,0x397)+1;
advance:
        B(record,0x397) = nextState;
        break;
    case 2:
        func_8005BD1C(record);
        if (B(scratch,0x29A) == 1) {
            direction = func_8005B36C(H(record,2),H(record,6),H(P(scratch,0x2F4),2),H(P(scratch,0x2F4),6));
            angle2 = func_8005B7CC((u8)direction,B(record,0x3AA),12);
            B(record,0x3AA) = angle2;
            orientation = 448 - angle2;
            H(record,0x26) = (orientation % 256)*16;
        }
        if (B(record,0x390) != 46) goto common;
        func_8005BA30(record,1,0);
        B(record,0x396) = 130;
        B(record,0x397) = 0;
        break;
    case 16:
        direction = func_8005B36C(H(record,2),H(record,6),H(scratch,0x44),H(scratch,0x74));
        heading = B(P(scratch,0x2F4),0x3A4);
        difference = (direction-heading)&255;
        if (difference >= 129U) {
            if (((heading-direction)&255) < 64) goto accepted;
        } else if (difference < 64) {
accepted:
            B(record,0x3AC) = ((func_8005B36C(H(P(scratch,0x2F4),2),H(P(scratch,0x2F4),6),H(record,2),H(record,6))-direction)&255) < 129U;
            U(record,0x3C2) = U(scratch,0x40);
            U(record,0x3C4) = U(scratch,0x58);
            U(record,0x3C6) = U(scratch,0x70);
            B(record,0x397) = 0;
            return;
        }
        return;
    }
common:
    playerOffset = B(record,0x392)*12;
    teamOffset = B(record,0x398)*264;
    packed = W(D_8010C330,playerOffset+teamOffset);
    spread = 88;
    /* Extracted stat+100 is100..227; its signed negative product is safe. */
    if ((s16)U(scratch,0x4E) < -(((s32)((packed>>11)&127)+100)*160)/180) spread = 48;
    spreadByte = (u8)spread;
    commonBase = B(record,0x3AA)+128;
    if (B(record,0x3AC)) spread = commonBase-spreadByte;
    else spread = commonBase+spreadByte;
    if (func_8009462C(record,12,(u8)spread,0,func_8001E6B8(8)+16)) func_80057A14(record);
    func_800954E8(record);
}
