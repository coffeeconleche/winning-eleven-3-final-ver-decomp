#include "common.h"
extern u8 D_800FF748[]; extern u32 D_8010C330[];
extern u32 func_80054BA4(void *,u32),func_8004A07C(void *),func_8005B7CC(u32,u32,u32),func_80031E80(void *,u32);
extern u32 func_8005B36C(s32,s32,s32,s32),func_80067E7C(void *);
extern void func_8005BA30(void *,u32,u32),func_80049DF0(void *,u32,u32,u32);
/* The original also reads the incoming $s1 when record byte 0x39A is set.
 * The alternate signature makes that machine input explicit for a reference. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
void func_80031B58(u8 *input)
#else
void func_80031B58(u8 *input, u32 incoming_s1)
#endif
{
 register u8 *r=input; register u8 *scratch; register u8 *base=D_800FF748; u8 *p; s32 z; u32 delta; register u32 h; u32 target,flag; register u8 *callA; register u32 callB;
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
 /* Capture the initialized incoming callee-saved register. */
 register u32 incoming_s1 __asm__("$17");
 __asm__ volatile("" : "=r"(incoming_s1));
#endif

 { register u32 selector=r[0x39a];  scratch=(u8 *)0x1f800000;
 if(selector) {
  { register u32 result=func_80054BA4(input,r[0x3c2]);   callA=r; callB=incoming_s1&255;
     *(u16 *)(r+0x3c2)=result; }
  goto select_player_ready;
 }
 }
 { u32 desired=func_8004A07C(r); h=func_8005B7CC(desired&255,r[0x3aa],32); }
 { register s32 firstX=*(s16 *)(r+2);
 if(r[0x399]) { register s32 nx=-firstX;  if(nx>4096) goto angle_check; goto select_player; }
 { register s32 cmp=firstX<=4096;  if(cmp) goto select_player; } }
angle_check:
 {
  delta=(r[0x399]*128-r[0x3aa])&255;
  if(delta>128) { s32 near=((r[0x3aa]-r[0x399]*128)&255)<80; __asm__("" : "=r"(near) : "0"(near)); callA=r; if(!near)goto no_player; goto select_with_a0; }
  else { s32 near=(s32)delta<80;  if(near)goto select_player; goto no_player; }
 }
no_player:
 *(u16 *)(r+0x3c2)=0;
 goto have_player;
select_player:
 callA=r;
select_with_a0:
 __asm__("" : "=r"(h) : "0"(h)); callB=h&255;
select_player_ready:
 *(u16 *)(r+0x3c2)=func_80031E80(callA,callB)&255;
have_player:
 { s32 index=*(s16 *)(r+0x3c2);
 if(index) {
  { register s32 m=(s16)(index%24);  { register u8 *out=(u8 *)((u32)base+(u32)(m*1000));  p=out; } }
  h=func_8005B36C(*(s16 *)(r+2),*(s16 *)(r+6),*(s16 *)(r+0x3c8),*(s16 *)(p+6));
 } else {
  { register u32 facing=r[0x399]; register s32 rx; register s32 mirrored; s32 narrowed; __asm__ volatile("" : "=r"(facing) : "0"(facing) : "memory"); rx=*(s16 *)(r+2);  mirrored=-rx; if(!facing) mirrored=rx; narrowed=(s16)mirrored;

  if(narrowed>4096) {
   if(narrowed>=7138) { *(u16 *)(r+0x3c2)=255;return; }

   z=*(s16 *)(r+6);if(z<0)z=-z;
   if(z>=5365) { *(u16 *)(r+0x3c2)=255;return; }
   delta=(r[0x399]*128-r[0x3aa])&255;
   if(delta>128) { flag=((r[0x3aa]-r[0x399]*128)&255)<80; }
   else {  flag=(s32)delta<80;  }
   if(!flag || func_80067E7C(r)) { *(u16 *)(r+0x3c2)=255;return; }
  }
  { register s32 cmp=(s16)mirrored;  if(cmp < -6543) { *(u16 *)(r+0x3c2)=254;return; } } }
  h=r[0x3aa];
 } }
 target=func_8005B36C(*(s16 *)(r+2),*(s16 *)(r+6),*(s16 *)(scratch+0x40),*(s16 *)(scratch+0x70));
 delta=(h-target)&255;
 if((s32)delta<24) r[0x3ac]=(*(u32 *)((u8 *)D_8010C330+r[0x392]*12+r[0x398]*264)>>4)&1;
 else r[0x3ac]=delta>>7;
 func_8005BA30(r,15,21);
 h=func_8005B7CC(h&255,target&255,12);
 func_80049DF0(r,h&255,26,5);
 r[0x3ab]=h;r[0x397]=3;
}
