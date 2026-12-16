#include "common.h"

/* Resident actor/action update, 0x800434D4..0x8004419B (3272 bytes).
 * Known callers pass an actor and a word whose low byte is the phase.
 * Only that byte is consumed; record/field names remain provisional.
 * Guest pointers denote valid aligned PS1 storage, not complete host layouts.
 *
 * Exact profile: GCC 2.7.2.SN16.3.7.0003, -quiet -O2 -G0.
 * Initialized register handoffs preserve measured allocation and callback/load
 * chronology. Empty asm contains no opcodes. The guarded h/x operations read
 * HI solely from the immediately initialized complete unsigned product; l/0
 * handoffs preserve the initialized scalar product's low word in hardware LO.
 * Neither operation assumes an incoming HI/LO value or uses a union projection.
 *
 * Unsigned reciprocal references over every u32 n are:
 * /24: h=((u64)n*0xAAAAAAAB)>>32, q=h>>4.
 * /5:  h=((u64)n*0xCCCCCCCD)>>32, q=h>>2.
 * /7:  h=((u64)n*0x24924925)>>32, q=(h+((n-h)>>1))>>2.
 * WE3_PORTABLE_DIVISION and other compiler/architecture views use ordinary
 * complete-domain unsigned division and multiplication instead. A future
 * native backend must also replace guest addresses and PS1 register bindings.
 *
 * Coordinate differences are signed halfword differences; squares and sums
 * wrap as u32. Explicit signed reinterpretations preserve native comparisons.
 * Point variables retain their observable low halfwords; correction additions
 * are explicitly unsigned before narrowing. No signed left shift is used.
 */
#define F(T,P,O) (*(T *)((u8 *)(P)+(O)))
#define SQ(X) ((u32)(X)*(u32)(X))
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define LOCAL_SQUARE(X) ({u32 difference=(u32)(X);u32 square=difference*difference;u32 low;__asm__("" : "=l"(low) : "0"(square));low;})
#else
#define LOCAL_SQUARE(X) SQ(X)
#endif
extern u8 D_800FF748[],D_8010C330[];
extern u32 func_80049D94(u8 *),func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32),func_800B1128(u32);
extern s32 func_8005CE14(u32),func_800550C8(u8 *),func_8001E694(u32,s32),func_8001E5A4(u32,s32),func_8001E6B8(s32);
extern void func_800676C4(u32,s16,s16,u8),func_8005BA30(u8 *,u32,u32),func_8005C2AC(u8 *,u8,u8,u8,u8);

/* Fully initialized product -> actual hardware HI projection. No union view. */
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define Q24(n,nr,mr,qr) ({register u32 numerator __asm__(nr)=(n);register u32 magic __asm__(mr);unsigned long long product;u32 hardwareHigh;register u32 high __asm__("$9");register u32 quotient __asm__(qr);magic=0xAAAAAAABU;product=(unsigned long long)numerator*magic;__asm__("" : "=h"(hardwareHigh) : "x"(product));high=hardwareHigh;__asm__("" : : "r"(high));quotient=high>>4;__asm__("" : : "r"(quotient));quotient;})
#else
#define Q24(n,nr,mr,qr) ((n)/24U)
#endif
#define ROW(n,ir,orr,nr,mr,qr) ({register u32 id __asm__(nr)=(n);u32 quotient=Q24(id,nr,mr,qr);register u32 reduced=(u8)(id-quotient*24U);register u32 offset __asm__(orr)=reduced*1000U;register u8 *base __asm__("$9");base=D_800FF748;__asm__("" : "=r"(base) : "0"(base));(u8*)((u32)base+offset);})



#define SCRATCH_DISTANCE(record,xoff,zoff) ({ register u32 raw; register s32 coordinate __asm__("$2"); register u32 xSquare __asm__("$4"),zSquare __asm__("$3"); raw=F(u16,scratch,xoff); coordinate=F(s16,record,2); raw<<=16;  raw=(s32)raw>>16;  coordinate-=(s32)raw; __asm__(""); xSquare=SQ(coordinate); raw=F(u16,scratch,zoff); coordinate=F(s16,record,6); raw<<=16;  raw=(s32)raw>>16;  coordinate-=(s32)raw;  zSquare=SQ(coordinate);  xSquare+zSquare; })


