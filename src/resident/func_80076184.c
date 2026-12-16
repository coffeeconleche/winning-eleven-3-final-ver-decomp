#include "types.h"
extern s32 func_8004FB68(u32);
extern void func_8005BA30(u8 *,u32,u32);
extern void func_800477A0(u8 *,u32),func_800989C8(s16 *,u8),func_800171DC(void);
extern u32 func_800B1128(u32),func_8005B61C(u32,u32,u32,u32);
extern s32 func_8001E5A4(u32,s32),func_8001E694(u32,s32);
extern u8 D_800FF748[],D_800CA578[];
extern u16 D_800F0EE0,D_8010C2A0,D_800EF936;
extern s16 D_800EF934,D_800EF938,D_800F2B08;
extern u8 *func_80188F78[];
#define H(o) (*(u16 *)(scratch+(o)))
#define SH(o) ((s16)H(o))
#define W(o) (*(u32 *)(scratch+(o)))
#define B(o) (scratch[(o)])
#define BALL (*(u8 **)(scratch+0x2F4))

/* Native access views, not recovered complete object types or gameplay names.
 * The wrapper forwards four words, but this routine consumes none of them.
 * Dataset/sample indices and the six-byte zero-terminated exception list must
 * reference valid aligned memory; the record bank includes the final helper's
 * record at byte 23000. All 22-element loops remain within signed-halfword range.
 * Unsigned squares, coordinate sums and smoothing retain native low words;
 * signed division uses normal C / after the target's two's-complement conversion.
 * The sole initialized empty identity retains the actually consumed origin
 * snapshot before the scratch store. The qualified word read preserves the
 * observed store/reload pair. Neither introduces storage or instructions. */
