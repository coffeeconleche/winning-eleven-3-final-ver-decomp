#include "common.h"

/* Partial guest views, not original array/record layouts. All native addresses
* must be valid/aligned; the selector4 fallback intentionally continues past
* ten records. Signed tick remainder and every full byte default are retained. */
extern u8 D_800FF748[],D_8010C1D8[],D_8010C32B[];
extern u8 D_800CB650,D_801002B0,D_80102DA8;
extern s32 func_8001E6B8(s32);
#define B(o) (*(u8 *)(scratch+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define H(p,o) (*(s16 *)((p)+(o)))

void func_800A27C0(void)
{
    u8 *scratch=(u8 *)0x1F800000;
    u8 *bank=D_800FF748;
    u8 *page=D_8010C1D8;
    u8 mode=B(0x29A);
    u8 *actor;
    register u32 field __asm__("$4");
    u32 count;
    u8 selector;
    u32 recordOffset;
    if(mode!=1)return;
    if(*(s32 *)(scratch+0x290)%300==0)D_800CB650=func_8001E6B8(2);
    B(8)=0;
    B(6)=0;
    B(7)=0;
    actor=bank+2000;
    if(B(0x2CF+D_801002B0)!=0) {
        actor=bank+13000;
        if(B(0x2CF+D_80102DA8)!=0)return;
    }
    if(actor[0x399]==0 && H(BALL,2)>0)goto allowed;
    if(actor[0x399]!=mode)return;
    if(H(BALL,2)>=0)return;
allowed:
    selector=(page+actor[0x398])[13];
    switch(selector) {
    case 2:case 3:goto ordinary;
    case 4:break;
    default:goto direction;
    }
    {
        register u32 field __asm__("$6");
        s32 best;
        u32 state21,state18,state17;
        actor=bank+2000;
        if((scratch+bank[0xB68])[0x2CF]!=0)actor=bank+13000;
        count=0;
        do {
            if(actor[0x391]==25 && actor[0]!=0)goto chosen25;
            count++;
            actor+=1000;
        }while((u8)count<10);
        actor=bank+2000;
        if((scratch+bank[0xB68])[0x2CF]!=0)actor=bank+13000;
        best=0;
        count=0;
        state21=21;
        field=(u32)(actor+0x38D);
        do {
            u32 state;
            state=(*(u8 *)(field+4));
            if((u32)(state-22)<2U || (state==state21 && actor[0]!=0)) {
                u32 attribute=(*(u8 *)(field+5));
                u32 team=(*(u8 *)(field+11));
                u32 offset=attribute*12U;
                s32 score;
                offset+=team*264U;
                score=(D_8010C32B[offset]&15)*10;
                if(best<score){best=score;B(8)=(*(u8 *)field);}
            }
            count++;
            field+=1000;
            actor+=1000;
        }while((u8)count<10);
        if(B(8)==0) {
            count=0;
            state18=18;
            state17=17;
            field=(u32)(actor+0x38D);
            do {
                u32 state;
                state=(*(u8 *)(field+4));
                if(state==state18 || (state==state17 && actor[0]!=0)) {
                    u32 attribute=(*(u8 *)(field+5));
                    u32 team=(*(u8 *)(field+11));
                    u32 offset=attribute*12U;
                    s32 score;
                    offset+=team*264U;
                    score=(D_8010C32B[offset]&15)*10;
                    if(best<score){best=score;B(8)=(*(u8 *)field);}
                }
                count++;
                field+=1000;
                actor+=1000;
            }while((u8)count<10);
        }
        recordOffset=(u8)(B(8)%24U)*1000U;
        actor=bank+recordOffset;
        actor[0x3E2]=10;
        actor[0x3E3]=0;
        return;
    }
direction:
    if(actor[0x399]==0 && H(BALL,2)>0)goto chooseDirection;
    if(actor[0x399]!=1)return;
    if(H(BALL,2)>=0)return;
chooseDirection:
    if(actor[0x399]!=0) {
        selector=3;
        if(H(BALL,6)>0)selector=2;
    } else {
        selector=2;
        if(H(BALL,6)>0)selector=3;
    }
ordinary:
    actor=bank+2000;
    if((scratch+bank[0xB68])[0x2CF]!=0)actor=bank+13000;
    count=0;
    {
        u32 state12=12;
        u32 state11=11;
        u32 state19=19;
        u32 state20=20;
        u8 excluded;
        excluded=B(0x2A9);
        field=(u32)(actor+0x38D);
        do {
            u32 id;
            id=(*(u8 *)field);
            if(id!=excluded && actor[0]!=0) {
                u32 lookupOffset=(*(u8 *)(field+12))*2U;
                u8 *lookup;
                u32 selectedByte;
                lookup=(u8 *)((u32)scratch+lookupOffset);
                selectedByte=lookup[0x31E];
                if(id!=selectedByte) {
                    s32 state=(*(u8 *)(field+4));
                    if(state==state12)goto forward6;
                    if(state<13) {
                        if(state==state11)goto forward7;
                    } else {
                        if(state==state19)goto forward7;
                        if(state==state20)goto forward6;
                    }
                    goto nextForward;
forward6:
                    B(6)=(*(u8 *)field);
                    goto nextForward;
forward7:
                    B(7)=(*(u8 *)field);
                }
            }
nextForward:
            count++;
            field+=1000;
            actor+=1000;
        }while((u8)count<10);
    }
    actor=bank+11000;
    if((scratch+bank[0x2E90])[0x2CF]!=0)actor=bank+22000;
    count=0;
    {
        u32 field;
        register u32 rawExcluded __asm__("$2")=B(0x2A9);
        u32 excluded;
        u8 randomChoice;
        randomChoice=D_800CB650;
        excluded=(u8)rawExcluded;
        do {
            u32 id;
            field=(u32)(actor+0x38D);
            id=(*(u8 *)field);
            if(id!=excluded && actor[0]!=0) {
                u32 lookupOffset=(*(u8 *)(field+12))*2U;
                u8 *lookup;
                u32 selectedByte;
                lookup=(u8 *)((u32)scratch+lookupOffset);
                selectedByte=lookup[0x31E];
                if(id!=selectedByte) {
                    switch((*(u8 *)(field+4))) {
                    case 4:
                        if((scratch+(*(u8 *)(field+11)))[0x2FF]>=2)goto nextRandom;
                        if(randomChoice==0)goto nextRandom;
                        goto first6;
                    case 3:
                        if((scratch+(*(u8 *)(field+11)))[0x2FF]>=2)goto nextRandom;
                        if(randomChoice==0)goto nextRandom;
                    case 6:case 10:case 11:
first7:
                        if(B(7)==0)B(7)=(*(u8 *)field);
                        break;
                    case 7:case 9:case 12:
first6:
                        if(B(6)==0)B(6)=(*(u8 *)field);
                        break;
                    }
                }
            }
nextRandom:
            count++;
            actor-=1000;
        }while((u8)count<10);
    }
    actor=bank+11000;
    if((scratch+bank[0x2E90])[0x2CF]!=0)actor=bank+22000;
    count=0;
    {
        u32 field;
        u8 excluded=B(0x2A9);
        do {
            u32 id;
            field=(u32)(actor+0x38D);
            id=(*(u8 *)field);
            if(id!=excluded && actor[0]!=0) {
                u32 lookupOffset=(*(u8 *)(field+12))*2U;
                u8 *lookup;
                u32 selectedByte;
                lookup=(u8 *)((u32)scratch+lookupOffset);
                selectedByte=lookup[0x31E];
                if(id!=selectedByte) {
                    switch((*(u8 *)(field+4))) {
                    case 8:case 13:case 16: {
                            u32 side=(*(u8 *)(field+12));
                            s32 coordinate=(*(s16 *)(field-0x387));
                            if(side!=0) {
                                if(coordinate<0)goto second6;
                            } else if(coordinate>0)goto second6;
                            goto second7;
                        }
                    case 4:case 7:case 9:case 12:case 15:
second6:
                        if(B(6)==0)B(6)=(*(u8 *)field);
                        break;
                    case 3:case 6:case 10:case 11:case 14:
second7:
                        if(B(7)==0)B(7)=(*(u8 *)field);
                        break;
                    }
                }
            }
            count++;
            actor-=1000;
        }while((u8)count<10);
    }
    if(selector==2)goto chosen2;
    if(selector!=3)return;
    {
        u32 id=B(6);
        B(7)=0;
        recordOffset=(u8)(id%24U)*1000U;
        actor=bank+recordOffset;
        actor[0x3E2]=9;
        actor[0x3E3]=0;
        return;
    }
chosen25:
    {
        u8 id=actor[0x38D];
        B(8)=id;
        recordOffset=(u8)(id%24U)*1000U;
        actor=bank+recordOffset;
        actor[0x3E2]=10;
        actor[0x3E3]=0;
        return;
    }
chosen2:
    {
        u32 id=B(7);
        B(6)=0;
        recordOffset=(u8)(id%24U)*1000U;
        actor=bank+recordOffset;
        actor[0x3E2]=8;
        actor[0x3E3]=0;
    }
}
