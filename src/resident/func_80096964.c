#include "common.h"
extern u8 D_800FF748[];
extern s16 D_800EF934,D_800EF938,D_800F2B08;
extern u16 D_800EF936;
extern s32 func_8001E6B8(s32);
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B61C(u32,u32,u32,u32),func_800B1128(u32);
extern void func_800171FC(u32);
#define B(o) (scratch[(o)])
#define H(o) (*(u16 *)(scratch+(o)))
#define SH(o) ((s16)H(o))
#define W(o) (*(u32 *)(scratch+(o)))
#define P (*(u8 **)(scratch+0x2F4))
#define R(o) (*(s16 *)(record+(o)))
#define U(o) (*(u16 *)(record+(o)))
/* Valid aligned initialized native memory and actual helper lookup/fault domains
 * remain prerequisites. Wrapped smoothing sums convert before signed division;
 * no binary selector, arbitrary default or complete historical type is assumed. */
void func_80096964(void)
{
    u8 *scratch=(u8 *)0x1F800000;
    /* B01 */ register u8 *bank __asm__("$5")=D_800FF748;
    u8 *record=bank+(u8)(B(0x2AD)%24u)*1000;
    s32 distance,phase,value,quotient;
    u32 dx;
    u32 dz;
    u8 adjust;
    switch(B(0x2F0)) {
    case 0:
        H(0x2E8)=0;
        B(0x2F0)++;
        break;
    case 1:
        if(SH(0x2E8)>=24 && U(0x38E)!=33) {
            {
            s32 origin;
            switch(func_8001E6B8(3)) {
            case 0:
                D_800EF934=0;
                if(func_8001E6B8(2)) origin=0x4200;
                else origin=-0x4200;
                D_800EF938=origin;
                break;
            case 1:
                if(func_8001E6B8(2)) {
                    if(R(2)>0) origin=0x5535;
                    else origin=-0x5535;
                } else {
                    if(R(2)>0) origin=-0x3320;
                    else origin=0x3320;
                }
                D_800EF934=origin;
                D_800EF938=0;
                break;
            case 2: {
                s32 coordinate, second;
                if(R(2)>0) coordinate=0x3FE8;
                else coordinate=-0x3FE8;
                second=R(6);
                D_800EF934=coordinate;
                if(second>0) origin=0x4200;
                else origin=-0x4200;
                D_800EF938=origin;
                break;
            }
            }
            }
            if(D_800EF938==0 && R(2)*D_800EF934>0) {
                s32 heightQuotient;
                D_800F2B08=func_8001E6B8(24)*256+0x1600;
                heightQuotient=(D_800F2B08-0xD33)/256;
                D_800EF936=-0x380-heightQuotient*16;
            } else {
                D_800F2B08=func_8001E6B8(16)*256+0xD33;
                quotient=((D_800F2B08-0xD33)/256)*16;
                {
                s32 returnedFactor=func_8001E6B8(2);
                s32 speedValue=D_800F2B08;
                {
                s32 numerator=speedValue-0xD33;
                s32 divided=numerator/256;
                /* B05 */ register s32 randomFactor __asm__("$5")=returnedFactor;
                /* B06 */ register s32 scaled __asm__("$2")=divided;
                scaled*=16;
                randomFactor=scaled*randomFactor;
                {
                u8 modeByte=B(0x2E3);
                u32 actualMode;
                u32 firstMode;
                /* I03 */ __asm__ ("" : "=r"(modeByte) : "0"(modeByte));
                actualMode=modeByte;
                firstMode=1;
                /* I04 */ __asm__ ("" : "=r"(actualMode), "=r"(firstMode), "=r"(randomFactor) : "0"(actualMode), "1"(firstMode), "2"(randomFactor));
                value=randomFactor;
                if(actualMode==firstMode || actualMode==5) phase=-0x300;
                else phase=-0x2E0;
                }
                }
                }
                D_800EF936=phase-value-quotient;
            }
            W(0x200)=(u32)-0x120;
            B(0x2F0)++;
        } else {
            W(0x1FC)=(s32)(W(0x1FC)*9u+(u32)*(s16 *)(P+2))/10;
            W(0x200)=(s32)(W(0x200)*9u+(u32)*(s16 *)(P+4))/10;
            W(0x204)=(s32)(W(0x204)*9u+(u32)*(s16 *)(P+6))/10;
            H(0x2E8)++;
        }
        break;
    case 2:
        {
        /* B10 */ register s32 actualX __asm__("$2")=R(2);
        W(0x1FC)=actualX;
        }
        {
        /* B11 */ register s32 originX __asm__("$2")=D_800EF934;
        /* V01 */ dx=(u32)originX-*(volatile u32 *)(scratch+0x1FC);
        }
        {
        s32 actualZ=R(6);
        dz=(u32)(s32)D_800EF938-(u32)actualZ;
        W(0x204)=actualZ;
        }
        distance=func_800B1128(dx*dx+dz*dz);
        phase=func_8005B36C(0,(s16)(W(0x200)-D_800EF936),(s16)distance,(s16)D_800EF936);
        {
        u32 vertical=func_8001E5A4(phase&255,D_800F2B08);
        s32 comparedSpeed=D_800F2B08;
        W(0x1F4)=vertical;
        if(distance-0x1600<comparedSpeed) H(0x2EA)=0x1600;
        else H(0x2EA)=distance-D_800F2B08;
        }
        phase=func_8005B36C(D_800EF934,D_800EF938,(s16)W(0x1FC),(s16)W(0x204));
        B(0x2E7)=phase;
        W(0x1F0)=(u32)(s32)D_800EF934+(u32)func_8001E694(phase&255,SH(0x2EA));
        W(0x1F8)=(u32)(s32)D_800EF938+(u32)func_8001E5A4(B(0x2E7),SH(0x2EA));
        B(0x2F2)=func_8001E6B8(3);
        H(0x2E8)=0;
        B(0x2F0)++;
        break;
    case 3:
        {
        /* B14 */ register s32 actualX __asm__("$2")=R(2);
        W(0x1FC)=actualX;
        }
        {
        /* B15 */ register s32 originX __asm__("$2")=D_800EF934;
        /* V02 */ dx=(u32)originX-*(volatile u32 *)(scratch+0x1FC);
        }
        {
        s32 actualZ=R(6);
        dz=(u32)(s32)D_800EF938-(u32)actualZ;
        adjust=0;
        W(0x204)=actualZ;
        }
        distance=func_800B1128(dx*dx+dz*dz);
        if(B(0x2F2)==0 && R(0x3C8)!=0 &&
            __builtin_abs(record[0x3AA]-B(0x2E7))<64 && D_800F2B08>0xD33) adjust=1;
        if(distance-0x1600<D_800F2B08) H(0x2EA)=0x1600;
        else H(0x2EA)=distance-D_800F2B08;
        B(0x2E7)=func_8005B61C(D_800EF934,D_800EF938,(s16)W(0x1FC),(s16)W(0x204));
        if(__builtin_abs(record[0x3AA]-B(0x2E7))>=64 || B(0x2F2)!=0 || adjust) {
            phase=func_8005B61C(0,(s16)(W(0x200)-D_800EF936),(s16)distance,(s16)D_800EF936);
            value=func_8001E5A4(phase&255,D_800F2B08);
            W(0x1F4)=(s32)(W(0x1F4)*97u+(u32)value*3u)/100;
            value=func_8001E694(B(0x2E7),SH(0x2EA));
            W(0x1F0)=(s32)(W(0x1F0)*97u+((u32)(s32)D_800EF934+(u32)value)*3u)/100;
            value=func_8001E5A4(B(0x2E7),SH(0x2EA));
            W(0x1F8)=(s32)(W(0x1F8)*97u+((u32)(s32)D_800EF938+(u32)value)*3u)/100;
        }
        if(R(0x3C8)!=0) {
            switch(R(0x3C8)) {
            case 4: {
                if(D_800EF934!=0 || __builtin_abs(record[0x3AA]-B(0x2E7))<128) {
                    u32 newHeading;
                    if(R(6)>0) newHeading=64;
                    else newHeading=192;
                    B(0x2E7)=newHeading;
                    H(0x2EA)=func_8001E6B8(8)*256+0x1080;
                    W(0x1F4)=func_8001E6B8(10)*16-0x2C0;
                    W(0x1FC)=R(2);
                    W(0x204)=R(6);
                    value=func_8001E694(B(0x2E7),SH(0x2EA));
                    W(0x1F0)=W(0x1FC)+(u32)value;
                    value=func_8001E5A4(B(0x2E7),SH(0x2EA));
                    W(0x1F8)=W(0x204)+(u32)value;
                    B(0x2F0)++;
                }
                break;
            }
            case 2: {
                u16 before=H(0x2E8);
                H(0x2E8)=before+1;
                if((s16)before>=129) func_800171FC(3);
                break;
            }
            }
        }
        if(*(s16 *)(P+2)*R(2)<0 && __builtin_abs(R(2))>=0x110B) func_800171FC(3);
        break;
    case 4:
        W(0x1FC)=R(2);
        W(0x204)=R(6);
        value=func_8001E694(B(0x2E7),SH(0x2EA));
        W(0x1F0)=W(0x1FC)+(u32)value;
        value=func_8001E5A4(B(0x2E7),SH(0x2EA));
        W(0x1F8)=W(0x204)+(u32)value;
        break;
    }
}
