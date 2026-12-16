#include "common.h"

/* Existing aligned guest-memory views, not complete SDK/storage layouts.
 * Dimension unions model the actual word and little-endian low-half accesses.
 * Both input words retain their complete low16 domains; unsigned numerator
 * arithmetic wraps before native signed DIV interpretation. Native divide
 * faults do not return normally; a host port must explicitly emulate them
 * before matrix writes, not rely on host division undefined behavior.
 * Matrix copies use distinct fixed 32-byte locations and native grouped reads.
 * Empty matching identities carry initialized pointers with later C consumers. */

typedef union MatrixView {
    struct {
        s16 m[3][3];
        s16 unused;
        s32 t[3];
    } narrow;
    u32 words[8];
} MatrixView;
typedef union DimensionView4330 {
    volatile s32 word;
    u16 low;
} DimensionView4330;
extern DimensionView4330 D_800FB57C, D_800FB5AC;
/* GNU assembler-name views of the real volatile word FIRST MEMBERS of the
 * ASM-owned four-byte unions above. These externs define no C storage or
 * independent objects; +0 is the measured subobject address. A host port
 * must use each single union object's word/low members directly. */
extern volatile s32 widthWordView __asm__("D_800FB57C+0");
extern volatile s32 heightWordView __asm__("D_800FB5AC+0");
extern u8 D_800FB5C0[];
extern MatrixView D_800FF708, D_800F0EC0, D_800F1078;
extern u16 D_800E81F8[], D_800E8200[], D_800EF868[], D_800FF738[];
extern u8 D_800E7198[];
extern s32 D_8010CD50;

void func_800B4330(u32 widthWord, u32 heightWord)
{
    s32 ratio;
    register u16 *clear __asm__("$2");
    u16 *screen;
    MatrixView *projection;
    MatrixView *working;
    u8 *center;

    widthWordView=widthWord & 0xFFFFU;
    heightWordView=heightWord & 0xFFFFU;
    ratio=(s32)((u32)heightWordView * 16384U)/widthWordView;
    center=D_800FB5C0;
    __asm__("" : "=r"(center) : "0"(center));
    projection=&D_800FF708;
    __asm__("" : "=r"(projection) : "0"(projection));
    *(s16 *)((u8 *)((u32)center-12U))=0;
    *(s16 *)((u8 *)((u32)center-14U))=0;
    *(s16 *)((u8 *)((u32)center-6U))=0;
    *(s16 *)((u8 *)((u32)center-10U))=0;
    *(s16 *)((u8 *)((u32)center-2U))=0;
    *(s16 *)((u8 *)((u32)center-4U))=0;
    *(s32 *)(center+12)=0;
    *(s32 *)(center+8)=0;
    *(s32 *)(center+4)=0;
    *(s16 *)((u8 *)((u32)center-16U))=4096;
    *(s16 *)((u8 *)((u32)center-8U))=4096;
    *(s16 *)(center)=4096;
    *projection=*(MatrixView *)((u8 *)((u32)center-16U));
    working=&D_800F0EC0;
    __asm__("" : "=r"(working) : "0"(working));
    *working=*(MatrixView *)((u8 *)((u32)center-16U));
    working->narrow.m[2][2]=0;
    working->narrow.m[1][1]=0;
    working->narrow.m[0][0]=0;
    D_800F1078=*working;
    ratio=ratio/3;
    clear=D_800E81F8;
    *clear++=0;
    *clear=0;
    clear=D_800E8200;
    __asm__("" : "=r"(clear) : "0"(clear));
    clear[0]=0;
    clear[1]=0;
    clear=D_800EF868;
    __asm__("" : "=r"(clear) : "0"(clear));
    screen=D_800FF738;
    __asm__("" : "=r"(screen) : "0"(screen));
    clear[1]=0;
    clear[0]=0;
    clear=(u16 *)D_800E7198;
    __asm__("" : "=r"(clear) : "0"(clear));
    screen[1]=0;
    __asm__("" : "=r"(clear) : "0"(clear));
    projection->narrow.m[1][1]=ratio;
    screen[0]=0;
    ((u8 *)clear)[3]=3;
    ((u8 *)clear)[7]=2;
    clear+=8;
    ((u8 *)clear)[3]=3;
    ((u8 *)clear)[7]=2;
    {
        u16 finalWidth=D_800FB57C.low;
        u16 finalHeight=D_800FB5AC.low;
        D_8010CD50=1;
        screen[2]=finalWidth;
        screen[3]=finalHeight;
    }
}
