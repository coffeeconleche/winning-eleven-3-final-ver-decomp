#include "common.h"

/* Same no-storage helper view as current MAIN's 8005B864 definition. */
typedef struct {
    u8 before2[2];
    u16 half2;
    u8 between4[2];
    u16 half6;
    u32 word8;
    u8 betweenC[4];
    u32 word10;
    u8 between14[0x12];
    u16 half26;
    u8 between28[0x37C];
    u8 copied3A4;
    u8 between3A5[5];
    u8 phase3AA;
} RecordView;
extern u8 D_800FF748[], D_8010A5A8[], D_8010C330[];
extern u8 D_8010591C, D_80105944, D_8010596C;
extern u8 D_80105C8C, D_80105B9C, D_80105BC4, D_80107FEC;
extern u8 D_8010A327, D_8010A5BC, D_8010C538;
extern s32 func_8004FBC4(u32), func_8001E6B8(s32), func_800AD678(void);
extern void func_80098428(void), func_80089BD8(void), func_800732B0(void), func_800729CC(void);
extern void func_8004ED28(u32), func_800A69D8(void), func_800204D8(void), func_800171DC(void);
extern void func_8001D470(u8,u8,s16,s16,u8,u32,u32,u32,u8);
extern void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
extern u32 func_8005B36C(s32,s32,s32,s32), func_80049D94(u8 *);
extern void func_8005BA30(u8 *,u32,u32), func_80078CE4(u8 *,u32), func_800598C8(u8 *);
extern void func_800676C4(u32,s16,s16,u8), func_8005B864(RecordView *,u16);
extern void func_800512B8(u8 *,u32), func_80079C50(u8 *);
extern s32 func_8001E694(u32,s32), func_8001E5A4(u32,s32);

/* Matching-only GCC 2.7.2 product view. In the measured register-pair
 * context, the first scalar member projection reads the product's HI word.
 * This is a compiler value representation, not portable little-endian field
 * order. Every product is initialized in full before projection. The guarded
 * alternatives use ordinary division/remainder; preserve or revalidate the
 * emitted multiply/high-word read when changing the matching branches. */
typedef union { long long full; struct { s32 high; } words; } MatchingSignedProduct;

#define B(p,o) (*(u8 *)((u32)(p)+(o)))
#define H(p,o) (*(s16 *)((u32)(p)+(o)))
#define U(p,o) (*(u16 *)((u32)(p)+(o)))
#define W(p,o) (*(u32 *)((u32)(p)+(o)))
#define BALL (*(u8 * volatile *)(scratch+0x2F4))

