#include "common.h"

extern u8 D_8010C32F[];
extern void func_8006EC5C(void *);
extern void func_8005C2AC(u8 *,u8,u8,u8,u8);
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32);
extern void func_80094474(s32 *,s32,s32);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005B7CC(u32,u32,u32),func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *,u32);
extern void func_80095E8C(u8 *),func_800954E8(u8 *);
extern s32 func_8001E6B8(s32),func_80095F40(void);
extern s32 func_8009462C(u8 *,u32,u32,s32,s32);

#define B(o) (record[(o)])
#define H(o) (*(s16 *)(record+(o)))
#define U(o) (*(u16 *)(record+(o)))
#define W(o) (*(u32 *)(record+(o)))
#define I(o) (*(s32 *)(record+(o)))
#define S(o) (*(s16 *)(scratch+(o)))
#define P (*(u8 **)(scratch+0x2F4))
static __inline__ s32 nibbleHalf(u8 packed)
{
    s32 nibble=packed&15;
    return nibble>>1;
}
#define NIBBLE nibbleHalf(D_8010C32F[B(0x398)*264+B(0x392)*12])

/*
 * Native-domain view: record, scratch/current pointers, packed bytes and the
 * reached helpers' memory must be valid; byte selectors need not be binary.
 * Coordinate updates and damping products wrap as u32 before narrowing or
 * conversion to s32. The case9 right shift is arithmetic, not C division.
 *
 * Reached helper traps are not replaced with guards/defaults. In particular,
 * 95F40 -> 5C7A0 -> 1E6B8 can narrow its signed bound to -1: a reached wrapped
 * RNG dividend must then differ from INT_MIN. In each reached 4BC20 ground
 * DIVU through 95E8C/9462C simulation, scratch word B8+1 must be nonzero.
 * The initial multiple-of-736 vertical velocity does not prove this for later
 * simulation steps. Imported callbacks keep their own native prerequisites.
 */
void func_80092578(u8 *record)
{
    u8 *scratch=(u8 *)0x1F800000;
    u32 angle;
    u32 speed;
    u32 cap;
    s32 lift;
    u32 count;
    register s32 adjustment __asm__("$4");

    switch (B(0x397)) {
    case 0: {
        if (S(0x31C)<22-(s32)(u8)(B(0x3B9)/10u)) {
            if (B(0x3D0)) {
                u32 separation;
                u32 current;
                func_8006EC5C(record);
                if (S(0x31C)!=1) return;
                angle=func_8005B36C(H(2),H(6),H(0x3C2),H(0x3C6));
                current=P[0x3A4];
                separation=(u8)(angle-current);
                if (separation>128u) {
                    s32 reverse=(u8)(current-angle);
                    if (reverse>=64) goto bail;
                } else if ((s32)separation>=64) goto bail;
                goto setup;
            bail:
                B(0x396)=150;
                B(0x397)=0;
                return;
            }
        }
    setup:
        func_8005C2AC(record,99,9,B(0x3AB),B(0x3AC));
        {
            s32 dx=H(0x3C2)-S(0xF0);
            s32 dz=H(0x3C6)-S(0xF4);
            speed=func_800B1128((u32)dx*(u32)dx+(u32)dz*(u32)dz)/10u;
        }
        if (W(0x3A0)>=48u) cap=NIBBLE+42;
        else cap=NIBBLE+36;
        if (cap<speed) speed=cap;
        angle=func_8005B36C(S(0xF0),S(0xF4),H(0x3C2),H(0x3C6));
        B(0x3A4)=angle;
        W(8)=func_8001E694((u8)angle,(s32)speed);
        I(12)=(H(0x3C4)-S(0xF2))/5;
        func_80094474((s32 *)(record+12),255,-26-NIBBLE);
        W(16)=func_8001E5A4((u8)angle,(s32)speed);
        func_8005BA30(record,99,0);
        {
            u32 turned=func_8005B7CC(B(0x3AB),B(0x3AA),64);
            s32 rotation=448-(s32)(u8)turned;
            B(0x3AA)=turned;
            {
                s32 remainder=rotation%256;
                u32 state,dx;
                state=B(0x397);
                dx=W(8);
                U(0x26)=remainder*16;
                {
                    u32 x=U(2);
                    u32 dz=W(16);
                    u32 z=U(6);
                    U(4)=0;
                    state=state+1;
                    U(2)=x+dx;
                    U(6)=z+dz;
                    B(0x397)=state;
                }
            }
        }
        break;
    }
    case 1: {
        func_8005BD1C(record);
        switch (B(0x390)) {
        case 5: case 6: case 7: case 8:
            U(4)=U(4)+W(12);
        case 1: case 2: case 3: case 4:
            {
                u32 turned=func_8005B7CC(B(0x3AB),B(0x3AA),12);
                s32 rotation=448-(s32)(u8)turned;
                B(0x3AA)=turned;
                {
                    s32 orientation=(rotation%256)*16;
                    u32 dx=W(8);
                    U(0x26)=orientation;
                    {
                        u32 x=U(2);
                        u32 dz=W(16);
                        u32 z=U(6);
                        U(2)=x+dx;
                        U(6)=z+dz;
                    }
                }
            }
            break;
        case 9:
            {
                u32 dx=W(8),dy=W(12),dz=W(16);
                U(2)=U(2)+dx;
                U(4)=U(4)+dy;
                U(6)=U(6)+dz;
            }
            if (func_80094EEC(record,80)) func_80095E8C(record);
            I(12)=I(12)>>1;
            break;
        case 10: case 11: case 12: case 13:
            if (func_80094EEC(record,80)) func_80095E8C(record);
        case 14: case 15: case 16: case 17: case 18: case 19:
            {
                /* These record-relative fields are disjoint. Ordinary source
                 * grouping yields the native X,Z,Y scheduled access order. */
                U(2)=U(2)+W(8);
                U(4)=U(4)-W(12);
                U(6)=U(6)+W(16);
                I(8)=(s32)(W(8)*94u)/100;
                I(16)=(s32)(W(16)*94u)/100;
            }
            break;
        default:
            {
                /* Independent X,Z updates schedule in native Z,X order. */
                U(4)=0;
                U(2)=U(2)+W(8);
                U(6)=U(6)+W(16);
                I(8)=(s32)(W(8)*8u)/10;
                I(16)=(s32)(W(16)*8u)/10;
            }
            if (B(0x390)==23) {
                if (B(0x38D)==scratch[0x2A8]) {
                    B(0x396)=132;
                    B(0x397)=0;
                } else {
                    func_8005BA30(record,98,23);
                    B(0x396)=141;
                    B(0x397)=1;
                }
            }
            break;
        }
    }
    }
    func_800954E8(record);
    adjustment=func_8001E6B8(36)+32;
    {
        u32 flag=B(0x3AC);
        u32 base;
        /* Initialized flag output is consumed by the real add/subtract arm. */
        __asm__ ("" : "=r"(flag) : "0"(flag));
        base=B(0x3AB);
        angle=base+(u32)adjustment;
        if (!flag) angle=base-(u32)adjustment;
    }
    count=12;
    if (B(0x390)==9) count=10;
    lift=func_8001E6B8(16)+8;
    func_8009462C(record,count,(u8)angle,lift,func_80095F40());
}
