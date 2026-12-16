#include "types.h"
extern u8 D_800FF748[];
extern s32 func_8001E694(u32,s32),func_8001E5A4(u32,s32);
#define B(o) (scratch[o])
#define H(o) (*(u16 *)(scratch+(o)))
#define SH(o) ((s16)H(o))
#define W(o) (*(u32 *)(scratch+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define CAPTURE_BALL (*(u8 *volatile *)(scratch+0x2F4))
#define S(p,o) (*(s16 *)((p)+(o)))
/* Native scratch/record access views; complete types and meanings are unknown.
 * No incoming argument or saved-register value is consumed. Record selection
 * uses the actual unsigned byte modulo24. Pointer fields must address valid,
 * aligned records; selector399 XOR1 must index valid scratch words at314.
 * Low-word weighted sums are unsigned before the native signed /10 conversion.
 * Halfword absolute values and scale adjustments fit signed words; arithmetic
 * right shift follows the matching target compiler's native convention.
 * Two qualified pointer captures retain the observed pointer-before-store
 * chronology. The qualified word store/byte read and one consumed word binding
 * preserve the actual direction/counter accesses. These are matching access
 * constraints, not MMIO or reconstructed historical local declarations.
 * No empty asm, extra storage, padding, dummy arguments or reciprocal rewrite. */
void func_80097DB0(void)
{
    u8 *scratch=(u8 *)0x1F800000;
    u8 *base=D_800FF748;
    u8 *record=base+(u8)((u32)B(0x2AE)%24U)*1000;
    s32 x,z,lastX;
    u32 result;
    switch(B(0x2F2)) {
    case 0:
        W(0x1FC)=S(record,2);
        W(0x200)=-0x200;
        W(0x204)=S(record,6);
        W(0x1F0)=W(0x1FC)+(u32)func_8001E694(B(0x2E7),SH(0x2EA));
        W(0x1F4)=-SH(0x2EA)/4;
        W(0x1F8)=W(0x204)+(u32)func_8001E5A4(B(0x2E7),SH(0x2EA));
        break;
    case 1:
        W(0x1FC)=S(record,2);
        W(0x200)=S(record,4);
        if((s32)W(0x200)>-0x200) W(0x200)=-0x200;
        W(0x204)=S(record,6);
        result=func_8001E694(B(0x2E7),SH(0x2EA));
        W(0x1F4)=-0xA00;
        W(0x1F0)=W(0x1FC)+result;
        W(0x1F8)=W(0x204)+(u32)func_8001E5A4(B(0x2E7),SH(0x2EA));
        break;
    case 2:
        result=func_8001E694(B(0x2E7),(SH(0x2EA)-0x1C00)>>1);
        W(0x1FC)=(u32)S(record,2)+result;
        W(0x200)=-0x200;
        W(0x204)=(u32)S(record,6)+(u32)func_8001E5A4(B(0x2E7),(SH(0x2EA)-0x1C00)>>1);
        result=func_8001E694(B(0x2E7),0x2800);
        W(0x1F4)=-0x4000;
        W(0x1F0)=W(0x1FC)+result;
        W(0x1F8)=W(0x204)+(u32)func_8001E5A4(B(0x2E7),0x2800);
        break;
    case 3:
        record=base+(u8)((u32)B(0x2AD)%24U)*1000;
        W(0x1FC)=W(0x314+((record[0x399]^1)*4));
        W(0x200)=-0x200;
        W(0x204)=0x1080;
        W(0x1F0)=W(0x314+((record[0x399]^1)*4));
        if(B(0x2E3)==1 || B(0x2E3)==5) {
            W(0x1F4)=-0x120;
            W(0x1F8)=-0x3200;
        } else {
            W(0x1F4)=-0x600;
            W(0x1F8)=-0x4400;
        }
        break;
    case 4:
        W(0x1FC)=S(BALL,2);
        W(0x200)=S(BALL,4);
        W(0x204)=S(BALL,6);
        if(__builtin_abs((s32)*(u32 *)(scratch+0x1FC))<0x23E2) {
            W(0x1FC)=S(BALL,2)<0?-0x23E2:0x23E2;
        }
        {
            s32 nextX=S(BALL,2)<0?-0x1FE2:0x1FE2;
            register u32 verticalWord __asm__("$2")=(u32)CAPTURE_BALL;
            W(0x1F0)=nextX;
            W(0x1F4)=-0x1000;
            verticalWord=(s32)S((u8 *)verticalWord,6);
            if((s32)verticalWord<=0) verticalWord=0x2500;
            else verticalWord=-0x2500;
            *(volatile u32 *)(scratch+0x1F8)=verticalWord;
            verticalWord=*(volatile u8 *)(scratch+0x2F2);
            verticalWord++;
            B(0x2F2)=verticalWord;
        }
        break;
    case 5:
        x=S(BALL,2);
        if(__builtin_abs(x)<0x23E2) {
            u32 scaled=W(0x1FC)*9U;
            s32 quotient=(s32)(x<0?scaled-0x23E2U:scaled+0x23E2U)/10;
            W(0x1FC)=quotient;
        } else W(0x1FC)=(s32)(W(0x1FC)*9U+(u32)x)/10;
        W(0x200)=(s32)(W(0x200)*9U+(u32)S(BALL,4))/10;
        {
            u32 smoothZ=(s32)(W(0x204)*9U+(u32)S(BALL,6))/10;
            u8 *captured=CAPTURE_BALL;
            W(0x204)=smoothZ;
            lastX=S(captured,2);
        }
        goto check;
    case 8:
        W(0x1FC)=S(BALL,2)<0?-0x23E2:0x23E2;
        W(0x200)=0;
        W(0x204)=0;
        W(0x1F0)=S(BALL,2)<0?-0x6120:0x6120;
        W(0x1F4)=-0xE00;
        W(0x1F8)=0;
        B(0x2F2)++;
        break;
    case 9:
        z=S(BALL,6);
        if(z>0x8B6) W(0x204)=(s32)(W(0x204)*9U+0x8B6U)/10;
        else if(z< -0x8B6) W(0x204)=(s32)(W(0x204)*9U-0x8B6U)/10;
        else if(__builtin_abs(z)<0x400) W(0x204)=(s32)(W(0x204)*9U)/10;
        lastX=S(BALL,2);
check:
        if(__builtin_abs(lastX)>=0x3520) B(0x2F2)=255;
        break;
    case 12:
        W(0x1FC)=S(record,2);
        W(0x200)=-0x140;
        W(0x204)=S(record,6);
        W(0x1F0)=S(record,2);
        W(0x1F4)=-0x800;
        W(0x1F8)=S(record,6)-0x2000;
        B(0x2F2)++;
        break;
    case 13:
        W(0x1FC)=(s32)(W(0x1FC)*9U+(u32)S(record,2))/10;
        W(0x204)=(s32)(W(0x204)*9U+(u32)S(record,6))/10;
        break;
    }
}
