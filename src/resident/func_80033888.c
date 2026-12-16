#include "common.h"
extern u8 D_8010C32E[]; extern u32 D_8010C330[];
extern s32 func_8005C7A0(u32),func_8001E6B8(s32);
extern void func_8004B0F0(u8 *,u32,u32,u32),func_8004B278(void),func_80049A94(u8 *,u32,u32,s32,s32),func_800AB620(u32),func_80089D00(u8 *,u32,s32,s32),func_80056A98(u8 *);
/* Compute the shot parameters and update the current scratch reference. */
void func_80033888(u8 *input)
{
 register u8 *r=input; register u8 *s=(u8 *)0x1f800000; u8 *p; u32 index,bits; s32 heading,n,extra; register s32 speed __asm__("$16"); register s32 base,factor;
 index=r[0x392]*12+r[0x398]*264;
 n=func_8005C7A0((s16)(11-(*(u16 *)(D_8010C32E+index)&15)));
 heading=r[0x3c4]+n;
 { register s32 sel=func_8001E6B8(8);
 switch(sel) {
 case 0: base=0xb0; extra=func_8001E6B8(4)+36; break;
 case 1: case 3: base=0xb4; extra=func_8001E6B8(4)+32; break;
 case 2: base=0xb8; extra=func_8001E6B8(4)+28; break;
 default: base=0xb8; extra=func_8001E6B8(4)+34; break;
 } }
 { register u32 curr=r[0x3c2]; register u32 raw=heading-curr; register u32 d;  d=raw&255;
 if(d>128) { register s32 rev=(curr-heading)&255; register s32 c;  rev>>=2;  c=256;  factor=c-rev; }
 else { register s32 c; register s32 quarter=(s32)d>>2;  c=256;  factor=c-quarter; } }
 bits=*(u32 *)((u8 *)D_8010C330+r[0x392]*12+r[0x398]*264);
 if(r[0x3ac]!=((bits>>4)&1))factor-=32;
 speed=base-func_8001E6B8((u32)base>>2);
 func_8004B0F0(r,heading&255,((u32)speed*(u32)factor)>>8,extra);
 (*(u16 **)(s+0x2f4))[0x3bc/2]=1;
 (*(u8 **)(s+0x2f4))[0x3b2]=8;
 (*(u16 **)(s+0x2f4))[0x3ca/2]=((u32)(heading-r[0x3aa])&255)<=128;
 p=*(u8 **)(s+0x2f4);
 { register s32 remain=10-func_8001E6B8(2); register u32 cur=r[0x3aa]; register u32 raw=cur-(u32)heading; register u32 d;  d=raw&255;

 if(d>128) { register s32 rev=(heading-cur)&255;  n=rev>>6; } else n=(s32)d>>6;
 { register s32 value=remain-n;  *(u16 *)(p+0x3c8)=value; } }
 r[0x3d1]=0;
 (*(u16 **)(s+0x2f4))[1]=*(u16 *)(s+0x36);
 (*(u16 **)(s+0x2f4))[2]=*(u16 *)(s+0x4e);
 (*(u16 **)(s+0x2f4))[3]=*(u16 *)(s+0x66);
 (*(u8 **)(s+0x2f4))[0x396]=4;
 func_8004B278();
 func_80049A94(r,1,1,*(s16 *)(s+0x2b4),*(s16 *)(s+0x2b6));
 func_800AB620(0x507);
 func_80089D00(r,0,*(s16 *)(s+0x2b4),*(s16 *)(s+0x2b6));
 *(u32 *)(s+0x2b0)=2;
 func_80056A98(r);
}
