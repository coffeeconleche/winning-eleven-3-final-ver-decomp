#include "common.h"
extern u8 D_800FF748[], D_8010C330[];
extern u8 scratchArea[] __asm__("0x1F800000");
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_8005C2AC(u8 *,u8,u8,u8,u8);
extern void func_800956C0(u8 *,s32);
#define H(p,n) (*(s16 *)((p)+(n)))
#define HU(p,n) (*(u16 *)((p)+(n)))
#define W(p,n) (*(s32 *)((p)+(n)))
#define U(p,n) (*(u32 *)((p)+(n)))
#define B(p,n) ((p)[n])

#define SQ(n) ((u32)((long long)(n)*(n)))

u32 func_8008DB84(u8 *input) {
    u8 *arg0 = input;
    register u32 scratch               ;
    register u8 *base __asm__("$9") = D_800FF748;
    register s32 temp_a0_2              ;
    register s32 temp_a1              ;
    register s32 temp_a1_2              ;
    register s32 temp_a2              ;
    register          s16 temp_s5               ;
    register s32 var_a2_2 __asm__("$6");
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 temp_a1_4;
    register s32 temp_s3 __asm__("$19");
    register s32 temp_s3_2 __asm__("$19");
    register s32 temp_v0_12              ;
    register s32 temp_v0_13              ;
    register s32 temp_v1_5              ;
    register s32 temp_v1_6              ;
    register s32 temp_v1_7              ;
    register s32 temp_v1_9              ;
    register s32 var_a2              ;
    s32 var_v0_5;
    register s32 var_v0_6              ;
    register s32 var_v0_7              ;
    register s32 var_v0_9              ;
    s32 var_v1_2;
    s32 var_v1_4;
    register u16 temp_s6               ;
    register u32 temp_v0_10              ;
    register s32 targetZ              ;
    register s32 delta __asm__("$2");
    u32 distanceX2; register u32 distanceZ2 __asm__("$6"), candidateX2 __asm__("$3"), candidateZ2 __asm__("$9");
    register u32 temp_v0_8              ;
    register s32 targetX               ;
    register u32 temp_v1_4              ;
    register s32 height __asm__("$7");
    register u32 temp_s4               ;
    register u32 temp_s7               ;
    u32 temp_v1;
    u32 temp_v1_10;
    u32 temp_v1_2;
    u32 var_t0;
    register s32 retainedXVelocity              ;
    register s32 retainedZVelocity              ;
    register s32 retainedArithmeticWord              ;
    register u32 successResult              ;
    u8 temp_a0_3;
    u8 temp_a0_4;
    u8 temp_a0_5;
    u8 temp_a0_6;
    u8 temp_a0_7;
    u8 temp_a1_3;
    u8 temp_v0_14;
    u8 temp_v0_15;
    u8 temp_v0_5;
    register s32 var_v1 __asm__("$3");
    register s32 var_v1_3 __asm__("$3");
    register s32 var_v1_5 __asm__("$3");
    register u8 *temp_a0              ;
    register u32 selector __asm__("$4");
    u32 quotient;
    register u32 quotientValue __asm__("$2"), threeQuotients              ;
    u32 ownX2; register u32 ownZ2 __asm__("$7");
    register u32 otherX2 __asm__("$6"), otherZ2 __asm__("$9");
    register u32 ownSum __asm__("$3"), otherSum __asm__("$2");

    var_v0 = *(s16 *)0x1F800042;
    temp_s6 = *(u16 *)0x1F800072;
    scratch=(u32)scratchArea;
    temp_s5 = var_v0;
    var_v0 = __builtin_abs(var_v0);
    if ((u32) (var_v0 - 0x2422) < 0xEFFU) {
        var_v0_2 = (s16) temp_s6;
        var_v0_2 = __builtin_abs(var_v0_2);
        if (var_v0_2 < 0x12F5) {
            selector=*(u8 *)(0x1F80031E + ((B(arg0,0x399)^1)*2));
            quotient=selector/24U;
            temp_a2=*(s16 *)0x1F800036;
            delta=H(arg0,2)-temp_a2;
            ownX2=SQ(delta);
            quotientValue=quotient; __asm__("" : : "r"(quotientValue));
            threeQuotients=quotientValue*2U;                                     
            threeQuotients+=quotientValue; __asm__("" : "=r"(threeQuotients) : "0"(threeQuotients));
            temp_a1=*(s16 *)0x1F800066;
            delta=H(arg0,6)-temp_a1;
            ownZ2=SQ(delta);
            threeQuotients*=8U;
            selector=(u8)(selector-threeQuotients);
            temp_a0=selector*1000+base;
            delta=H(temp_a0,2)-temp_a2;
            otherX2=SQ(delta);
            delta=H(temp_a0,6)-temp_a1;
            otherZ2=SQ(delta);
            ownSum=ownX2+ownZ2;
            otherSum=otherX2+otherZ2;
                                                      
            if ((s32)otherSum<(s32)ownSum) {
                temp_v0_5 = B(temp_a0,0x396);
                switch (temp_v0_5) {
                case 31:
                case 32:
                case 34:
                case 35:
                case 36:
                case 37:
                    if ((u8) B(temp_a0,0x390) < 8U) {
                        return 0;
                    }
                    goto block_21;
                case 13:
                    if ((u8) B(temp_a0,0x390) < 6U) {
                        return 0;
                    }
                    goto block_21;
                case 38:
                case 39:
                    if ((u8) B(temp_a0,0x390) < 4U) {
                        return 0;
                    }
                    goto block_21;
                case 33:
                    if ((u8) B(temp_a0,0x390) < 2U) {
                        return 0;
                    }
                    goto block_21;
                case 41:
                    if ((u8) B(temp_a0,0x390) < 5U) {
                        return 0;
                    }
                    goto block_21;
                case 30:
                    if ((u8) B(temp_a0,0x390) >= 7U) {
                    default:
                        goto block_21;
                    }
                    return 0;
                }
            } else {
block_21:
                temp_a0_2 = H(arg0,0x2);
                delta=temp_a0_2-(s16)temp_s5;
                distanceX2=SQ(delta);
                temp_a1_2 = H(arg0,0x6);
                delta=temp_a1_2-(s16)temp_s6;
                distanceZ2=SQ(delta);
                temp_v0_8=({ register u32 loaded __asm__("$2")=*(u16 *)(scratch+(0x44)); __asm__("" : : "r"(loaded)); loaded; });
                targetX=(s16)temp_v0_8;
                delta=temp_a0_2-targetX;
                candidateX2=SQ(delta);
                temp_v0_10=({ register u32 loaded __asm__("$2")=*(u16 *)(scratch+(0x74)); __asm__("" : : "r"(loaded)); loaded; });
                targetZ=(s16)temp_v0_10;
                delta=temp_a1_2-targetZ;
                candidateZ2=SQ(delta);
                                                                                                  
                temp_s4=distanceX2+distanceZ2;
                                                             
                temp_s7=candidateX2+candidateZ2;
                __asm__("" : "=r"(temp_s5) : "0"(temp_s5));
                if (temp_s4 > 0x9000U) {
                    var_a2 = (s32)((u32)temp_s5 << 0x10);
                    if (temp_s7 < temp_s4) {
                        temp_s3 = func_8005B36C(temp_a0_2, temp_a1_2, targetX, targetZ);
                        var_v0_4 = H(arg0,0x2);
                        var_a2_2 = __builtin_abs(targetX);
                        var_v0_4 = __builtin_abs(var_v0_4);
                        if ((var_a2_2 < var_v0_4) && ({ register s32 within __asm__("$2")=var_a2_2<0x32A0;                              within; })) {
                            temp_a0_3 = B((*(u8 **)(scratch+0x2F4)),0x3A4);
                            temp_v1 = (temp_s3 - temp_a0_3) & 0xFF;
                            if (temp_v1 >= 0x81U) {
                                var_v0_5 = ((temp_a0_3 - temp_s3) & 0xFF) < 0x40;
                            } else {
                                var_v0_5 = (s32) temp_v1 < 0x40;
                            }
                            __asm__ volatile("" : : "r"(temp_s3));
                            if (var_v0_5 != 0) {
                                goto block_33;
                            }
                            return 0;
                        }
                        goto block_33;
                    }
                    goto block_34;
                }
block_33:
                var_a2 = (s32)((u32)temp_s5 << 0x10);
block_34:
                temp_s3_2 = func_8005B36C(H(arg0,0x2), H(arg0,0x6), (s16) (var_a2 >> 0x10), (s16) temp_s6);
                temp_a1_3 = B(arg0,0x3AA);
                temp_a0_4 = B((*(u8 **)(scratch+0x2F4)),0x3A4);
                temp_v1_2 = (temp_a1_3 - temp_a0_4) & 0xFF;
                if (temp_v1_2 >= 0x81U) {
                    if (((temp_a0_4 - temp_a1_3) & 0xFF) < 0x21) {
                        goto block_38;
                    }
                    goto block_39;
                }
                if ((s32) temp_v1_2 < 0x21) {
block_38:
                    temp_v0_12 = ({     register u32 first              =B(arg0,0x392);     register u32 second              =B(arg0,0x398);     register u32 index              ;     register u32 word              ;     register u32 masked              ;     register s32 result              ;                                                 index=first*12; index+=second*264;     word=U(D_8010C330,index); word>>=11;     masked=word&127;                                  result=masked+100;                              result; });
                    { register s32 baseRadius              ;
                      u32 speedWord;
                      register u32 term              ;
                      baseRadius=({     register s32 scaled              =(temp_v0_12)*(240);     register s32 quotient              ;                                                   quotient=scaled/180;     quotient*=scaled;     quotient/180; });
                      speedWord=U(arg0,0x3A0);
                      term=speedWord*speedWord*36U+0x4000U;
                                                
                      var_t0=(u32)baseRadius+term;
                    }
                } else {
block_39:
                    temp_v0_13 = ({     register u32 first              =B(arg0,0x392);     register u32 second              =B(arg0,0x398);     register u32 index              ;     register u32 word              ;     register u32 masked              ;     register s32 result              ;                                                 index=first*12; index+=second*264;     word=U(D_8010C330,index); word>>=11;     masked=word&127;                                  result=masked+100;                              result; });
                    var_t0 = ({     register s32 scaled              =(temp_v0_13)*(240);     register s32 quotient              ;                                                   quotient=scaled/180;     quotient*=scaled;     quotient/180; });
                }
                { register u32 first              =B(arg0,0x392);
                  register u32 second              =B(arg0,0x398);
                  register u32 index              ;
                  register u32 loaded              ;
                  u32 masked;
                                                         
                  index=first*12; index+=second*264;
                  loaded=U(D_8010C330,index);
                  masked=(loaded>>11)&127;
                  temp_a1_4=masked+100;
                }
                temp_v1_4 = ({ register u32 loaded __asm__("$3")=*(u16 *)(scratch+(0x5A)); __asm__("" : : "r"(loaded)); loaded; });
                height=(s16)temp_v1_4;
                if (({     register s32 numerator              =-(s32)(((((((u32)temp_a1_4<<1)+(u32)temp_a1_4)<<2)-(u32)temp_a1_4)<<4));     register s32 quotient __asm__("$3");                                         quotient=numerator/180;                                quotient; }) < height) {
                    if ((temp_s4 < var_t0) || ({ register u32 owner              =*(u8 *)(scratch+0x2A8); register u32 actorID              =B(arg0,0x38D);                                          actorID==owner; })) {
                        if ((*(u8 *)(scratch+0x2A9) != 0) || ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= (0x15 - ((B(arg0,0x3B9) / 10) & 0xFF)))) {
                            func_800956C0(arg0,21-(u8)(B(arg0,0x3B9)/10U));
                            B(arg0,0x3AC) = 0U;
                            func_8005C2AC(arg0, 0x60, 6, B(arg0,0x3AB), 0);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                            { register s32 arithmeticWord              =(s32)0x92492493U;
                              register s32 xDelta __asm__("$2");
                              register s32 xOrigin              ;
                              register s32 xVelocity __asm__("$3");
                              register s32 zDelta              ;
                              register s32 zOrigin              ;
                              register s32 zVelocity              ;
                              register u32 state __asm__("$3");
                              long long product;
                              s32 hardwareHigh;
                                                                  
                              xDelta=({ register u32 loaded              =*(u16 *)(scratch+(0x42)); __asm__("" : : "r"(loaded)); loaded; }); xOrigin=({ register u32 loaded              =*(u16 *)(scratch+(0xF0)); __asm__("" : : "r"(loaded)); loaded; });
                              xDelta=(s16)xDelta; xOrigin=(s16)xOrigin; xDelta-=xOrigin;
                              product=(long long)xDelta*arithmeticWord;
                              __asm__("" : "=h"(hardwareHigh) : "x"(product));
                              xVelocity=((hardwareHigh+xDelta)>>2)-(xDelta>>31);
                                                              W(arg0,8)=xVelocity;
                              zDelta=({ register u32 loaded              =*(u16 *)(scratch+(0x72)); __asm__("" : : "r"(loaded)); loaded; }); zOrigin=({ register u32 loaded __asm__("$2")=*(u16 *)(scratch+(0xF4)); __asm__("" : : "r"(loaded)); loaded; });
                              zDelta=(s16)zDelta; zOrigin=(s16)zOrigin; zDelta-=zOrigin;
                              product=(long long)zDelta*arithmeticWord;
                              __asm__("":"=h"(hardwareHigh):"x"(product),"r"(xVelocity):"memory");                      
                              state=8;                             HU(arg0,0x3CC)=state;
                              state=0x88;
                              H(arg0,4)=0; U(arg0,0x3A0)=0; B(arg0,0x3B0)=0; B(arg0,0x3D1)=0;
                                                          B(arg0,0x396)=state; B(arg0,0x397)=0;
                              __asm__("":::"memory");                                    
                              successResult=1;
                              __asm__("":"=h"(hardwareHigh):"0"(hardwareHigh));                       
                              zVelocity=((hardwareHigh+zDelta)>>2)-(zDelta>>31);
                              W(arg0,16)=zVelocity;
                              return successResult;
                            }
#else
                            W(arg0,0x8) = ({      register          u16 loadedA              =HU(scratch,0x42);      register          u16 loadedB              =HU(scratch,0xF0);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;      register s32 quotient              ;      first-=second; quotient=first/7;                                     quotient; });
                            { register s32 zDelta              ;
                              register s32 zVelocity              ;
                              zDelta=({      register          u16 loadedA              =HU(scratch,0x72);      register          u16 loadedB              =HU(scratch,0xF4);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;            first-=second;      first; });
                              { register u32 timer              =8;                             HU(arg0,0x3CC)=timer; }
                              H(arg0,0x4) = 0;
                              U(arg0,0x3A0) = 0;
                              B(arg0,0x3B0) = 0;
                              B(arg0,0x3D1) = 0;
                              { register u32 state              =0x88;                             B(arg0,0x396)=state; }
                              B(arg0,0x397) = 0;
                              zVelocity=zDelta/7;
                              W(arg0,0x10) = zVelocity;
                            }
                            return 1;
#endif
                        }
                        return 0;
                    }
                    if (((u32) ({      register s32 scaled              =(u32)(temp_a1_4)<<9;      register s32 quotient __asm__("$3");                                        quotient=scaled/180; quotient*=scaled; quotient/180; }) >= temp_s4) && ((*(u8 *)(scratch+0x2A9) != 0) || ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= 0xA))) {
                        temp_a0_5 = B((*(u8 **)(scratch+0x2F4)),0x3A4);
                        temp_v1_5 = temp_a0_5 - temp_s3_2;
                                                       
                        if (({ register u32 forward              =(u32)(temp_v1_5&255)<129; forward; })) {
                            var_v0_6 = temp_v1_5;
                        } else {
                            var_v0_6 = temp_s3_2 - temp_a0_5;
                        }
                                                                 
                        if ((u32) ((var_v0_6 - 0x24) & 0xFF) < 0x29U) {
                            { register u32 phaseState              =5;
                              __asm__("" : : "r"(phaseState));
                              B(arg0,0x3D1) = 0;
                              B(arg0,0x3B0) = phaseState;
                            }
                            B(arg0,0x3AC) = (u8) ((u32) ((temp_s3_2 - ({      register s32 x              ;      register s32 z              ;      register s32 targetX              ;      register s32 targetZ              ;      x=H(arg0,2); __asm__("" : : "r"(x));      targetX=({ register u32 loaded              =*(u16 *)(scratch+(0x36)); __asm__("" : : "r"(loaded)); loaded; });      z=H(arg0,6); __asm__("" : : "r"(z)); targetZ=({ register u32 loaded              =*(u16 *)(scratch+(0x66));                              loaded; });      __asm__(""::"r"(targetZ));                      func_8005B36C(x,z,(s16)targetX,(s16)targetZ); })) & 0xFF) < 0x81U);
                            HU(arg0,0x3C2) = ({ register u32 loaded              =*(u16 *)(scratch+(0x042));                              loaded; });
                            HU(arg0,0x3C4) = ({ register u32 loaded              =*(u16 *)(scratch+(0x05A));                              loaded; });
                            HU(arg0,0x3C6) = ({ register u32 loaded              =*(u16 *)(scratch+(0x072));                              loaded; });
                            
                            if (({ register u32 direction              =B(arg0,0x3AC);                                                                temp_v1_6=temp_s3_2&255; direction; }) == 0) {
                                var_v1 = temp_v1_6 + 0x40;
                            } else {
                                var_v1 = temp_v1_6 - 0x40;
                            }
                            successResult=1;                                    
                            B(arg0,0x3AB) = var_v1;
                            var_v1_2 = 0x8A;
                            goto block_93;
                        }
                        goto block_100;
                    }
                    return 0;
                }
                if ((-(s32)((((u32)temp_a1_4<<4)-(u32)temp_a1_4)<<5)/180) < height) {
                    if (temp_s4 < var_t0) {
                        if ((*(u8 *)(scratch+0x2A9) != 0) || ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= (0x15 - ((B(arg0,0x3B9) / 10) & 0xFF)))) {
                            func_800956C0(arg0,21-(u8)(B(arg0,0x3B9)/10U));
                            if ((*(u32 *)(scratch+0x2B0) == 4) && ((u32) U((*(u8 **)(scratch+0x2F4)),0x3A0) > 0x9000U)) {
                                func_8005C2AC(arg0, 0x73, 6, B(arg0,0x3AB), (s32) B(arg0,0x3AC));
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                { register s32 arithmeticWord __asm__("$4")=(s32)0x92490000U;
                                  register u32 state99              =0x99;
                                  register s32 deltaWord __asm__("$2");
                                  register s32 originWord              ;
                                  register s32 velocityWord              ;
                                  register s32 signWord              ;
                                  long long product;
                                  s32 hardwareHigh;
                                  __asm__("" : "=r"(arithmeticWord) : "0"(arithmeticWord),"r"(state99));
                                  arithmeticWord=(u32)arithmeticWord|0x2493U;
                                                                                                 
                                  B(arg0,0x396)=state99; B(arg0,0x397)=0;
                                  deltaWord=({ register u32 loaded __asm__("$2")=*(u16 *)(scratch+(0x42)); __asm__("" : : "r"(loaded)); loaded; }); originWord=({ register u32 loaded __asm__("$3")=*(u16 *)(scratch+(0xF0)); __asm__("" : : "r"(loaded)); loaded; });
                                  deltaWord=(s16)deltaWord; originWord=(s16)originWord; deltaWord-=originWord;
                                  product=(long long)deltaWord*arithmeticWord;
                                  __asm__("" : "=h"(hardwareHigh) : "x"(product));
                                  velocityWord=(hardwareHigh+deltaWord)>>2; signWord=deltaWord>>31; velocityWord-=signWord;
                                  W(arg0,8)=velocityWord;
                                  deltaWord=({ register u32 loaded __asm__("$2")=*(u16 *)(scratch+(0x72)); __asm__("" : : "r"(loaded)); loaded; }); originWord=({ register u32 loaded __asm__("$3")=*(u16 *)(scratch+(0xF4)); __asm__("" : : "r"(loaded)); loaded; });
                                  deltaWord=(s16)deltaWord; originWord=(s16)originWord; deltaWord-=originWord;
                                  product=(long long)deltaWord*arithmeticWord;
                                  __asm__("" : "=h"(hardwareHigh) : "x"(product) : "memory");
                                  retainedXVelocity=W(arg0,8);
                                  __asm__("" : "=h"(hardwareHigh) : "0"(hardwareHigh),"r"(retainedXVelocity));
                                  velocityWord=(hardwareHigh+deltaWord)>>2; signWord=deltaWord>>31; velocityWord-=signWord;
                                  retainedZVelocity=velocityWord; retainedArithmeticWord=arithmeticWord;
                                }
#else
                                B(arg0,0x396) = 0x99;
                                B(arg0,0x397) = 0;
                                W(arg0,0x8) = ({      register          u16 loadedA              =HU(scratch,0x42);      register          u16 loadedB              =HU(scratch,0xF0);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;      register s32 quotient              ;      first-=second; quotient=first/7;                                     quotient; });
                                W(arg0,0x10) = ({      register          u16 loadedA              =HU(scratch,0x72);      register          u16 loadedB              =HU(scratch,0xF4);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;      register s32 quotient              ;      first-=second; quotient=first/7;                                     quotient; });

#endif
                                {
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                  register s32 velocity              =retainedXVelocity;
#else
                                  register s32 velocity              =W(arg0,8);
#endif
                                  register u32 stepTerm __asm__("$2")=(u32)velocity*7U;
                                  register u32 origin __asm__("$3");
                                  register u32 target              ;
                                  register u32 position __asm__("$2");
                                  #if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                                  __asm__(""::"r"(stepTerm),"r"(retainedArithmeticWord):"memory");                                            W(arg0,16)=retainedZVelocity;
#else
                                                                
#endif
                                  origin=HU(scratch,0xF0); target=HU(scratch,0x42);
                                  H(arg0,4)=0;
                                  origin+=stepTerm;
                                  position=HU(arg0,2); target-=origin;
                                  position+=target;                                H(arg0,2)=(s16)position;
                                }
                                { register s32 velocity              =W(arg0,16);
                                  register u32 stepTerm __asm__("$2");
                                  register u32 origin              ;
                                  register u32 target              ;
                                  register u32 position __asm__("$2");
                                  stepTerm=(u32)velocity<<3;                               
                                  origin=HU(scratch,0xF4); target=HU(scratch,0x72);
                                                                                                       
                                  stepTerm-=velocity;                                          
                                  B(arg0,0x3AC)=0; U(arg0,0x3A0)=0; B(arg0,0x3B0)=0;
                                  origin+=stepTerm;
                                  position=HU(arg0,6); target-=origin;
                                  position+=target;                                H(arg0,6)=(s16)position;
                                }
                            } else {
                                func_8005C2AC(arg0, 0x5F, 6, B(arg0,0x3AB), (s32) B(arg0,0x3AC));
                                W(arg0,0x8) = ({      register          u16 loadedA __asm__("$2")=HU(scratch,0x42);      register          u16 loadedB __asm__("$3")=HU(scratch,0xF0);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;      register s32 quotient              ;      first-=second; quotient=first/7;                                     quotient; });
                                { register s32 zDelta              ;
                                  register s32 zVelocity              ;
                                  zDelta=({      register          u16 loadedA __asm__("$3")=HU(scratch,0x72);      register          u16 loadedB __asm__("$2")=HU(scratch,0xF4);      register s32 first              =(s16)loadedA;      register s32 second              =(s16)loadedB;            first-=second;      first; });
                                  H(arg0,0x4) = 0;
                                  B(arg0,0x397) = 0;
                                  B(arg0,0x396) = 0x87;
                                  zVelocity=zDelta/7;
                                  W(arg0,0x10) = zVelocity;
                                }
                            }
                            B(arg0,0x3D1) = 0;
                            return 1;
                        }
                        return 0;
                    }
                    if (temp_s4 < (u32) ({      register s32 scaled              =(u32)(temp_a1_4)<<9;      register s32 quotient __asm__("$3");                                        quotient=scaled/180; quotient*=scaled; quotient/180; })) {                              
                        if (*(u8 *)(scratch+0x2A9) == 0) {
                            if (({     register s32 numerator              =-(s32)(((((((u32)temp_a1_4<<3)-(u32)temp_a1_4)<<2)-(u32)temp_a1_4)<<4));     register s32 quotient              ;                                         quotient=numerator/180;                                quotient; }) < height) {
                                if ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) < 0xA) {
                                    return 0;
                                }
                                goto block_71;
                            }
                            if ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= 4) {
                                goto block_71;
                            }
                            return 0;
                        }
