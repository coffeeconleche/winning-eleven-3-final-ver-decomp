#include "common.h"

/* Observed guest accesses and consumed call views, not historical APIs. */
extern u8 D_800CB690;
extern u8 D_800FF6A4;
extern void func_800A7C2C(void);
extern void func_800A7D58(void);
extern void func_800987CC(u8 *, u32);
extern void func_80098968(void);
extern void func_800AB620(s32);
extern s32 func_800AD678(void);
extern s32 func_8001E6B8(s32);

#define BALL (*(u8 **)(scratch+0x2F4))
#define H(p,n) (*(s16 *)((p)+(n)))
#define W(p,n) (*(u32 *)((p)+(n)))

void func_800A7F04(void)
{
    u8 *p;
    u8 *averageRecord;
    register u8 *scratch __asm__("$17") = (u8 *)0x1F800000;
    register s32 capturedX __asm__("$16");

    register u16 x __asm__("$8");
    u16 y;
    u16 z;
    s32 ax, ay, b;
    s32 n;
    s32 nearAngle;
    register u32 angle __asm__("$11");
    u16 sourceX;
    u16 sourceY;
    u16 sourceZ;
    u16 currentX;
    u16 currentY;
    u16 currentZ;

    if (*(u8 *)0x1F8002FC == 1) return;
    {
        u32 timer=D_800CB690;
        if(timer) {
            timer--;
            D_800CB690=timer;
        }
    }
    {
        u8 *entryRecord=BALL;
        s32 entryCoordinate=H(entryRecord,2);
        s32 entryMagnitude=(entryCoordinate>=0 ? entryCoordinate : -entryCoordinate);
        if(entryMagnitude<0x32FF) return;
        nearAngle=0;
        if(entryCoordinate>0){
            register u32 loadedAngle __asm__("$2")=entryRecord[0x3A4];
            u32 reversedAngle;
            __asm__("" : : "r"(loadedAngle));
            angle=loadedAngle;
            reversedAngle=0U-angle;
            if((u8)reversedAngle<=128U) angle=reversedAngle;
        }else{
            register u32 loadedAngle __asm__("$4")=entryRecord[0x3A4];
            register u32 halfTurn __asm__("$2")=128U;
            register u32 difference __asm__("$3");
            difference=halfTurn-loadedAngle;
            if((u8)difference<=128U){
                angle=difference;
                goto entry_angle_ready;
            }
            goto entry_negative_angle;
early_average_y:
                H(averageRecord,4)=(H(averageRecord,4)-0x246)/2;
                func_800A7D58();
                return;
early_crossing_y:
                H(BALL,4)=y;
                H(BALL,6)=z;
                func_800A7D58();
                return;
entry_negative_angle:
            angle=loadedAngle-128U;
entry_angle_ready:;

        }
    }
    if ((u8)angle < 64U) nearAngle = 1;
    n = 0;
    if (D_800CB690 != 0) nearAngle = 0;
    {
    u8 *p=BALL;
    sourceX = H(p,0x3C2);
    sourceY = H(p,0x3C4);
    sourceZ = H(p,0x3C6);
    currentX = H(p,2);
    currentY = H(p,4);
    currentZ = H(p,6);
    }
    do {
        s32 quotient;
        register s32 quotientZ __asm__("$3");
        s32 quotientY;

        {
            quotient = ((s16)sourceX*(100-(u8)n)+(s16)currentX*(u8)n)/100;

            x = quotient;
        }
        {
            s32 weight=(u8)n;
            s32 inverse=100-weight;
             s32 previousY  = (s16)sourceY*inverse;
             s32 currentYPart  = (s16)currentY*weight;
             s32 previousZ  = (s16)sourceZ*inverse;
             s32 currentZPart  = (s16)currentZ*weight;
            s32 numeratorY=previousY+currentYPart;
            s32 numeratorZ=previousZ+currentZPart;
            quotientY=numeratorY/100;
            y=quotientY;
            quotientZ=numeratorZ/100;

        }
        {
            s32 coordinateX=(s16)quotient;
            register s32 magnitudeX __asm__("$5")=coordinateX;
            if(coordinateX<0) magnitudeX=-magnitudeX;
            ax=magnitudeX;
        }
        z=quotientZ;
        if (ax < 0x32FE) goto next_point;
        {
            u32 shiftedY=(u32)quotientY<<16;
            ay=(s32)shiftedY>>16;
        }
        if (ay < 0) ay = -ay;
        if (ay < 0x29E) {
            if ((u8)nearAngle != 0) {
                s32 distance=0x3A2;
                s32 sampleZ;
                register s32 threshold __asm__("$2");
                register s32 withinBoundary __asm__("$4");
                {
                    u32 shiftedZ=(u32)quotientZ<<16;
                    __asm__("" : : "r"(shiftedZ),"r"(quotientZ));
                    sampleZ=(s32)shiftedZ>>16;
                }
                if(sampleZ<0) sampleZ=-sampleZ;
                distance-=sampleZ;
                if(distance<0) distance=-distance;
                __asm__("" : : "r"(distance));
                threshold=32-(s32)((u8)angle>>1);
                withinBoundary=distance<threshold;
                if(withinBoundary && ax<0x3360) {
                    u8 *p=BALL;
                    register u32 word __asm__("$2")=H(p,6);
                    if((s32)word<0) word-=0x3A2; else word+=0x3A2;
                    H(p,6) = (word+(word>>31))>>1;
                    func_800A7D58();
                    return;
                }
                {
                s32 secondZ=(s16)z;
                register s32 magnitudeZ __asm__("$3")=secondZ;
                if(secondZ<0) magnitudeZ=-magnitudeZ;
                if ((u32)(magnitudeZ-0x373) < 0x5FU) {
                    register u8 *p __asm__("$5");
                    s32 a;
                    register u32 word __asm__("$2");
                    s32 reboundValue;
                    s32 previousMagnitude;
                    register s32 currentMagnitude __asm__("$3");
                    s32 sampleY;
                    if (0x3A2-magnitudeZ < 0) {
                        p = BALL;
                        a = H(p,6);
                        previousMagnitude=H(p,0x3C6);
                        currentMagnitude=a;
                        if(a<0) currentMagnitude=-currentMagnitude;
                        if(previousMagnitude<0) previousMagnitude=-previousMagnitude;
                        if((currentMagnitude=currentMagnitude<previousMagnitude)!=0) {
                            reboundValue = a < 0 ? -0x3D2 : 0x3D2;
                            goto rebound_z;
                        }
                        word = a >= 0 ? a+0x3A2 : a-0x3A2;
                        goto average_z;
                    }
                    p = BALL;
                    a = H(p,6);
                    previousMagnitude=H(p,0x3C6);
                    currentMagnitude=a;
                    if(a<0) currentMagnitude=-currentMagnitude;
                    if(previousMagnitude<0) previousMagnitude=-previousMagnitude;
                    if((currentMagnitude=currentMagnitude<previousMagnitude)!=0) {
                        word = a >= 0 ? a+0x3A2 : a-0x3A2;
average_z:
                        H(p,6) = (word+(word>>31))>>1;
                        func_800A7D58();
                            return;
                    }
                    /* Scheduling aid: preserve this initialized sample for the next projection.
                       The empty asm emits no instructions and has no memory clobber. */
                    __asm__("" : "=r"(y) : "0"(y));
                    sampleY=(s16)y;
                    if(sampleY<0) sampleY=-sampleY;
                    if(sampleY<0x247) {
                        reboundValue = a < 0 ? -0x372 : 0x372;
rebound_z:
                        H(p,6) = reboundValue;
                        func_800A7C2C();
                        {
                            u8 *postRecord=BALL;
                            s32 postCoordinate;
                            postCoordinate = H(postRecord,6);
                            postCoordinate=(postCoordinate>=0 ? postCoordinate : -postCoordinate);
                            if (postCoordinate == 0x372 && H(postRecord,4) < H(postRecord,0x3C4)) {
                                s32 clampValue = H(postRecord,2) < 0 ? -0x3361 : 0x3361;
                                H(postRecord,2) = clampValue;
                                {
                                    u8 *heightRecord = BALL;
                                    if(H(heightRecord,4)<-0x246) H(heightRecord,4)=-0x246;
                                }
                            }
                        }
                        return;
                    }
                    averageRecord=p;
                    goto early_average_y;
                }
                }
            }
            {
            /* Scheduling aid: preserve this initialized sample for the next projection.
               The empty asm emits no instructions and has no memory clobber. */
            __asm__("" : "=r"(x) : "0"(x));
{
            s32 cornerX=(s16)x;
            if(cornerX<0) cornerX=-cornerX;
            if(cornerX>=0x3321) {
                s32 cornerDistance=(s16)z;
                if(cornerDistance<0) cornerDistance=-cornerDistance;
                cornerDistance-=0x3A2;
                if(cornerDistance<0) cornerDistance=-cornerDistance;
                if(cornerDistance<32) {
                    u8 *cornerRecord=BALL;
                    s32 coordinateZ=H(cornerRecord,6);
                    s32 previousMagnitude=H(cornerRecord,0x3C6);
                    s32 currentMagnitude=(coordinateZ>=0 ? coordinateZ : -coordinateZ);
                    if(previousMagnitude<0) previousMagnitude=-previousMagnitude;
                    if(currentMagnitude<previousMagnitude){
                        if(previousMagnitude==0x372) return;
                        {
                            s32 clampValue=0x3D2;
                            if(coordinateZ<0) clampValue=-0x3D2;
                            H(cornerRecord,6)=clampValue;
                        }
                        {
                            u8 *clampRecord=BALL;
                            s32 coordinateX=H(clampRecord,2);
                            register s32 magnitudeX __asm__("$2")=coordinateX;
                            if(coordinateX<0) magnitudeX=-magnitudeX;
                            if(magnitudeX<0x3361) H(clampRecord,2)=coordinateX<0 ? -0x3361 : 0x3361;
                        }
                        {
                            u8 *modeRecord=BALL;
                            s32 modeValue=H(modeRecord,2);
                            if(modeValue>0){
                                modeValue=H(modeRecord,6);
                                if(modeValue>0) modeValue=1; else modeValue=3;
                            }else{
                                modeValue=H(modeRecord,6);
                                if(modeValue>0) modeValue=2; else modeValue=4;
                            }
                            D_800FF6A4=modeValue;
                        }
                        func_800987CC(BALL,1);
                    } else {
                        {
                            s32 clampValue=0x372;
                            if(coordinateZ<0) clampValue=-0x372;
                            H(cornerRecord,6)=clampValue;
                        }
                        {
                            u8 *clampRecord=BALL;
                            s32 coordinateX=H(clampRecord,2);
                            register s32 magnitudeX __asm__("$2")=coordinateX;
                            if(coordinateX<0) magnitudeX=-magnitudeX;
                            if(magnitudeX<0x3361) H(clampRecord,2)=coordinateX<0 ? -0x3361 : 0x3361;
                        }
                        {
                            u8 *modeRecord=BALL;
                            s32 modeValue=H(modeRecord,2);
                            if(modeValue>0){
                                modeValue=H(modeRecord,6);
                                if(modeValue>0) modeValue=1; else modeValue=3;
                            }else{
                                modeValue=H(modeRecord,6);
                                if(modeValue>0) modeValue=2; else modeValue=4;
                            }
                            D_800FF6A4=modeValue;
                        }
                        func_800987CC(BALL,0);
                    }
                    return;
                }
            }
        }
        }
            }
        {
            register s32 incomingY __asm__("$5");
            s32 contactDistance;
            {
                s32 rangeZ=(s16)z;
                if(rangeZ<0) rangeZ=-rangeZ;
                if(rangeZ>=0x3D2 || D_800CB690!=0) goto next_point;
            }
            {
                register u32 shiftedY __asm__("$2")=(u32)y<<16;

                incomingY=(s32)shiftedY>>16;
            }
            {
                s32 magnitudeY=incomingY;
                register s32 offsetY __asm__("$2");
                if(incomingY<0) magnitudeY=-magnitudeY;
                offsetY=0x272-magnitudeY;
                contactDistance=offsetY;
                if(offsetY<0) contactDistance=-contactDistance;
            }
        if (contactDistance < 32) {
            s32 crossingX=(s16)x;
            if(crossingX<0) crossingX=-crossingX;
            if(crossingX<0x3320) {
                goto early_crossing_y;
            }
        }
        {
        s32 eligible=contactDistance<42;
        if(eligible) {
            s32 bounceY=incomingY;
            __asm__("" : : "r"(bounceY));
            {
                register u32 shiftedX __asm__("$2")=(u32)x<<16;
                capturedX=(s32)shiftedX>>16;
            }
            b = capturedX;
            if (capturedX < 0) b = -b;
            if (b < 0x3360) {
                register u8 *bounceRecord __asm__("$4")=BALL;
                s32 previousHeight=H(bounceRecord,0x3C4);
                s32 currentHeight=H(bounceRecord,4);
                currentHeight=currentHeight<previousHeight;
                if(currentHeight) {
                    s32 belowHeight=bounceY < -0x251;
                    if(belowHeight) { p=bounceRecord; goto interpolate_y; }
                    H(bounceRecord,4) = -0x246;
                    {
                        s32 randomValue=func_800AD678();
                        register s32 remainder __asm__("$2")=randomValue%5;
                        s32 increment;
                        u8 *randomRecord=BALL;
                        register u32 magnitude __asm__("$5")=W(randomRecord,0xC);
                        /* This signed-word view folds to old PsyQ GCC2's nontrapping
                           abssi2 pattern. Negation stays unsigned; converting its
                           bits back to s32 uses the guest two's-complement view.
                           Other compilers use the unsigned result directly. */
#if defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_ABS)
                        {
                            s32 signedVelocity=(s32)magnitude;
                            s32 absoluteWord=signedVelocity>=0?signedVelocity:(s32)(0U-(u32)signedVelocity);
                            magnitude=(u32)absoluteWord;
                        }
#else
                        magnitude=(s32)magnitude<0?0U-magnitude:magnitude;
#endif
                        increment=(remainder+6)*736;
                        magnitude+=increment;
                        W(randomRecord,0xC)=magnitude;
                    }
                    bounceRecord = BALL;
                    W(bounceRecord,0x3A0) = W(bounceRecord,0x3A0)*6U/10U+1000U;
                    bounceRecord = BALL;
                    {
                        s32 coordinate=H(bounceRecord,6);
                        register s32 magnitude __asm__("$2")=coordinate;
                        if(coordinate<0) magnitude=-magnitude;
                        if(magnitude>=0x373) {
                            s32 clampValue=0x372;
                            if(coordinate<0) clampValue=-0x3B2;
                            H(bounceRecord,6)=clampValue;
                            goto reload_bounce;
                        }
                    }
                    goto finish_bounce;
                }
                {
                    register s32 belowHeight __asm__("$2")=incomingY < -0x292;
                    if(!belowHeight) { p=bounceRecord; goto interpolate_y; }
                }
                H(bounceRecord,4) = -0x2A2;
                {
                    u8 *velocityRecord=BALL;
                    W(velocityRecord,0xC)=(s32)(0U-(W(velocityRecord,0xC)<<3))/10-32;
                }
                if (func_8001E6B8(10) == 5) {
                    u32 halfTurn=128;
                    bounceRecord = BALL;
                    {
                        register u32 storedAngle __asm__("$3")=bounceRecord[0x3A4];
                        halfTurn-=storedAngle;
                        bounceRecord[0x3A4]=halfTurn;
                    }
                    bounceRecord = BALL;
                    {
                        register u32 averageWord __asm__("$2")=H(bounceRecord,2)<0 ? capturedX-0x3320 : capturedX+0x3320;
                        H(bounceRecord,2)=(averageWord+(averageWord>>31))>>1;
                    }
                    {
                        u8 *speedRecord=BALL;
                        W(speedRecord,0x3A0)=(W(speedRecord,0x3A0)>>1)+4000U;
                    }
                    func_800AB620(0x515);
                    {
                        u8 *metadataRecord=BALL;
                        *(u32 *)(scratch+0x2B0)=13;
                        D_800CB690=5;
                        H(metadataRecord,0x3C8)=0;
                    }
                    *(u16 *)(scratch+0x31C) = 8;
                    return;
                }
                bounceRecord = BALL;
                W(bounceRecord,0x3A0) = W(bounceRecord,0x3A0)*7U/10U+2000U;
                goto reload_bounce;
interpolate_y:
    H(p,4) = y;
interpolate_yz:
    H(BALL,6) = z;
    func_800A7D58();
    return;
reload_bounce:
                bounceRecord=BALL;
finish_bounce:
                {
                    s32 coordinate=H(bounceRecord,2);
                    s32 magnitude=(coordinate>=0 ? coordinate : -coordinate);
                    if(magnitude>=0x3361) {
                        s32 clampValue=0x3361;
                        if(coordinate<0) clampValue=-0x3361;
                        H(bounceRecord,2)=clampValue;
                    }
                }
                bounceRecord = BALL;
                {
                    s32 coordinate=H(bounceRecord,2);
                    register s32 magnitude __asm__("$2")=coordinate;
                    if(coordinate<0) magnitude=-magnitude;
                    if(magnitude<0x3320) {
                        s32 clampValue=0x3320;
                        if(coordinate<0) clampValue=-0x3320;
                        H(bounceRecord,2)=clampValue;
                    }
                }
                func_800AB620(0x515);
                {
                    u8 *metadataRecord=BALL;
                    *(u32 *)(scratch+0x2B0)=13;
                    D_800CB690=5;
                    H(metadataRecord,0x3C8)=0;
                }
                bounceRecord = BALL;
                *(u16 *)(scratch+0x31C) = 8;
                {
                s32 currentMagnitude=H(bounceRecord,6);
                s32 previousMagnitude=H(bounceRecord,0x3C6);
                if(currentMagnitude<0) currentMagnitude=-currentMagnitude;
                if(previousMagnitude<0) previousMagnitude=-previousMagnitude;
                if(previousMagnitude<currentMagnitude && H(bounceRecord,4)==-0x246) {
                    {
                        s32 clampValue=H(bounceRecord,2)<0 ? -0x3361 : 0x3361;
                        H(bounceRecord,2)=clampValue;
                    }
                    bounceRecord = BALL;
                    {
                        s32 coordinate=H(bounceRecord,6);
                        register s32 magnitude __asm__("$2")=coordinate;
                        if(coordinate<0) magnitude=-magnitude;
                        if(magnitude>=0x373) {
                            s32 clampValue=0x372;
                            if(coordinate<0) clampValue=-0x3B2;
                            H(bounceRecord,6)=clampValue;
                        }
                    }
                }
                }
                return;
            }
        }
        }
        }
        {
        register s32 finalX __asm__("$2")=(s16)x;
        if(finalX<0) finalX=-finalX;
        if((u32)(finalX-0x3321)<0x2A4U) {
            s32 finalY=(s16)y;
            register s32 magnitudeY __asm__("$5")=finalY;
            s32 finalDistance;
            if(finalY<0) magnitudeY=-magnitudeY;
            finalDistance=0x272-magnitudeY;
            if(finalDistance<0) finalDistance=-finalDistance;
            if(finalDistance<32) {
                u8 *boundaryRecord=BALL;
                if(H(boundaryRecord,4)<H(boundaryRecord,0x3C4)) {
                    register s32 belowHeight __asm__("$2")=magnitudeY<0x273;
                    if(!belowHeight) {
                        H(boundaryRecord,4)=y;
                        H(BALL,6)=z;
                        func_800A7D58();
                        return;
                    }
                    H(boundaryRecord,4)=-0x246;
                    H(boundaryRecord,0x3C4)=-0x246;
                    {
                        u8 *clampRecord=BALL;
                        s32 coordinate=H(clampRecord,6);
                        register s32 magnitude __asm__("$2")=coordinate;
                        if(coordinate<0) magnitude=-magnitude;
                        if(magnitude>=0x393) {
                            s32 clampValue=0x391;
                            if(coordinate<0) clampValue=-0x391;
                            H(clampRecord,6)=clampValue;
                            clampRecord=BALL;
                        }
                        coordinate=H(clampRecord,0x3C6);
                        magnitude=coordinate;
                        if(coordinate<0) magnitude=-magnitude;
                        if(magnitude>=0x393) {
                            s32 clampValue=0x391;
                            if(coordinate<0) clampValue=-0x391;
                            H(clampRecord,0x3C6)=clampValue;
                        }
                    }
                    {
                        u8 *clampRecord=BALL;
                        s32 coordinate=H(clampRecord,2);
                        register s32 magnitude __asm__("$2")=coordinate;
                        if(coordinate<0) magnitude=-magnitude;
                        if(magnitude<0x3361) {
                            s32 clampValue=0x3361;
                            if(coordinate<0) clampValue=-0x3361;
                            H(clampRecord,2)=clampValue;
                        }
                    }
                }else{
                    s32 coordinate=H(boundaryRecord,2);
                    s32 magnitude=(coordinate>=0 ? coordinate : -coordinate);
                    if(magnitude<0x3361) {
                            s32 clampValue=0x3361;
                            if(coordinate<0) clampValue=-0x3361;
                            H(boundaryRecord,2)=clampValue;
                        }
                    H(BALL,4)=0x285;
                    *(u16 *)(scratch+0xE0)=2;
                    func_80098968();
                }
                return;
            }
        }
        }
next_point:
        n++;
    } while ((u8)n < 101U);
    return;
}
