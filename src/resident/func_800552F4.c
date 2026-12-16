#include "common.h"

/* Observed actor and scratchpad offsets, not complete object layouts.
 * Initialized register and empty constraints retain native scheduling;
 * the handoff contains an unconstrained reference implementation. */
#define U8(p,o) ((p)[o])
#define U16(p,o) (*(u16 *)((p)+(o)))
#define S16(p,o) (*(s16 *)((p)+(o)))
#define U32(p,o) (*(u32 *)((p)+(o)))
#define SCR ((u8 *)0x1f800000)
#define SQ(v) ((u32)((long long)(v)*(v)))
extern u8 D_800FF748[],D_8010C330[];
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_8004840C(u8 *);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_800B1128(u32);
extern u32 func_8005B7CC(u32,u32,u32);
u32 func_800552F4(u8 *input)
{
    register u8 *actor __asm__("$17")=input;
    register u8 *base=D_800FF748;
    register u8 *scratch=SCR;
    register u16 oldx,oldz;
    register u32 angle,dist;
    s32 dx,dz;
    register s32 diff __asm__("$5");
    register u8 *other;
    if (SCR[0x2a9]) return 0;

    if (S16(SCR,0x31c)<17) return 0;
    {
        register u32 got=func_8005B36C(S16(actor,2),S16(actor,6),S16(SCR,0x40),S16(SCR,0x70));
        register u32 facing __asm__("$4")=U8(*(u8 **)(SCR+0x2f4),0x3a4);
        register s32 delta __asm__("$3");

        angle=got;
        delta=(s32)(angle-facing);

        if ((u8)delta>128) diff=(s32)(facing-angle);
        else diff=delta;
    }

    {
        register u32 xsq __asm__("$4");
        register u32 zsq __asm__("$3");
        register s32 coordinate __asm__("$2");
        register s32 signedOld __asm__("$3");
        register u8 *ready __asm__("$17");
        oldx=U16(scratch,0xf8);
        coordinate=S16(actor,2);

        signedOld=(s16)oldx;

        dx=coordinate-signedOld;
        xsq=SQ(dx);
        oldz=U16(scratch,0xfc);
        signedOld=(u32)oldz<<16;
        ready=actor;

        coordinate=S16(ready,6);

        signedOld=signedOld>>16;
        dz=coordinate-signedOld;
        zsq=SQ(dz);

        dist=xsq+zsq;
    }
    if (dist>0x40000U) return 0;
    {
        u16 height=U16(scratch,0x58);

        if ((s16)height<-160) return 0;
    }
    if (U32(*(u8 * volatile *)(scratch+0x2f4),0x3a0)<0x5800U) return 0;
    {
        register u32 selector __asm__("$2")=(u8)(diff-32);

        if (selector>64) return 0;
    }
    if (dist<=0x8fffU) return 0;
    if (dist+0x400000U<dist) {
    {
        u32 offset=(U8(actor,0x399)^1)*2;
        u8 *address=(u8 *)((u32)scratch+offset);
        other=base+((u8)(address[0x31e]%24))*1000;
    }
    func_8004840C(other);
    {
        register u32 x=U16(scratch,0xf8);
        register u32 z;
        register s32 position __asm__("$2");
        register u32 xsq __asm__("$4");
        register u32 zsq __asm__("$3");
        position=S16(other,2);

        dx=position-(s16)x;
        xsq=SQ(dx);
        z=U16(scratch,0xfc);
        position=S16(other,6);

        dz=position-(s16)z;
        zsq=SQ(dz);

        {
            register u32 total __asm__("$2")=xsq+zsq;

            if (dist<total) {
        U16(scratch,0xf8)=oldx;
        U16(scratch,0xfc)=oldz;
        return 0;
            }
        }
    }
    {
    register u8 *arg0=actor;
    register u32 arg1=11;
    register u32 who=U8(actor,0x392);
    register u32 team=U8(actor,0x398);
    u32 index;
    __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(who), "=r"(team) : "0"(arg0), "1"(arg1), "2"(who), "3"(team));
    U8(actor,0x3d1)=0;
    U16(actor,0x3c2)=0;
    U16(actor,0x3c4)=1;
    U16(actor,0x3c8)=0;
    __asm__("" : : "m"(U8(actor,0x3d1)), "m"(U16(actor,0x3c2)), "m"(U16(actor,0x3c4)), "m"(U16(actor,0x3c8)));
        index=who*12+team*264;
        U8(actor,0x3ac)=(U32(D_8010C330,index)>>4)&1;
    func_8005BA30(arg0,arg1,0);
    }
    U16(actor,0x3c6)=func_800B1128(dist)/5;
    if (S16(actor,0x3c6)>=57) U16(actor,0x3c6)=56;
    U8(actor,0x3aa)=func_8005B7CC((u8)angle,U8(actor,0x3aa),40);
    U16(actor,0x3ca)=12;
    U8(actor,0x396)=12;
    U8(actor,0x3ab)=angle;
    U16(actor,0x3cc)=1;
    U8(actor,0x397)=32;
    return 1;
    }
    return 0;
}