void func_800772F8(void)
{
    u32 phase=D_8010C538;
    u8 *settings=D_8010A5A8;
    u8 *records=D_800FF748;
    u8 *scratch=(u8 *)0x1F800000;
    register u8 *actor __asm__("$18");
    u8 *other;
    register u8 *fields __asm__("$16");
    u8 *randomRecord;
    u8 *positionRecord;
    register u32 selected __asm__("$3");
    u32 loopPhase;
    u32 indexMagic;
    u32 id, result, packed, boundaryWord;
    u8 nextDirection;
    u32 incrementAddress;
    u32 offset;
    u32 tableOffset;
    u32 quotient;
    register u32 heading __asm__("$16");
    s32 draw;
    register s32 product __asm__("$2");
    s32 reciprocal;
    s32 quotient20;
    MatchingSignedProduct reciprocalProduct;
    s32 coordinate, magnitude, z;
    s32 i;
    register u32 sharedZ __asm__("$2");
    u8 *sharedBall;
    s32 zQuotient;
    u32 tableAddress;
    register u32 tableIndex __asm__("$3");
    s32 clampCoordinate;
    s32 groundHeight;
    s32 argumentX;
    s32 argumentZ;
    s32 ballX;
    s32 otherX;
    u32 partnerOffset;
    u32 indexRole;
    u32 indexSide;
    register u32 partnerId __asm__("$2");
    u8 *ballCallRecord;
    u32 callSide;
    u32 settingsBits;
    s32 clampPredicate;
    s32 scratchCoordinate;
    u32 flagValue;
    u32 indexedScratch;
    u32 configOffset;
    u32 nextPhase;
    u8 *receiver;
    register u32 shiftedZ __asm__("$3");

    switch (phase) {
    case 0: {
        if (!func_8004FBC4(0)) return;
        func_80098428();
        func_80089BD8();
        __asm__ volatile("" : "=r"(records) : "0"(records));
        selected=B(scratch,0x2AD);
        B(scratch,0x1EC)=0;
        D_8010591C=0;
        D_80105944=0;
        D_8010596C=0;
        B(records,0x59D8)=0;
        quotient=selected/24U;

        selected=(selected-quotient*24U)&255U;
        offset=selected*1000U;

        actor=(u8 *)(offset+(u32)records);
        __asm__("" : "=r"(actor) : "0"(actor));
        tableIndex=B(actor,0x398);
        tableOffset=0x88A5U;
        tableAddress=tableIndex*22U+(u32)records;
        tableIndex=B(actor,0x392);
        tableAddress+=tableOffset;
        tableAddress+=tableIndex;

        D_8010A5BC=B(tableAddress,0);
        tableIndex=B(actor,0x398);
        tableAddress=tableIndex*22U+(u32)records;
        tableIndex=B(actor,0x392);
        tableAddress+=tableOffset;
        tableAddress+=tableIndex;

        if (B(tableAddress,0)>=2) {
            B(actor,0)=0;
            func_800732B0();
        }
        if (U(scratch,0x334)) func_800729CC();
        selected=B(scratch,0x2AE);
        quotient=selected/24U;

        selected=(selected-quotient*24U)&255U;
        offset=selected*1000U;

        actor=(u8 *)(offset+(u32)records);

        tableIndex=B(actor,0x398);
        offset=0x8ED4U;
        incrementAddress=tableIndex+(u32)records;
        incrementAddress+=offset;

        B(incrementAddress,0)++;
        func_8004ED28(8);
        if (B(scratch,0x2E1)==5) {
            func_8001D470(17,9,0,0,64,4096,4096,4096,0);
            D_80105C8C=0;
            D_80105B9C=0;
            D_80105BC4=0;
            if (D_8010A327&1) {
                groundHeight=-32;
                H(BALL,4)=groundHeight;
                randomRecord=*(u8 **)(scratch+0x2F4);
                draw=func_8001E6B8(20);
                result=(u32)func_800AD678();

                if (result&1U) {
                    reciprocal=0x66666667;

                    product=draw*8448;
                } else {
                    reciprocal=0x66666667;

                    product=-(draw*8448);
                }
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_DIVISION)

                reciprocalProduct.full=(long long)product*reciprocal;

                quotient20=(reciprocalProduct.words.high>>3)-(product>>31);
#else
                quotient20=product/20;
#endif
                H(randomRecord,6)=quotient20;
                magnitude=H(BALL,6);
                if (magnitude<0) magnitude=-magnitude;
                if (magnitude<4852) {
                    u16 nearValue=9186-(func_8001E6B8(10)*4593)/10;
                    U(BALL,2)=nearValue;
                } else {
                    u16 farValue=(func_8001E6B8(20)*9816)/20+3272;
                    U(BALL,2)=farValue;
                }
                positionRecord=BALL;
                if (H(positionRecord,2)>=9187) {
                    z=H(positionRecord,6);
                    magnitude=__builtin_abs(z);
                    if (magnitude<4852) {
                        if (z!=0) {
                            sharedZ=(func_8001E6B8(10)*3596)/10;
                            __asm__ volatile("" : : "r"(sharedZ));
                            sharedBall=BALL;
                            sharedZ+=4852U;
                        } else {
                            s32 zNumerator=func_8001E6B8(10)*3596;
                            zQuotient=zNumerator/10;
                            __asm__ volatile("" : "=r"(sharedZ) : "0"((u32)-4852));
                            sharedBall=BALL;
                            sharedZ-=zQuotient;
                        }
                        goto store_ball_z;
                    }
                } else goto clamp_loaded_record;
            }
            goto clamp_ball;
        } else {
            z=H(scratch,0x2BE);
            magnitude=__builtin_abs(z);
            if (magnitude<2230) {
                if (B(actor,0x399)==0) {
                    if (H(scratch,0x2BC)<-11783) {
                        H(scratch,0x2BC)=-11784;
                        scratchCoordinate=2230;
                        if (z<=0) scratchCoordinate=-2230;
                        H(scratch,0x2BE)=scratchCoordinate;
                    }
                    if (B(actor,0x399)!=0) goto positive_boundary;
                } else {
positive_boundary:
                    boundaryWord=U(scratch,0x2BC);
                    __asm__("" : : "r"(boundaryWord));
                    if ((s16)boundaryWord>=11784) {
                        u32 scratchZ;
                        groundHeight=11784;
                        H(scratch,0x2BC)=groundHeight;
                        scratchZ=U(scratch,0x2BE);
                        scratchZ<<=16;
                        if ((s32)scratchZ>0) {
                            scratchZ=2230;
                            goto store_scratch_z;
                        }
                        scratchZ=(u32)-2230;
store_scratch_z:
                        U(scratch,0x2BE)=scratchZ;
                    }
                }
            }
            U(BALL,2)=U(scratch,0x2BC);
            H(BALL,4)=-32;
            sharedBall=BALL;
            sharedZ=U(scratch,0x2BE);
store_ball_z:

            U(sharedBall,6)=sharedZ;
        }
clamp_ball:
        positionRecord=BALL;
clamp_loaded_record:
        /* This entry reuses the initialized pointer from the X-small path. */
        clampCoordinate=H(positionRecord,2);
        if (clampCoordinate>=13025) H(positionRecord,2)=13024;
        else {
            clampPredicate=clampCoordinate<-13024;
            if (clampPredicate) H(positionRecord,2)=-13024;
        }
        positionRecord=BALL;
        clampCoordinate=H(positionRecord,6);
        if (clampCoordinate>=8385) H(positionRecord,6)=8384;
        else {
            clampPredicate=clampCoordinate<-8384;
            if (clampPredicate) H(positionRecord,6)=-8384;
        }
        B(BALL,0x396)=0;
        W(scratch,0x2B0)=0;
        B((u32)scratch+B(actor,0x398),0x2CF)=0;

        indexedScratch=(u32)scratch+(B(actor,0x398)^1U);
        flagValue=1;
        B(indexedScratch,0x2CF)=flagValue;
        nextPhase=D_8010C538;
        flagValue=255;
        B(scratch,0x2AD)=flagValue;
        D_8010C538=nextPhase+1U;
        return;
    }
    case 1:
    D_80107FEC=0;
    actor=records+1000;
    func_800A69D8();
    __asm__("" : "=r"(settings) : "0"(settings));
    i=0;
    loopPhase=53;

    fields=records+1995;
    do {
        phase=B(fields,-77);
        if (phase!=loopPhase && phase!=255) {
            if (U(fields,-85)!=1) {
                result=func_8001E6B8(16);
                func_8005BA30(actor,1,(u8)result);
            }
            B(fields,-77)=48;
            B(fields,-76)=0;
            B(fields,-1)=2;
            B(fields,0)=0;
        }
        i++;
        fields+=1000;
        actor+=1000;
    } while (i<22);
    /* Keep the loaded byte and its later masked numerator as real epochs. */
    selected=B(scratch,0x2AD);
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__) && !defined(WE3_PORTABLE_DIVISION)
    __asm__("" : : "r"(selected));
    indexMagic=0xAAAAAAABU;
    __asm__("" : "=r"(selected) : "0"(selected));
    selected&=255U;
    reciprocalProduct.full=(unsigned long long)selected*indexMagic;

    quotient=(u32)reciprocalProduct.words.high>>4;
