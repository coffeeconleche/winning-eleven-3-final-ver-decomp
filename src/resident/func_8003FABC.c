#include "common.h"

/* Partial native byte views: backing extents and aliases remain prerequisites.
 * Fixed registers and empty tied outputs are measured matching constraints;
 * every output captures an initialized value used by later native work.
 * Volatile access views retain measured native rereads and chronology;
 * they do not claim recovered historical or hardware volatility.
 * The ordinary initial halfword reads and signed helper-argument conversions
 * leave the compiler's natural 16-byte spill residue in the native 80-byte frame. */
extern u8 D_800FF748[],D_8010C330[];
extern s32 func_8005CE30(u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u8 func_80052A68(u8 *,u32,u32);
extern u32 func_8005B7CC(u32,u32,u32),func_800B1128(u32);
extern void func_8005BA30(u8 *,u32,u32),func_8005C2AC(u8 *,u8,u8,u8,u8);
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32);
#define B(o) object[o]
#define H(o) (*(s16 *)(object+(o)))
#define W(o) (*(u32 *)(object+(o)))
#define SB(o) scratch[o]
#define SUH(o) (*(volatile u16 *)(scratch+(o)))
#define SH(o) (*(s16 *)(scratch+(o)))
static __inline__ u32 squareDifference(s32 difference)
{
    return (u32)difference*(u32)difference;
}
#define SQ(x) squareDifference(x)
s32 func_8003FABC(u8 *argument)
{
    u8 *object=argument;
    register u8 *scratch __asm__("$22")=(u8 *)0x1F800000;
    u8 *records;
    u8 *other;
    register s32 angle __asm__("$21");
    s32 turn;
    register s32 orientation __asm__("$2");
    s32 delta,sector;
    u32 limit,speed;
    u32 mirror;
    u32 callAngle;
    s16 targetX;
    s16 targetZ;
    u32 ownSquared,otherSquared;
    u32 selected=(u8)func_8005CE30(B(0x38D));
    records=D_800FF748;
    other=records+(u8)(selected%24U)*1000;
    targetX=*(s16 *)(scratch+0x42);targetZ=*(s16 *)(scratch+0x72);
    angle=func_8005B36C(H(2),H(6),SH(0x42),SH(0x72));
    __asm__("" : "=r"(angle) : "0"(angle));
    {
        s32 facing=B(0x3AA);
        register s32 initialDelta __asm__("$7");
        register u32 forwardHalf __asm__("$2");
        initialDelta=angle-facing;
        forwardHalf=(u8)initialDelta<=128U;
        turn=initialDelta;
        if(!forwardHalf) turn=facing-angle;
    }
    {
        u32 gateWord;
        u32 gate;
        __asm__("" : "=r"(scratch) : "0"(scratch));
        gateWord=SB(0x2A9);
        __asm__("" : "=r"(gateWord) : "0"(gateWord));
        gate=(u8)gateWord;
        if((gate==0 || B(0x38D)==(u8)gate) && (u8)turn<81U &&
           (!*((u8 *)((u32)scratch+(u32)B(0x398))+0x2CF) || (s16)SUH(0x31C)>=9) &&
           !(u8)func_80052A68(object,6,0x24000)) {
    {
        u32 rawLimit=B(0x3B4);
        s32 desired=B(0x3A4);
        s32 baseLimit=rawLimit+2;
        s32 correction;
        s32 byteDelta=(u8)(desired-angle);
        if((u32)byteDelta>128U) {
            correction=(u8)(angle-desired);
            correction=correction>>2;
        } else correction=byteDelta>>2;
        limit=baseLimit-correction;
    }
            {
                s32 centerObjectX=H(2);
                s32 centerObjectZ=H(6);
                s32 centerX=-0x3320;
                if(!B(0x399)) centerX=0x3320;
                turn=func_8005B36C(centerObjectX,centerObjectZ,centerX,0);
            }
            delta=(u8)(angle-turn);
            if(delta>128U) {
                s32 reverse=(u8)(turn-angle);
                if(reverse>=24) goto first_distance;
                goto second_attempt;
            }
            if(delta<24) goto second_attempt;
first_distance:
            ownSquared=SQ(H(2)-targetX)+SQ(H(6)-targetZ);
            otherSquared=SQ(*(s16 *)(other+2)-targetX)+SQ(*(s16 *)(other+6)-targetZ);
            if((s32)otherSquared<(s32)ownSquared) return 0;
            func_8005BA30(object,0x4D,3);
            B(0x3AA)=func_8005B7CC((u8)angle,B(0x3AA),0x28);
            mirror=(u8)(turn-angle)<=128U;
            B(0x3AC)=mirror;
            func_8005C2AC(object,0x4D,9,(u8)angle,mirror);
            turn=func_8005B36C((s16)SUH(0xF0),(s16)SUH(0xF4),targetX,targetZ);
            speed=func_800B1128(SQ((s16)SUH(0xF0)-targetX)+SQ((s16)SUH(0xF4)-targetZ))/7U;
            if(limit<speed) speed=limit;
            callAngle=(u8)turn;
            W(8)=func_8001E694(callAngle,speed);
            W(0x10)=func_8001E5A4(callAngle,speed);
            H(0x3CA)=speed;B(0x3AB)=angle;B(0x397)=3;
            return 1;
        }
    }
second_attempt:
    if((u8)turn<80U) {
        if((s32)(SQ(H(2)-(s16)SUH(0x4A))+SQ(H(6)-(s16)SUH(0x7A)))<=0x78FFF && (B(0x399)?-H(2):H(2))<0x1FE2) {
            targetX=SUH(0x4A);targetZ=SUH(0x7A);
            angle=func_8005B36C(H(2),H(6),targetX,targetZ);
    {
        register u32 rawLimit __asm__("$2")=B(0x3B4);
        s32 desired=B(0x3A4);
        register s32 baseLimit __asm__("$5")=rawLimit+2;
        register s32 correction __asm__("$2");
        s32 byteDelta=(u8)(desired-turn);
        __asm__("" : "=r"(byteDelta) : "0"(byteDelta));
        if((u32)byteDelta>128U) {
            correction=(u8)(turn-desired);
            __asm__("" : "=r"(correction) : "0"(correction));
            correction=correction>>2;
        } else correction=byteDelta>>2;
        limit=baseLimit-correction;
    }
            {
                register u8 *sectorRecord __asm__("$2")=*(u8 **)(scratch+0x2F4);
                s32 sectorByte=sectorRecord[0x3A4];
                sectorByte=(u8)(sectorByte-angle+8);
                sector=(u32)sectorByte>>4;
                __asm__("" : "=r"(sector) : "0"(sector));
            }
            if(sector<3) goto final_attempt;
            if(sector>=6) {
                if(sector>=14) goto final_attempt;
                if(sector<11) goto final_attempt;
            }
            {
                B(0x3AC)=(u32)sector>>3;
                func_8005BA30(object,0x4C,2);
                turn=func_8005B36C(H(2),H(6),(s16)SUH(0x4A),(s16)SUH(0x7A));
                B(0x3AB)=turn;
                {
                    s32 side=B(0x3AC);
                    s32 byteTurn=(u8)turn;
                    if(side==0) orientation=byteTurn+48;
                    else orientation=byteTurn-48;
                }
                B(0x3AA)=func_8005B7CC((u8)orientation,B(0x3AA),0x28);
                func_8005C2AC(object,0x4C,12,(u8)turn,B(0x3AC));
                turn=func_8005B36C((s16)SUH(0xF0),(s16)SUH(0xF4),targetX,targetZ);
                speed=func_800B1128(SQ((s16)SUH(0xF0)-targetX)+SQ((s16)SUH(0xF4)-targetZ))/11U;
                if(limit<speed) speed=limit;
                callAngle=(u8)turn;
                W(8)=func_8001E694(callAngle,speed);
                W(0x10)=func_8001E5A4(callAngle,speed);
                B(0x3B0)=2;W(0x3A0)=0;B(0x397)=2;
                return 1;
            }
        }
    }
final_attempt:
    if(SB(0x2A9)==0) {
        s32 referenceX=(s16)SUH(0x42);
        s32 referenceZ=(s16)SUH(0x72);
        ownSquared=SQ(H(2)-referenceX)+SQ(H(6)-referenceZ);
        otherSquared=SQ(*(s16 *)(other+2)-referenceX)+SQ(*(s16 *)(other+6)-referenceZ);
        if((s32)otherSquared<(s32)ownSquared) return 0;
    }
    func_8005BA30(object,0x1E,0);
    *(volatile u8 *)(object+0x3AC)=(*(u32 *)(D_8010C330+B(0x392)*12+B(0x398)*264)>>4)&1;
    {
        register u32 rawLimit __asm__("$2")=*(volatile u8 *)(object+0x3B4);
        register s32 desired __asm__("$4")=*(volatile u8 *)(object+0x3A4);
        register s32 baseLimit __asm__("$5");
        register s32 correction __asm__("$2");
        s32 byteDelta;
        __asm__("" : "=r"(rawLimit) : "0"(rawLimit));
        baseLimit=rawLimit+2;
        byteDelta=(u8)(desired-angle);
        __asm__("" : "=r"(byteDelta) : "0"(byteDelta));
        if((u32)byteDelta>128U) {
            correction=(u8)(angle-desired);
            __asm__("" : "=r"(correction) : "0"(correction));
            correction=correction>>2;
        } else correction=byteDelta>>2;
        limit=baseLimit-correction;
    }
    func_8005C2AC(object,0x1E,6,(u8)angle,B(0x3AC));
    turn=func_8005B36C((s16)SUH(0xF0),(s16)SUH(0xF4),(s16)SUH(0x42),(s16)SUH(0x72));
    B(0x3AA)=func_8005B7CC((u8)angle,B(0x3AA),0x28);
    speed=func_800B1128(SQ((s16)SUH(0xF0)-(s16)SUH(0x42))+SQ((s16)SUH(0xF4)-(s16)SUH(0x72)))/7U;
    if(limit<speed) speed=limit;
    callAngle=(u8)turn;
    W(8)=func_8001E694(callAngle,speed);
    W(0x10)=func_8001E5A4(callAngle,speed);
    H(0x3CA)=speed;B(0x3AB)=angle;B(0x3A4)=turn;B(0x397)=1;
    return 1;
}
