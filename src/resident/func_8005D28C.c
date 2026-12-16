#include "common.h"

/* Actor update, native slot 8005D28C..8005E09C (3600 bytes).
 * Partial guest-memory views: record/selector meanings remain provisional.
 * All byte selectors retain their complete native domains. Coordinate stores
 * narrow to signed 16-bit; squared differences and word limits wrap unsigned before
 * signed comparisons. Every abs input is a signed 16-bit value or a difference of
 * signed 16-bit values, so its magnitude is at most 65535, never INT_MIN.
 *
 * Matching profile: pinned GCC 2.7.2.SN16.3.7.0003, -quiet -O2 -G0.
 * Empty identities and conservative lifetime fences consume initialized real
 * actor/coordinate/address values and preserve measured allocation/load order.
 * The existing s2 fence has no scratch-value operand: scratch is assigned only
 * afterwards. It changes no already-required save set or frame size.
 *
 * The guarded /22 block projects actual initialized products from HI/LO using
 * empty x-input/h-output constraints. It assumes no incoming HI/LO value.
 * Unsigned: M=0xBA2E8BA3, q=umulhi(n,M)>>4, r=n-q*22.
 * Signed: M=0x2E8BA2E9, q=(smulhi(n,M)>>2)-(n>>31), r=n-q*22.
 * Correct references are ordinary n%22U and n%22 respectively, used by the
 * WE3_PORTABLE_DIVISION fallback. Full-domain arithmetic and actual emitted
 * producer/read proofs are separate package artifacts. Future native backends
 * must also replace PS1 register constraints and guest-memory accesses.
 */
#define M(t,p,o) (*(t *)((p)+(o)))
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32);
/* Machine return view: every native A76C path converges on SLL16/SRA16,
 * returning the canonical signed-half result as a complete v0 word.
 * Entry narrows all 32 weight bits to signed 16-bit before any test; every return
 * signextends signed 16-bit to a complete v0 word. Shared provisional declarations
 * remain unchanged. Caller halfword stores retain the observed projections. */
