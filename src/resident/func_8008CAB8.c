#include "common.h"
extern u32 D_8010C330[];
extern void func_8006EC5C(void *);
extern void func_8005BA30(void *, u32, u32);
extern void func_8005BD1C(void *);
extern u32 func_8005B7CC(u32,u32,u32);
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s32 func_8001E6B8(s32);
extern u32 func_8009462C(void *,u32,u32,u32,s32);
extern void func_80057A14(void *),func_8005B864(void *,u32),func_800954E8(void *);
/* State 0x8B; calls can update the record and scratch reference. */
void func_8008CAB8(u8 *record)
{
 u8 *scratch=(u8 *)0x1f800000;
 register u32 h; register u32 side __asm__("$18"); u32 stats; s32 sign,amount,random; register s32 z __asm__("$4"); register s32 turn;
 if (record[0x397]==0) {
  if (*(s16 *)(scratch+0x31c) < 14-(record[0x3b9]/10) && record[0x38d]!=scratch[0x2ac]) {
   func_8006EC5C(record);
   if (*(u32 *)(record+0x3a0)<19) *(u32 *)(record+0x3a0)=0;
   else *(u32 *)(record+0x3a0)-=18;
  } else {
   func_8005BA30(record,0x65,0);
   *(u32 *)(record+0x3a0)=0;
   record[0x397]++;
  }
 } else {
  func_8005BD1C(record);
  if (record[0x390]==0) {
   func_8005BA30(record,0x62,0x17);
   record[0x396]=0x8d;
   record[0x397]=1;
  }
 }
 { register u8 heading=func_8005B7CC(record[0x3ab],record[0x3aa],12); s32 phase=0x1c0-(heading&255); register s32 value __asm__("$2"); record[0x3aa]=heading; value=(phase%256)*16;  *(u16 *)(record+0x26)=value; }
 { register u32 flag __asm__("$2")=record[0x3ac]; __asm__ volatile("" : "=r"(flag) : "0"(flag) : "memory"); side=record[0x3aa]+0x40; if (!flag) side=record[0x3aa]-0x40; }
 { register u32 byteSide __asm__("$16") = side & 255;  side=byteSide; }
 *(u16 *)(record+2)+=func_8001E694(side,12);
 *(u16 *)(record+6)+=func_8001E5A4(side,12);
 h=func_8005B36C(*(s16 *)(record+2),*(s16 *)(record+6),*(s16 *)(scratch+0x36),*(s16 *)(scratch+0x66));
 sign=1;if (((h-record[0x3aa])&255)<129) sign=-1;
 stats=*(u32 *)((u8 *)D_8010C330+record[0x392]*12+record[0x398]*264);
 { register s32 positive=(s32)(((stats>>11)&127)+100)*160;  amount=-positive/180; }
 if (*(s16 *)(scratch+0x4e)<amount) h=func_8001E6B8(20)+52;
 else h=func_8001E6B8(64)+48;

 turn=(*(u8 **)(scratch+0x2f4))[0x3a4]+sign*h; __asm__ volatile("" : "=r"(turn) : "0"(turn) : "memory");
 { register u8 *r=*(u8 **)(scratch+0x2f4);  z=*(s32 *)(r+12)/736; }
 if(z<0)z=-z;
 random=func_8001E6B8(z);
 amount=func_8001E6B8(4);
 { register u8 *a0 __asm__("$4")=record; register u32 a1=12, a2=turn&255, a3=0;
 __asm__("" : "=r"(a0),"=r"(a1),"=r"(a2),"=r"(a3) : "0"(a0),"1"(a1),"2"(a2),"3"(a3));
 if (func_8009462C(a0,a1,a2,a3,amount-random)&255)func_80057A14(record); }
 func_8005B864(record,*(u16 *)(record+0x3a0));
 func_800954E8(record);
}
