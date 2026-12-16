#include "types.h"

/* Storage-free native access views; full historical layouts remain unknown.
 * Byte392/398 retain their full ranges: ROW is divisible by four, not a
 * guessed fixed-column array index. Unsigned arithmetic preserves low32 wrap.
 * Records, table/scratch addresses and reached helper paths must be valid,
 * aligned and nontrapping; no extra guard or default result is invented. */
extern u8 D_800FF748[];
struct Word { u32 value; };
extern struct Word D_8010C32C[],D_8010C330[];
extern s32 func_8002B1E4(u8 *),func_8001E6B8(s32),func_8005C7A0(u32),func_8005CE30(u32);
extern u32 func_800B1128(u32),func_8005B36C(s32,s32,s32,s32);
extern u32 func_80067860(u8,s16,s16,u8,u8,u32);
extern void func_8004B0F0(u8 *,u32,u32,u32),func_800AB620(s32),func_80056ED0(u8 *,u32),func_8002B5A4(u8 *,s32);
#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define S(o) (*(s16 *)(record+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define UH(o) (*(u16 *)(scratch+(o)))
#define ROW (B(0x392)*12+B(0x398)*264)
#define NIB ((D_8010C32C[ROW/sizeof(struct Word)].value>>4)&15U)
#define R(n) func_8001E6B8(n)
void func_80029F30(u8 *record,u32 inputScale,u32 inputHeading)
{
    u32 scale=inputScale;
    u32 heading=inputHeading;
    u8 *scratch=(u8 *)0x1F800000;
    u8 *base=D_800FF748;
    s32 level;
    s32 x;
    register u32 distance __asm__("$19");
    u32 speed;
    u32 angle,code;
    __asm__("" : "=r"(base) : "0"(base));
    if(B(0x39A)) H(0x3C6)=func_8002B1E4(record);
    {
        s32 rawCap=S(0x3C6);
        register s32 underLimit __asm__("$2")=rawCap<17;
        level=rawCap;
        if(!underLimit) level=16;
    }
    {
        s32 coordX=S(2);
        s32 shiftedX=B(0x399)?coordX+0x3320:coordX-0x3320;
        register s32 coordZ __asm__("$2")=S(6);
        register u32 squareZ __asm__("$4")=(u32)coordZ*(u32)coordZ;
        {
            s32 otherX=B(0x399)?coordX+0x3320:coordX-0x3320;
            distance=func_800B1128((u32)shiftedX*(u32)otherX+squareZ);
        }
    }
    switch(S(0x3C2)) {
    case 0:
    default:
        {
            u32 currentSpeed=H(0x3B6);
            speed=currentSpeed+(u32)level;
        }
        {
        register u32 initialScale __asm__("$5");
        initialScale=(u16)scale;
        if(B(0x396)==4) {
            __asm__("" : "=r"(scale) : "0"(scale));
            speed-=(u32)R(speed>>4);
            {
                s32 random=R((level*4)/10+3*(9-(s32)NIB));
                s32 capProduct;
                capProduct=level*18;
                {
                    s32 randomLevel=random;
                    s32 quotient=capProduct/16;
                    level=quotient+randomLevel;
                }
            }
            if(B(0x3AC)==((D_8010C330[ROW/sizeof(struct Word)].value>>4)&1U)) {
                {
                    s32 roll=R(3*(9-(s32)NIB)+4);
                    if(roll==0) {
                        u32 comparedScale=(u16)scale;
                        if(comparedScale>256U) {
                            scale+=8;
                            level=R(8)+12;
                        }
                    }
                }
                {
                    u32 factor=(u16)scale;
                    speed=(speed*factor)>>8;
                }
            } else {
                u32 factor=(u16)scale;
                speed=(speed*factor)/272U;
            }
            if(B(0x39B)) {
                s32 roll=R(12);
                u32 numerator=speed<<8;
                speed=numerator/(272U+(u32)roll);
            }
            if(H(0x38E)==15) {
                register u32 nineSpeed __asm__("$2")=speed*9U;
                u32 numerator;
                s32 current;
                register u32 rawDelta __asm__("$2");
                register s32 difference __asm__("$4");
                s32 divisor;
                __asm__("" : "=r"(nineSpeed) : "0"(nineSpeed));
                numerator=nineSpeed*32U;
                current=B(0x3A4);
                rawDelta=(u32)current-heading;
                difference=(u8)rawDelta;
                if((u32)difference>128U) {
                    s32 backward=(u8)(heading-current);
                    divisor=backward>>1;
                } else divisor=difference>>1;
                speed=numerator/(divisor+288);
            }
            {
                s32 target=B(0x399)*128;
                s32 difference=(u8)((u32)target-heading);
                if((u32)difference>128U) {
                    s32 backward=(u8)(heading-(u32)target);
                    if(backward<17) goto attempt;
                    goto noAttempt;
                } else if(difference>=17) goto noAttempt;
attempt:
                if(func_80067860(B(0x399)^1,S(2),S(6),(u8)heading,8,0x100000)!=255) {
                    u8 *selection=scratch+((B(0x399)^1)*2);
                    u32 index=(u8)(selection[0x322]%24U);
                    u8 *other=base+index*1000;
                    angle=func_8005B36C(S(2),S(6),*(s16 *)(other+2),*(s16 *)(other+6));
                    if((u8)(angle-heading)>128U) heading+=4;
                    else heading-=4;
                }
noAttempt: ;
            }
        } else {
            speed=(speed*initialScale)>>8;
            {
                s32 random=R(2*(9-(s32)NIB)+2);
                s32 capProduct;
                capProduct=level*30;
                {
                    s32 randomLevel=random;
                    s32 quotient=capProduct/16;
                    level=quotient+randomLevel;
                }
            }
        }
        }
        func_8004B0F0(record,(u8)heading,speed,level);
        {
            u8 *ball=BALL;
            u32 field=B(0x3B1);
            *(u16 *)(ball+0x3C8)=field;
        }
        {
            s32 smallLevel=level<10;
            if(!smallLevel) *(u16 *)(BALL+0x3BC)=1;
        }
        UH(0x31C)=(u8)(B(0x399)^1);
        break;
    case 1:
        distance=(distance*(u32)(R(2*(9-(s32)NIB))+6))/10U;
        {
            s32 random=R(2*(9-(s32)NIB));
            s32 divisorRandom=R(128);
            register u32 quotient __asm__("$3");
            level=random;
            quotient=distance/(640U-(u32)divisorRandom)+22U;
            level=(s32)((u32)level+quotient);
        }
        func_8004B0F0(record,(u8)heading,(distance/(u32)level)*7U/10U,level);

        break;
    case 2:
        func_8005CE30(B(0x38D));
        distance=distance*(u32)((s16)func_8005C7A0(10-((u32)*(u8 *)&D_8010C32C[ROW/sizeof(struct Word)].value>>4))+7)/10U;
        {
            s32 random=R(9-(s32)NIB);
            s32 divisorRandom=R(128);
            register u32 divisor __asm__("$5")=640U-(u32)divisorRandom;
            u32 quotient=distance/divisor+16U;
            level=(s32)((u32)random+quotient);
        }
        {
            register u32 squareX __asm__("$6");
            register u32 squareZ __asm__("$3");
            {
                s32 first=S(2);
                register s32 second __asm__("$3")=*(s16 *)(BALL+2);
                register s32 coordDiff __asm__("$2")=first-second;
                squareX=(u32)coordDiff*(u32)coordDiff;
            }
            {
                register s32 first __asm__("$2")=S(6);
                s32 second=*(s16 *)(BALL+6);
                s32 coordDiff=first-second;
                squareZ=(u32)coordDiff*(u32)coordDiff;
            }
            speed=func_800B1128(squareX+squareZ);
        }
        if(speed<=0x600U) level=(s32)((u32)level+((0x600U-speed)>>8));
        x=R(2*(9-(s32)NIB));
        {
            u32 velocity=(distance/(u32)level)*4U/10U;
            u8 *submitRecord=record;
            u32 submitHeading=(u8)heading;
            s32 submitLevel=level;
            u32 penalty=(u32)x-28U;
            func_8004B0F0(submitRecord,submitHeading,velocity-penalty,submitLevel);
        }

        break;
    }
    *(u16 *)(BALL+2)=UH(0x36);
    *(u16 *)(BALL+4)=UH(0x4E);
    *(u16 *)(BALL+6)=UH(0x66);
    BALL[0x396]=4;
    distance*=distance;
    func_800AB620(0x507);
    BALL[0x3B2]=2;
    B(0x3D1)=3;
    func_80056ED0(record,distance);
    code=12;
    if(S(0x3C2)==0) {
        if(distance<=0xFFFFFFU) code=4;
        else if(distance<=0x383FFFFU) code=6;
        else code=7;
    }
    func_8002B5A4(record,code);
    if(S(0x3C2)) {
        s32 random=R(5);
        u32 updated=UH(0x31C)+3U;
        updated+=(u32)random;
        UH(0x31C)=updated;
    }
}