void func_80076184(void)
{
    u8 *scratch=(u8 *)0x1F800000;
    u8 *record,*fields,*entry;
    s16 i,j;
    s32 distance,phase,x,z,absolute;
    s32 one;
    u32 dx,dz;
    func_8004FB68(0);
    fields=D_800FF748;
    if(D_800F0EE0==*(s16 *)0x1F800288) {
        record=fields;
        i=0;
        do { *record=1; i++; record+=1000; } while(i<23);
    }
    record=fields+1000;
    i=0;
    one=1;
    fields+=0x795;
    entry=func_80188F78[(s16)(SH(0x2E8)%5)];
    do {
        *(u16 *)(fields-0x1F)=*(u8 *)((u32)*(u8 **)(entry+0)+(u32)(SH(0x288)*22)+i);
        fields[-0x1D]=*(u8 *)((u32)*(u8 **)(entry+4)+(u32)(SH(0x288)*22)+i);
        j=0;
        do {
            if(*(u16 *)(fields-0x1F)==D_800CA578[j]) {
                *(u16 *)(fields-0x1F)=one;
                fields[-0x1D]=0;
            }
            j++;
        } while(j<19);
        fields[-3]=*(u8 *)((u32)*(u8 **)(entry+8)+(u32)(SH(0x288)*22)+i);
        *(u16 *)(fields-0x3AB)=*(u16 *)((u32)*(u8 **)(entry+12)+(u32)(SH(0x288)*44)+i*2);
        *(u16 *)(fields-0x3A9)=0;
        j=0;
        while((*(s16 **)(entry+16))[j*3+2]) {
            s16 *p=(s16 *)((u32)(j*6)+(u32)*(s16 **)(entry+16));
            if(p[0]==SH(0x288) && p[1]==i) *(u16 *)(fields-0x3A9)=(u16)p[2];
            j++;
        }
        *(u16 *)(fields-0x3A7)=*(u16 *)((u32)*(u8 **)(entry+20)+(u32)(SH(0x288)*44)+i*2);
        fields[-1]=((*(s32 **)(entry+24))[SH(0x288)]>>(22-i))&1;
        func_8005BA30(record,fields[-0x1F],fields[-0x1D]);
        *(u16 *)(fields-0x387)=((0x1C0-fields[-3])%256)*16;
        switch(*(u16 *)(fields-0x1F)) {
        case 119:
            if(fields[-0x1D]<5) fields[-6]=one;
        case 33: case 39: case 44: case 46: case 98: case 99: case 107: case 110: case 117:
            fields[0]=0; break;
        case 1:case 2:case 3:case 4:case 5:case 6:case 8:case 9:case 10:case 11:
        case 13:case 14:case 15:case 16:case 18:case 20:case 21:case 22:case 23:case 24:
        case 27:case 28:case 34:case 35:case 38:case 40:case 42:case 45:case 49:case 50:
        case 83:case 84:case 85:case 87:case 88:case 90:case 97:case 100:case 106:
            fields[-6]=one; fields[0]=2; break;
        default: fields[0]=2; break;
        }
        i++;
        fields+=1000;
        record+=1000;
    } while(i<22);
    { u16 *selected=(u16 *)((u32)(SH(0x288)*2)+(u32)*(u8 **)(entry+0x1C)); u8 *destination=BALL; *(u16 *)(destination+2)=*selected; }
    { u16 *selected=(u16 *)((u32)(SH(0x288)*2)+(u32)*(u8 **)(entry+0x20)); u8 *destination=BALL; *(u16 *)(destination+4)=*selected; }
    { u16 *selected=(u16 *)((u32)(SH(0x288)*2)+(u32)*(u8 **)(entry+0x24)); u8 *destination=BALL; *(u16 *)(destination+6)=*selected; }
    *(u16 *)(BALL+0x24)=0;
    { u16 *selected=(u16 *)((u32)(SH(0x288)*2)+(u32)*(u8 **)(entry+0x28)); u8 *destination=BALL; *(u16 *)(destination+0x26)=*selected; }
    { u16 *selected=(u16 *)((u32)(SH(0x288)*2)+(u32)*(u8 **)(entry+0x2C)); u8 *destination=BALL; *(u16 *)(destination+0x28)=*selected; }
    func_8005BA30(record,0,0);
    func_800477A0(BALL,2);
    B(0xDE)=1;
    func_800989C8((s16 *)BALL,1);
    {
        u8 *ball=BALL;
        x=*(s16 *)(ball+2);
        absolute=__builtin_abs(x);
        if(absolute<0x3360 || (absolute<0x35C5 && __builtin_abs(*(s16 *)(ball+6))<0x392 && __builtin_abs(*(s16 *)(ball+4))<-0x266)) {
            s32 origin=D_800EF934;
            __asm__("" : "=r"(origin) : "0"(origin));
            W(0x1FC)=x;
            dx=(u32)origin-*(volatile u32 *)(scratch+0x1FC);
            z=*(s16 *)(BALL+6);
            dz=(u32)(s32)D_800EF938-(u32)z;
            W(0x204)=z;
            distance=func_800B1128(dx*dx+dz*dz);
            if(distance-0x1600<D_800F2B08) H(0x2EA)=0x1600;
            else H(0x2EA)=distance-D_800F2B08;
            phase=func_8005B61C(0,(s16)(W(0x200)-D_800EF936),(s16)distance,(s16)D_800EF936);
            B(0x2E7)=func_8005B61C(D_800EF934,D_800EF938,(s16)W(0x1FC),(s16)W(0x204));
            W(0x1F4)=(s32)(W(0x1F4)*95U+(u32)func_8001E5A4(phase&255,D_800F2B08)*5U)/100;
            W(0x1F0)=(s32)(W(0x1F0)*95U+((u32)(s32)D_800EF934+(u32)func_8001E694(B(0x2E7),SH(0x2EA)))*5U)/100;
            W(0x1F8)=(s32)(W(0x1F8)*95U+((u32)(s32)D_800EF938+(u32)func_8001E5A4(B(0x2E7),SH(0x2EA)))*5U)/100;
            H(0x294)=0;
        } else {
            if(H(0x294)++>=6) goto finish;
        }
    }
    {
    u16 sample=H(0x288);
    if((s16)sample==D_8010C2A0) {
finish:
        func_800171DC();
    } else H(0x288)=(s16)(sample+1)%120;
    }
}
