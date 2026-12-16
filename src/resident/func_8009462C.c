#include "common.h"

extern u8 D_800CA6A0[],D_800CA6A1[];
extern s32 func_8005CE14(u32);
extern void func_8005C1CC(u8 *,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32);
extern s32 func_8001E6B8(s32),func_8005C7A0(u32);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_800951C4(u8 *,u32,s32,u32);

#define B(o) (record[(o)])
#define H(p,o) (*(s16 *)((p)+(o)))
#define U(p,o) (*(u16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))
#define I(p,o) (*(s32 *)((p)+(o)))
#define SB(o) (scratch[(o)])
#define SH(o) H(scratch,o)
#define SU(o) U(scratch,o)
#define SW(o) W(scratch,o)
#define P (*(u8 **)(scratch+0x2F4))

/* Valid mapped guest record/scratch/shared indexed point views and the reached
* transform/helper domains are required. Byte indices are not bounded here.
* Every reached ground DIVU at4BC20 requires scratchB8+1 nonzero; no invented
* guard/default replaces the native trap. Word products wrap before casts.
* Count is narrowed inside this function; incoming heading/adjustment/level
* retain their full canonical word types. Helpers can change the shared views.
*/
s32 func_8009462C(u8 *record,u32 count,u32 initialHeading,s32 adjustment,s32 level)
{
    u32 heading=initialHeading;
    u8 *scratch=(u8 *)0x1F800000;
    u8 pointCount=(u8)count;
    s32 radiusBias;
    s32 pass;
    u16 candidateX,candidateY,candidateZ;
    s32 x;
    s32 z;
    s32 offset;
    u8 *radiusPtr;
    register u32 hit __asm__("$18");
    if (SB(0x29A)==12) return 0;
    if (SB(0x2A8)==1 || SB(0x2A8)==12) return 0;
    if (B(0x38D)==SB(0x2AA) && SH(0x31C)<9) return 0;
    if (*(u8 *)0x1F8002A9 && !*(u8 *)(0x1F8002CFu+B(0x398))) return 0;
    if (SW(0x2B0)==11 && SH(0x31C)<5) return 0;

    if (B(0x38D)==(u8)func_8005CE14(B(0x38D)) &&
    (*(scratch+B(0x398)+0x2CF))==1 && SH(0x31C)<24 &&
    B(0x38D)!=SB(0x2AA)) radiusBias=0;
    else radiusBias=B(0x38D)==SB(0x2AA)?-32:0;

    pass=0;
    candidateX=(u32)(H(P,2)+SH(0x36))>>1;
    candidateY=(u32)(H(P,4)+SH(0x4E))>>1;
    candidateZ=(u32)(H(P,6)+SH(0x66))>>1;
    do {
        s32 index;

        index=(s32)pointCount-1;

        if(index>=0) {
            x=(s32)(s16)candidateX;
            z=(s32)(s16)candidateZ;
            index=index*2;
            radiusPtr=D_800CA6A1+index;
            offset=index;
            for (;;) {
                s32 dx,dz,radius;
                s32 dy;
                register u32 distance __asm__("$17");
                func_8005C1CC(record,D_800CA6A0[offset]);
                dx=SH(0xF0)-x;
                dz=SH(0xF4)-z;
                distance=(u32)dx*(u32)dx+(u32)dz*(u32)dz;
                radius=*radiusPtr+radiusBias;
                {register s32 within __asm__("$2")=(s32)distance<radius*radius;

                    if (!within) goto nextPoint;}
                dy=(s16)candidateY-SH(0xF2);
                dy=__builtin_abs(dy);

                if (dy>=radius) goto nextPoint;
                hit=func_8005B36C(SH(0xF0),SH(0xF4),x,z);
                {
                    u32 phase=(u8)hit;
                    u32 radius=*radiusPtr;
                    u32 dx=func_8001E694(phase,(s32)radius);
                    U(P,2)=SU(0xF0)+dx;
                    U(P,4)=SU(0x4E);
                    {
                        u32 dz=func_8001E5A4(phase,(s32)radius);
                        U(P,6)=SU(0xF4)+dz;
                    }
                }
                if (B(0x396)==12 && H(record,0x3CC)==2) {
                    register u32 difference __asm__("$5");
                    u32 current;
                    u32 directionDifference;
                    register u32 target __asm__("$16");
                    heading=hit;
                    {register u32 raw __asm__("$2")=hit-P[0x3A4];

                        difference=raw-128u;}
                    hit=difference;
                    if ((u8)difference>128u) hit=0u-difference;
                    if ((u8)hit>64u) hit=64;
                    current=(*(u8 * volatile *)(scratch+0x2F4))[0x3A4];
                    directionDifference=heading-current-128u;
                    target=current-16u;
                    if ((u8)directionDifference>128u) target=current+16u;
                    {register u32 targetByte __asm__("$5")=(u8)target;
                        register u32 turnStep __asm__("$2")=(u32)(u8)hit*2u;

                        heading=func_8005B7CC((u8)((*(u8 * volatile *)(scratch+0x2F4))[0x3A4]+128u),
                        targetByte,(-128u-turnStep)&254u);}
                    hit=heading;
                } else {
                    switch(SW(0x2B0)) {
                    case 13: {
                            u32 facing=P[0x3A4];
                            u32 axis=(u32)B(0x399)<<7;
                            u32 separation=(u8)(facing-axis);
                            if (separation>128u ? ({s32 reverse=(u8)(axis-facing); reverse<41;}) :
                            (s32)separation<41) {
                                register u32 base __asm__("$16")=192;
                                heading=128u-P[0x3A4];
                                if (H(P,6)>0) base=64;
                                heading=func_8005B7CC((u8)base,(u8)heading,
                                (u8)(func_8001E6B8(8)+8));
                                W(P,0x3A0)=(W(P,0x3A0)*4u)/10u;
                            } else heading=hit;
                            {
                                s32 random=func_8001E6B8(8);
                                s32 vertical=I(P,12)/736;
                                vertical=(__builtin_abs(vertical)*6)/10;
                                __asm__ ("" : "=r"(random) : "0"(random));
                                adjustment=-32;
                                level=vertical+random;
                            }
                            break;
                        }
                    case 9:
                        heading=func_8005B7CC((u8)heading,(u8)hit,
                        (u8)(func_8001E6B8(40)+32));
                        break;
                    case 14:
                        heading=hit;
                        break;
                    case 11:
                        W(P,0x3A0)=W(P,0x3A0)>>1;
                    default:
                        if (B(0x38D)==SB(0x2AC)) {
                            s32 random=func_8001E6B8(4);
                            u8 *associated=P;
                            s32 vertical=I(associated,12)/736;
                            u32 damped=(W(associated,0x3A0)*7u)/10u;
                            heading=hit;
                            adjustment=0;
                            vertical=__builtin_abs(vertical);

                            level=-vertical-random;
                            W(associated,0x3A0)=damped;
                        }
                        break;
                    }
                }
                {
                    s32 numerator=(s32)((u32)adjustment*48u);
                    u32 current=B(0x3A4);
                    u32 rawDifference=current-heading;
                    u32 separation=(u8)rawDifference;
                    register s32 amount __asm__("$7")=numerator;
                    if (separation>128u) {
                        s32 divisor=(s32)(u8)(heading-current)+64;
                        adjustment=numerator/divisor;
                    } else {
                        s32 divisor=(s32)separation+64;
                        adjustment=amount/divisor;
                    }
                }
                {
                    s32 jitter=func_8005C7A0(8);
                    u32 turned=func_8005B7CC((u8)(heading+(u32)jitter),(u8)hit,88);
                    func_800951C4(record,(u8)turned,level,(u32)adjustment);
                }
                {
                    u32 mode=SW(0x2B0);
                    SU(0x2B4)=32767;
                    if (mode==11) SU(0x31C)=(u8)(B(0x399)^11);
                    else SU(0x31C)=(u8)(B(0x399)^1);
                    SW(0x2B0)=11;
                    {

                        *(u8 *)((u32)scratch+B(0x398)+0x2CFu)=1;}
                }
                return 1;
            nextPoint:
                offset-=2;
                radiusPtr-=2;
                if(offset<0) break;
            }
        }
        pass++;
        candidateX=SU(0x36);
        candidateY=SU(0x4E);
        candidateZ=SU(0x66);
    } while(pass<2);
    return 0;

}
