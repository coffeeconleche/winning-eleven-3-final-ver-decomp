#include "common.h"

/* Partial guest record/scratch views, not complete historical object types.
 * Numeric scalar naming aliases the actual scratch halfword without storage.
 * Register constraints observe only initialized values used by real helpers. */

extern u8 D_800E6CB9;
extern s16 timerCoordinate __asm__("0x1F8000FC");
extern s16 func_8005A76C(s32, s32, s16);
extern s16 func_8005A7E4(s32, s32, s32);
extern s16 func_8006B7F4(u8 *);
extern void func_800A1484(u8 *, u8 *, u8 *, u32);
extern s32 func_800652EC(u8 *, u32);

#define U(o) scratch[(o)/2]
#define S(o) (*(s16 *)((u8 *)scratch+(o)))
#define B(o) (((u8 *)scratch)[o])
#define BALL (*(u8 **)((u8 *)scratch+0x2F4))
#define H(p,o) (*(s16 *)((p)+(o)))

void func_8006BDE4(u8 *record)
{
    u16 *scratch=(u16 *)0x1F800000;
    s16 direction;
    s32 weight;
    s32 coordinate;
    s32 magnitude;
    u16 target;
    s32 clamp;
    u8 *timer=&D_800E6CB9;
    u8 countdown;
    register u8 *selectRecord __asm__("$4");
    register u8 *selectX __asm__("$5");
    register u8 *selectZ __asm__("$6");
    register u32 selectDistance __asm__("$7");

    countdown=*timer;
    if (countdown != 0) {
        register u32 remaining __asm__("$2")=countdown-1;
        s32 second=0;
        s32 first=timerCoordinate;
        s16 blendWeight=6;
        *timer=remaining;
        timerCoordinate=func_8005A76C(first,second,blendWeight);
    }
    direction=-1;
    if (record[0x399]==0) direction=1;
    U(0xF8)=func_8006B7F4(record);
    switch (B(0x30B)) {
    case 0:
        break;
    case 1:
        weight=15;
        goto blend;
    case 2:
        weight=20;
blend:
        U(0xFC)=func_8005A7E4((s16)U(0xFC),H(BALL,6),weight);
        break;
    case 3:
        U(0xFC)=func_8005A7E4((s16)U(0xFC),H(BALL,6),30);
        func_800A1484(record,(u8 *)scratch+0xF8,(u8 *)scratch+0xFC,0xA00);
        coordinate=(s16)U(0xF8);
        magnitude=__builtin_abs(coordinate);
        if (magnitude>=0x23E3) {
            clamp=0x23E2;
            if (coordinate<0) clamp=-0x23E2;
            U(0xF8)=clamp;
        }
        if (record[0x3E1]==0) {
            target=U(0x2B8);
            if ((s16)target!=0x7FFF) {
                U(0xF8)=target-direction*0x500;
                U(0xFC)=((s16)U(0xFC)+S(0x2BA)*2)/3;
            }
        }
        break;
    case 4:
        if (B(0x328)<2U) U(0xFC)=func_8005A76C((s16)U(0xFC),0,5);
        else U(0xFC)=func_8005A76C((s16)U(0xFC),0,4);
        selectRecord=record;
        selectX=(u8 *)scratch+0xF8;
        selectZ=(u8 *)scratch+0xFC;
        selectDistance=0x1000;

        {
            s32 ballCoordinate=H(BALL,2);
            U(0xF8)=((s16)U(0xF8)+(ballCoordinate-direction*0x200))/2;
        }
        goto selectAndClamp;
    case 5:
        U(0xF8)=*(u16 *)(BALL+2)-direction*0x500;
        if (B(0x328)<2U) U(0xFC)=func_8005A76C((s16)U(0xFC),0,5);
        else U(0xFC)=func_8005A76C((s16)U(0xFC),0,4);
        selectRecord=record;
        selectX=(u8 *)scratch+0xF8;
        selectZ=(u8 *)scratch+0xFC;
        selectDistance=0x1000;
selectAndClamp:
        func_800A1484(selectRecord,selectX,selectZ,selectDistance);
        coordinate=(s16)U(0xF8);
        magnitude=__builtin_abs(coordinate);
        if (magnitude>=0x2C09) {
            clamp=0x2C08;
            if (coordinate<0) clamp=-0x2C08;
            U(0xF8)=clamp;
        }
        break;
    }
    coordinate=(s16)U(0xFC);
    magnitude=__builtin_abs(coordinate);
    if (magnitude<0x8B6) {
        clamp=0x8B6;
        if (coordinate<0) clamp=-0x8B6;
        U(0xFC)=clamp;
    }
    if (record[0x3E1]==0 && B(0x30B)<3U) {
        if (func_800652EC(record,0x840)==0) record[0x3DA]=0;
        if ((u8)(record[0x3DA]%10U)<6U) {
            U(0xFC)=func_8005A7E4((s16)U(0xFC),H(BALL,6),20);
        }
    }
    if ((B(0x30B)&0xFF)!=4 && B(0xB)!=0) {
        U(0xFC)=func_8005A76C((s16)U(0xFC),H(BALL,6),3);
    }
}