#define PROJECT(strength) ({ register u32 horizontal __asm__("$16"); register u32 vertical; u32 phaseArgument; s32 horizontalResult,verticalResult; horizontal=(u8)phase; __asm__("" : "=r"(horizontal) : "0"(horizontal)); horizontalResult=func_8001E694(horizontal,strength); phaseArgument=horizontal; horizontal=(u32)F(u16,scratch,0x3E)+(u32)horizontalResult; tx=horizontal; verticalResult=func_8001E5A4(phaseArgument,strength);  horizontal<<=16;  vertical=(u32)F(u16,scratch,0x6E)+(u32)verticalResult; tz=vertical;  vertical<<=16;  func_8005B36C(F(s16,actor,2),F(s16,actor,6),(s32)horizontal>>16,(s32)vertical>>16); })

#define SIDE_CURSOR(value) ({register u32 offset=(value);register u8 *cursor __asm__("$2");__asm__("" : "=r"(offset) : "0"(offset));cursor=scratch+offset;cursor;})

#define WORD_BOUND(value) ({ register u32 bound __asm__("$2")=(value);  bound; })

#define POINT_DISTANCE(record,px,pz) ({ register u32 raw; register s32 coordinate __asm__("$2"); register u32 xSquare __asm__("$4"),zSquare __asm__("$3"); raw=(u32)(px)<<16; coordinate=F(s16,record,2);  raw=(s32)raw>>16;  coordinate-=(s32)raw;  xSquare=LOCAL_SQUARE(coordinate); raw=(u32)(pz)<<16; coordinate=F(s16,record,6);  raw=(s32)raw>>16;  coordinate-=(s32)raw; __asm__("" : : "r"(coordinate)); zSquare=LOCAL_SQUARE(coordinate); __asm__("" : : "r"(xSquare),"r"(zSquare)); xSquare+zSquare; })
#define MODEL_FLAGS_VALUE(value,fr,sr) ({ register u32 firstIndex=(value); register u32 offset __asm__("$3"); register u32 secondIndex __asm__(sr); register u32 secondOffset; register u32 word;  offset=firstIndex<<1;  offset+=firstIndex;  secondIndex=actor[0x398];  offset*=4U; secondOffset=secondIndex*264U;  offset+=secondOffset; word=F(u32,D_8010C330,offset);  (word>>4)&1; })

