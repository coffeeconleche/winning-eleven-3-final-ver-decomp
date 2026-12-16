#include "common.h"
extern u8 D_8010C32F[];
/* Same guest RAM halfword as SH(0x31C); no object or linker symbol allocated. */
extern s16 scratch31C __asm__("0x1F80031C");
/* Measured MIPSel low-four-bit guest-byte view, not an SDK structure.
 * sizeof1 and exact LBU/ANDI15 establish the selected compiler layout. */
struct NibbleByte { unsigned char low:4; };
typedef char nibble_size[(sizeof(struct NibbleByte)==1)?1:-1];
extern void func_8006EC5C(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_8005C2AC(u8 *,u32,u32,u32,u32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32,u32),func_8001E5A4(u32,u32);
extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005B7CC(u32,u32,u32),func_8005BD1C(u8 *);
extern s32 func_80094EEC(u8 *,u32);
extern void func_80095E8C(u8 *),func_800954E8(u8 *);
extern s32 func_8001E6B8(s32),func_80095F40(void);
extern s32 func_8009462C(u8 *,u32,u32,s32,s32);
#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define S(o) (*(s16 *)(record+(o)))
#define W(o) (*(u32 *)(record+(o)))
#define I(o) (*(s32 *)(record+(o)))
#define SH(o) (*(s16 *)(0x1F800000U+(o)))
#define UH(o) (*(u16 *)(scratch+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
/* Partial guest-memory and observed caller ABI views, not a portable host API.
 * All coordinate squares, word products and sums retain their native low word.
 * Helpers remain native imports; no hidden arguments or bounded geometry are
 * assumed. Positive-bound random returns can be NEGATIVE signed remainders.
 * The register name below is a measured hint on a real consumed value only. */
void func_80091EE4(u8 *record)
{
    u8 *scratch=(u8 *)0x1F800000;
    u32 phase,speed,cap,step;
    s32 dx,dz,angle,lift,count;
    switch(B(0x397)) {
    case 0:
        if(SH(0x31C)<20-(u8)(B(0x3B9)/10U)) {
            if(B(0x3D0)!=0) {
                func_8006EC5C(record);
                if(scratch31C!=1) return;
                phase=func_8005B36C(S(2),S(6),S(0x3C2),S(0x3C6));
                step=(u8)(phase-BALL[0x3A4]);
                if(step>128) {
                    s32 reverse=(u8)(BALL[0x3A4]-phase);
                    if(reverse>=64) goto cancel;
                } else if((s32)step>=64) {
cancel:
                    B(0x396)=150;B(0x397)=0;return;
                }
            }
        }
        func_8005C2AC(record,0x62,9,B(0x3AB),B(0x3AC));
        dx=S(0x3C2)-(s16)UH(0xF0);
        dz=S(0x3C6)-(s16)UH(0xF4);
        speed=func_800B1128((u32)((long long)dx*dx)+(u32)((long long)dz*dz))/10U;
        if(W(0x3A0)>=48) cap=(((struct NibbleByte *)(D_8010C32F+B(0x392)*12))[B(0x398)*264].low>>1)+44;
        else cap=(((struct NibbleByte *)(D_8010C32F+B(0x392)*12))[B(0x398)*264].low>>1)+38;
        if(cap<speed) speed=cap;
        phase=func_8005B36C((s16)UH(0xF0),(s16)UH(0xF4),S(0x3C2),S(0x3C6));
        B(0x3A4)=phase;
        I(8)=func_8001E694((u8)phase,speed);
        I(12)=(S(0x3C4)-(s16)UH(0xF2))/6;
        I(16)=func_8001E5A4((u8)phase,speed);
        func_8005BA30(record,0x62,0);
        B(0x3B0)=0;H(4)=0;
        H(2)+=W(8);H(6)+=W(16);
        B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),64);
        angle=448-B(0x3AA);
        H(0x26)=(angle%256)*16;
        B(0x397)++;
        break;
    case 1:
        func_8005BD1C(record);
        switch(B(0x390)) {
        case 4:case 5:case 6:case 7:case 8:
            H(4)+=W(12);
        case 1:case 2:case 3:
            B(0x3AA)=func_8005B7CC(B(0x3AB),B(0x3AA),12);
            angle=448-B(0x3AA);
            H(0x26)=(angle%256)*16;
            H(2)+=W(8);H(6)+=W(16);
            break;
        case 9:
            H(2)+=W(8);H(4)+=W(12);H(6)+=W(16);
            if(func_80094EEC(record,80))func_80095E8C(record);
            break;
        case 10:case 11:case 12:case 13:case 14:
            if(func_80094EEC(record,80))func_80095E8C(record);
            H(2)+=W(8);H(4)-=W(12);H(6)+=W(16);
            I(8)=(s32)(W(8)*94U)/100;
            I(16)=(s32)(W(16)*94U)/100;
            break;
        case 15:
            I(8)=(s32)(W(8)*7U)/10;
            I(16)=(s32)(W(16)*7U)/10;
        default:
            H(4)=0;
            H(2)+=W(8);H(6)+=W(16);
            I(8)=(s32)(W(8)*88U)/100;
            I(16)=(s32)(W(16)*88U)/100;
            if(B(0x390)==22 && B(0x38D)==scratch[0x2A8]) { B(0x396)=132;B(0x397)=0; }
            else if(B(0x390)==27) {B(0x396)=131;B(0x397)=0;}
            break;
        }
        break;
    }
    func_800954E8(record);
    {
        register u32 adjustment __asm__("$4")=(u32)func_8001E6B8(36)+32;
        u32 flag=B(0x3AC);
        step=B(0x3AB);
        if(flag)phase=step+adjustment;
        else phase=step-adjustment;
    }
    count=10;
    if(*(u32 *)(scratch+0x2B0)==4)count=12;
    lift=func_8001E6B8(16)+8;
    func_8009462C(record,count,(u8)phase,lift,func_80095F40());
}
