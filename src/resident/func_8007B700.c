#include "common.h"
extern s32 D_800E7658; extern u16 D_800E6B86;
extern s32 func_8001E6B8(s32);
extern void func_8005BA30(u8 *,u32,u32),func_8005BD1C(u8 *),func_800512B8(u8 *,u32),func_8005C7EC(u8 *);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_800AB620(u32),func_80050510(u32),func_8005B908(u8 *);
/* Actor state update; helpers may change the record or scratch reference. */
void func_8007B700(u8 *r)
{
 u8 *s=(u8 *)0x1f800000; u8 *p; u32 side,h; register u32 mask __asm__("$4"); s32 n;
 r[0x3a7]=1;
 switch(r[0x397]) {
 case 0:
  if(s[0x29b]==0) {
   if(*(u16 *)(r+0x38e)!=1) { n=func_8001E6B8(21); func_8005BA30(r,1,n&255); }
   func_8005BD1C(r); *(u32 *)(r+0x3a0)=0;
  } else { r[0x396]=0;r[0x397]=0;*(u32 *)(r+0x3a0)=0; }
  break;
 case 1:
  func_800512B8(r,6);
  if(D_800E7658<16)break;
  (*(u16 *)(s+0x294))++;
  func_8005C7EC(r);
  if(*(u16 *)(r+0x3d4)&0x8000) { p=*(u8 **)(s+0x2f4);p[0x3a4]++; }
  if(*(u16 *)(r+0x3d4)&0x2000) { p=*(u8 **)(s+0x2f4);p[0x3a4]--; }
  h=func_8005B7CC((*(u8 **)(s+0x2f4))[0x3a4],r[0x3ab],8);
  (*(u8 **)(s+0x2f4))[0x3a4]=h;
  if(D_800E6B86 && *(s16 *)(s+0x296)<60) { (*(u16 *)(s+0x296))++;*(u16 *)(s+0x294)=0;return; }
  if(*(s16 *)(s+0x296)!=255) { func_800AB620(0x517);*(u16 *)(s+0x296)=255; }
  if(r[0x39a] && *(u16 *)(s+0x294)>=31) {
   if(func_8001E6B8(4)) *(u16 *)(r+0x3d6)=*(u16 *)(s+0x1a+r[0x398]*2);
   else *(u16 *)(r+0x3d6)=*(u16 *)(s+0x16+r[0x398]*2);
  }
  side=r[0x398]*2;mask=*(u16 *)(r+0x3d6);
  if(*(u16 *)(s+0x1a+side)&mask) {
   func_80050510(0);*(u32 *)(s+0x2b0)=3;r[0x396]=48;r[0x397]=2;
  } else if(*(u16 *)(s+0x12+side)&mask) {
   *(u32 *)(s+0x2b0)=4;r[0x396]=48;r[0x397]=2;func_80050510(0);
  } else if(*(u16 *)(s+0x16+side)&mask) {
   *(u32 *)(s+0x2b0)=1;r[0x396]=48;*(u16 *)(r+0x3c4)=0;r[0x397]=2;func_80050510(0);
  }
  break;
 }
 func_8005B908(r);
}
