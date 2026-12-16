#include "common.h"

/* Fixed-register locals and empty ties retain the observed PsyQ allocation.
 * All tied values are initialized; none of the ties emit instructions.
 * The coordinate shifts use the native signed-right-shift convention. */
extern u8 D_800FF748[];
extern u32 func_80052C6C(void);
extern u8 scratch2a9 __asm__("0x1F8002A9");
#define B(o) (*(u8 *)((u32)s + (o)))
#define H(o) (*(s16 *)((u32)s + (o)))
#define W(o) (*(u32 *)((u32)s + (o)))
#define P(o) (*(u8 **)((u32)s + (o)))

s32 func_8005346C(u8 *input)
{
    register u8 *actor __asm__("$16")=input;
    register u8 *s __asm__("$17");
    register u8 *base __asm__("$19");
    register u32 one __asm__("$18");
    s32 z;
    u8 *other;
    { u32 flag=scratch2a9; base=D_800FF748; s=(u8 *)0x1f800000; if (flag) return 0; }
    { register u32 mode __asm__("$2")=W(0x2b0); one=1; __asm__("" : "=r"(mode),"=r"(one) : "0"(mode),"1"(one)); if (mode==one) return 0; }
    if ((u8)func_80052C6C()) return 0;
    if (B(0x29a)!=one) return 0;
    if (H(0x2b4)==0x7fff) { if (H(0x31c)!=8) return 0; }
    else if (H(0x31c)!=16) return 0;
    if (!B(0x2a9)) {
        if (H(0x4e)<-255) goto goal_test;
        {
            s32 n=*(s32 *)(P(0x2f4)+12);
            if ((s32)(n<0 ? 0U-(u32)n : (u32)n)<0x1700) goto no_goal;
        }
goal_test:
        {
            { register u32 v __asm__("$4")=*(u16 *)(s+0x2b4); register u32 zraw __asm__("$4"); register u32 xraw __asm__("$2");
              __asm__("" : "=r"(v) : "0"(v));
              if ((s16)v!=0x7fff) { xraw=v; __asm__("" : "=r"(xraw) : "0"(xraw)); zraw=*(u16 *)(s+0x2b6); xraw<<=16; }
              else { xraw=*(u16 *)(s+0x4a); __asm__("" : "=r"(xraw) : "0"(xraw)); zraw=*(u16 *)(s+0x7a); xraw<<=16; __asm__("" : "=r"(xraw) : "0"(xraw)); }
              __asm__("" : "=r"(xraw),"=r"(zraw) : "0"(xraw),"1"(zraw));
              { register s32 sx __asm__("$2")=(s32)xraw>>16;
              if (actor[0x399]) { if (-sx < -0x23e2) goto angle_ok; goto no_goal; }
              if (sx >= -0x23e2) goto no_goal; }
angle_ok:     { register s32 sz __asm__("$2")=(s16)zraw; __asm__("" : "=r"(sz) : "0"(sz)); z=sz; }
            }
            if ((z<0?-z:z)<0x12f4) {
                if (actor[0x39a] && !B(0x328)) return 0;
                actor[0x396]=0x24; actor[0x397]=0; return 1;
            }
        }
    }
no_goal:
    if (actor[0x396]==0x1b) return 0;
    { u32 mode=W(0x2b0); if (mode<2) goto allowed; if (mode<5) return 0; if (mode==8) return 0; }
allowed:
    { register u32 ix __asm__("$2")=actor[0x399]*2U; register u8 *at __asm__("$2"); __asm__("" : "=r"(ix) : "0"(ix)); at=s+ix; __asm__("" : "=r"(at) : "0"(at)); { register u32 off __asm__("$2")=(at[0x31e]%24U)*1000U; __asm__("" : "=r"(off) : "0"(off)); other=base+off; } }
    switch (other[0x396]) {
    case 0: case 1: case 3: case 15:
        return 0;
    case 27:
        if (actor[0x397]<0x30) return 0;
        break;
    case 2: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    case 11: case 12: case 13: case 14: case 16: case 17: case 18:
    case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    default:
        break;
    }
    actor[0x396]=0x1b; actor[0x397]=0; *(u16 *)(actor+0x3c2)=255;
    return 1;
}