#else
    selected&=255U;
    quotient=selected/24U;
#endif

    selected=(selected-quotient*24U)&255U;
    offset=selected*1000U;

    actor=(u8 *)((u32)records+offset);

    id=U(actor,0x394);
    if (id==663 || id==883) U(actor,0x3C8)=1;
    else U(actor,0x3C8)=0;
    B(scratch,0x2A8)=0;
    func_8005BA30(actor,47,0);
    B(actor,0x397)=1;
    positionRecord=*(u8 **)(scratch+0x2F4);
    argumentX=H(positionRecord,2);
    argumentZ=H(positionRecord,6);
    coordinate=-13088;
    if (B(actor,0x399)==0) coordinate=13088;
    heading=func_8005B36C(argumentX,argumentZ,coordinate,0);
    B(BALL,0x3A4)=heading;
    B(actor,0x3AB)=heading;
    indexRole=B(actor,0x392);
    indexSide=B(actor,0x398);
    receiver=actor;
    __asm__ volatile("" : "=r"(indexRole), "=r"(indexSide) : "0"(indexRole), "1"(indexSide), "r"(receiver));
    configOffset=indexRole*12U;
    __asm__ volatile("" : : "r"(receiver));
    offset=indexSide*264U;
    configOffset+=offset;
    packed=W(D_8010C330,configOffset);
    B(actor,0x3AC)=(packed>>4)&1U;
    func_80078CE4(receiver,(u8)heading);
    func_800598C8(actor);
    ballCallRecord=BALL;
    callSide=B(actor,0x399);

    func_800676C4(callSide,H(ballCallRecord,2),H(ballCallRecord,6),0);
    partnerId=(u8)func_80049D94(actor);

    quotient=partnerId/24U;

    partnerId=(partnerId-quotient*24U)&255U;
    partnerOffset=partnerId*1000U;

    other=(u8 *)((u32)records+partnerOffset);
    __asm__ volatile("" : : "r"(other));
    ballX=H(BALL,2);
    if (B(actor,0x399)!=0) {
        if (-ballX<9186) goto near_boundary;
        goto far_boundary;
    }
    if (ballX<9186) {
near_boundary:
        if ((u8)(heading-((u32)B(actor,0x399)<<7))<129U) {
            {
                u8 byteDirection=(u8)heading;
                __asm__("" : : "r"(byteDirection));
                nextDirection=byteDirection-32;
            }
        } else goto turn_other;
    } else {
far_boundary:
        if ((u8)(heading-((u32)B(actor,0x399)<<7))>=129U) {
            nextDirection=heading-32U;
        } else {
turn_other:
            nextDirection=heading+32U;
        }
    }
    heading=nextDirection;
    result=func_8001E694(heading,1536);
    U(other,2)=U(BALL,2)+result;
    result=func_8001E5A4(heading,1536);
    z=U(BALL,6)+result;
    H(other,6)=z;
    __asm__("" : : "m"(H(other,6)));
    shiftedZ=(u32)z<<16;

    z=(s32)shiftedZ>>16;
    if (z>=8321) H(other,6)=8320;
    else if (z<-8320) H(other,6)=-8320;
    otherX=H(other,2);
    if (B(actor,0x399)!=0) {
        clampPredicate=-otherX<-9185;
        if (clampPredicate) goto correct_partner;
    } else {
        clampPredicate=otherX<-9185;
        if (clampPredicate) {
correct_partner:
        otherX=8930;
        if (B(actor,0x399)==0) otherX=-8930;
        H(other,2)=otherX;
        }
    }
    argumentX=H(other,2);
    ballCallRecord=BALL;
    argumentZ=H(other,6);
    __asm__ volatile("" : : "r"(ballCallRecord));
    B(other,0x3AA)=func_8005B36C(argumentX,argumentZ,H(ballCallRecord,2),H(ballCallRecord,6));
    W(other,0x3A0)=0;
    func_8005B864((RecordView *)other,0);
    __asm__("" : "=r"(scratch) : "0"(scratch));
    indexedScratch=(u32)scratch+B(actor,0x399)*2U;
    B(indexedScratch,0x31E)=B(actor,0x38D);
    indexedScratch=(u32)scratch+B(actor,0x399)*2U;
    B(indexedScratch,0x31F)=B(other,0x38D);
    func_800512B8(actor,6);
    B(scratch,0x2AE)=B(other,0x38D);
    B(other,0x397)=10;
    func_800204D8();
    B(scratch,0x2F2)=0;
    B(scratch,0x309)=1;
    settingsBits=B(settings,10);
    U(scratch,0x2B8)=32767;
    U(scratch,0x294)=0;
    U(scratch,0x296)=0;
    D_8010C538=0;
    B(scratch,0x1E8)=0;
    B(records,0x64A4)=settingsBits&3;
    ballX=H(BALL,2);
    if (B(actor,0x399) ? ballX<0 : ballX>0) {
        func_8001CEE0(34,70,0,0,-20,6,88,1);
        func_80079C50(actor);
    }
    func_800171DC();
    }
}