extern s32 func_8005A76C(s32,s32,s32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_800A1484(u8 *,u8 *,u8 *,u32);
extern void func_800A3EC8(u8 *,s16 *,s16 *),func_800A4D30(u8 *,s16 *,s16 *);
extern void func_800A5980(u8 *,s16 *,s16 *,u32);
extern u8 D_800C8488[],D_800FF748[],D_8010C1D8[];
void func_8005D28C(u8 *input) {
    register u8 *scratch __asm__("s2");
    u8 *arg0=input;
    u8 *roster;
    u8 *table;
    register s32 var_a2 __asm__("a2");
    s32 blendX;
    s32 var_a2_2;
    s32 blendZero;
    s32 blendZ;
    s32 var_a2_3;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a2;
    s32 temp_a3_2;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1_12;
    s32 temp_v1_16;
    register s32 temp_v1_22 __asm__("v1");
    register s32 temp_v1_24 __asm__("v1");
    s32 temp_v1_25;
    s32 temp_v1_26;
    s32 temp_v1_7;
    s32 temp_v1_9;
    s32 var_a1;
    s32 var_a2_4;
    register u32 work __asm__("s0");
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_13;
    s32 var_v0_15;
    s32 var_v0_16;
    s16 var_v0_18;
    s32 var_v0_19;
    s32 var_v0_20;
    s32 var_v0_21;
    s32 var_v0_22;
    s32 var_v0_23;
    s32 var_v0_24;
    s16 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s16 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a3;
    s32 temp_lo;
    register s32 temp_v0_10 __asm__("v0");
    s32 temp_v0_7;
    register s32 temp_v0_8 __asm__("v0");
    s32 temp_v0_9;
    register s32 temp_v1_15 __asm__("v1");
    register s32 direction __asm__("v0");
    s32 scaledDirection;
    s32 capturedX;
    s32 capturedZ;
    s32 compare;
    register s32 actorProduct __asm__("a1");
    register s32 ballProduct __asm__("v1");
    register s32 var_a1_2 __asm__("a1");
    s32 var_v0_14;
    register s32 var_v0_17 __asm__("v0");
    s32 var_v1_2;
    s32 temp_a0;
    s32 var_v0;
    s32 var_v0_2;
    register u32 zSquare __asm__("t1");
    u32 firstSquare;
    u32 temp_v1_18;
    u32 temp_v1_21;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_8;
    u8 *temp_a0_3;
    register u8 *temp_v0_4 __asm__("v0");
    u8 *temp_v1_17;
    u8 *temp_v1_19;
    u8 *temp_v1_20;
    u8 *temp_v1_23;

    __asm__("" : : : "s2");
    roster=D_800FF748;
    { u32 actorID=M(u8,arg0,0x38D);
    u32 currentID=*(u8 *)0x1F8002A9;
    table=D_8010C1D8;
    scratch=(u8 *)0x1F800000;
    if (actorID != currentID) {
        { register u32 rowRemainder __asm__("v1");
        s32 cadence;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
        unsigned long long product;
        long long signedProduct;
        s32 signedHardwareHigh;
        register s32 signedHigh __asm__("a2");
        register s32 signedQuotient __asm__("a0");
        u32 hardwareHigh;
        register u32 high __asm__("v1");
        u32 quotient;
        register u32 arithmeticWord __asm__("v0")=0xBA2E8BA3U;
        product=(unsigned long long)actorID*arithmeticWord;
        __asm__("" : "=h"(hardwareHigh) : "x"(product));
        arithmeticWord=0x2E8B0000U;
        high=hardwareHigh;
        __asm__("" : : "r"(high),"r"(arithmeticWord));
        cadence=M(s32,scratch,0x290);
        arithmeticWord|=0xA2E9U;
        signedProduct=(long long)cadence*(s32)arithmeticWord;
        __asm__("" : "=h"(signedHardwareHigh) : "x"(signedProduct),"r"(high));
        quotient=high>>4;
        rowRemainder=(actorID-quotient*22U)&255;
        arithmeticWord=(u32)(cadence>>31);
        signedHigh=signedHardwareHigh;
        __asm__("" : : "r"(signedHigh));
        signedQuotient=(signedHigh>>2)-(s32)arithmeticWord;
        cadence=cadence-signedQuotient*22;
#else
        rowRemainder=actorID%22U;
        cadence=M(s32,scratch,0x290)%22;
#endif
        if (rowRemainder != cadence) {
            M(u16,arg0,0x3D6) = 0;
            M(u16,arg0,0x3D4) = (u16) M(u16,arg0,0x3D8);
            return;
        }
        work=-1;
        }
        temp_a0 = M(u16,arg0,0x3D4);
        M(u16,arg0,0x3D8) = temp_a0;
        if (M(u8,arg0,0x399) == 0) {
            work = 1;
        }
        if ((*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2CF)) == 0) {
            if ((M(s32,scratch,0x2B0) == 3) && (M(s16,scratch,0x2B8) != 0x7FFF)) {
                M(u16,arg0,0x3D4) = temp_a0;
                M(u16,arg0,0x3D6) = 0;
                return;
            }
            if (!(M(u8,arg0,0x3DA) & 3)) {
                temp_v1 = M(u8,arg0,0x3E2);
                switch (temp_v1) {
                case 2:
                    { u8 *rosterBase=roster;
                    register u8 *firstCallActor __asm__("a0")=arg0;
                    s16 *firstOutX;
                    u32 counter;
                    u32 rowWord;
                    u32 address;
                    
                    counter=M(u8,scratch,0x2AE);
                    __asm__("" : : "r"(counter));
                    firstOutX=(s16 *)(arg0+0x3BC);
                    rowWord=(counter&255)*1000;
                    
                    address=(u32)rosterBase+rowWord;
                    rowWord=address;
                    func_800A5980(firstCallActor, firstOutX, (s16 *)(arg0 + 0x3BE), M(u8,rowWord,0x399));
                    }
                    break;
                case 3:
                    func_800A3EC8(arg0, (s16 *)(arg0 + 0x3BC), (s16 *)(arg0 + 0x3BE));
                    break;
                case 1:
                    func_800A4D30(arg0, (s16 *)(arg0 + 0x3BC), (s16 *)(arg0 + 0x3BE));
                    break;
                }
                { u8 *choices=D_800C8488;
                  register u32 column __asm__("v1")=M(u8,arg0,0x3DA)>>2;
                  u32 row=M(u8,arg0,0x38D)&7;
                  u8 *entry=choices+row*4;
                  entry+=column&3;
                  temp_v1_2=*entry; }
                if (temp_v1_2 != 1) {
                    if ((s32) temp_v1_2 < 2) {
                        var_v0 = 0x280;
                        if (temp_v1_2 != 0) {
                            var_v0_2 = 0x400;
                            goto storeVerticalOffset;
                        }
                        goto storeHorizontalOffset;
                    }
                    if (temp_v1_2 != 2) {
                        if (temp_v1_2 == 3) { var_v0_2 = -0x400; }
                        else { __asm__(""); var_v0_2 = 0x400; }
                        goto storeVerticalOffset;
                    }
                    var_v0 = -0x280U;
storeHorizontalOffset:
                    M(u16,arg0,0x3DC) = var_v0;
                    M(u16,arg0,0x3DE) = 0U;
                } else {
                    var_v0_2 = 0x400;
storeVerticalOffset:
                    M(u16,arg0,0x3DC) = 0U;
                    M(u16,arg0,0x3DE) = var_v0_2;
                }
                temp_v1_3 = M(u8,arg0,0x399);
                if (((temp_v1_3 == 0) && (M(s16,(M(u8 *,scratch,0x2F4)),2) < 0)) || ((temp_v1_3 == 1) && (M(s16,(M(u8 *,scratch,0x2F4)),2) > 0))) {
                    M(u16,arg0,0x3DE) = (u16) ((s16) M(u16,arg0,0x3DE) / 2);
                }
                temp_v0 = M(u8,arg0,0x391);
                switch (temp_v0) {
                case 14:
                case 15:
                case 16:
                    temp_v1_4 = M(u8,arg0,0x399);
                    if (((temp_v1_4 == 0) && (M(s16,(M(u8 *,scratch,0x2F4)),2) < 0)) || ((temp_v1_4 == 1) && (M(s16,(M(u8 *,scratch,0x2F4)),2) > 0))) {
                    case 17:
                    case 18:
                    case 21:
                    case 22:
                    case 23:
                    case 24:
                    case 25:
                        M(u16,arg0,0x3DE) = 0U;
                        M(u16,arg0,0x3DC) = 0U;
                    }
                    break;
                }
                temp_a0_2 = M(u8,arg0,0x3E2);
                if (temp_a0_2==1) goto oneRole;
                if (temp_a0_2==0) goto afterBlend;
                if (temp_a0_2>=4) goto afterBlend;

                    temp_v1_5 = (*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2FF));
                    switch (temp_v1_5) {
                    case 0: break;
                    case 1:
                        temp_v1_6 = M(u8,arg0,0x391);
                        if(temp_v1_6==0) goto blendDefaultX;
                        compare=temp_v1_6<6;
                        
                        if(compare) goto smallRole;
                        compare=temp_v1_6<21;
                        
                        if(!compare) goto blendDefaultX;
                        compare=temp_v1_6<19;
                        
                        if(compare) goto blendDefaultX;
                        var_a2=2;
                        blendX=M(s16,arg0,0x3BC);
                        var_a1=(*(s16 *)(scratch+M(u8,arg0,0x399)*2+0x30C));
                        
                        goto blendXOnly;
smallRole:
                        blendZero=0;
                        var_a2_2=1;
                        blendZ=M(s16,arg0,0x3BE);
                        M(s16,arg0,0x3BC)=(s16)(M(u16,arg0,0x3BC)+(s16)work*1024);
                        goto blendZOnly;
blendDefaultX:
                        var_v0_3=func_8005A76C(M(s16,arg0,0x3BC),(*(s16 *)(scratch+M(u8,arg0,0x399)*2+0x30C)),1);
                        blendZero=0;
                        blendZ=M(s16,arg0,0x3BE);
                        
                        var_a2_2=1;
                        goto storeXBeforeBlendZ;
                        break;
                    case 2:
                        temp_v0_2 = M(u8,arg0,0x391);
                        switch (temp_v0_2) {
                        case 17: case 18: case 23: case 24:
                            break;
                        case 19:
                        case 20:
                            blendX=M(s16,arg0,0x3BC);
                            var_a1 = (*(s16 *)(scratch + M(u8,arg0,0x399)*2 + 0x30C));
                            __asm__("" : : "r"(var_a1) : "a2");
                            var_a2 = 3;
blendXOnly:
                            M(s16,arg0,0x3BC) = func_8005A76C(blendX, var_a1, var_a2);
                            break;
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                            blendZero=0;
                            var_a2_2 = 2;
                            blendZ=M(s16,arg0,0x3BE);
                            var_v0_3 = (u16) M(s16,arg0,0x3BC) + ((s16)work * 0x700);
                            goto storeXBeforeBlendZ;
                        case 9:
                        case 10:
                        case 11:
                        case 12:
                        case 13:
                            M(s16,arg0,0x3BC) = func_8005A76C(M(s16,arg0,0x3BC), (*(s16 *)(scratch + M(u8,arg0,0x399)*2 + 0x30C)), 2);
                            /* fallthrough */
                        default:
                            var_v0_3 = func_8005A76C(M(s16,arg0,0x3BC), (*(s16 *)(scratch + M(u8,arg0,0x399)*2 + 0x30C)), 2);
                            blendZero=0;
                            blendZ=M(s16,arg0,0x3BE);
                            __asm__("");
                            var_a2_2 = 2;
storeXBeforeBlendZ:
                            M(s16,arg0,0x3BC) = var_v0_3;
blendZOnly:
                            M(s16,arg0,0x3BE) = func_8005A76C(blendZ, blendZero, var_a2_2);
                            break;
                        }
                        break;
                    }
                    temp_v1_7 = M(s16,arg0,0x3BC);
                    var_v0_4 = __builtin_abs(temp_v1_7);
                    if (var_v0_4 >= 0x2745) {
                        var_v0_5 = 0x2744;
                        if (temp_v1_7 < 0) {
                            var_v0_5 = -0x2744;
                        }
                        M(s16,arg0,0x3BC) = var_v0_5;
                    }

                goto afterBlend;
oneRole:

                    temp_v1_8 = (*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2FF));
                    switch(temp_v1_8) {
                    case 0: break;
                    case 1:
                        var_v0_6 = func_8005A76C(M(s16,arg0,0x3BC), (*(s16 *)(scratch + M(u8,arg0,0x399)*2 + 0x30C)), 1);
                        blendZero=0;
                        blendZ=M(s16,arg0,0x3BE);
                        
                        var_a2_3 = 1;
                        goto storeRoleXBeforeBlendZ;
                    case 2:
                        var_v0_6 = func_8005A76C(M(s16,arg0,0x3BC), (*(s16 *)(scratch + M(u8,arg0,0x399)*2 + 0x30C)), 2);
                        blendZero=0;
                        blendZ=M(s16,arg0,0x3BE);
                        __asm__("");
                        var_a2_3 = 2;
storeRoleXBeforeBlendZ:
                        M(s16,arg0,0x3BC) = var_v0_6;
                        M(s16,arg0,0x3BE) = func_8005A76C(blendZ, blendZero, var_a2_3);
                        break;
                    }

afterBlend:
                M(s16,arg0,0x3BC) = (s16) ((u16) M(s16,arg0,0x3BC) + M(u16,arg0,0x3DC));
                M(s16,arg0,0x3BE) = (s16) ((u16) M(s16,arg0,0x3BE) + M(u16,arg0,0x3DE));
                if (M(u8,arg0,0x399)==0) {
                    var_v1=(s32)(M(u32,scratch,0x318)-256U);
                    if(var_v1<M(s16,arg0,0x3BC)) goto storeBound;
                }
                __asm__("" : : : "memory");
                if(M(u8,arg0,0x399)==1) {
                    var_v1=(s32)(M(u32,scratch,0x314)+256U);
                    if(M(s16,arg0,0x3BC)<var_v1) {
storeBound:
                        M(s16,arg0,0x3BC)=var_v1;
                    }
                }
                if ((u8) M(u8,arg0,0x391) >= 6U) {
                    temp_v1_9 = M(s16,arg0,0x3BC);
                    var_v0_7 = __builtin_abs(temp_v1_9);
                    if (var_v0_7 >= 0x2A09) {
                        var_v0_8 = 0x2A08;
                        if (temp_v1_9 < 0) {
                            var_v0_8 = -0x2A08;
                        }
                        M(s16,arg0,0x3BC) = var_v0_8;
                    }
                }
                var_v0_9 = __builtin_abs(M(s16,arg0,0x3BC));
                if (var_v0_9 >= 0x2E09) {
                    var_v0_10 = 0x2E08;
                    if (M(s16,arg0,0x3BC) < 0) {
                        var_v0_10 = -0x2E08;
                    }
                    M(s16,arg0,0x3BC) = var_v0_10;
                }
            }
            if (M(u8,arg0,0x3E3) == 0) {
                temp_v1_10 = M(u8,arg0,0x391);
                if (temp_v1_10<17) goto commonDistanceChecks;
                if (temp_v1_10>=19) {
                    compare=temp_v1_10<25;
                    
                    if(!compare) goto commonDistanceChecks;
                    if(temp_v1_10<23) goto commonDistanceChecks;
                }
                { register s32 x __asm__("v1")=M(s16,arg0,0x3BC);
                  register s32 product __asm__("t0");
                  direction=(s16)work;
                  
                  product=x*direction;
                  
                  if(product>0) M(s16,arg0,0x3BC)=0;
                }
            }
            goto commonDistanceChecks;
        }
        temp_v1_11 = M(u8,arg0,0x3E2);
        { u8 *callActor;
        switch (temp_v1_11) {
        case 2:
            { u32 rosterID;
            u8 *cursor;
            
            callActor=arg0;
            rosterID=M(u8,scratch,0x2AE);
            cursor=roster+rosterID*1000;
            func_800A5980(callActor, (s16 *)(arg0+0x3BC), (s16 *)(arg0+0x3BE), M(u8,cursor,0x399));
            }
            temp_v1_12 = M(s16,arg0,0x3BC);
            var_v0_11 = __builtin_abs(temp_v1_12);
            if (var_v0_11 >= 0x28F6) {
                var_v0_12 = 0x28F5;
                if (temp_v1_12 < 0) {
                    var_v0_12 = -0x28F5;
                }
                goto storeSecondX;
            }
            break;
        case 3:
            func_800A3EC8(arg0, (s16 *)(arg0 + 0x3BC), (s16 *)(arg0 + 0x3BE));
            break;
        case 1:
            func_800A4D30(arg0, (s16 *)(arg0 + 0x3BC), (s16 *)(arg0 + 0x3BE));
            if (((*(u8 *)((u32)table+M(u8,arg0,0x398)+13)) == 6) && ((u8) M(u8,arg0,0x391) < 9U)) {
                direction=(s16)work;
                
                scaledDirection=direction*0x500;
                var_v0_12 = M(u16,arg0,0x3BC) + scaledDirection;
storeSecondX:
                M(s16,arg0,0x3BC) = var_v0_12;
            }
            break;
        }
        }
        temp_v1_13 = (*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2FF));
        switch (temp_v1_13) {
        case 2:
            direction=(s16)work;
                
                scaledDirection=direction*0x300;
                var_v0_13 = M(u16,arg0,0x3BC) + scaledDirection;
            goto storeModeX;
        case 1:
            M(s16,arg0,0x3BC) = (s16) ((u16) M(s16,arg0,0x3BC) - ((s32)(s16)work * 256));
            break;
        case 0:
            direction=(s16)work;
            
            scaledDirection=direction*0x500;
            var_v0_13=M(u16,arg0,0x3BC)-scaledDirection;
storeModeX:
            M(s16,arg0,0x3BC) = var_v0_13;
            break;
        }
        temp_v0_3 = M(u8,arg0,0x391);
        switch (temp_v0_3) {
        case 21:
        case 22:
        case 23:
            temp_v1_14 = M(u8,arg0,0x399);
            if ((temp_v1_14 != 0) || (M(s16,(M(u8 *,scratch,0x2F4)),2) >= 0)) {
                if (temp_v1_14 == 1) {
                    
                    var_v1_2 = (s32)((u32)work<<16);
                    if (M(s16,(M(u8 *,scratch,0x2F4)),2) > 0) {
                        goto distance0C00;
                    }
                } else {
                case 24:
                case 25:
                    goto captureDirection;
                }
            } else {
            case 17:
            case 18:
            case 19:
            case 20:
distance0C00:
                func_800A1484(arg0, arg0 + 0x3BC, arg0 + 0x3BE, 0xC00);
                
                    var_v1_2 = (s32)((u32)work<<16);
            }
            break;
        case 14:
        case 15:
        case 16:
            func_800A1484(arg0, arg0 + 0x3BC, arg0 + 0x3BE, 0x1000);
            
                    var_v1_2 = (s32)((u32)work<<16);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            if ((u8) (*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2FF)) < 2U) {
                func_800A1484(arg0, arg0 + 0x3BC, arg0 + 0x3BE, 0x1200);
                
                    var_v1_2 = (s32)((u32)work<<16);
            } else {
                goto clearFlag3E1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            { u8 *decision=(u8 *)((u32)table+M(u8,arg0,0x398));
            if (M(u8,decision,13) == 6) {
                M(s16,arg0,0x3BC) = func_8005A76C(M(s16,arg0,0x3BC), (*(s32 *)(scratch + (M(u8,arg0,0x399)^1)*4 + 0x314)), 5);
            }
            }
            /* fallthrough */
        default:
            if ((*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2FF)) == 0) {
                func_800A1484(arg0, arg0 + 0x3BC, arg0 + 0x3BE, 0x1400);
                
                    var_v1_2 = (s32)((u32)work<<16);
            } else {
clearFlag3E1:
                M(u8,arg0,0x3E1) = 0;
captureDirection:
                
                var_v1_2 = (s32)((u32)work<<16);
            }
            break;
        }
        temp_v1_15 = var_v1_2 >> 16;
        capturedX=M(s16,arg0,0x3BC);
        actorProduct=temp_v1_15 * capturedX;
        
        temp_a0_3 = (M(u8 *,scratch,0x2F4));
        ballProduct=temp_v1_15 * M(s16,temp_a0_3,0x2);
        compare=ballProduct < actorProduct;
        
        if (compare) {
            temp_v1_16 = M(s16,arg0,0x3BE);
            capturedZ=M(s16,temp_a0_3,0x6);
            
            temp_a0_4 = temp_v1_16 - capturedZ;
            var_v0_14 = __builtin_abs(temp_a0_4);
            if (var_v0_14 < 0x800) {
                var_v0_15 = temp_v1_16 + 0x800;
                if (temp_a0_4 < 0) {
                    var_v0_15 = temp_v1_16 - 0x800;
                }
                M(s16,arg0,0x3BE) = var_v0_15;
            }
        }