#define MODEL_FLAGS(fr,sr) MODEL_FLAGS_VALUE(actor[0x392],fr,sr)
#define KEY_ROW(n) ({register u32 id=(n);register u32 quotient=Q24(id,"$4","$2","$2");register u32 reduced __asm__("$3");register u32 offset __asm__("$2");register u8 *base __asm__("$9");reduced=(u8)(id-quotient*24U);offset=reduced*1000U;base=D_800FF748;__asm__("" : "=r"(base) : "0"(base));base+offset;})
s32 func_800434D4(u8 *actor, u8 angle) {
    register u8 *scratch __asm__("$20")=(u8 *)0x1F800000;
    register u8 *other;
    register u32 dist;
    register s32 ox;
    register s32 oz;
    register s32 phase __asm__("$22");
    register s32 heading;
    register u32 headingResult __asm__("$2");
    u16 tx;
    u16 tz;
    u8 delta;
    register u32 speed __asm__("$19");
    u32 limit;
    s32 v;
    if(actor[0x39A] && !scratch[0x328])return 0;
    {
        register s32 eligibilityKey;
        register u8 *eligibilityCursor __asm__("$3");
        register u32 sideOffset __asm__("$2")=actor[0x399]*2;
        eligibilityKey=actor[0x38D];
        __asm__("" : "=r"(sideOffset) : "0"(sideOffset));
        eligibilityCursor=scratch+sideOffset;
        if(eligibilityKey!=eligibilityCursor[0x31E] && eligibilityKey!=eligibilityCursor[0x31F])return 0;
    }
    func_800676C4(actor[0x399], F(s16, actor, 2), F(s16, actor, 6), 0);
    other=ROW(func_80049D94(actor)&255, "$2", "$3", "$2", "$3", "$4");
    if(other[0x396]==13)return 0;
    {
        register u32 rawCoordinate __asm__("$3");
        register s32 actorCoordinate;
        register s32 scratchX;
        register u32 squareX __asm__("$5"), squareZ __asm__("$3");
        register s32 nearGoal;
        rawCoordinate=F(u16, scratch, 0x44);
        actorCoordinate=F(s16, actor, 2);
        rawCoordinate<<=16;
        scratchX=(s32)rawCoordinate>>16;
        actorCoordinate-=scratchX;
        squareX=SQ(actorCoordinate);
        rawCoordinate=F(u16, scratch, 0x74);
        actorCoordinate=F(s16, actor, 6);
        rawCoordinate<<=16;
        
        rawCoordinate=(s32)rawCoordinate>>16;
        actorCoordinate-=(s32)rawCoordinate;
        squareZ=SQ(actorCoordinate);
        dist=squareX+squareZ;
        if(actor[0x399]) {
            nearGoal=-scratchX < -0x32DF;
            if(!nearGoal)goto next;
            __asm__("" : : "r"(scratchX));
        }
        else {
            nearGoal=scratchX < -0x32DF;
            if(!nearGoal)goto next;
        }
        if(!scratch[0x2A9] && (s16)F(u16, scratch, 0x31C)>=9) {
            {
                register s32 magnitude=(s16)F(u16, scratch, 0x74);
                if(magnitude<0)magnitude=-magnitude;
                v=magnitude;
            }
            if(v<0x400 && (s16)F(u16, scratch, 0x5C)>=-256) {
                {
                    register u32 id;
                    register u32 arithmeticWord;
                    unsigned long long product;
                    u32 hardwareHigh;
                    register u32 high __asm__("$9");
                    register u32 quotient __asm__("$8");
                    register u32 reduced;
                    register u32 offset __asm__("$3");
                    register u8 *base __asm__("$9");
                    register s32 fromX __asm__("$4"), fromZ __asm__("$5");
                    register u32 toX __asm__("$6"), toZ;
                    id=(u8)func_8005CE14(actor[0x38D]);
                    __asm__("");
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
                    arithmeticWord=0xAAAAAAABU;
                    product=(unsigned long long)id*arithmeticWord;
#endif
                    fromX=F(s16, actor, 2);
                    toX=F(u16, scratch, 0x42);
                    fromZ=F(s16, actor, 6);
                    toZ=F(u16, scratch, 0x72);
                    toX=(u32)((s32)(toX<<16)>>16);
                    toZ=(u32)((s32)(toZ<<16)>>16);
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
                    __asm__("" : "=h"(hardwareHigh) : "x"(product),"r"(toZ));
                    high=hardwareHigh;
                    __asm__("" : : "r"(high));
                    quotient=high>>4;
#else
                    quotient=id/24U;
#endif
                    __asm__("" : : "r"(quotient));
                    reduced=(u8)(id-quotient*24U);
                    offset=reduced*1000U;
                    base=D_800FF748;
                    __asm__("" : "=r"(base) : "0"(base));
                    other=base+offset;
                    heading=func_8005B36C(fromX, fromZ, (s32)toX, (s32)toZ);
                }
                if((u8)(heading-func_8005B36C(F(s16, actor, 2), F(s16, actor, 6), F(s16, other, 2), F(s16, other, 6)))>128) {
                    if((((s32)func_8005B36C(F(s16, actor, 2), F(s16, actor, 6), F(s16, other, 2), F(s16, other, 6))-heading)&255)<24) {
                        __asm__("" : : );
                        goto next;
                    }
                }
                else if(((heading-(s32)func_8005B36C(F(s16, actor, 2), F(s16, actor, 6), F(s16, other, 2), F(s16, other, 6)))&255)<24)goto next;
                if(dist<=0x2A3FFF && F(s16, other, 0x3BC)) {
                    {
                        register u32 turnDistance;
                        register s32 turnWord;
                        register u32 facing=actor[0x3AA];
                        turnWord=heading-facing;
                        turnDistance=turnWord&255;
                        if(turnDistance>128) {
                            turnWord=facing-heading;
                            turnWord=(turnWord&255)<81;
                            if(turnWord)goto early_success;
                            goto next;
                        }
                        else {
                            turnWord=(s32)turnDistance<81;
                            if(!turnWord)goto next;
                        }
                    }
                    early_success: actor[0x396]=13;
                    actor[0x397]=0;
                    return 1;
                }
            }
        }
    }
    next: {
        register s32 ballX=F(s16, F(u8 * volatile, scratch, 0x2F4), 2);
        if(F(volatile u8, actor, 0x399))ballX=-ballX;
        if(ballX>=-0x1DE2)return 0;
    }
    other=ROW(SIDE_CURSOR((actor[0x399]^1)*2)[0x31E], "$3", "$2", "$3", "$2", "$4");
    {
        register u32 owner __asm__("$3")=scratch[0x2A9];
        if(other[0x38D]!=owner)return 0;
    }
    {
        register u8 *ballView=F(u8 *, scratch, 0x2F4);
        register s32 coordinate __asm__("$2");
        register s32 ballX;
        register s32 ballZ;
        register u32 actorXSquare __asm__("$6"), actorZSquare __asm__("$5"), otherXSquare, otherZSquare __asm__("$10"), actorDistance __asm__("$3");
        coordinate=F(s16, actor, 2);
        ballX=F(s16, ballView, 2);
        coordinate-=ballX;
        actorXSquare=SQ(coordinate);
        ballZ=F(s16, ballView, 6);
        coordinate=F(s16, actor, 6);
        coordinate-=ballZ;
        actorZSquare=SQ(coordinate);
        ox=F(s16, other, 2);
        ballX=ox-ballX;
        __asm__("" : : "r"(ballX));
        otherXSquare=SQ(ballX);
        oz=F(s16, other, 6);
        ballZ=oz-ballZ;
        __asm__("" : : "r"(ballZ));
        otherZSquare=SQ(ballZ);
        actorDistance=actorXSquare+actorZSquare;
        __asm__("" :  : "r"(otherXSquare));
        if((s32)(otherXSquare+otherZSquare)>=(s32)actorDistance)return 0;
    }
    {
        register s32 goalX=-0x3320;
        if(!other[0x399])goalX=0x3320;
        phase=func_8005B36C(ox, oz, goalX, 0);
    }
    
    {
        register u32 action=other[0x396];
        if(action!=4 && action!=9 && action!=30)return 0;
    }
    __asm__("" : : "m"(angle));
    {
        register u32 inputPhase __asm__("$9")=angle;
        register u8 phaseDifference=phase-inputPhase;
        if(phaseDifference<=128)delta=phaseDifference;
        else delta=inputPhase-phase;
    }
    if(!func_800550C8(other))return 0;
    dist=SCRATCH_DISTANCE(actor, 0x36, 0x66);
    if(dist>0x190000)return 0;
    angle=PROJECT(0x180);
    if((dist<=WORD_BOUND(0x23FFF) && delta>=50) || delta>=96 || other[0x396]==9 || F(u32, scratch, 0x2B0)==4) {
        if(dist>0x40000)return 0;
        angle=PROJECT(0xF0);
        if(!func_8001E6B8(3) && other[0x396]==9) {
            angle=func_8005B36C(F(s16, actor, 2), F(s16, actor, 6), (s16)F(u16, scratch, 0x3E), (s16)F(u16, scratch, 0x6E));
            tx=F(u16, scratch, 0x3E);
            tz=F(u16, scratch, 0x6E);
            __asm__("" :  : "r"(tx),"r"(tz));
        }
        {
            register u8 *animationActor __asm__("$4")=actor;
            register u32 selector __asm__("$5")=11;
            register u32 owner __asm__("$3");
            register u32 modelIndex;
            register u32 stateOne __asm__("$2");
            actor[0x3D1]=0;
            owner=scratch[0x2A9];
            modelIndex=actor[0x392];
            __asm__ volatile("" : : );
            stateOne=1;
            F(u16, actor, 0x3C4)=stateOne;
            F(u16, actor, 0x3C8)=0;
            F(u16, actor, 0x3C2)=owner;
            __asm__("");
            actor[0x3AC]=MODEL_FLAGS_VALUE(modelIndex, "$6", "$6");
            func_8005BA30(animationActor, selector, 0);
        }
        {
            u32 numerator;
            register u32 arithmeticWord __asm__("$3");
            unsigned long long product;
            u32 hardwareHigh;
            register u32 high __asm__("$9");
            register u32 quotient __asm__("$2");
            register s32 maximum;
            numerator=func_800B1128(POINT_DISTANCE(actor, tx, tz));
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
            arithmeticWord=0xCCCCCCCDU;
            __asm__("");
            product=(unsigned long long)numerator*arithmeticWord;
#endif
            maximum=actor[0x3B4];
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
            __asm__("" : "=h"(hardwareHigh) : "x"(product), "r"(maximum));
            high=hardwareHigh;
            __asm__("" : : "r"(high));
            quotient=high>>2;
#else
            quotient=numerator/5U;
#endif
            F(u16, actor, 0x3C6)=quotient;
            if(maximum<(s16)(u16)quotient)F(u16, actor, 0x3C6)=maximum;
        }
        actor[0x3AA]=func_8005B7CC(angle, actor[0x3AA], 40);
        {
            register u32 success __asm__("$2")=1;
            register u32 field=8;
            register u32 phaseWord __asm__("$9");
            F(u16, actor, 0x3CA)=field;
            phaseWord=angle;
            
            field=12;
            actor[0x3AB]=phaseWord;
            __asm__ volatile("" :  : "r"(field));
            actor[0x396]=field;
            field=32;
            F(u16, actor, 0x3CC)=0;
            actor[0x397]=field;
            return success;
        }
    }
    {
        register u32 actorKey=actor[0x38D];
        register u32 candidate;
        register u32 sideOffset=actor[0x399]*2;
        register u8 *cursor;
        cursor=scratch+sideOffset;
        candidate=cursor[0x31E];
        if(actorKey!=candidate) {
            if(delta<49)return 0;
            other=KEY_ROW(candidate);
            if(F(u16, other, 0x38E)==30) {
                {
                    register u8 *ballView=F(u8 *, scratch, 0x2F4);
                    register s32 coordinate __asm__("$2");
                    register s32 ballX, ballZ;
                    register u32 actorXSquare __asm__("$6"), actorZSquare __asm__("$5"), otherXSquare, otherZSquare __asm__("$8"), actorDistance __asm__("$3");
                    coordinate=F(s16, actor, 2);
                    ballX=F(s16, ballView, 2);
                    coordinate-=ballX;
                    actorXSquare=SQ(coordinate);
                    ballZ=F(s16, ballView, 6);
                    coordinate=F(s16, actor, 6);
                    coordinate-=ballZ;
                    actorZSquare=SQ(coordinate);
                    coordinate=F(s16, other, 2);
                    coordinate-=ballX;
                    otherXSquare=SQ(coordinate);
                    coordinate=F(s16, other, 6);
                    coordinate-=ballZ;
                    otherZSquare=SQ(coordinate);
                    actorDistance=actorXSquare+actorZSquare;
                    __asm__("" :  : "r"(otherXSquare));
                    coordinate=(s32)(otherXSquare+otherZSquare);
                    coordinate=coordinate<(s32)actorDistance;
                    if(coordinate)return 0;
                }
            }
        }
    }
    other=ROW((u8)func_8005CE14(actor[0x38D]), "$2", "$3", "$2", "$3", "$4");
    {
        register u32 referenceX __asm__("$4"), referenceZ __asm__("$3");
        register s32 coordinate __asm__("$2");
        register u32 xSquare, zSquare __asm__("$3"), sum __asm__("$3");
        register s32 outside;
        referenceX=F(u16, scratch, 0x42);
        coordinate=F(s16, other, 2);
        referenceX<<=16;
        referenceX=(s32)referenceX>>16;
        coordinate-=(s32)referenceX;
        xSquare=LOCAL_SQUARE(coordinate);
        referenceZ=F(u16, scratch, 0x72);
        referenceZ<<=16;
        coordinate=F(s16, other, 6);
        __asm__("" : : "r"(coordinate), "r"(xSquare));
        referenceZ=(s32)referenceZ>>16;
        coordinate-=(s32)referenceZ;
        {
            u32 square=SQ(coordinate);
            u32 low;
            register u32 outsideLimit __asm__("$2")=0x23FFFU;
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
            low=square;
#else
            low=square;
#endif
            zSquare=low;
            __asm__("" : : "r"(zSquare));
            sum=xSquare+zSquare;
            outside=(s32)outsideLimit<(s32)sum;
        }
        if(!outside) {
            register s32 nearGoal;
            if(actor[0x399]) {
                register s32 negativeX=-(s32)referenceX;
                nearGoal=negativeX < -0x32DF;
            }
            else nearGoal=(s32)referenceX < -0x32DF;
            __asm__("" : : "r"(referenceX));
            if(!nearGoal)return 0;
        }
    }
    {
        register s32 currentPhase __asm__("$4")=actor[0x3A4];
        register s32 inputPhase __asm__("$9")=angle;
        register s32 maximum __asm__("$5")=actor[0x3B4];
        register u32 circular __asm__("$3");
        register s32 penalty __asm__("$2");
        penalty=currentPhase-inputPhase;
        circular=penalty&255;
        if(circular>128) {
            penalty=(inputPhase-currentPhase)&255;
            __asm__("" : "=r"(penalty) : "0"(penalty));
            penalty>>=2;
        }
        else penalty=(s32)circular>>2;
        maximum-=penalty;
        limit=(u32)maximum;
    }
    __asm__("");
    {
        register u8 *callbackActor=actor;
        register u32 action __asm__("$5")=30;
        register u32 amount __asm__("$6")=6;
        
        func_8005C2AC(callbackActor, action, amount, angle, MODEL_FLAGS("$2", "$7"));
    }
    {
        register u32 shifted __asm__("$3"), scratchWord __asm__("$2");
        register s32 difference __asm__("$2");
        register s32 projectedX, projectedZ;
        register u32 xSquare, zSquare __asm__("$3");
        shifted=(u32)tx<<16;
        scratchWord=F(u16, scratch, 0xF0);
        
        projectedX=(s32)shifted>>16;
        scratchWord<<=16;
        difference=(s32)scratchWord>>16;
        difference-=projectedX;
        xSquare=SQ(difference);
        shifted=(u32)tz<<16;
        scratchWord=F(u16, scratch, 0xF4);
        projectedZ=(s32)shifted>>16;
        scratchWord<<=16;
        difference=(s32)scratchWord>>16;
        difference-=projectedZ;
        zSquare=SQ(difference);
        __asm__("" : : "r"(xSquare));
        dist=func_800B1128(xSquare+zSquare);
        if(dist>0x380)goto range_failed;
        headingResult=func_8005B36C((s16)F(u16, scratch, 0xF0), (s16)F(u16, scratch, 0xF4), projectedX, projectedZ);
    }
    {
        register s32 facing=actor[0x3AA];
        register s32 turn;
        register u32 circular;
        register s32 accepted;
        heading=headingResult;
        turn=heading-facing;
        circular=turn&255;
        if(circular>128) {
            turn=(facing-heading)&255;
            accepted=turn<80;
        }
        else accepted=(s32)circular<80;
        if(!accepted)return 0;
    }
    if(actor[0x38D]==SIDE_CURSOR(actor[0x399]*2)[0x31E]) {
        func_8005BA30(actor, 30, 0);
        v=MODEL_FLAGS("$2", "$4");
    }
    else {
        func_8005BA30(actor, 77, 3);
        {
            register s32 fromX __asm__("$4")=F(s16, actor, 2);
            register u32 side __asm__("$2")=actor[0x399];
            register s32 fromZ=F(s16, actor, 6);
            register s32 goalX;
            u32 result;
            register u32 phaseWord __asm__("$9");
            goalX=-0x3320;
            if(!side)goalX=0x3320;
            result=func_8005B36C(fromX, fromZ, goalX, 0);
            phaseWord=angle;
            v=((result-phaseWord)&255)<=128;
        }
    }
    actor[0x3AC]=v;
    actor[0x3AA]=func_8005B7CC(angle, actor[0x3AA], 8);
    if(delta<=16) {
        {
            register u32 phaseWord __asm__("$9")=angle;
            register u32 phaseDifference __asm__("$2");
            phaseDifference=phaseWord-phase;
            heading=phase-64;
            if((phaseDifference&255)>128)heading=phase+64;
        }
        {
            register u32 phaseByte __asm__("$16")=(u8)heading;
            tx=(u32)tx+func_8001E694(phaseByte, 256);
            tz=(u32)tz+func_8001E5A4(phaseByte, 256);
        }
    }
    heading=func_8005B7CC(func_8005B36C((s16)F(u16, scratch, 0xF0), (s16)F(u16, scratch, 0xF4), (s16)tx, (s16)tz)&255, actor[0x3AA], 40);
    __asm__("" :  : "r"(heading));
    {
        register u32 arithmeticWord __asm__("$3");
        unsigned long long product;
        u32 hardwareHigh;
        register u32 high __asm__("$3");
        register u32 correction;
        register u32 maximum __asm__("$9");
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
        arithmeticWord=0x24924925U;
        product=(unsigned long long)dist*arithmeticWord;
#endif
        maximum=limit;
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
        __asm__("" : "=h"(hardwareHigh) : "x"(product));
        __asm__("" : "=g"(limit) : "0"(limit));
        high=hardwareHigh;
        correction=(dist-high)>>1;
        high+=correction;
        speed=high>>2;
#else
        speed=dist/7U;
#endif
        {
            register u32 below __asm__("$2")=maximum<speed;
            if(below)speed=limit;
        }
    }
    F(u32, actor, 8)=func_8001E694((u8)heading, speed);
    {
        s32 velocityZ=func_8001E5A4((u8)heading, speed);
        register u32 opponentOffset=actor[0x399];
        register u32 success __asm__("$2");
        register u32 phaseWord __asm__("$9");
        register u8 *opponentCursor __asm__("$3");
        register u32 opponentKey;
        register u32 state __asm__("$3");
        
        F(u32, actor, 16)=velocityZ;
        success=1;
        F(u16, actor, 0x3CA)=speed;
        phaseWord=angle;
        opponentOffset^=1;
        opponentOffset<<=1;
        __asm__("" : "=r"(opponentOffset) : "0"(opponentOffset));
        opponentCursor=scratch+opponentOffset;
        actor[0x3AB]=phaseWord;
        __asm__("" : : : "memory");
        actor[0x3A4]=heading;
        actor[0x3D1]=0;
        opponentKey=opponentCursor[0x31E];
        state=1;
        F(u16, actor, 0x3C4)=state;
        F(u16, actor, 0x3C8)=state;
        state=13;
        actor[0x396]=state;
        state=1;
        actor[0x397]=state;
        F(u16, actor, 0x3C6)=0;
        F(u16, actor, 0x3C2)=opponentKey;
        return success;
    }
    range_failed: return 0;
}
