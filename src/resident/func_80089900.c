#include "common.h"
extern u8 D_800FF748[],D_800F2B10[],D_800F0450[],D_800F20B8[],D_800FB6C0[],D_800FCC50[],D_800FE1E0[],D_800EF9D0[];
extern u8 D_800FB5D0[],D_800FCB60[],D_800FE0F0[],D_800E7DF8[];

#define SLOT (*(u16 *)(sp+0x288))
#define R8(tab,field) { register u8 *row=(u8 *)((u32)((s16)SLOT*22)+(u32)(tab));  row[i]=(field); }
#define R16(tab,field) { register u8 *row=(u8 *)((u32)((s16)SLOT*44)+(u32)(tab));  *(u16 *)((u32)i2+(u32)row)=(field); }
#define AT16(p,o) (*(u16 *)((u32)(p)+(u32)(o)))
/* Record the current frame in the scratch-selected snapshot slot. */
void func_80089900(void)
{
 register u8 *sp=(u8 *)0x1f800000;
 register u8 *root __asm__("$2")=D_800FF748;
 register u8 *r=root+1000;
 register u8 *field __asm__("$5");
 register s32 i=0;
 register u8 *b0=D_800F2B10,*b1=D_800F0450,*b2=D_800F20B8;
 register u8 *w0=D_800FB6C0,*w1=D_800FCC50,*w2=D_800FE1E0,*b3=D_800EF9D0;
  field=root+0x794;
 do {
  register s32 i2 __asm__("$4")=i*2;
  if(r[0]) {
   R8(b0,*(u16 *)(field-0x1e));
   R8(b1,field[-0x1c]);
   R8(b2,field[-2]);
   R16(w0,*(u16 *)(field-0x3aa));
   R16(w1,*(u16 *)(field-0x3a8));
   { register u8 *row=(u8 *)((u32)((s16)SLOT*44)+(u32)w2); u32 source; register u8 *out;  source=*(u16 *)(field-0x3a6);  out=(u8 *)((u32)i2+(u32)row);  *(u16 *)out=source; }
   R8(b3,field[0]);
  }
  i++;field+=1000;r+=1000;
 } while(i<22);
 AT16(D_800FB5D0,(s16)SLOT*2)=*(u16 *)(*(u8 **)(sp+0x2f4)+2);
 AT16(D_800FCB60,(s16)SLOT*2)=*(u16 *)(*(u8 **)(sp+0x2f4)+4);
 AT16(D_800FE0F0,(s16)SLOT*2)=*(u16 *)(*(u8 **)(sp+0x2f4)+6);
 /* The PsyQ intrinsic emits both loads before either store. The reference
  * path snapshots bytes so overlapping ranges have defined behavior. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
 { __builtin_memcpy((void *)((u32)D_800E7DF8+(u32)((s16)SLOT*8)),(void *)(*(u8 **)(sp+0x2f4)+0x24),8); }
#else
 { s32 position=(s16)SLOT, j; u8 *src=*(u8 **)(sp+0x2f4)+0x24; u8 *dst=(u8 *)((u32)D_800E7DF8+(u32)(position*8)); u8 copy[8];
   for(j=0;j<8;j++)copy[j]=src[j];
   for(j=0;j<8;j++)dst[j]=copy[j]; }
#endif
 *(u16 *)(sp+0x288)=(s16)((s16)(SLOT+1)%120);
}
