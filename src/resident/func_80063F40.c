#include "common.h"

extern u8 D_8010C1D8[], D_800FF748[], D_800C84A8[], D_800C84B0[];
extern u8 D_8010C1ED, D_800E6CB2;
extern u32 D_8010C328[], D_8010C32C[]; extern u16 D_8010C32E[];
extern void func_80064B44(u8 *);
extern u32 func_800653D4(u8 *, u32, u32);
extern s32 func_8005CE30(u32);
extern s32 func_8001E6B8(s32);
extern void func_800667E8(u8 *, u32);
extern s32 func_800652EC(u8 *, u32);
extern u32 func_800655BC(u8 *, u32, u32, u32);
typedef struct { u8 unknown[0x398]; u8 byte398; u8 unknown399[0x3B]; u16 half3D4; } Resident5E09CView;
extern u32 func_8005E09C(Resident5E09CView *, u32, u32);

#define H(p,o) (*(s16 *)((p)+(o)))
#define ATTR32(name) \
    ({ u32 index=actor[0x392]*12U + actor[0x398]*264U; \
       *(u32 *)((u8 *)(name)+index); })
#define SCR ((u8 *)scratch)
#define BALL (*(u8 **)(SCR+0x2F4))
#define ANGLE(a,b) ((u8)((a)-(b)) > 128 ? (u8)((b)-(a)) : (u8)((a)-(b)))
#define ABS16(p,o) __builtin_abs((s32)H(p,o))
#define DIST(p,q) ((s32)((u32)(H(p,2)-H(q,2))*(u32)(H(p,2)-H(q,2)) + (u32)(H(p,6)-H(q,6))*(u32)(H(p,6)-H(q,6))))

/* Partial guest-memory access views and observed caller ABI, not recovered types.
 * Differences of signed halfwords fit32 bits; their squared low words and
 * sum deliberately wrap unsigned32 before the native signed-word comparison.
 * All byte selectors retain their native modulo24 and zero/nonzero behavior. */
void func_80063F40(u8 *actor) {
    u8 *state;
    u32 scratch;
    u8 *roster;
    u8 *selected;
    u32 heading;
    s32 divisor;
    state=D_8010C1D8;

    scratch=0x1F800000U;
    roster=D_800FF748;
    if(actor[0x396]==2) return;

    switch(D_8010C1ED) {
    case 0:
        if(state[0]!=0) {
            D_8010C1ED=1;
            return;
        }
        if(ANGLE(actor[0x3AA], actor[0x399]<<7)<24) goto cancel;
        if(ABS16(actor,2)>=0x27E3 && ABS16(actor,6)<0x8B6) goto cancel;
        /* The same initialized actor pointer supplies the later native reloads. */
        __asm__("" : "=r"(actor) : "0"(actor));
        selected=roster+(u8)(({
            u32 scaled=2U*(actor[0x399]^1U);
            u32 address=scratch+scaled;

            *(u8 *)(address+0x31EU);
        })%24U)*1000;

        if(DIST(actor,selected)<=0x3FFFF) goto cancel;
        state[0x15]++;
        func_80064B44(actor);
        heading=func_800653D4(actor[0x399]==0 ? D_800C84A8 : D_800C84B0,3,3);
        if((u8)heading==255) heading=({
            u32 side=actor[0x399];
            side<<7;
        });
        goto finish;
    case 1:
        func_80064B44(actor);
        heading=func_800653D4(actor[0x399]==0 ? D_800C84A8 : D_800C84B0,3,3);
        switch(state[0]) {
        case 0: case 1: break;
        case 2:
            goto cancel;
        default:
            break;
        }
        {
            u32 selector;
            u32 randomDivisor;
            selector=(u8)func_8005CE30(actor[0x38D]);

            randomDivisor=(~ATTR32(D_8010C328))&15U;
            selected=roster+(u8)(selector%24U)*1000U;
            divisor=func_8001E6B8(randomDivisor);
        }
        if(divisor==0) {
            if(DIST(actor,selected)<(s32)(0x310000 + (ATTR32(D_8010C328)&15)*(D_800E6CB2<<14))) goto cancel;
        }
        if(ANGLE(actor[0x3AA],actor[0x399]<<7)<24) goto cancel;
        if(ANGLE(actor[0x3AA],actor[0x399]<<7)<24) goto cancel;
        if(ABS16(actor,6)<0x9B6 && !({
            s32 x=H(actor,2);
            actor[0x399] ? -x<0x22E3 : x<0x22E3;
        })) goto cancel;
        if(actor[0x396]==3 && ANGLE(actor[0x3AA],actor[0x399]<<7)<34 && ABS16(actor,6)<0xCF4) {
            s32 x=H(actor,2);
            if(actor[0x399]) {
                u32 below=(-x<0x1CE3);
                if(!below) goto random_pair;
                goto skip_random_pair;
            } else {
                if(x<0x1CE3) goto skip_random_pair;
            }
        random_pair:
            divisor=100;
            if(func_8001E6B8(divisor-(ATTR32(D_8010C328)&15)*5)==0) goto cancel;
            if(func_8001E6B8(divisor-(ATTR32(D_8010C32C)&15)*5)==0) goto cancel;
        }
    skip_random_pair:
        selected=roster+(u8)((u8)func_8005CE30(actor[0x38D])%24U)*1000;
        if(!(ABS16(selected,2)>=0x2E09 && ABS16(selected,6)<0x8B6)) {
            if(func_8001E6B8(5)==0) {
                func_800667E8(actor,1);
                return;
            }
        }
        if((u8)heading==255) heading=({
            u32 side=actor[0x399];
            side<<7;
        });
        if(ABS16(actor,2)>=0x2E09) {
            if(ANGLE(actor[0x3AA],BALL[0x3A8])>=49) heading=H(actor,6)<0 ? 0x40 : 0xC0;
        }
        if(ABS16(actor,2)>=0x2E09 && ABS16(actor,6)>=0x8B7) {
            if(func_800652EC(actor,0x300)!=0) {
                if(func_8001E6B8(60-(9-((*(u16 *)((u8 *)D_8010C32E + actor[0x392]*12 + actor[0x398]*264))&15))*5)==0) {
                    u32 result=func_800655BC(actor,BALL[0x3A8],0,0x30);
                    if((u8)result!=255) {
                        state[0x14]=2;
                        state[0x15]=16;
                        state[2]=result;
                        return;
                    }
                }
                if(func_8001E6B8(60-(ATTR32(D_8010C328)&15)*5)!=0) return;
                if(ANGLE(BALL[0x3A8],actor[0x3AA])<32) goto cancel;
                return;
            }
        }
        goto final_position;
    cancel:
        func_800667E8(actor,0);
        return;
    final_position:
        if(ABS16(actor,2)>=0x2F21) heading=H(actor,6)<0 ? 0x40 : 0xC0;
        goto finish;
    default:
        return;
    }
finish:
    func_8005E09C((Resident5E09CView *)actor,(u8)heading,0);
}
