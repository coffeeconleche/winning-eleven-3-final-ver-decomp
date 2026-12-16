#include "common.h"

/* Offsets describe observed native actor and scratchpad accesses.
 * Empty constraints preserve measured scheduling and emit no instructions;
 * the evidence handoff includes a constraint-free reference. */
#define B(p,o) ((p)[o])
#define S(p,o) (*(s16 *)((p)+(o)))
#define H(p,o) (*(u16 *)((p)+(o)))
#define SCR ((u8 *)0x1f800000)
extern u8 D_8010A392;
extern u8 D_8010C328[];
extern s32 func_8001E6B8(s32);
extern s32 func_80057AE4(u8 *,s32,s32);
extern void func_800AB620(s32);
void func_80056764(u8 *actor)
{
    u32 disabled=D_8010A392;
    u8 *scratch=SCR;
    s32 x, z, r;
    if (disabled) return;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    if (SCR[0x29a]!=1 || *(u32 *)(*(u8 **)(SCR+0x2f4)+0x3a0)<=0x1800) return;
    {
        u32 side=B(actor,0x399);
        s32 direction;
        __asm__("" : : "r"(side));
        direction=*(s16 *)(SCR+0x36);
        x=-direction;
        if (!side) x=direction;
    }
    switch (scratch[0x332]) {
    case 2:
        if (func_8001E6B8(2)) return;
        if ((s16)x<0x23e3) return;
        if (!func_8001E6B8(2)) {
            register s32 zero __asm__("$5")=0;
            __asm__("" : : "r"(zero));
            if (func_80057AE4(actor,zero,0)) goto finish;
        }
        z=S(actor,6); if (z<0) z=-z;
        if (z<0x12f4) { func_800AB620(0xd78); goto finish; }
        func_800AB620(0xde0); goto finish;
    case 5: case 8: case 12:
        {
            s32 pos=S(actor,2);
            if (B(actor,0x399)) {
                if (-pos>=0x110b) goto high;
                goto low;
            }
            if (pos<0x110b) goto low;
        }
high:
        switch (func_8001E6B8(24)) {
        case 0: case 4: case 12: func_800AB620(0xd67); goto finish;
        case 16: case 20: case 21: func_800AB620(0xd68); goto finish;
        default:
            if (!func_8001E6B8(3) && func_80057AE4(actor,0,0)) goto finish;
            if (func_8001E6B8(3)) return;
            z=S(actor,6); if (z<0) z=-z;
            if (z<0x13f5 || H(actor,0x38e)!=4) return;
            if (func_8001E6B8(2)) func_800AB620(0xd69);
            else func_800AB620(0xd7a);
            goto finish;
        }
low:
        r=func_8001E6B8(48);
        if (r==0 || r==12) { func_800AB620(0xd74); goto finish; }
        return;
    case 6: case 18:
        if ((s16)x>=0x20e3) { func_800AB620(16); func_800AB620(0xd78); goto finish; }
        if ((s16)x<0x110b) return;
        if (func_8001E6B8(2)) { func_800AB620(16); func_800AB620(0xd77); goto finish; }
        if (H(actor,0x38e)!=4) return;
        {
            u32 who=B(actor,0x392);
            u32 team=B(actor,0x398);
            u32 idx;
            idx=who*12;
            idx+=team*264;
            if ((s32)((*(u32 *)(D_8010C328+idx)>>20)&15)<7) return;
        }
        if (!func_8001E6B8(3)) return;
        func_800AB620(16); func_800AB620(0xd6a); goto finish;
    case 13:
        if ((s16)x>=0x1fe3) { func_800AB620(0xd72); goto finish; }
        if (func_8001E6B8(8)) return;
        func_800AB620(0xd75); goto finish;
    default: return;
    }
finish:
    scratch[0x332]=32;
}
