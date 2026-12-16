#include "common.h"
extern u8 D_800FF748[], D_8010A320, D_8010A5A8[], D_8010A5DE;
extern s32 func_80070348(void),func_80072098(u32,u32);
extern void func_8011D82C(void),func_80138018(void),func_80050738(void),func_8004FAC0(u32,u32),func_8001722C(u32),func_800171C4(u32),func_800AB620(s32);
extern u8 *func_8001D004(u32);
extern u32 func_8007BA04(u8 *);
s32 func_80070008(void)
{
    u8 *settings=D_8010A5A8;
    u8 *base=D_800FF748;
    u8 *scratch=(u8 *)0x1F800000;
    s32 result=0;
    register u8 i = 0;
    switch (D_8010A320) {
    case 0: result=func_80070348(); break;
    case 1: break;
    case 2: result=func_80072098(5,5); break;
    case 3: func_8011D82C(); break;
    case 4: func_80138018(); break;
    case 5: case 6: result=func_80072098(5,3); break;
    }
    if ((u8)result) {
        func_80050738();
        { u8 *cursor=base+0x5DC0;

          for(i=0;i<26;i++,cursor+=40) cursor[4]=0; }
        if (scratch[0x2E1]==5 && D_8010A5DE) {
            if (scratch[0x29A]==13) {
                i=0;

                { u8 *cursor=base+0x3E8;

                  for(;i<22;i++,cursor+=1000) *cursor=1; }
            }
            switch(base[0xABDE]) {
            case 0:
                if (scratch[0x29A]==13) {
                    func_8004FAC0(0,0);
                    func_8001722C(1);
                    func_800171C4(0);
                }
                break;
            case 2:
                if (scratch[0x29A]!=4) {
                    u8 *v;
                    { register u32 boundary=0x3320;

                      *(u16 *)(scratch+0x2BC)=boundary; }
                    { register s32 coord;
                      if (base[0xABDF]>>1) coord=0x2120;
                      else { coord=-0x2120; __asm__("" : : "r"(coord)); }
                      *(u16 *)(scratch+0x2BE)=coord;
                      __asm__ volatile("" : : : "$4", "memory"); }
                    *(u32 *)(scratch+0x2C8)=0;
                    func_8004FAC0(0,0);
                    base[0x64CC]=(settings[10]&4)>>2;
                    base[0x656C]=(settings[10]&4)>>2;
                    base[0x64F4]=(settings[10]&4)>>2;
                    v=func_8001D004(0);
                    if (settings[10]&32) { v[0x28]=0xD0;v[0x26]=16;v[0x34]=0xE0;v[0x32]=16; }
                    else { v[0x28]=200;v[0x26]=8;v[0x34]=200;v[0x32]=8; }
                    func_800171C4(4);
                    scratch[0x2AD]=func_8007BA04(base+0x3E8);
                }
                break;
            case 1:
                if (base[0xABDF]&1) {
                    if (scratch[0x29A]!=2) {
                        scratch[0x2F2]=0;
                        func_8004FAC0(0,0);
                        func_800171C4(2);
                    }
                } else if (scratch[0x29A]!=2 && scratch[0x29A]!=13) {
                    scratch[0x2F2]=0;
                    func_8004FAC0(0,0);
                    func_800171C4(13);
                }
                break;
            }
            func_800AB620(13);
        }
    }
    return (u8)result;
}
