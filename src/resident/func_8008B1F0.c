#include "common.h"
extern void func_8005BD1C(u8 *),func_8005BA30(u8 *,u32,u32),func_800951C4(u8 *,u32,u32,u32);
extern void func_80095090(u8 *),func_80057968(u8 *),func_80094FF4(u8 *),func_800578E0(u8 *),func_8008B518(u8 *),func_800954E8(u8 *);
extern u32 func_8005B7CC(u32,u32,u32),func_80094EEC(u8 *,u32),func_80094DC4(u8 *),func_80095F40(void),func_8005B36C(s32,s32,s32,s32),func_8009462C(u8 *,u32,u32,u32,u32);
#define B(o) p[o]
#define H(o) (*(s16 *)(p+(o)))
#define UH(o) (*(u16 *)(p+(o)))
#define W(o) (*(s32 *)(p+(o)))
void func_8008B1F0(u8 *p)
{
    u8 *scratch=(u8 *)0x1F800000;
    s32 angle;
    u32 value;
    func_8005BD1C(p);
    switch (B(0x390)) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        { u8 v=func_8005B7CC(B(0x3AB),B(0x3AA),8);
          s32 rot=448-v;
          B(0x3AA)=v;
          UH(0x26)=(rot%256)*16; }
        UH(2)+=(u32)W(8); UH(6)+=(u32)W(0x10);
        break;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        { s32 product=(s32)((u32)*(volatile s32 *)(p+8)*92U);
          register s32 x __asm__("$6")=*(volatile s32 *)(p+8);
          s32 other=*(volatile s32 *)(p+0x10);
          register s32 z __asm__("$7")=*(volatile s32 *)(p+0x10);
          s32 nx,nz;
          __asm__("" : : "r"(x), "r"(z));
          nx=product/100; nz=(s32)((u32)other*92U)/100;
          UH(2)+=(u32)x; W(8)=nx; UH(6)+=(u32)z; W(0x10)=nz; }
        if (!H(0x3CE) && func_80094EEC(p,192)) {
            if (func_80094DC4(p) && B(0x38D)!=scratch[0x2AA]) {
                { u32 side=B(0x3AC); register s32 facing __asm__("$3")=B(0x3AB); angle=side ? facing+16 : facing-16; }
                value=func_80095F40();
                func_800951C4(p,(u8)angle,value,W(0x3A0));
                func_80095090(p); func_80057968(p); UH(0x3CE)=1;
            } else { func_80094FF4(p); func_800578E0(p); }
            func_8008B518(p);
        }
        break;
    default:
        { s32 product=(s32)((u32)*(volatile s32 *)(p+8)*85U);
          register s32 x __asm__("$6")=*(volatile s32 *)(p+8);
          s32 other=*(volatile s32 *)(p+0x10);
          register s32 z __asm__("$7")=*(volatile s32 *)(p+0x10);
          s32 nx,nz;
          __asm__("" : : "r"(x), "r"(z));
          nx=product/100; nz=(s32)((u32)other*85U)/100;
          UH(2)+=(u32)x; W(8)=nx; UH(6)+=(u32)z; W(0x10)=nz; }
        break;
    case 35:
        func_8005BA30(p,93,4); B(0x396)=0x85; B(0x397)=0;
        break;
    }
    func_800954E8(p);
    value=func_8005B36C(H(2),H(6),*(s16 *)(scratch+0x36),*(s16 *)(scratch+0x66));
    { register s32 facing __asm__("$3")=B(0x3AB); if ((u8)(value-facing)<=128) angle=facing-16; else angle=facing+16; }
    value=func_80095F40();
    if ((u8)func_8009462C(p,12,(u8)angle,W(0x3A0),value)) { UH(0x3CE)=1; func_8008B518(p); }
}