block_71:
                        temp_a0_6 = B((*(u8 **)(scratch+0x2F4)),0x3A4);
                        temp_v1_7 = temp_a0_6 - temp_s3_2;
                                                       
                        if (({ register u32 forward              =(u32)(temp_v1_7&255)<129; forward; })) {
                            var_v0_7 = temp_v1_7;
                        } else {
                            var_v0_7 = temp_s3_2 - temp_a0_6;
                        }
                                                                 
                        if ((u32) ((var_v0_7 - 0x24) & 0xFF) < 0x29U) {
                            B(arg0,0x3B0) = 0;
                            B(arg0,0x3D1) = 0;
                            HU(arg0,0x3C2) = ({ register u32 loaded              =*(u16 *)(scratch+(0x042));                              loaded; });
                            HU(arg0,0x3C4) = ({ register u32 loaded              =*(u16 *)(scratch+(0x05A));                              loaded; });
                            HU(arg0,0x3C6) = ({ register u32 loaded              =*(u16 *)(scratch+(0x072));                              loaded; });
                            temp_v0_14 = (u32) ((temp_s3_2 - ({      register s32 x              ;      register s32 z              ;      register s32 targetX              ;      register s32 targetZ              ;      x=H(arg0,2);                              targetX=({ register u32 loaded              =*(u16 *)(scratch+(0x36));                              loaded; });      z=H(arg0,6);                         targetZ=({ register u32 loaded              =*(u16 *)(scratch+(0x66));                              loaded; });      __asm__("" : : "r"(targetX),"r"(targetZ));      func_8005B36C(x,z,(s16)targetX,(s16)targetZ); })) & 0xFF) < 0x81U;
                            B(arg0,0x3AC) = temp_v0_14;
                            
                            if (!(temp_v0_14 & 0xFF)) {
                                var_v1_3 = (temp_s3_2 & 0xFF) + 0x40;
                            } else {
                                var_v1_3 = (temp_s3_2 & 0xFF) - 0x40;
                            }
                            B(arg0,0x3AB) = var_v1_3;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_DIVISION)
                            { register u32 first              =B(arg0,0x392);
                              register u32 second              ;
                              register u32 index              ;
                              register u32 stride              ;
                              register u32 word              ;
                              register s32 arithmeticWord              ;
                              register s32 numerator              ;
                              register volatile u16 rawHeight __asm__("$4");
                              register s32 heightValue              ;
                              register s32 limit              ;
                              register s32 numberSign              ;
                              register u32 nextState              ;
                              long long product;
                              s32 hardwareHigh;
                              
                              second=B(arg0,0x398);                                                arithmeticWord=(s32)0xB60B0000U;
                              index=first*12; stride=second*264;                              index+=stride;
                              word=U(D_8010C330,index);
                                                                                                 
                              arithmeticWord=(u32)arithmeticWord|0x60B7U;
                                                                                       
                              word>>=11; word&=127; word+=100;
                              numerator=-(s32)(word*432U);
                              product=(long long)numerator*arithmeticWord;
                              rawHeight=HU(scratch,0x5A); heightValue=(s16)rawHeight;
                              __asm__("" : "=h"(hardwareHigh) : "x"(product),"r"(heightValue));
                              limit=(hardwareHigh+numerator)>>7;
                              numberSign=numerator>>31; limit-=numberSign;
                              if (limit<heightValue) { __asm__(""::);                   nextState=0x8A; }
                              else nextState=0xA1;
                              B(arg0,0x396)=nextState; B(arg0,0x397)=0;
                              __asm__("":::"memory");                                      
                              return 1;
                            }
