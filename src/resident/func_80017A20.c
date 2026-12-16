#include "common.h"

/* PS1 guest-address view. Resource callbacks may change selector bytes, so
 * repeated reads remain separate. GNU label values preserve the initialized
 * dispatch-address return for the native table holes (4, 12..15).
 *
 * The register bindings, object qualifiers and empty initialized handoffs are
 * measured old-GCC allocation/scheduling aids. Qualifiers retain genuine local
 * declaration backing before hard binding; the generated body has no local
 * stack accesses. They do not assert historical source volatility. See the
 * accompanying analysis and literal omission receipts.
 */

extern s32 func_80017684(s32),func_800198E8(s32),func_8001E6B8(s32);
extern void func_80019564(u8 *,u32);
extern void func_80050140(u32,u32,u32,u32),func_80050380(u32),func_80050510(u32);
/* AACB4 is an explicit full-word machine call view: this caller passes
 * byte+1 in 1..256; native AACB4 projects low bytes internally. MAIN's current
 * u8 formals require canonical source-type unification before a native C port.
 * UNIFORM 80189720 has zero actual arguments. */
extern void func_800AACB4(u32,u32),func_80189720(void);
extern s16 D_800E6B84;
extern u16 D_800E6BF0[],D_800E6BF2;
extern s32 D_800E765C,D_800E7668,D_8010A3E8;
extern u8 D_800E7DE8,D_800F106E,D_800F3564,D_800FF748[],D_8010C1D8[],D_8010CE20;
extern u8 *D_801A6000[],*D_801A6004[],*D_801A6008[],*D_801A600C,*D_801A6010,*D_801A6018[],*D_801A6020,*D_801A6024,*D_801A6028[],*D_801A6030[];
s32 func_80017A20(void) {
    register volatile u32 word __asm__("$3");
    register u8 *volatile resource __asm__("$4");
    register u8 **volatile resourceBase __asm__("$16");
    register volatile u32 y __asm__("$16");
    register u8 *volatile primaryAlternateResource __asm__("$4");
    register u8 *volatile otherResource __asm__("$4");
    register u8 *volatile otherAlternateResource __asm__("$4");
    register volatile s32 enabled __asm__("$17");
    register volatile s32 recordIndex __asm__("$17");
    register volatile s32 primaryRow __asm__("$17");
    register volatile s32 otherRow __asm__("$17");
    register volatile u32 value __asm__("$2");
    register u16 *volatile recordCursor __asm__("$3");
    register u16 *volatile alternateRecordCursor __asm__("$3");
    register volatile s32 variant __asm__("$3");
    register u8 *volatile base __asm__("$18");
    register u8 *volatile scratch __asm__("$19");
    register u8 *volatile state __asm__("$23");
    register s32 state0Five;
    register u16 *volatile state1Records __asm__("$6");
    register u8 state1LowNibble __asm__("$2");
    register u32 state1Kind;
    register u32 state1Replacement;
    register u32 state1Kind2;
    register u32 state1Replacement2;
    register u8 state1LoopFlag;
    register volatile u8 state1InitialFlag __asm__("$16");
    register u32 state1Sentinel;
    register u8 **volatile state1List __asm__("$16");
    register volatile u32 state1Zero __asm__("$5");
    register u8 *volatile state1Argument __asm__("$4");
    register volatile u32 state1ModeOffset __asm__("$20");
    register u8 state2LoopFlag __asm__("$21");
    register volatile u8 state2InitialFlag __asm__("$16");
    register u32 state2Sentinel;
    register u8 **volatile state2List __asm__("$16");
    register volatile u32 state2Zero __asm__("$5");
    register u8 *volatile state2Argument __asm__("$4");
    register volatile u32 state3Event __asm__("$4");
    register volatile u32 state5Event __asm__("$4");
    register volatile u32 state6Event __asm__("$4");
    register volatile u32 state7Event __asm__("$4");
    register volatile u32 state8Event __asm__("$4");
    register u32 state8EvenKind __asm__("$2");
    /* All selector bytes are retained; the loaded target is never narrowed. */
    static void *const dispatch[17] __asm__("$L_dispatch") = {
        &&state0, &&state1, &&state2, &&state3, &&returnDispatchAddress, &&state5, &&state6, &&state7, &&state8, &&state9, &&state10, &&state11, &&returnDispatchAddress, &&returnDispatchAddress, &&returnDispatchAddress, &&returnDispatchAddress, &&state16
    };

    u8 selector;

    base=D_800FF748;

    scratch=(u8 *)0x1F800000;

    state=D_8010C1D8;
    selector = scratch[0x29F];
    value = selector < 0x11U;
    if (!value) return value;
    value = (u32)dispatch[selector];
    goto *(void *)value;
    state0:
        {

            state0Five=5;
            value=scratch[0x2E1];
            __asm__("" : "=r"(value) : "0"(value));
            value=(u8)value;
            if(value!=state0Five) {
                func_800198E8(6);
                value=1;
                D_800F106E=value;
                func_80189720();
            }
            value=1;
            D_800F106E=value;
            value=scratch[0x29F];
            value++;
            scratch[0x29F]=value;
            word=scratch[0x2E1];
            if(word==state0Five) {
                value=6;
                scratch[0x2E3]=value;
                scratch[0x2E5]=0;
                scratch[0x2E4]=0;
                base[0x8F15]=0;
                value=func_8001E6B8(4);
                if(value==0) {
                    value=3;
                    base[0x8F16]=value;
                } else base[0x8F16]=0;
            }
            value=scratch[0x2E5];
            D_8010CE20=0;
            if(value) {
                value=scratch[0x2E3];
                if(!value) {value=7;D_8010CE20=value;}
            }
            value=0;
            return value;
        }
    state1:
            value=base[0x8F15];
            __asm__("" : "=r"(value) : "0"(value));
            value=(u32)(scratch+value);
            value=*(u8 *)(value+0x2DD);
            value=func_80017684(value*3+0x13);
            value=(u8)value;
            if(value) {

                state1Records=D_800E6BF0;
                word=scratch[0x2E1];
                state1Records[0]=0;
                D_800E6BF2=0;
                __asm__("" : "=r"(word) : "0"(word));
                word=(u8)word;
                value=2;
                if(word==value) {
                    word=base[0x8F1F];
                    value=word&0x40;
                    if(value) {

                        state1LowNibble=word&15;
                        if(!state1LowNibble) {

                            enabled=0;
                            state1Kind=2;
                            state1Replacement=0xB5;
                            recordCursor=state1Records;
                            do {
                                value=(u32)scratch+enabled;
                                value=*(u8 *)(value+0x2DD);
                                if(value==state1Kind) *recordCursor=state1Replacement;
                                enabled++;
                                value=enabled<2;
                                recordCursor++;
                            } while(value);
                        }
                    }
                }
                value=scratch[0x2E1];
                if(value) goto variantDone;
                value=base[0x8F21];
                variant=value>>1;
                value=1;
                if(variant==value) goto variant1;
                value=variant<2;
                if(value) goto variantDone;
                value=2;
                if(variant==value) goto variant2;
                value=3;
                recordIndex=0;
                if(variant==value) goto variant3;
                enabled=1;
                goto variantReady;
variant1:
                value=scratch[0x2DD];
                __asm__("" : "=r"(value) : "0"(value));
                word=2;
                value=(u8)value;
                if(value!=word) goto variantDone;
                value=0xB5;
                D_800E6BF0[0]=value;
                goto variantDone;
variant2:
                value=scratch[0x2DE];
                if(value!=variant) goto variantDone;
                value=0xB5;
                D_800E6BF2=value;
                goto variantDone;
variant3:
                {

                    state1Kind2=2;

                    state1Replacement2=0xB5;
                    alternateRecordCursor=D_800E6BF0;
                    do {
                        value=(u32)scratch+recordIndex;
                        value=*(u8 *)(value+0x2DD);
                        if(value==state1Kind2) *alternateRecordCursor=state1Replacement2;
                        recordIndex++;
                        value=recordIndex<2;
                        alternateRecordCursor++;
                    } while(value);
                }
variantDone:
                enabled=1;
variantReady:
                value=0x200;
                D_800F3564=enabled;
                D_800E765C=value;
                value=base[0x8F15];
                word=0x100;
                D_800E7668=word;
                value=(u32)(base+value);
                value=*(u8 *)(value+0x8F16);
                resource=D_801A6000[value];
                func_80019564(resource,0);
                value=0x240;
                D_800F3564=enabled;
                D_800E765C=value;
                value=base[0x8F15];
                y=0x180;
                D_800E7668=y;
                value=(u32)(base+value);
                value=*(u8 *)(value+0x8F16);
                resource=D_801A6004[value];
                func_80019564(resource,0);
                D_800E7668=y;
                value=0x340;
                D_800E765C=value;
                D_800F3564=enabled;
                value=base[0x8F15];
                __asm__("" :  : "r"(value));
                resourceBase=D_801A6000;
                __asm__("" : "=r"(resourceBase) : "0"(resourceBase));
                value=(u32)(base+value);
                word=*(u8 *)(value+0x8F18);
                value=1;
                if(word==value) resource=D_801A6010;
                else resource=resourceBase[1];
                func_80019564(resource,0);
                value=0x180;
                D_800E7668=value;
                value=0x380;
                D_800E765C=value;
                value=base[0x8F15];
                word=1;
                D_800F3564=word;
                value=(u32)(base+value);
                word=*(u8 *)(value+0x8F18);
                value=1;
                if(word==value) primaryAlternateResource=D_801A600C;
                else primaryAlternateResource=D_801A6000[0];
                func_80019564(primaryAlternateResource,0);
                func_80050380(0);
                {

                    state1Zero=0;
                    
                    primaryRow=0;
                    state1LoopFlag=1;
                    __asm__("" :  : "r"(state1LoopFlag));
                    state1InitialFlag=1;
                    
                    value=0x1E0;
                    D_800F3564=state1InitialFlag;
                    D_800E765C=0;
                    D_800E7668=value;
                    value=base[0x8F15];
                    
                    word=0xFF;
                    
                    D_8010A3E8=word;
                    
                    value=(u32)(base+value);
                    value=*(u8 *)(value+0x8F16);
                    __asm__ volatile("" :  : );
                    state1Sentinel=0xFF;
                    __asm__("" :  : "r"(state1Sentinel));
                    value*=4;
                    state1Argument=*(u8 **)((u32)D_801A6008+value);
                    state1ModeOffset=0x8F18;
                    func_80019564(state1Argument,state1Zero);
                    value=0x180;
                    D_800F3564=state1InitialFlag;
                    D_800E765C=value;
                    value=base[0x8F15];
                    __asm__("");
                    word=0x100;
                    
                    D_800E7668=word;
                    
                    value=(u32)(base+value);
                    value=*(u8 *)(value+0x8F18);
                    
                    state1List=D_801A6028;
                    
                    value*=4;
                    state1Argument=*(u8 **)((u32)D_801A6018+value);
                    func_80019564(state1Argument,0);
                    do {
                        D_800F3564=state1LoopFlag;
                        D_800E765C=0;
                        word=base[0x8F15];
                        
                        value=primaryRow+0x1E0;
                        D_800E7668=value;
                        D_8010A3E8=state1Sentinel;
                        word=(u32)(base+word);
                        word+=state1ModeOffset;
                        value=*(u8 *)word;
                        __asm__ volatile("" :  : );
                        state1Zero=0;
                        __asm__ volatile("" :  : );
                        value*=4;
                        value+=(u32)state1List;
                        state1Argument=*(u8 **)value;
                        primaryRow++;
                        func_80019564(state1Argument,state1Zero);
                        value=primaryRow<4;
                    } while(value);
                    
                }
                value=(u32)(u8)(state[0x10]/10U)*4;
                resource=*(u8 **)((u32)D_801A6030+value);
                value=0xFF;
                D_8010A3E8=value;
                func_80019564(resource,0);
                func_80050140(((((u32)state[0x10] % 10U) & 0xFF) * 0x10) + 0x10, 0x1E8, 0, 0x1EA);
                value=scratch[0x2E1];
                __asm__("" : "=r"(value) : "0"(value));
                word=5;
                value=(u8)value;
                if(value==word) goto afterExtras1;
                value=1;
                word=base[0x8F15];
                D_800F3564=value;
                if(word) {
                    value=0x280;
                    D_800E765C=value;
                    value=0x140;
                } else {
                    value=0x280;
                    D_800E765C=value;
                    value=0x100;
                }
                D_800E7668=value;
                __asm__("");
                func_80019564(D_801A6020,0);
                word=base[0x8F15];
                value=1;
                D_800F3564=value;
                if(word) {__asm__("");value=0x1FB;}
                else {__asm__("");value=0x1FA;}
                D_800E765C=0;
                D_800E7668=value;
                __asm__("");
                resource=D_801A6024;
                __asm__("" :  : "r"(resource));
                value=0xFF;
                D_8010A3E8=value;
                func_80019564(resource,0);
afterExtras1:
                word=1;
                value=scratch[0x29F];
                D_800F106E=word;
                value++;
                goto publishState;
            }
            goto returnZero;
    state2:
            value=base[0x8F15];
            value^=1U;
            __asm__("" : "=r"(value) : "0"(value));
            value=(u32)(scratch+value);
            value=*(u8 *)(value+0x2DD);
            value = func_80017684(value*3+0x13);
            value = (u8)value;
            if (value) {
                enabled=1;
                value=0x1C0;
                D_800F3564=enabled;
                D_800E765C=value;
                value=base[0x8F15];
                y=0x180;
                D_800E7668=y;
                value^=1U;
                value=(u32)(base+value);
                value=*(u8 *)(value+0x8F16);
                otherResource=D_801A6000[value];
                func_80019564(otherResource,0);
                D_800F3564=enabled;
                value=base[0x8F15];
                
                word=0x280;
                D_800E765C=word;
                D_800E7668=y;
                value^=1U;
                value=(u32)(base+value);
                value=*(u8 *)(value+0x8F16);
                otherResource=D_801A6004[value];
                func_80019564(otherResource,0);
                D_800E7668=y;
                value=base[0x8F15];
                
                word=0x340;
                D_800E765C=word;
                D_800F3564=enabled;
                
                value^=1U;
                value=(u32)(base+value);
                value=*(u8 *)(value+0x8F18);
                __asm__("" :  : "r"(y),"r"(value));
                resourceBase=D_801A6000;
                __asm__("" : "=r"(resourceBase) : "0"(resourceBase));
                if(value==0) otherResource=resourceBase[1];
                else otherResource=D_801A6010;
                func_80019564(otherResource,0);
                value=0x180;
                D_800E7668=value;
                value=0x380;
                D_800E765C=value;
                value=base[0x8F15] ^ 1U;
                word=1;
                D_800F3564=word;
                value=(u32)(base+value);
                word=*(u8 *)(value+0x8F18);
                value=1;
                if(word==value) otherAlternateResource=D_801A600C;
                else otherAlternateResource=D_801A6000[0];
                func_80019564(otherAlternateResource,0);
                func_80050380(1);
                {

                    state2Zero=0;
                    
                    otherRow=0;
                    state2InitialFlag=1;
                    
                    value=0x1E4;
                    D_800F3564=state2InitialFlag;
                    D_800E765C=0;
                    D_800E7668=value;
                    value=base[0x8F15];
                    
                    word=0xFF;
                    
                    D_8010A3E8=word;

                    value^=1U;
                    value=(u32)(base+value);
                    value=*(u8 *)(value+0x8F16);
                    __asm__ volatile("" :  : );
                    state2LoopFlag=1;
                    __asm__("" : "=r"(state2LoopFlag) : "0"(state2LoopFlag));
                    value*=4;
                    state2Argument=*(u8 **)((u32)D_801A6008+value);
                    state2Sentinel=0xFF;
                    func_80019564(state2Argument,state2Zero);
                    value=0x1C0;
                    D_800F3564=state2InitialFlag;
                    D_800E765C=value;
                    value=base[0x8F15];
                    __asm__("");
                    word=0x100;
                    
                    D_800E7668=word;

                    value^=1U;
                    value=(u32)(base+value);
                    value=*(u8 *)(value+0x8F18);
                    
                    state2List=D_801A6028;
                    
                    value*=4;
                    state2Argument=*(u8 **)((u32)D_801A6018+value);
                    func_80019564(state2Argument,0);
                    do {
                        D_800F3564=state2LoopFlag;
                        D_800E765C=0;
                        word=base[0x8F15];
                        
                        value=otherRow+0x1E4;
                        D_800E7668=value;
                        D_8010A3E8=state2Sentinel;
                        
                        word^=1U;
                        word=(u32)(base+word);
                        value=*(u8 *)(word+0x8F18);
                        __asm__ volatile("" :  : );
                        state2Zero=0;
                        __asm__ volatile("" :  : );
                        value*=4;
                        value+=(u32)state2List;
                        state2Argument=*(u8 **)value;
                        otherRow++;
                        func_80019564(state2Argument,state2Zero);
                        value=otherRow<4;
                    } while(value);
                }
                word=5;
                value=scratch[0x2E1];
                __asm__("" : "=r"(value) : "0"(value));
                value=(u8)value;
                if(value==word) goto afterExtras2;
                value=1;
                word=base[0x8F15];
                D_800F3564=value;
                value=0x280;
                if(word) {
                    D_800E765C=value;
                    value=0x100;
                } else {
                    D_800E765C=value;
                    value=0x140;
                }
                D_800E7668=value;
                __asm__("");
                func_80019564(D_801A6020,0);
                word=base[0x8F15];
                value=1;
                D_800F3564=value;
                value=0x1FA;
                if(!word) value=0x1FB;
                D_800E765C=0;
                D_800E7668=value;
                __asm__("");
                resource=D_801A6024;
                __asm__("" :  : "r"(resource));
                value=0xFF;
                D_8010A3E8=value;
                func_80019564(resource,0);
afterExtras2:
                value=scratch[0x2E1];
                word=1;
                D_800F106E=word;
                word=5;
                __asm__("" : "=r"(value) : "0"(value));
                value=(u8)value;
                if(value!=word) goto advanceState;
                __asm__("");
                value=16;
                goto publishState;
            }
            goto returnZero;
    state3:
        {

            state3Event=scratch[0x2E3];
            value=scratch[0x2E5];
            word=scratch[0x2E4];
            state3Event=state3Event*4+0x9A;
            value*=2;
            state3Event+=value;
            state3Event=word+state3Event;
            value=func_80017684(state3Event);
            value=(u8)value;
            if(value) {
                func_80019564(D_801A6000[0],0);
                func_80019564(D_801A6004[0],0);
                func_80019564(D_801A6008[0],0);
                func_80019564(D_801A600C,0);
                func_80050140(0x60,0x1FE,0xF0,0x1FC);
                value=scratch[0x2E1];
                __asm__ volatile("" : "=r"(value) : "0"(value));
                word=2;
                value=(u8)value;
                state3Event=1;
                if(value==word) {
                    value=base[0x8F1F]&15;
                    if(!value) {
                        func_80050140(0x70,0x1FE,0xF0,0x1FC);
                        state3Event=1;
                    }
                }
                value=scratch[0x29F];
                word=1;
                D_800F106E=word;
                value+=2;
                scratch[0x29F]=value;
                func_80050510(state3Event);
            }
            value=0;
            return value;
        }
    state5:
        {

            state5Event=D_8010CE20;
            value=scratch[0x2E3];
            state5Event+=0x92;
            state5Event=value+state5Event;
            value=func_80017684(state5Event);
            value=(u8)value;
            if(!value) goto returnZero;
            word=1;
            value=scratch[0x29F];
            D_800F106E=word;
            
            value++;
            goto publishState;
        }
    state6:
        {

            word=base[0x8F15];
            __asm__("" : "=r"(word) : "0"(word));
            value=(u32)(scratch+word);
            state6Event=*(u8 *)(value+0x2DD);
            __asm__("" : "=r"(state6Event) : "0"(state6Event));
            word*=2;
            value=state6Event*2;
            value+=state6Event;
            state6Event=*(u16 *)((u32)D_800E6BF0+word);
            value+=17;
            state6Event+=value;
            
            state6Event=(u16)state6Event;
            value=func_80017684(state6Event);
            value=(u8)value;
            if(!value) goto returnZero;
            word=1;
            value=scratch[0x29F];
            D_800F106E=word;
            
            value++;
            goto publishState;
        }
    state7:
        {

            word=base[0x8F15];
            word^=1U;
            __asm__("" : "=r"(word) : "0"(word));
            value=(u32)(scratch+word);
            state7Event=*(u8 *)(value+0x2DD);
            __asm__("" : "=r"(state7Event) : "0"(state7Event));
            word*=2;
            value=state7Event*2;
            value+=state7Event;
            state7Event=*(u16 *)((u32)D_800E6BF0+word);
            value+=18;
            state7Event+=value;
            
            state7Event=(u16)state7Event;
            value=func_80017684(state7Event);
            value=(u8)value;
            if(!value) goto returnZero;
            word=1;
            value=scratch[0x29F];
            D_800F106E=word;
            
            value++;
            goto publishState;
        }
    state8:
        {

            value=scratch[0x2E1];
            word=5;
            __asm__("" : "=r"(value) : "0"(value));
            value=(u8)value;
            if(value==word) {
                value=func_800198E8(9);
                value=(u8)value;
                if(value) {value=10;scratch[0x29F]=value;}
                goto returnZero;
            }
            value=scratch[0x298];
            
            state8Event=(u8)value;
            value=3;
            if(state8Event!=value) goto normalEvent8;
            word=D_800E7DE8;
            value=word&1;
            if(value) goto oddKind;
            {

                state8EvenKind=2;
                word&=3;
                state8Event=0xC0;
                if(word==state8EvenKind) state8Event=0xC5;
            }
            value=func_80017684(state8Event);
            value=(u8)value;
            if(!value) goto returnZero;
            return 1;
oddKind:
            /* The earlier event == 3 guard proves this equality for every
             * kind byte. Native comparison value 2 executes on both paths.
             * This no-operand scheduling boundary keeps its real producer
             * before the comparison, avoiding old GCC's false liveness
             * through forced dispatch labels. */
            state8EvenKind=2;
            __asm__("" :  : );
            if(word==state8EvenKind+1U) goto normalEvent8;
            value=func_80017684(0xBF);
            value=(u8)value;
            if(value) {value=10;scratch[0x29F]=value;}
            goto returnZero;
normalEvent8:
            value=func_800198E8(8);
            value=(u8)value;
            if(!value) goto returnZero;
            word=1;
            value=scratch[0x29F];
            D_800F106E=word;
            
            value++;
            goto publishState;
        }
    state9:
        value=func_80017684(0xC3);
        value=(u8)value;
        if(!value) goto returnZero;
advanceState:
        value=scratch[0x29F];
        value++;
publishState:
        __asm__("" :  : );
        scratch[0x29F]=value;
returnZero:
        __asm__("");
        value=0;
        return value;
    state10:
        func_800AACB4(scratch[0x2DD]+1,scratch[0x2DE]+1);
        word=scratch[0x29F];
        value=0;
        word++;
        scratch[0x29F]=word;
        return value;
    state11:
            return D_800E6B84 == 0;
    state16:
        value=func_80017684(0xB2);
        value=(u8)value;
        if(value) {
            func_80019564(D_801A6000[0],0);
            func_80019564(D_801A6004[0],0);
            func_80019564(D_801A6008[0],0);
            func_80019564(D_801A600C,0);
            func_80050140(0x60,0x1FE,0xF0,0x1FC);
            value=1;
            D_800F106E=value;
            func_80050510(0);
            value=5;
            scratch[0x29F]=value;
        }
        value=0;
        return value;
    returnDispatchAddress:
        return value;
}
