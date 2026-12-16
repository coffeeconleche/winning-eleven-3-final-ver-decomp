#include "common.h"
extern u8 D_800FF748[],D_8010C330[],D_8010C32F[];
extern u32 func_8005BD1C(u8 *),func_8005B36C(s32,s32,s32,s32),func_800B1128(u32);
extern void func_8005BA30(u8 *,u32,u32),func_8005B908(u8 *);
extern u32 func_8005B7CC(u32,u32,u32),func_800489A8(void);
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32),func_8004968C(u8 *,s32,s32);
extern u32 func_800484F8(s32,s32,u32,u32);
extern void func_80048AD8(u8 *,u32,u32,u32),func_80048D94(u8 *,u32,u32,u32);
extern void func_80048FC4(u8 *,u32,u32,u32),func_800479B8(u8 *,u32);
#define B(o) (record[(o)])
#define H(o) (*(u16 *)(record+(o)))
#define S(o) ((s16)H(o))
#define W(o) (*(u32 *)(record+(o)))
#define SB(o) (scratch[(o)])
#define HH(o) (*(u16 *)(scratch+(o)))
#define SH(o) ((s16)HH(o))
#define SW(o) (*(u32 *)(scratch+(o)))
#define CURRENT (*(u8 **)(scratch+0x2F4))
/* Valid initialized aligned guest addresses and reached helper lookup/fault
 * domains remain prerequisites. In particular reached simulation ground
 * divisors B8+1 and movement divisor record[3B5]-2 must be nonzero.
 * Raw side bytes, wrapped squares, and quotient lowbyte tests are retained. */