#else
                            { register s32 numerator              ;
                              register          u16 rawHeight              ;
                              register s32 limit              ;
                              register s32 numberSign              ;
                              register u32 nextState              ;
                              numerator=-(({     register u32 first              =B(arg0,0x392);     register u32 second              =B(arg0,0x398);     register u32 index              ; register u32 stride              ;     register u32 word              ;     register u32 masked              ;     register s32 result              ;                                                 index=first*12; stride=second*264;                              index+=stride;     word=U(D_8010C330,index); word>>=11;     masked=word&127;                                  result=masked+100;                              result; })*432);
                              rawHeight=HU(scratch,0x5A);
                              limit=numerator/180; numberSign=numerator>>31;
                              if (limit<(s16)rawHeight) {                                  nextState=0x8A; }
                              else nextState=0xA1;
                              B(arg0,0x396)=nextState;
                              B(arg0,0x397)=0;
                                                                                           
                              return 1;
                            }
#endif
                        }
                        return 0;
                    }
                    return 0;
                }
                if (height >= ({     register s32 numerator __asm__("$2")=-(s32)(((((((u32)temp_a1_4<<2)+(u32)temp_a1_4)<<2)-(u32)temp_a1_4)<<5));     register s32 quotient __asm__("$3");                                         quotient=numerator/180;                                quotient; })) {
                    if (temp_s4 < (u32) (({ register s32 scaled              =((u32)temp_a1_4<<4)-temp_a1_4; register s32 q              ; scaled=(u32)scaled<<4;                                           q=scaled/180; q*=scaled; q/180; }))) {
                        if ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= (0x13 - ((B(arg0,0x3B9) / 10) & 0xFF))) {
                            successResult=1;                                     var_v1_4 = 0x9F;
                            goto block_99;
                        }
                        return 0;
                    }
                    if (temp_s4 < (u32) ({      register s32 scaled              =(u32)(temp_a1_4)<<9;      register s32 quotient __asm__("$3");                                        quotient=scaled/180; quotient*=scaled; quotient/180; })) {                              
                        temp_a0_7 = B((*(u8 **)(scratch+0x2F4)),0x3A4);
                        temp_v1_9 = temp_a0_7 - temp_s3_2;
                                                       
                        if (({ register u32 forward              =(u32)(temp_v1_9&255)<129; forward; })) {
                            var_v0_9 = temp_v1_9;
                        } else {
                            var_v0_9 = temp_s3_2 - temp_a0_7;
                        }
                                                                 
                        temp_v1_10 = var_v0_9 & 0xFF;
                        if (temp_v1_10 < 0x4DU) {
                            if (temp_v1_10 < 0x24U) {
                                if ((temp_s7 >= temp_s4) && ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= (0x13 - ((B(arg0,0x3B9) / 10) & 0xFF)))) {                                           
                                    successResult=1;                                     var_v1_2 = 0x9F;
                                    B(arg0,0x3D1) = 0;
block_93:
                                    B(arg0,0x396) = var_v1_2;
                                    B(arg0,0x397) = 0;
                                    return successResult;
                                }
                                return 0;
                            }
                            if ((s16) ({ register u32 loaded              =*(u16 *)(scratch+(0x31C)); __asm__("" : : "r"(loaded)); loaded; }) >= 4) {
                                HU(arg0,0x3C2) = ({ register u32 loaded              =*(u16 *)(scratch+(0x042));                              loaded; });
                                HU(arg0,0x3C4) = ({ register u32 loaded              =*(u16 *)(scratch+(0x05A));                              loaded; });
                                HU(arg0,0x3C6) = ({ register u32 loaded              =*(u16 *)(scratch+(0x072));                              loaded; });
                                temp_v0_15 = (u32) ((temp_s3_2 - ({      register s32 x              ;      register s32 z              ;      register s32 targetX              ;      register s32 targetZ              ;      x=H(arg0,2);                              targetX=({ register u32 loaded              =*(u16 *)(scratch+(0x36));                              loaded; });      z=H(arg0,6);                         targetZ=({ register u32 loaded              =*(u16 *)(scratch+(0x66));                              loaded; });      __asm__("" : : "r"(targetX),"r"(targetZ));      func_8005B36C(x,z,(s16)targetX,(s16)targetZ); })) & 0xFF) < 0x81U;
                                B(arg0,0x3AC) = temp_v0_15;
                                
                                if (!(temp_v0_15 & 0xFF)) {
                                    var_v1_5 = (temp_s3_2 & 0xFF) + 0x40;
                                } else {
                                    var_v1_5 = (temp_s3_2 & 0xFF) - 0x40;
                                }
                                successResult=1;                                    
                                B(arg0,0x3AB) = var_v1_5;
                                var_v1_4 = 0xA1;
block_99:
                                B(arg0,0x396) = var_v1_4;
                                B(arg0,0x397) = 0;
                                B(arg0,0x3D1) = 0;
                                return successResult;
                            }
                            return 0;
                        }
                        goto block_100;
                    }
                    return 0;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
block_100:
        return 0;
    }
}
