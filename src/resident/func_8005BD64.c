#include "common.h"
extern u8 D_800FF748[];
extern u32 func_800B1128(u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s32 func_8001E694(u32,s32);
extern s32 func_8001E5A4(u32,s32);
extern s32 abs(s32);
/* Partial aligned guest-record views. Full byte indices and wrapped square
 * distances are retained; no complete record extent or 22-player subarray is
 * asserted. Word damping first wraps 8*word to32 bits, then truncates /10.
 * Initialized register/capture identities are matching annotations and emit
 * no instructions or memory clobbers; all values have real later consumers.
 *
 * The guarded full-product view is specific to the measured old PSYQ/GNU2
 * compiler context. A fully initialized DI scalar passes through an x identity
 * before its first scalar projection; here that projection emits MFHI, unlike
 * ordinary little-endian field order. No uninitialized output is constructed.
 * The actual q is (signedHigh32(n*0x66666667)>>2)-(n>>31), exact for every s32.
 * Modern compilers or WE3_PORTABLE_DAMPING use the ordinary /10 reference.
 * Recheck every MULT/MFHI reaching writer and the absence of product spills.
 */
#define H(p,o) (*(u16 *)((p)+(o)))
#define S(p,o) (*(s16 *)((p)+(o)))
#define W(p,o) (*(s32 *)((p)+(o)))
#define SQ(x) ((u32)((long long)(x)*(x)))
#if defined(_PSYQ) && defined(mips) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DAMPING)
typedef union { long long full; struct { s32 high; } words; } DampingProduct;
#endif
void func_8005BD64(void)
{
    /* One real pointer payload. Packed TYPE keeps old-GCC BLK storage; the
     * declaration guarantees word alignment for the member view below. The
     * compiler rounds its4-byte payload to an8-byte slot, not an extra field.
     * Three required pointer qualifiers retain measured declaration backing
     * before hard-register rebind; those backing bytes have no runtime access.
     */
    struct { u8 *cursor; } __attribute__((packed)) first __attribute__((aligned(4)));
    register u8 * base __asm__("$8");
    s32 i;
    s32 j;
    register u8 *timer __asm__("$3");

    register u8 * volatile outer __asm__("$19");
    register u8 * volatile second __asm__("$21");
    register u8 * volatile inner __asm__("$18");
    u32 distance;
    u32 angle;
    u32 opposite;
    u32 updatedZ;
#if defined(_PSYQ) && defined(mips) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DAMPING)
    s32 dampingFactor;
#endif
    i=1;
    base=D_800FF748;
    __asm__("" :  : "g"(base));
    timer=base+0x783;
    do {
        if(*timer!=0) --*timer;
        i++;
        timer+=1000;
    } while(i<23);
    base=D_800FF748;
    __asm__("" : "=r"(base) : "0"(base));
    (*(u8 **)(void *)&first)=base+1000;
    i=1;
#if defined(_PSYQ) && defined(mips) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DAMPING)
    dampingFactor=0x66666667;
#endif
    base=D_800FF748;
    __asm__("" : : "g"(base));
    outer=base+1016;
    do {
        base=(*(u8 **)(void *)&first);
        if(*base!=0 && outer[0x3C2]==0) {
            {
                u32 idWord=outer[0x37D];
                u32 nextRecordOffset;
                __asm__("" : : "g"(idWord));
                base=D_800FF748;
                __asm__("" : "=r"(base) : "0"(base));
                nextRecordOffset=idWord*1000U+1000U;
                __asm__("" : : "g"(nextRecordOffset));
                second=base+nextRecordOffset;
            }
            j=second[0x38D];
            if(j<23) {
                inner=second+16;
                do {
                    if(*second!=0 && inner[0x3C2]==0) {
                        {
                            u32 squareX;
                            register u32 squareZ __asm__("$3");
                            { register s32 difference __asm__("$2")=S(outer,-14); s32 other=S(inner,-14); difference-=other; squareX=SQ(difference); }
                            { register s32 difference __asm__("$2")=S(outer,-10); s32 other=S(inner,-10); difference-=other; squareZ=SQ(difference); }
                            __asm__("" :  : "g"(squareX));
                            distance=squareX+squareZ;
                        }
                        if(distance<=25600U) {
                            if(outer[0x389]!=inner[0x389]) {
                                if(inner[0x3AA]>=outer[0x3AA]-2) outer[0x38B]=3;
                                else if(outer[0x3AA]>=inner[0x3AA]-2) inner[0x38B]=3;
                            }
                            distance=func_800B1128(distance);
                            {
                                u32 returnedAngle=func_8005B36C(S(outer,-14),S(outer,-10),S(inner,-14),S(inner,-10));
                                { u32 projectedDistance=160U-distance;
                                projectedDistance >>= 1; distance=projectedDistance+2; }
                                angle=returnedAngle;
                            }
                            opposite=(angle+128)&0xFF;
                            { u32 movement=func_8001E694(opposite,distance); H(outer,-14)=H(outer,-14)+movement; }
                            { u32 movement=func_8001E5A4(opposite,distance); H(outer,-10)=H(outer,-10)+movement; }
                            angle&=0xFF;
                            { u32 movement=func_8001E694(angle,distance); H(inner,-14)=H(inner,-14)+movement; }
                            {
                                u32 movement=func_8001E5A4(angle,distance);
                                u32 storedZ=H(inner,-10);
                                updatedZ=storedZ+movement;
                            }
                            H(inner,-10)=updatedZ;
                            if(S(outer,-12)==0 && S(inner,-12)==0) {
                                if((u32)W(outer,0x390)+(u32)W(inner,0x390)!=0) {
                                    register s32 firstX __asm__("$7");
                                    register s32 firstZ __asm__("$6");
                                    s32 deltaX;
                                    s32 deltaZ;
                                    s32 rawFirstX=S(outer,-14);
                                    register s32 rawOtherX __asm__("$2")=S(inner,-14);
                                    s32 signedZ;
                                    firstZ=S(outer,-10);
                                    firstX=rawFirstX;
                                    rawFirstX-=rawOtherX;
                                    rawFirstX=abs(rawFirstX);
                                    deltaX=rawFirstX;
                                    {
                                        u32 shiftedZ=updatedZ<<16;
                                        signedZ=(s32)shiftedZ>>16;
                                    }
                                    deltaZ=abs(firstZ-signedZ);
                                    if(deltaZ<deltaX) {
                                        register s32 storeZBase __asm__("$5")=firstZ;
                                        register s32 below __asm__("$2");
                                        __asm__("" : "=r"(storeZBase) : "0"(storeZBase));
                                        below=signedZ<firstZ;
                                        if(below) {
                                            { register s32 newPosition __asm__("$2")=storeZBase+8;
                                            H(outer,-10)=newPosition; }
                                            { u32 moved=H(inner,-10)-8U; H(inner,-10)=moved; }
                                        } else {
                                            { register s32 newPosition __asm__("$2")=storeZBase-8;
                                            H(outer,-10)=newPosition; }
                                            { u32 moved=H(inner,-10)+8U; H(inner,-10)=moved; }
                                        }
                                    } else {
                                        s32 outerVelocity=W(outer,-8);
                                        s32 innerVelocity=W(inner,-8);
                                        if(innerVelocity<outerVelocity) {
                                        { register s32 newPosition __asm__("$2")=firstX+8;
                                        H(outer,-14)=newPosition; }
                                        { u32 moved=H(inner,-14)-8U; H(inner,-14)=moved; }
                                    } else {
                                        { register s32 newPosition __asm__("$2")=firstX-8;
                                        H(outer,-14)=newPosition; }
                                        { u32 moved=H(inner,-14)+8U; H(inner,-14)=moved; }
                                        }
                                    }
                                }
                            } else {
                                if(outer[0x37D]!=1 && outer[0x37D]!=12) {
#if defined(_PSYQ) && defined(mips) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DAMPING)
                                    {
                                        register s32 scaledX __asm__("$3")=(s32)((u32)W(outer,-8)*8U);
                                        DampingProduct productX;
                                        long long fullProductX;
                                        register s32 quotient __asm__("$2");
                                        register s32 highX __asm__("$9");
                                        register s32 scaledZ __asm__("$4");
                                        DampingProduct productZ;
                                        long long fullProductZ;
                                        register s32 highZ __asm__("$5");
                                        fullProductX=(long long)scaledX*dampingFactor;
                                        __asm__("" : "=x"(fullProductX) : "0"(fullProductX));
                                        productX.full=fullProductX;
                                        highX=productX.words.high;
                                        __asm__("" : : "g"(highX));
                                        scaledZ=(s32)((u32)W(outer,0)*8U);
                                        fullProductZ=(long long)scaledZ*dampingFactor;
                                        scaledX>>=31;
                                        quotient=highX>>2;
                                        quotient-=scaledX;
                                        scaledZ>>=31;
                                        W(outer,-8)=quotient;
                                        __asm__("" : "=x"(fullProductZ), "=r"(outer) : "0"(fullProductZ), "1"(outer));
                                        productZ.full=fullProductZ;
                                        highZ=productZ.words.high;
                                        __asm__("" : : "g"(highZ));
                                        quotient=highZ>>2;
                                        quotient-=scaledZ;
                                        W(outer,0)=quotient;
                                    }
#else
                                    W(outer,-8)=(s32)((u32)W(outer,-8)*8U)/10;
                                    W(outer,0)=(s32)((u32)W(outer,0)*8U)/10;
#endif
                                }
                                if(inner[0x37D]!=1 && inner[0x37D]!=12) {
#if defined(_PSYQ) && defined(mips) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_DAMPING)
                                    {
                                        register s32 scaledX __asm__("$3")=(s32)((u32)W(inner,-8)*8U);
                                        DampingProduct productX;
                                        long long fullProductX;
                                        register s32 quotient __asm__("$2");
                                        register s32 highX __asm__("$9");
                                        register s32 scaledZ __asm__("$4");
                                        DampingProduct productZ;
                                        long long fullProductZ;
                                        register s32 highZ __asm__("$5");
                                        fullProductX=(long long)scaledX*dampingFactor;
                                        __asm__("" : "=x"(fullProductX) : "0"(fullProductX));
                                        productX.full=fullProductX;
                                        highX=productX.words.high;
                                        __asm__("" : : "g"(highX));
                                        scaledZ=(s32)((u32)W(inner,0)*8U);
                                        fullProductZ=(long long)scaledZ*dampingFactor;
                                        scaledX>>=31;
                                        quotient=highX>>2;
                                        quotient-=scaledX;
                                        scaledZ>>=31;
                                        W(inner,-8)=quotient;
                                        __asm__("" : "=x"(fullProductZ), "=r"(inner) : "0"(fullProductZ), "1"(inner));
                                        productZ.full=fullProductZ;
                                        highZ=productZ.words.high;
                                        __asm__("" : : "g"(highZ));
                                        quotient=highZ>>2;
                                        quotient-=scaledZ;
                                        W(inner,0)=quotient;
                                    }
#else
                                    W(inner,-8)=(s32)((u32)W(inner,-8)*8U)/10;
                                    W(inner,0)=(s32)((u32)W(inner,0)*8U)/10;
#endif
                                }
                            }
                        }
                    }
                    j++;
                    inner+=1000;
                    second+=1000;
                }while(j<23);
            }
        }
        i++;
        outer+=1000;
        base=(*(u8 **)(void *)&first);
        base+=1000;
        (*(u8 **)(void *)&first)=base;
    }while(i<22);
}
