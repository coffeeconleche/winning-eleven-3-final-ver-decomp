#include "common.h"

/* Partial byte views of existing mapped storage, not complete object layouts.
 * The caller supplies a main-memory object; scratch is fixed PS1 scratchpad.
 * Native alignment, traversed table ranges and helper input ranges are required.
 * Unsigned intermediates preserve low-word wrapping before signed interpretation.
 * Register bindings retain only actual divisors, results, flags and call inputs.
 * There are no empty-asm observations or fabricated stack/data objects. */
extern u8 D_800F1018[];
extern u8 scratchBase[] __asm__("0x1F800000");
extern s32 scratchDepth __asm__("0x1F800120");
typedef struct { u32 words[8]; } MatrixWords;
extern void func_8001A19C(u8 *),func_8001A544(u8 *),func_8001A814(u8 *),func_8001A968(u8 *);
extern u32 func_800B1128(u32),func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32);
extern void func_800B2388(u8 *,u8 *),func_800B1F78(u8 *,u8 *),func_800B6A78(u8 *,u8 *),func_800B4A14(u8 *);
extern u32 func_800B2728(u32,u32,u32,u32,u32,s32,u8 *);
#define B(o) object[o]
#define H(o) (*(s16 *)(object+(o)))
#define UH(o) (*(u16 *)(object+(o)))
#define SB(o) scratch[o]
#define SH(o) (*(s16 *)(scratch+(o)))
#define SW(o) (*(s32 *)(scratch+(o)))
#define BH(o) (*(s16 *)(bone+(o)))
#define BUH(o) (*(u16 *)(bone+(o)))
#define MH(o) (*(s16 *)(matrix+(o)))
#define MW(o) (*(s32 *)(matrix+(o)))
#define PH(o) (*(s16 *)(previous+(o)))
#define PW(o) (*(s32 *)(previous+(o)))
#define AVG_H(o) MH(o)=(MH(o)+PH(0x208+(o)))>>1
#define AVG_W(o) MW(o)=(s32)((u32)MW(o)+(u32)PW(0x208+(o)))>>1
void func_8001BE00(u8 *argument)
{
    s32 loadedDepth=scratchDepth;
    {
        u8 *object=argument;
        u8 *scratch=scratchBase;
        register s32 depth __asm__("$4");
        s32 value;
        s32 slot,count;
        u8 *previous,*tables;
        if(loadedDepth<0x201) depth=0x200;
        else depth=loadedDepth;
        H(0x14)=(s32)((u32)SW(0x118)<<10)/depth;
        if(SB(0x338)) value=(s32)((u32)SW(0x11C)-0x2A0U);
        else value=(s32)((u32)SW(0x11C)-0x210U);
        {
            register s32 quotient __asm__("$2")=(s32)((u32)value<<10)/depth;
            H(0x16)=quotient;
        }
        {
            register u32 cullFlag __asm__("$2")=B(0x3D3);

            if(!cullFlag) {

                if((u16)(UH(0x14)+0xD0)>=0x199 || (u16)(UH(0x16)+0x98)>=0x101) {
                    B(0x3D2)=1;
                    return;
                }
            }
        }
        B(0x3D2)=0;
        if(!B(0x38D)) func_8001A19C(object);
        else if(!SB(0x2E5)) {
            if(!SB(0x2E4)) func_8001A544(object);
            else func_8001A814(object);
        } else func_8001A968(object);
        slot=B(0x3A5);
        count=0;
        if(slot<B(0x3A6)) {
            previous=object;
            tables=(u8 *)((u32)(slot*4)+(u32)object);
            do {
                u8 *matrix,*bone;
                if(slot==20 || slot==23) goto next_slot;
                *(u8 **)(scratch+0x384)=object+0x3C;
                SW(0x33C)=0;
                matrix=scratch+0x33C;
                bone=*(u8 **)(object+0x1C)+count*12;
                if(count==0 && B(0x3A7)==1) {
                    if(SB(0x1EC)!=0) {
                        s32 timing=SW(0x290);
                        if(timing%11!=(u8)((u32)B(0x38D)%11U)) goto skip_update;
                    }
                    {
                        u8 *current=*(u8 **)(scratch+0x2F4);
                        s32 dx=H(2)-*(s16 *)(current+2);
                        s32 dz=H(6)-*(s16 *)(current+6);
                        u32 distance=func_800B1128((u32)dx*(u32)dx+(u32)dz*(u32)dz)+16U;
                        s32 height=*(s16 *)(*(u8 **)(scratch+0x2F4)+4)+0x1A0;
                        u32 ratio;
                        u32 heading,turn;
                        height=__builtin_abs(height);
                        ratio=((u32)height<<5)/distance;
                        if((u8)ratio>=25U) ratio=24;
                        B(0x3A9)=ratio;
                        {
                            u8 *headingObject=*(u8 **)(scratch+0x2F4);
                            heading=func_8005B36C(H(2),H(6),*(s16 *)(headingObject+2),*(s16 *)(headingObject+6));
                            turn=func_8005B7CC((u8)(B(0x3AA)-heading),0,0x34);
                            B(0x3A8)=func_8005B7CC((u8)turn,B(0x3A8),0x20);
                        }
                    }
                skip_update:
                    if(*(s16 *)(*(u8 **)(scratch+0x2F4)+4)>=-0x1BF) {
                        SH(0x134)=((B(0x3A9)*7)/10)<<4;
                    } else SH(0x134)=(256-B(0x3A9))<<4;
                    value=B(0x3A8);
                    SH(0x138)=0;
                    SH(0x136)=value<<4;
                    func_800B2388(scratch+0x134,matrix+4);
                    if(B(0x3AC)==0) MW(0x18)=BH(6);
                    else MW(0x18)=-BH(6);
                    MW(0x1C)=BH(8);
                    MW(0x20)=BH(10);
                    B(0x3A7)=0;
                } else {
                    if(!B(0x3AC)) {
                        SH(0x134)=BUH(0);
                        SH(0x136)=BUH(2);
                        SH(0x138)=BUH(4);
                        func_800B1F78(scratch+0x134,matrix+4);
                        MW(0x18)=BH(6);
                    } else {
                        switch(count) {
                        case 6:case 7:case 8: bone+=12;
                        case 2:case 3:
                            bone+=24;
                            SH(0x134)=-BUH(0)+0x800;
                            SH(0x136)=BUH(2);
                            SH(0x138)=-BUH(4)+0x800;
                            break;
                        case 9:case 10:case 11: bone-=12;
                        case 4:case 5:
                            bone-=24;
                            SH(0x134)=-BUH(0)+0x800;
                            SH(0x136)=BUH(2);
                            SH(0x138)=-BUH(4)+0x800;
                            break;
                        default:
                            SH(0x134)=BUH(0);
                            SH(0x136)=-BUH(2);
                            SH(0x138)=-BUH(4);
                            break;
                        }
                        func_800B1F78(scratch+0x134,matrix+4);
                        MW(0x18)=-BH(6);
                    }
                    MW(0x1C)=BH(8);
                    MW(0x20)=BH(10);
                }
                if(B(0x3AD)) {
                    AVG_H(4);AVG_H(6);AVG_H(8);
                    AVG_H(10);AVG_H(12);AVG_H(14);
                    AVG_H(16);AVG_H(18);AVG_H(20);
                    AVG_W(24);AVG_W(28);AVG_W(32);
                }
                *(MatrixWords *)(previous+0x20C)=*(MatrixWords *)(matrix+4);
                func_800B6A78(matrix,scratch+0x104);
                matrix=scratch+0x104;
                func_800B4A14(matrix);
                {
                    u32 fifth=*(u32 *)(tables+0x1AC);
                    register u32 currentOT __asm__("$7")=*(u32 *)(scratch+0x2A4);
                    u32 depthInput=(u32)SW(0);
                    u32 rowIndex=SB(0x29D);
                    *(u32 *)(scratch+0x2A4)=func_800B2728(*(u32 *)(tables+0x14C),*(u32 *)(tables+0x8C),*(u32 *)(tables+0xEC),
                        currentOT,fifth,(s32)(14U-depthInput),D_800F1018+rowIndex*20);
                }
            next_slot:
                tables+=4;slot++;previous+=32;count++;
            } while(slot<B(0x3A6));
        }
        if(B(0x3AD)) B(0x3AD)--;
    }
}
