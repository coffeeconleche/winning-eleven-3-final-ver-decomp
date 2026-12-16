#include "common.h"

extern u8 D_800FF748[];
extern s32 func_8005CE14(u32);
extern s32 func_80052C6C(u8 *);
extern u32 func_800495B8(u8 *);
extern s32 func_8001E6B8(s32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_800B1128(u32);
#define B(o) object[o]
#define H(o) (*(s16 *)(object+(o)))
#define RH(p,o) (*(s16 *)((p)+(o)))
/* Unsigned squares and sums intentionally retain native low-32-bit wrap. */
#define SQ(x) ({ s32 squareDelta=(x); (u32)squareDelta*(u32)squareDelta; })

/* Requires the native mapped/aligned actor, bank, scratch and reached helper
 * lookup domains. No purity or non-aliasing is assumed for helper calls. */
u32 func_80031E80(u8 *argument,u8 heading)
{
    u8 *object=argument;
    register u8 *bank __asm__("$16");
    u8 *cursor;
    register u8 *row __asm__("$16");
    u8 *chosen;
    u32 bestScore=~0U;
    s32 referenceDistance;
    s32 side;
    s32 angle;
    u8 headingDifference;
    u32 distance;
    s32 direction;
    register s32 difference __asm__("$20");
    register s32 index __asm__("$22");
    s16 selector;
    s32 resultX;
    s32 closedState=0x1B;
    s32 closedDuration=0x40;
    u32 selected=(u8)func_8005CE14(B(0x38D));
    bank=D_800FF748;
    cursor=bank+(selected*1000+1000);

    *(s16 *)(object+0x3C4)=3;
    if(*(u8 *)(object+0x39A)) {
        s16 chosenIndex=H(0x3C2)%24;
        chosen=bank+chosenIndex*1000;
        {
            u32 headingResult=func_8005B36C(H(2),H(6),RH(chosen,2),RH(chosen,6));
            referenceDistance=func_800B1128(SQ(H(2)-RH(chosen,2))+({
                s32 dz=H(6)-RH(chosen,6);
                heading=headingResult;
                (u32)dz*(u32)dz;
            }));
        }
    } else referenceDistance=H(0x3C6)*640;
    side=-1;
    if(!B(0x399)) side=1;
    index=0;
    row=cursor;
    do {
        s32 facing;
        s32 facingClose;
        u32 forwardByte;
        register u8 *reference __asm__("$4");
        s32 product;
        s32 productX;
        /* Matching value views of the real first and middle row-X reads;
         * this is not a claim about the original source type. */
        union Coordinate { s32 word; s16 half; } coordinateX;
        u32 candidateDistance;
        register u32 score __asm__("$4");
        if(object==cursor) goto next;
        if((u8)func_80052C6C(cursor)) goto next;
        coordinateX.word=RH(row,2);
        angle=func_8005B36C(H(2),H(6),coordinateX.word,RH(row,6));
        {
            u8 forward=angle-heading;
            register u32 forwardHalf __asm__("$2")=forward<=128U;

            headingDifference=forward;
            if(!forwardHalf) headingDifference=heading-angle;
        }
        if(headingDifference>=49U) goto next;
        facing=B(0x3AA);
        forwardByte=(u8)(angle-facing);
        if(forwardByte>128U) {
            s32 reverseByte=(u8)(facing-angle);

            facingClose=reverseByte<64;
        } else facingClose=(s32)forwardByte<64;
        if(!facingClose) goto next;
        reference=*(u8 **)0x1F8002F4;
        coordinateX=(union Coordinate){ half: RH(row,2) };
        coordinateX.word=coordinateX.half;
        candidateDistance=func_800B1128(SQ(RH(reference,2)-coordinateX.word)+SQ(RH(reference,6)-RH(row,6)));
        /* One real scalar has sequential coordinate, raw-side and scaled-side
         * roles; each guest read remains at its native helper-call epoch. */
        productX=RH(row,2);
        product=side*productX;
        {
            register s32 forward __asm__("$4");
            register u32 forwardHalf __asm__("$2");
            productX=B(0x399);
            productX*=128;
            __asm__("" : "=r"(productX) : "0"(productX));

            distance=candidateDistance;
            forward=productX-angle;
            forwardHalf=(u8)forward<=128U;

            direction=forward;
            if(!forwardHalf) direction=angle-productX;
        }
        if((u8)direction>=48U && distance<=0xC00U) goto close_record;
        {
            s32 rawDifference=referenceDistance-(s32)distance;
            difference=rawDifference;
            if(rawDifference<0) difference=-difference;
        }
        __asm__("" : "=r"(direction) : "0"(direction));
        if((u16)(product-1)<0x23E1U && (u8)direction<57U &&
           (distance<0x2000U || func_8001E6B8(2))) {
            selector=2;
            if((u32)difference<=0x600U) goto consider;
            if((distance<0x600U)) goto close_record;
            goto next;
        }
        if(distance<0x600U) {
close_record:
            *(u8 *)(row+0x3AB)=heading;
            *(u8 *)(row+0x396)=closedState;
            *(u8 *)(row+0x397)=closedDuration;
            goto next;
        }
        facing=B(0x3AA);
        forwardByte=(u8)(angle-facing);
        if(forwardByte>128U) {
            s32 reverseByte =(u8)(facing-angle);

            facingClose=reverseByte<40;
        } else facingClose=(s32)forwardByte<40;
        if(!facingClose || (distance<0x1000U) || (u32)difference>0xA00U) goto next;
        selector=0;
        if((u8)(direction-40)<40U) selector=(s16)product>=-0x7FF;
consider:
        {
            register u32 weight __asm__("$2")=headingDifference+1U;

            score=weight*(u32)difference;
        }

        if(score<bestScore) {
            chosen=row;
            H(0x3C4)=selector;
            bestScore=score;
        }
next:
        index++;
        row+=1000;
        cursor+=1000;
    } while(index<10);
    if(H(0x3C4)==3) return 0;
    switch(H(0x3C4)) {
    case 0: goto state_zero;
    case 1: goto state_one;
    case 2: goto state_two;
    default: goto state_zero;
    }
state_two:
    {
        difference=func_800B1128(SQ(H(2)-RH(chosen,2))+SQ(H(6)-RH(chosen,6)));
        {
            register u32 quotient __asm__("$2")=(difference*8U)/20U;

            difference=quotient+0x600U;
        }
        if(difference>0x1400U) difference=0x1400U;
        {
            s32 targetSide=B(0x399);
            s32 chosenX=RH(chosen,2);
            if(targetSide) resultX=chosenX-difference;
            else resultX=chosenX+difference;
        }
        goto store_result;
    }
state_one:
    H(0x3C4)=1;
    if((s32)(SQ(H(2)-RH(chosen,2))+SQ(H(6)-RH(chosen,6)))>0x18FFFFF) {
        if(B(0x399)) {
            u32 within;
            difference=0x240000U;
            within=-RH(chosen,2)<0x1DE3;

            if(!within) goto partner_metric;
        } else if(RH(chosen,2)>=0x1DE3) goto default_metric;
        goto measure_partner;
    }
default_metric:
    difference=0x240000U;
    goto partner_metric;
measure_partner:
    difference=func_800495B8(chosen);
partner_metric:
    if(difference>0x400000U && ((u8)direction)<81U) {
        s32 absoluteX;
        register u32 increment __asm__("$22");
        s32 negative;
        difference=(func_800B1128(difference)-0x400U)>>1;
        if(difference>0x800U) difference=0x800U;
        {
            register s32 selectedX __asm__("$2")=RH(chosen,2);

            absoluteX=selectedX;
            if(selectedX<0) absoluteX=-absoluteX;
        }
        if((u32)absoluteX+difference>0x24E2U) {
            if(absoluteX>=0x23E2) difference=0;
            else {
                register s32 boundary __asm__("$2")=0x24E2;

                difference=boundary-absoluteX;
            }
        }
        increment=0;
        if(difference) {
            negative=0;
            do {
                s32 offsetAngle;
                s32 circular;
                direction=func_8005B36C(H(2),H(6),RH(chosen,2),RH(chosen,6));
                offsetAngle=func_8005B36C(H(2),H(6),(s16)(RH(chosen,2)+(B(0x399)?negative:increment)),RH(chosen,6));
                if((u8)(offsetAngle-direction)>128U) {
                    offsetAngle=func_8005B36C(H(2),H(6),(s16)(RH(chosen,2)+(B(0x399)?negative:increment)),RH(chosen,6));
                    circular=direction-offsetAngle;
                } else {
                    offsetAngle=func_8005B36C(H(2),H(6),(s16)(RH(chosen,2)+(B(0x399)?negative:increment)),RH(chosen,6));
                    circular=offsetAngle-direction;
                }
                {
                    s32 byteCircular=(u8)circular;

                    if(byteCircular>=17) break;
                }
                increment+=512;
                negative-=512;
            } while(increment<difference);
        }
        difference=increment;
    } else difference=0;
    {
        s32 targetSide=B(0x399);
        s32 chosenX=RH(chosen,2);
        if(targetSide) resultX=chosenX-difference;
        else resultX=chosenX+difference;
    }
    goto store_result;
state_zero:
    H(0x3C4)=0;
    resultX=*(u16 *)(chosen+2);
store_result:
    H(0x3C8)=resultX;
    return chosen[0x38D];
}
