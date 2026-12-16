#include "common.h"
extern u8 D_800FF748[];
extern u8 *D_800EF8A8;


extern void *func_800B1488(void *,void *), *func_800B1348(void *,void *), *func_800B1318(void *,void *);
extern void func_800B6A78(u8 *,u8 *),func_8001BE00(u8 *);
extern void func_8001C5A8(void),func_8001CA00(void),func_8009C6E8(void),func_80089900(void),func_8001AC74(void),func_8006F360(void),func_8001B0B8(void);
extern u8 *func_8001D004(u32);
extern s32 func_8001B894(void);
extern void func_80019C34(void *);
#define M(t,p,o) (*(t *)((u8 *)(p)+(o)))
/* Partial mapped guest views. Word arithmetic wraps before signed projection;
 * real matrix/callback operands remain initialized and mutable across calls. */

void func_8001D6A8(void)
{
    u8 *base=D_800FF748;
    register u8 *scratch __asm__("$19")=(u8 *)0x1F800000;
    u8 *record;
    register u8 *object __asm__("$16");
    u8 *matrix;
    s32 i;
    s32 enabled;
    s32 width;
    u32 value;
    u32 distanceWord;
    register s32 widthQuotient __asm__("$3");
    register u32 worldZ __asm__("$5");
    u32 actorZ;
    register s32 actorX __asm__("$4");
    s32 delta;
    u8 *packet;
    u8 *packetBase;
    u32 adjustedOutput;
    register u8 *position __asm__("$5");
    u32 marker;
    u32 index;
    u32 height;
    u32 selectorAddress;
    register u32 output __asm__("$5");
    register u32 rawOutput __asm__("$4");
    u32 loadedByte;
    u32 comparison;
    u32 callbackWord;
    s32 state;
    u8 *first;
    __asm__("" : "=r"(base), "=r"(scratch) : "0"(base), "1"(scratch));
    if(M(u8, 0x1F80029A, 0)==1) {
        enabled=0;
        if(M(u8, 0x1F8002F0, 0)==2 && M(u8, 0x1F8002E6, 0)<5U) {
            {
                s32 signedWord=(s32)M(u32, 0x1F8001FC, 0);
                s32 absoluteWord=signedWord>=0 ? signedWord : (s32)(0U-(u32)signedWord);
                value=(u32)absoluteWord;
            }
            value <<= 8;
            enabled=1;
            widthQuotient=(s32)value/13088;
            width=widthQuotient+0x800;
        }
    } else enabled=0;
    record=base;i=0;matrix=scratch+0x104;object=base+0x3C;
    do {
        if(*record) {
            if(enabled) {
                worldZ=M(u32,scratch,0x204);
                actorZ=M(u16,object,-0x36);
                actorX=M(s16,object,-0x3A);
                distanceWord=M(u32,scratch,0x1FC);
                actorZ-=worldZ;
                __asm__("" : : "r"(actorZ));
                distanceWord-=(u32)actorX;
                if((s32)distanceWord<0) distanceWord=0U-distanceWord;
                delta=(s32)(actorZ<<16)>>18;
                if(width+delta < (s32)distanceWord) {
                    object[0x396]=1;
                    goto next_record;
                }
            }
            M(s32,scratch,0x13C)=M(s16,object,-0x3A);
            M(s32,scratch,0x140)=M(s16,object,-0x38);
            M(s32,scratch,0x144)=M(s16,object,-0x36);
            M(u16,scratch,0x124)=M(u16,object,-0x18);
            M(u16,scratch,0x126)=M(u16,object,-0x16);
            M(u16,scratch,0x128)=M(u16,object,-0x14);
            M(u32,scratch,0x14C)=M(u32,object,-0x10);
            M(u32,scratch,0x150)=M(u32,object,-0xC);
            M(u32,scratch,0x154)=M(u32,object,-8);
            func_800B1488(scratch+0x124,matrix);
            func_800B1348(matrix,scratch+0x14C);
            func_800B1318(matrix,scratch+0x13C);
            {
                u32 a, b, c, d;
                a=M(u32,scratch,0x104);b=M(u32,scratch,0x108);c=M(u32,scratch,0x10C);d=M(u32,scratch,0x110);
                M(u32,object,4)=a;M(u32,object,8)=b;M(u32,object,12)=c;M(u32,object,16)=d;
                a=M(u32,scratch,0x114);b=M(u32,scratch,0x118);c=M(u32,scratch,0x11C);d=M(u32,scratch,0x120);
                M(u32,object,20)=a;M(u32,object,24)=b;M(u32,object,28)=c;M(u32,object,32)=d;
            }
            __asm__ ("");
            M(u32,object,0)=0;
            func_800B6A78(object,matrix);
            func_8001BE00(record);
        }
next_record:
        i++;object+=1000;record+=1000;
    }while(i<24);
    func_8001C5A8();func_8001CA00();
    if(M(u16,base,0xABE0)==0x100) {
        comparison=5;
        loadedByte=M(u8,scratch,0x2E1);
        __asm__("" : "=r"(loadedByte) : "0"(loadedByte));
        if((loadedByte&255)!=comparison)func_8009C6E8();
    }
    loadedByte=M(u8,scratch,0x298);
    __asm__("" :  : "r"(loadedByte));
    state=loadedByte&255;
    if(state==5 || state==3 || state==6 || state==99) {
        if(M(u8,scratch,0x2A0)==0) {
            comparison=1;
            loadedByte=M(u8,scratch,0x2C0);
            __asm__("" : "=r"(loadedByte) : "0"(loadedByte));
            if((loadedByte&255)==comparison)func_80089900();
        }
        i=0;func_8001AC74();
        packetBase=func_8001D004(0x25);
        marker=0x90;

        packet=packetBase+3;
        position=base+0x65F0;
        do {
            selectorAddress=(u32)scratch+(u32)i;
            index=M(u8,selectorAddress,0x240);
            *packet=marker;
            index%=24U;
            selectorAddress=(index&255)*1000;

            record=base+selectorAddress;
            height=M(u16,record,0x14);
            M(u16,position,0)=height;
            height=M(u16,record,0x16);
            M(u16,position,2)=height;
            if((s16)height>=100) {M(u16,position,2)=100;*packet=marker;}
            if(M(s16,position,2)<-95) {M(s16,position,2)=-96;*packet=0x80;}
            if(M(s16,position,0)>=168) {M(u16,position,0)=168;*packet=0xB0;}
            if(M(s16,position,0)<-167) {M(s16,position,0)=-168;*packet=0xA0;}
            i++;position+=40;packet+=12;
        }while(i<2);
        rawOutput=func_8001B894();
        loadedByte=M(u8,scratch,0x2E4);
        comparison=1;
        __asm__("" :  : "r"(loadedByte));
        loadedByte&=255;
        output=rawOutput;
        if(loadedByte!=comparison) {
            if(M(u8,scratch,0x2E5)==0) {
                adjustedOutput=rawOutput-128U;
                M(u16,base,0x666A)=adjustedOutput;
                adjustedOutput=rawOutput-256U;
                M(u16,base,0x6642)=output;

                M(u16,base,0x6692)=adjustedOutput;
            } else M(u16,base,0x6642)=output;
        } else {
            {
                s32 dividend=M(s32,scratch,0x290);
                M(u16,base,0x6692)=output;
                M(u8,base,0x6645)=dividend%5-6;
            }
        }
    }else if(state==6 || state==99)func_8001AC74();
    callbackWord=M(u8,scratch,0x330);
    __asm__("" :  : "r"(callbackWord));
    value=M(u32,scratch,0x2A4);
    callbackWord&=255;
    D_800EF8A8=(u8 *)value;
    if(callbackWord==1)func_8006F360();
    first=base+0x5DC0;
    if(base[0x5DC4] && M(u32,base,0x5DCC)) {
        u8 *argument=first;
        first=base+0x5DE8;
        func_80019C34(argument);
    }
    i=1;
    if(M(u8,scratch,0x1EC)==0)func_8001B0B8();
    object=first+12;
    do {
        if(object[-8] && M(u32,object,0))func_80019C34(first);
        i++;object+=40;first+=40;
    }while(i<58);
}
