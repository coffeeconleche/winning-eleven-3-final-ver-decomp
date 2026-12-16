#include "common.h"

/* Partial guest-memory views, not recovered complete actor/attribute types. */
extern u8 D_8010C330[];
extern s32 abs(s32);
extern void func_8006EC5C(u8 *);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32,s32);
extern s32 func_8001E5A4(u32,s32);
extern u32 func_8005BD1C(u8 *);
extern void func_8005B864(u8 *,u16);
extern s32 func_8001E6B8(s32);
extern s32 func_8005C7A0(u32);
extern s32 func_8009462C(u8 *,u32,u32,s32,s32);
extern void func_80057A14(u8 *);
extern void func_800954E8(u8 *);

#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define S(o) (*(s16 *)(record+(o)))
#define W(o) (*(u32 *)(record+(o)))
#define I(o) (*(s32 *)(record+(o)))
#define SH(o) (*(s16 *)(scratch+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define ATTRIBUTE ((*(u32 *)(D_8010C330+B(0x392)*12+B(0x398)*264)>>11)&127)

/* The known caller chain discards the return residue; this is not a recovered
 * historical return-type claim. Word products wrap before signed division.
 * abs operands here cannot be INT_MIN (bounded height delta, or word/736). */
void func_8008D358(u8 *record)
{
    u8 *scratch=(u8 *)0x1F800000;
    u32 heading,distance;
    s32 dx,dz,attribute,fixed,threshold,difference,side,random,amount;
    u32 end_state;
    switch (B(0x397)) {
    case 0:
        if (SH(0x31C)<14-(s32)((B(0x3B9)/10U)&255) &&
            B(0x38D)!=scratch[0x2AC]) {
            func_8006EC5C(record);
            break;
        }
        {
            s32 turn_angle;
            B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),12);
            turn_angle=0x1C0-B(0x3AA);
            H(0x26)=(turn_angle%256)*16;
        }
        dx=S(2)-S(0x3C2);
        dz=S(6)-S(0x3C6);
        distance=(u32)dx*(u32)dx+(u32)dz*(u32)dz;
        if (S(0x3C4)<-128) {
            attribute=ATTRIBUTE+100;
            fixed=attribute*256;
            threshold=((fixed/180)*fixed)/180;
            if ((u32)threshold>=distance) goto chase;
            difference=S(0x3C4)-(-296*attribute/180);
            if (abs(difference)>=25) goto chase;
        }
        func_8005BA30(record,100,0);
        B(0x397)=8;
        W(0x3A0)>>=1;
        break;
chase:
        heading=func_8005B36C(S(2),S(6),S(0x3C2),S(0x3C6));
        distance=func_800B1128(distance);
        if (distance>=64) {
            distance-=64;
            distance/=5U;
            if (distance>=32) distance=32;
            I(8)=func_8001E694((u8)heading,distance);
            I(16)=func_8001E5A4((u8)heading,distance);
            H(2)+=W(8);
            H(6)+=W(16);
        } else {
            W(8)=0;
            W(16)=0;
        }
        func_8005BA30(record,101,0);
        B(0x397)++;
        break;
    case 1:
        func_8005BD1C(record);
        {
            s32 turn_angle;
            B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),12);
            turn_angle=0x1C0-B(0x3AA);
            H(0x26)=(turn_angle%256)*16;
        }
        H(2)+=W(8);
        H(6)+=W(16);
        if (B(0x390)>=5) {
            I(8)=(s32)(W(8)*9U)/10;
            I(16)=(s32)(W(16)*9U)/10;
        }
        if (B(0x390)==0) {
            func_8005BA30(record,98,23);
            B(0x396)=0x8D;
            B(0x397)=1;
        }
        break;
    case 2:
        func_8005BD1C(record);
        B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),12);
        end_state=0x1C0-B(0x3AA);
        H(0x26)=((s32)end_state%256)*16;
        end_state=B(0x390);
        goto check_end;
    case 8:
        func_8005BD1C(record);
        {
            s32 turn_angle;
            B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),12);
            turn_angle=0x1C0-B(0x3AA);
            H(0x26)=(turn_angle%256)*16;
        }
        func_8005B864(record,H(0x3A0));
        W(0x3A0)=(W(0x3A0)*8U)/10U;
        if (B(0x390)==0) {
            func_8005BA30(record,44,35);
            B(0x397)++;
        }
        break;
    case 9:
        func_8005BD1C(record);
        end_state=B(0x390);
check_end:
        if (end_state==0x2E) {
            func_8005BA30(record,1,0);
            B(0x396)=0x82;
            B(0x397)=0;
        }
        break;
    case 16:
        heading=func_8005B36C(S(2),S(6),SH(0x46),SH(0x76));
        {
            u32 target=BALL[0x3A4];
            u32 delta=(heading-target)&255;
            if (delta>128) {
                if ((s32)((target-heading)&255)<64) goto aligned;
            } else if ((s32)delta<64) {
                goto aligned;
            }
            return;
        }
aligned:
        {
            u8 *ball=BALL;
            u32 approach=func_8005B36C(*(s16 *)(ball+2),*(s16 *)(ball+6),S(2),S(6));
            B(0x3AC)=((approach-heading)&255)<=128;
        }
        H(0x3C2)=SH(0x40);
        H(0x3C4)=SH(0x58);
        H(0x3C6)=SH(0x70);
        B(0x397)=0;
        return;
    }
    if (H(0x38E)==100) {
        fixed=ATTRIBUTE+100;
        if (-160*fixed/180>SH(0x4E)) {
            /* Matching-only carrier for this initialized, consumed RNG value. */
            register u32 adjustment __asm__("$4")=(u32)func_8001E6B8(32)+72U;
            u32 direction=B(0x3AC),aim=B(0x3AA);
            if (direction!=0) heading=aim+adjustment;
            else heading=aim-adjustment;
        } else {
            random=func_8005C7A0(16);
            heading=B(0x3AA)+(u32)random;
        }
    } else {
        heading=func_8005B36C(S(2),S(6),SH(0x36),SH(0x66));
        if (((heading-B(0x3AA))&255)<=128) side=-1;
        else side=1;
        fixed=ATTRIBUTE+100;
        {
            s32 angular_adjustment;
            if (-160*fixed/180>SH(0x4E)) angular_adjustment=func_8001E6B8(20)+52;
            else angular_adjustment=func_8001E6B8(32)+48;
            heading=BALL[0x3A4]+side*angular_adjustment;
        }
    }
    amount=abs((*(s32 *)(BALL+12))/736);
    random=func_8001E6B8(amount);
    amount=func_8001E6B8(4)-random;
    if ((u8)func_8009462C(record,12,(u8)heading,0,amount))
        func_80057A14(record);
    func_800954E8(record);
}

