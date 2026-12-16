#include "common.h"

extern u8 D_800FF748[];
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern s32 func_8001E6B8(s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_8004E5A8(u32);
extern s32 func_8009462C(u8 *, u32, u32, s32, s32);
extern void func_80059E4C(void);

#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define S(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
/* Native signed MULT low word, without signed 32-bit overflow. */
#define MUL(a,b) ((u32)((long long)(s32)(a)*(s32)(b)))

void func_8007950C(u8 *actor)
{
    u8 *record = actor;
    u8 *bank = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *selected;
    u8 *descriptor;
    s32 dx;
    s32 actorX;
    s32 targetX, targetZ, otherX;
    register s32 otherZ __asm__("$10");
    s32 actorZ;
    s32 baseline;
    s32 angle;
    s32 work;
    register s32 difference __asm__("$4");
    s32 scaled;
    register s32 heading __asm__("$5");
    u32 finalPhase;

    s32 randomValue;
    register s32 quotient __asm__("$4");
    u32 distance;
    u32 secondDistance;
    u32 descSquareX, descSquareZ, targetSquareX, targetSquareZ;

    switch (B(record,0x397)) {
    case 0: {
        s32 savedPhase;
        register s32 savedX __asm__("$4");
        s32 savedZ;
        register s32 nextState __asm__("$2");
        register s32 timer __asm__("$2");
        func_8005BA30(record,73,0);
        savedPhase = B(record,0x3AA);
        B(record,0x3D1) = 0;
        W(record,0x3A0) = 0;
        B(record,0x3AB) = savedPhase;
        B(record,0x3AC) = func_8001E6B8(2);
        timer = func_8001E6B8(40)+16;
        savedX = H(record,2);
        B(record,0x3B0) = timer;
        nextState = B(record,0x397);
        nextState++;
        savedZ = H(record,6);
        H(record,0x3C6) = savedX;
        H(record,0x3C8) = savedZ;
        B(record,0x397) = nextState;
        return;
    }
    case 1: {
        u8 *descriptor;
        s32 timer;

        s32 x, z;
        register s32 dx __asm__("$2");
        register u32 distance __asm__("$5");
        register u32 secondDistance __asm__("$3");
        timer = B(record,0x3B0);
        if (timer != 0) {
            B(record,0x3B0) = timer-1;
        } else {
            func_8005BD1C(record);
            if (B(record,0x390) == 15) {
                func_8005BA30(record,73,0);
                B(record,0x3AC) = func_8001E6B8(2);
                B(record,0x3B0) = func_8001E6B8(40)+16;
            }
        }
        selected = bank+(u8)((u32)B(scratch,0x2AD)%24)*1000;

        descriptor = (u8 *)W(scratch,0x2F4);
        dx = S(selected,2);
        dx -= S(descriptor,2);
        distance = MUL(dx,dx);
        dx = S(selected,6);
        dx -= S(descriptor,6);
        secondDistance = MUL(dx,dx);
        secondDistance = distance+secondDistance;
        if ((s32)secondDistance <= 0x3FFFF) {
            if (func_8001E6B8(3) == 0 && !(B(record,0x38D)&1)) {
                func_8005BA30(record,73,0);
                timer = 4;
            } else {
                register u8 *goal __asm__("$2");
                s32 goalX;
                s32 firstX;
                register s32 goalZ __asm__("$2");
                register u32 squareZ __asm__("$6");
                register s32 secondX __asm__("$2");
                func_8005BA30(record,74,0);
                goal = (u8 *)W(scratch,0x2F4);
                goalX = S(goal,2);
                if (B(selected,0x399)) firstX=goalX+0x3320;
                else firstX=goalX-0x3320;
                goalZ = S(goal,6);
                squareZ = MUL(goalZ,goalZ);
                if (B(selected,0x399)) secondX=goalX+0x3320;
                else secondX=goalX-0x3320;
                secondDistance = MUL(firstX,secondX)+squareZ;
                /* Initialized wrapped distance, consumed by both thresholds. */
                __asm__ volatile ("" : "=r"(secondDistance) : "0"(secondDistance));
                if (secondDistance > 0x2A3FFFFU) {
                    if (secondDistance <= 0x3FFFFFFU) timer=func_8001E6B8(4)+3;
                    else if (S(selected,0x3C8)) timer=func_8001E6B8(2)+1;
                    else timer=func_8001E6B8(4)+4;
                } else timer=func_8001E6B8(4)+4;
                B(record,0x3B0) = timer;
                timer=B(record,0x397);
                timer++;
            }
            B(record,0x397)=timer;
        }
        x = H(record,0x3C6);
        z = H(record,0x3C8);
        H(record,2) = x;
        H(record,6) = z;
        return;
    }
    case 2:
        B(record,0x3B0)--;
        if (B(record,0x3B0) == 0) {
            H(record,0x3CA) = func_8001E6B8(2)-4;
            if (func_8001E6B8(2)) H(record,0x3CC)=func_8001E6B8(8);
            else H(record,0x3CC)=0;
            B(record,0x397)++;
        }
        break;
    case 3:
        func_8005BD1C(record);
        switch (B(record,0x390)) {
        case 10: case 11: case 12: case 13: case 14: case 15: {
            register s32 delta __asm__("$4");
            s32 phase;
            s32 direction;
            delta = S(record,0x3CC);
            direction = B(record,0x3AC);
            phase = B(record,0x3AA);
            if (direction) phase-=delta;
            else phase+=delta;
            B(record,0x3AA)=phase;
            phase=(u8)phase;
            H(record,0x26)=((448-phase)%256)<<4;
            H(record,4)=H(record,4)-H(record,0x3CA);
            break;
        }
        case 16: case 17: case 18: case 19: case 20: {
            register s32 delta __asm__("$4");
            s32 phase;
            s32 direction;
            delta = S(record,0x3CC);
            direction = B(record,0x3AC);
            phase = B(record,0x3AA);
            if (direction) phase-=delta;
            else phase+=delta;
            B(record,0x3AA)=phase;
            phase=(u8)phase;
            H(record,0x26)=((448-phase)%256)<<4;
            H(record,4)=H(record,4)+H(record,0x3CA);
            break;
        }
        case 21: H(record,4)=0; break;
        case 30: B(record,0x396)=0; B(record,0x397)=0; break;
        }
        break;
    case 4:
        if (B(scratch,0x29A) == 1) {
            B(record,0x3B0)=func_8001E6B8(12)+16;
            B(record,0x397)++;
        }
        break;
    case 5:
        B(record,0x3B0)--;
        if (B(record,0x3B0) == 0) B(record,0x397)++;
        break;
    case 6:
        func_8005BD1C(record);
        B(record,0x390)=14;
        B(record,0x396)=0;
        B(record,0x397)=0;
        break;
    }

    descriptor=(u8 *)W(scratch,0x2F4);
    actorX=S(record,2);
    otherX=S(descriptor,2);
    dx=actorX-otherX;
    descSquareX=MUL(dx,dx);
    actorZ=S(record,6);
    otherZ=S(descriptor,6);
    dx=actorZ-otherZ;
    descSquareZ=MUL(dx,dx);
    targetX=(s16)H(scratch,0x36);
    dx=actorX-targetX;
    targetSquareX=MUL(dx,dx);
    targetZ=(s16)H(scratch,0x66);
    dx=actorZ-targetZ;
    targetSquareZ=MUL(dx,dx);
    {
        s32 headingByte;
        headingByte=B(descriptor,0x3A4);
        baseline=headingByte-128;
    }
    distance=descSquareX+descSquareZ;
    secondDistance=targetSquareX+targetSquareZ;
    if ((s32)distance < (s32)secondDistance) {
        targetX=otherX;
        targetZ=otherZ;
    }
    angle=func_8005B36C(actorX,actorZ,targetX,targetZ);
    difference=angle-baseline;
    {
        register u32 differenceByte __asm__("$2");
        differenceByte=(u8)difference;
        if (differenceByte > 128) work=baseline-angle;
        else work=difference;
    }
    if ((u8)work >= 61) work=60;
    randomValue=func_8001E6B8(3);
    {
        s32 magnitude;
        magnitude=(u8)work;
        scaled=11*magnitude;
        quotient=randomValue/10;
    }
    {
        u8 *headingPointer;
        headingPointer=(u8 *)W(scratch,0x2F4);
        heading=B(headingPointer,0x3A4);
    }

    scaled+=quotient;
    {
        s32 headingDifference;
        s32 weight;
        u32 oldHeadingByte;
        headingDifference=angle-heading-128;
        if ((u8)headingDifference>128) {
            oldHeadingByte=(u8)baseline;
            heading+=16;
        } else {
            oldHeadingByte=(u8)baseline;
            heading-=16;
        }
        heading=(u8)heading;
        weight=128;

        weight-=scaled;
        baseline=func_8005B7CC(oldHeadingByte,heading,(u8)weight);
    }
    /* Initialized blend result, narrowed and consumed by both following calls. */
    __asm__("" : "=r"(baseline) : "0"(baseline));
    finalPhase=(u8)baseline;

    if ((u8)func_8009462C(record,10,finalPhase,0,func_8004E5A8(finalPhase))) {

        selected=bank+(u8)((u32)B(scratch,0x2AB)%24)*1000;

        if (B(record,0x399)!=B(selected,0x399)) func_80059E4C();
    }
}