commonDistanceChecks:
        if (((*(u8 *)((u32)scratch+M(u8,arg0,0x398)+0x2CF)) == 0) && (M(u8,arg0,0x3E2) == 2)) {
            temp_v1_17 = (M(u8 *,scratch,0x2F4));
            var_v0_16 = __builtin_abs(M(s16,temp_v1_17,0x2));
            if (var_v0_16 >= 0x110B) {
                temp_a1 = M(u8,temp_v1_17,0x3A8);
                temp_a0_5 = M(u8,arg0,0x399) << 7;
                temp_v1_18 = (temp_a1 - temp_a0_5) & 0xFF;
                if (temp_v1_18 >= 0x81U) {
                    if ((s32)((temp_a0_5 - temp_a1) & 0xFF) < 0x20) {
                        goto compareGoalDirections;
                    }
                } else if ((s32) temp_v1_18 < 0x20) {
compareGoalDirections:
                    temp_v1_19 = (M(u8 *,scratch,0x2F4));
                    { s32 goalBallX=M(s16,temp_v1_19,2);
                    s32 goalBallZ=M(s16,temp_v1_19,6);
                    var_a2_4 = -0x3320;
                    if (M(u8,arg0,0x399) == 0) {
                        var_a2_4 = 0x3320;
                    }
                    work = func_8005B36C(goalBallX,goalBallZ,var_a2_4,0);
                    }
                    temp_v1_20 = (M(u8 *,scratch,0x2F4));
                    temp_a3 = func_8005B36C(M(s16,temp_v1_20,0x2), M(s16,temp_v1_20,0x6), M(s16,arg0,0x3BC), M(s16,arg0,0x3BE));
                    
                    temp_v0_4 = (M(u8 *,scratch,0x2F4));
                    { u32 initialSide=M(u8,arg0,0x399);
                    __asm__("" : : : "memory");
                    temp_a0_6 = M(s16,temp_v0_4,0x2);
                    var_a1_2 = temp_a0_6 + 0x3320;
                    if (initialSide == 0) {
                        var_a1_2 = temp_a0_6 - 0x3320;
                    }
                    }
                    __asm__("" : "=r"(temp_a0_6) : "0"(temp_a0_6));
                    temp_v0_5 = M(s16,temp_v0_4,0x6);
                    temp_lo = temp_v0_5 * temp_v0_5;
                    
                    { register u32 goalSquare __asm__("t0");
                    register s32 distanceSum __asm__("v1");
                    u32 side=M(u8,arg0,0x399);
                    
                    if (side == 0) {
                        capturedX=temp_a0_6-0x3320;
                        goalSquare=(u32)var_a1_2 * (u32)capturedX;
                        
                        distanceSum=(s32)(goalSquare+(u32)temp_lo);
                        if (distanceSum > 0x063FFFFF) {
                            __asm__("");
                        } else {
                            var_v0_17 = temp_a3 - work;
                            goto testGoalAngle;
                        }
                    } else {
                        capturedX=temp_a0_6+0x3320;
                        goalSquare=(u32)var_a1_2 * (u32)capturedX;
                        
                        distanceSum=(s32)(goalSquare+(u32)temp_lo);
                        if (distanceSum <= 0x063FFFFF) {
                            var_v0_17 = temp_a3 - work;
testGoalAngle:
                            temp_v1_21 = var_v0_17 & 0xFF;
                            if (temp_v1_21 >= 0x81U) {
                                var_v0_17=(work-temp_a3)&255;
                                
                                if (var_v0_17 < 0x11) {
                                    goto adjustNearGoalZ;
                                }
                            } else if ((s32) temp_v1_21 < 0x11) {
adjustNearGoalZ:
                                temp_v0_6 = M(s16,arg0,0x6);
                                if (temp_v0_6 < 0) {
                                    var_v0_18 = temp_v0_6 - 0x100;
                                } else {
                                    var_v0_18 = temp_v0_6 + 0x100;
                                }
                                M(s16,arg0,0x3BE) = var_v0_18;
                                var_v0_19 = __builtin_abs(var_v0_18);
                                if (var_v0_19 >= 0x8B7) {
                                    var_v0_20 = 0x8B6;
                                    if (var_v0_18 < 0) {
                                        var_v0_20 = -0x8B6;
                                    }
                                    M(s16,arg0,0x3BE) = var_v0_20;
                                }
                            }
                        }
                    }
                    }
                }
            }
        }
        temp_v1_23=M(u8 *,scratch,0x2F4);
        temp_a0_7 = M(s16,temp_v1_23,2);
        temp_v0_7 = temp_a0_7 - M(s16,arg0,0x3BC);
        firstSquare=(u32)temp_v0_7*(u32)temp_v0_7;
        temp_v1_22 = M(s16,temp_v1_23,6);
        temp_v0_8 = temp_v1_22 - M(s16,arg0,0x3BE);
        zSquare=(u32)temp_v0_8*(u32)temp_v0_8;
        __asm__("" : : "r"(firstSquare));
        compare=(s32)(firstSquare+zSquare) > 0x53DCA1;
        
        if (!compare) {
            work = func_8005B36C(temp_a0_7, temp_v1_22, M(s16,arg0,0x2), M(s16,arg0,0x6)) & 0xFF;
            M(s16,arg0,0x3BC) = (s16) ((u16) M(s16,(M(u8 *,scratch,0x2F4)),2) + func_8001E694(work, 0x9E8));
            M(s16,arg0,0x3BE) = (s16) ((u16) M(s16,(M(u8 *,scratch,0x2F4)),6) + func_8001E5A4(work, 0x9E8));
        }
        temp_v1_23 = (M(u8 *,scratch,0x2F4));
        temp_a2 = M(s16,arg0,0x2);
        temp_a0_8 = M(s16,temp_v1_23,0x2);
        temp_v0_9 = temp_a0_8 - temp_a2;
        firstSquare=(u32)temp_v0_9*(u32)temp_v0_9;
        temp_a3_2 = M(s16,arg0,0x6);
        temp_v1_24 = M(s16,temp_v1_23,0x6);
        temp_v0_10 = temp_v1_24 - temp_a3_2;
        zSquare=(u32)temp_v0_10*(u32)temp_v0_10;
        
        compare=(s32)(firstSquare+zSquare) > 0x53DCA1;
        
        if (!compare) {
            work = func_8005B36C(temp_a0_8, temp_v1_24, temp_a2, temp_a3_2) & 0xFF;
            M(s16,arg0,0x3BC) = (s16) ((u16) M(s16,(M(u8 *,scratch,0x2F4)),2) + func_8001E694(work, 0x9E8));
            M(s16,arg0,0x3BE) = (s16) ((u16) M(s16,(M(u8 *,scratch,0x2F4)),6) + func_8001E5A4(work, 0x9E8));
        }
        temp_v1_25 = M(s16,arg0,0x3BC);
        var_v0_21 = __builtin_abs(temp_v1_25);
        if (var_v0_21 >= 0x32F1) {
            var_v0_22 = -0x32F0;
            if (temp_v1_25 > 0) {
                var_v0_22 = 0x32F0;
            }
            M(s16,arg0,0x3BC) = var_v0_22;
        }
        temp_v1_26 = M(s16,arg0,0x3BE);
        var_v0_23 = __builtin_abs(temp_v1_26);
        if (var_v0_23 >= 0x2101) {
            var_v0_24 = -0x20D0;
            if (temp_v1_26 > 0) {
                var_v0_24 = 0x20D0;
            }
            M(s16,arg0,0x3BE) = var_v0_24;
        }
    }
}
}