void func_8006DD64(u8 *input)
{
    u8 *record=input;
    u8 *finishedRecord;

    u8 *scratch=(u8 *)0x1F800000;
    u8 *bank=D_800FF748;
    u32 firstHeading,angle,distance,difference,targetX,targetZ;
    u32 counter;
    s32 goal,threshold,delta;
    B(0x3A7)=1;
    B(0x3D1)=1;
    func_8005BD1C(record);
    firstHeading=func_8005B36C(S(2),S(6),SH(0x36),SH(0x66));
    if(SW(0x2B0)==1 || SW(0x2B0)==3) threshold=15-(u8)(B(0x3B9)/10U);
    else threshold=23-(u8)(B(0x3B9)/10U);
    if(B(0x38D)==SB(0x2A8) || B(0x38D)==SB(0x2A9)) {
        finishedRecord=record;
        B(0x396)=0;
        finishedRecord[0x397]=0;
        goto finish;
    }
    if(SB(0x29A)!=1) goto transition;
    {
        u32 side=B(0x399);
        s32 coordinate=S(2);
        if(side) {
            if(-coordinate>=-0x23E2) goto geometry;
            /* I02 */ __asm__ ("" : "=r"(record) : "0"(record));
        } else {
            if(coordinate>=-0x23E2) goto geometry;
        }
        {
            u8 *owners=scratch;
            owners+=B(0x398);
            if(owners[0x2CF]!=1 || SH(0x31C)>=threshold || SB(0x2A9)!=0) goto geometry;
        }
    }
transition:
    {
        func_8005BA30(record,14,15);
        angle=func_8005B7CC(B(0x3AA),firstHeading&255,56);
        {
            u32 facing=func_8005B7CC(angle&255,B(0x3AA),16);
            counter=W(0x3A0);
            B(0x3AA)=facing;
        }
        goto slow;
    }
storeSpeed:
    W(0x3A0)=counter-18;
    goto done;
geometry:
    {
        s32 currentX=*(s16 *)(CURRENT+2);
        u32 side=B(0x399);
        if(side) { if(currentX>=0) goto general; }
        else { if(currentX<=0) goto general; }
    }
    {
        u32 side=B(0x399);
        s32 coordinate=S(2);
        if(side) {
            if(-coordinate>=-0x1990) goto general;
            /* I03 */ __asm__ ("" : "=r"(record) : "0"(record));
        } else {
            if(coordinate>=-0x1990) goto general;
        }
    }
    {
        s32 magnitude;
        s32 numerator;
        u32 firstSquare;
        /* B06 */ register u32 verticalSquare __asm__("$3");
        /* B07 */ register s32 projected __asm__("$3");
        s32 targetGoal;
        u32 returned;
        magnitude=__builtin_abs(*(s16 *)(CURRENT+2));
        numerator=magnitude*7168;
        projected=(s16)(numerator/13088);
        projected-=0x3320;
        if(B(0x399)) {
            /* I07 */ __asm__ ("" : "=r"(record) : "0"(record));
            targetX=(u32)-projected;
        } else targetX=(u32)projected;
        targetGoal=(s16)targetX;
        returned=func_8005B36C(S(2),S(6),targetGoal,0);
        delta=S(2)-targetGoal;
        firstSquare=(u32)delta*(u32)delta;
        /* I08 */ __asm__ ("" : "=r"(firstSquare) : "0"(firstSquare));
        delta=S(6);
        verticalSquare=(u32)delta*(u32)delta;
        angle=returned;
        distance=func_800B1128(firstSquare+verticalSquare)&0xFC00;
        {
            u32 state=H(0x38E);
            u32 one;
            if(state==1) {
                if(distance<1024) {
                    one=1;
                    goto checkState;
                }
            }
            if(distance>=256) goto angular;
            one=1;
            state=*(u16 *)(record+0x38E);
checkState:
            if(state!=one) func_8005BA30(record,1,0);
            goto near;
        }
angular:
        difference=(firstHeading-angle)&255;
        if(difference>=129) {
            if((s32)((angle-firstHeading)&255)<16) goto setState;

            goto direct;
        } else {
            if((s32)difference>=16) {

                goto direct;
            }
        }
setState:
        {
            if(H(0x38E)!=5) func_8005BA30(record,5,0);
            B(0x3AA)=angle;
            B(0x3A4)=angle;
            W(0x3A0)=16;
            goto done;
        }
direct:
        func_80048AD8(record,angle&255,firstHeading&255,distance&65535);
        goto done;
    }
general:
    if(SW(0x2B0)==4 && ({ s32 checkedState=S(0x3BC);
         checkedState!=0; })) {
        u8 *current=CURRENT;
        /* B11 */ register s32 actualDelta __asm__("$2");
        /* B12 */ register u32 horizontalSquare __asm__("$5");
        /* B13 */ register u32 verticalSquare __asm__("$3");
        u32 combined;

        actualDelta=S(2);
        actualDelta-=*(s16 *)(current+2);
        horizontalSquare=(u32)actualDelta*(u32)actualDelta;
        actualDelta=S(6);
        actualDelta-=*(s16 *)(current+6);
        verticalSquare=(u32)actualDelta*(u32)actualDelta;
        combined=horizontalSquare+verticalSquare;

        if((s32)combined<=0x23FFFFF) {
            s32 attribute;
            u32 offset=B(0x392)*12+B(0x398)*264;
            attribute=((*(u32 *)(D_8010C330+offset)>>11)&127)+100;
            HH(0xF2)=(-736*attribute)/180-(D_8010C32F[offset]&15)+70;
            func_800484F8(S(2),S(6),(u16)(B(0x3B4)-2),2);
            {
                /* B15 */ register u32 capturedX __asm__("$20")=HH(0xF8);
                /* B16 */ register u32 capturedZ __asm__("$22")=HH(0xFC);
                /* I22 */ __asm__ ("" : "=r"(capturedX), "=r"(capturedZ) : "0"(capturedX), "1"(capturedZ));
                targetX=capturedX;
                targetZ=capturedZ;
            }
            goto coordinates;
        }
    }
    goal=0x3360;
    if(B(0x399)==0) goal=-0x3360;
    /* I23 */ __asm__ ("" : "=r"(goal) : "0"(goal));
    if(SH(0x2B4)==0x7FFF) {
        s32 vertical;
        angle=func_8005B36C((s16)goal,0,SH(0x46),SH(0x76));
        vertical=__builtin_abs(SH(0x76));
        if(vertical>=0x10F5) {
            s32 amount=(vertical-0x10F4)/80;
            if((u8)amount>=32) amount=32;
            angle=func_8005B7CC((B(0x399)<<7)&0x80,angle&255,(u8)amount);
        }
    } else {
        s32 simulatedX,simulatedZ;
        /* B17 */ register s32 actualDelta __asm__("$2");
        /* B18 */ register u32 horizontalSquare __asm__("$4");
        /* B19 */ register u32 verticalSquare __asm__("$3");
        u32 combined;

        {
            s32 impulse=-0x2D0;
            HH(0xF2)=impulse;
        }
        func_800489A8();
        simulatedX=SH(0xF8);
        actualDelta=S(2);
        actualDelta-=simulatedX;
        horizontalSquare=(u32)actualDelta*(u32)actualDelta;
        simulatedZ=SH(0xFC);
        actualDelta=S(6);
        actualDelta-=simulatedZ;
        verticalSquare=(u32)actualDelta*(u32)actualDelta;
        combined=horizontalSquare+verticalSquare;

        if((s32)combined<=0x18FFFFF &&
           (u32)func_8004968C(record,simulatedX,simulatedZ)<=0x3FFFFF) {
            u8 *selection=scratch;
            u8 *other;
            selection+=(B(0x399)^1)*2;
            other=bank+(u8)(selection[0x31E]%24U)*1000;
            angle=func_8005B36C((s16)goal,0,*(s16 *)(other+2),*(s16 *)(other+6));
        } else {
            angle=func_8005B36C((s16)goal,0,SH(0xF8),SH(0xFC));
        }
    }
    angle=func_8005B7CC((angle+4)&0xF8,(B(0x399)<<7)&0x80,48)&255;
    targetX=(u32)goal+(u32)func_8001E694(angle,0x280);
    targetZ=func_8001E5A4(angle,0x420);
coordinates:
    {
        s32 x=(s16)targetX;
        s32 z=(s16)targetZ;
        s32 actualDelta;
        u32 horizontalSquare;
        u32 verticalSquare;
        actualDelta=S(2);
        actualDelta-=x;
        horizontalSquare=(u32)actualDelta*(u32)actualDelta;
        actualDelta=S(6);
        actualDelta-=z;
        verticalSquare=(u32)actualDelta*(u32)actualDelta;
        distance=func_800B1128(horizontalSquare+verticalSquare);
        angle=func_8005B36C(S(2),S(6),x,z);
    }
    if(distance<64) {
        func_8005BA30(record,14,15);
near:
        {
            u32 facing=func_8005B7CC(firstHeading&255,B(0x3AA),16);
            counter=W(0x3A0);
            B(0x3AA)=facing;
            B(0x3A4)=facing;
        }
slow:
        if(counter>=19) goto storeSpeed;
        W(0x3A0)=0;
        goto done;
    }
    if((SH(0x2B4)==0x7FFF && distance<256) || distance<128) {
        func_80048FC4(record,angle&255,firstHeading&255,distance&65535);
        goto done;
    }
    if(distance<4096 && SB(0x2A9)) {
        u32 otherHeading=CURRENT[0x3A8];
        u32 inRange;
        difference=(angle-otherHeading)&255;
        inRange=difference>=129 ? (s32)((otherHeading-angle)&255)<33 : (s32)difference<33;
        if(inRange) {

            goto direct;
        }
    }
    if(distance>=1024) {
        HH(0xF8)=targetX;
        HH(0xFC)=targetZ;
        func_800479B8(record,1);
    } else func_80048D94(record,angle&255,firstHeading&255,distance&65535);
done:
    finishedRecord=record;
finish:
    func_8005B908(finishedRecord);
}

