#include "common.h"
extern u8 D_800FF748[], D_8010C330[];
extern s32 func_8005CE14(u32), func_800533F4(u8 *,u32,u32,u32),func_8005385C(u8 *,u32);
extern u32 func_8005B36C(s32,s32,s32,s32),func_80033B88(u8 *),func_8005B7CC(u32,u32,u32);
extern void func_8005BA30(u8 *,u32,u32),func_80049DF0(u8 *,u32,u32,u32),func_8002CE60(u8 *,u32,u32);
#define B(x) record[(x)]
#define H(x) (*(s16 *)(record+(x)))
#define U(x) (*(u16 *)(record+(x)))
void func_8003354C(u8 *record)
{
    u8 *base=D_800FF748;
    u8 *scratch=(u8 *)0x1F800000;
    u32 heading,sector;
    s32 dx,dz;
    u32 distance;
    if (B(0x39A)) {
        register u8 *other __asm__("$18");
        register u32 first_heading __asm__("$16");
        { u32 offset=(u8)((u8)func_8005CE14(B(0x38D))%24)*1000;
          __asm__("" : : "r"(offset)); other=base+offset; }
        first_heading=func_8005B36C(H(2),H(6),*(s16 *)(other+2),*(s16 *)(other+6));
        if (other[0x396]==0x82) {
            { register u32 facing __asm__("$4")=B(0x3AA);
              register s32 difference __asm__("$2")=(s32)((u32)first_heading-facing);
              s32 folded=difference & 255;

              if ((u32)folded<129) goto first_forward;
              difference=(s32)(facing-first_heading);
              difference &= 255;
              if (difference>=57) goto fallback;
              goto first_ok;
first_forward:
              difference=folded<57;
              if (!difference) goto fallback;
first_ok: ;
            }
            {
                dx=H(2)-*(s16 *)(other+2);
                dz=H(6)-*(s16 *)(other+6);
                distance=(u32)((long long)dx*dx)+(u32)((long long)dz*dz);
                if (distance<0x1440000U && !(u8)func_800533F4(record,(u8)first_heading,16,distance)) {
                    u32 action=5;
                    u32 identity;

                    U(0x3C4)=0;
                    identity=other[0x38D];

                    B(0x396)=action;
                    action=1;
                    B(0x397)=action;
                    U(0x3C2)=identity;
                    return;
                }
            }
        }
    }
fallback:
    U(0x3C4)=(u8)func_80033B88(record);
    U(0x3C2)=B(0x3AA);
    heading=func_8005B36C(H(2),H(6),*(s16 *)(scratch+0x40),*(s16 *)(scratch+0x70));
    { u32 facing=B(0x3AA);
      register s32 delta __asm__("$2")=(u32)heading-facing;
      if (((u8)delta>128 ? (u8)(facing-heading):(u8)delta)>=64) heading=B(0x3AA);
    }
    sector=((u8)(B(0x3C4)-heading+8))>>4;

    switch ((u8)sector) {
    default:
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 11: case 12: case 13: case 14: case 15:
        if ((u8)sector<2 || (u8)sector==15) B(0x3AC)=(*(u32 *)(D_8010C330+B(0x392)*12+B(0x398)*264)>>4)&1;
        else B(0x3AC)=((u8)sector>>3)&1;
        func_8005BA30(record,15,22);
        sector=func_8005B7CC(B(0x3C4),(u8)heading,12);
        func_80049DF0(record,(u8)sector,26,4);
        B(0x3AB)=sector;
        B(0x397)=2;
        return;
    case 6: case 7: case 8: case 9: case 10:
        if (!func_8005385C(record,1)) { B(0x3D1)=2; return; }
        scratch[0x2A8]=B(0x38D);
        (*(u8 **)(scratch+0x2F4))[0x396]=3;
        func_8002CE60(record,B(0x3C4),(u8)heading);
        B(0x397)=3;
        return;

    }
}
