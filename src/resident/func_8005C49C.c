#include "common.h"

extern u8 D_800FF748[];
extern u32 D_8010A36C;
extern s16 D_8010A370, D_8010A372, D_8010A374, D_8010A376;
extern s16 D_8010A378, D_8010A37A, D_8010A37C, D_8010A37E;
extern s16 D_8010A380, D_8010A384, D_8010A386, D_8010A388;
extern void func_800ADD94(u8 *);
extern void func_800ADCE0(u8 *, s32);
extern void func_800ADCB8(u8 *, s32);
extern u32 func_800ADAD8(s32, s32, s32, s32);

/* The scratchpad packet base is read for every packet, after prior callbacks.
 * Fixed registers and empty constraints retain the measured scheduling of
 * initialized program values. The portable memory/callback reference is
 * preserved with the verification evidence. */
void func_8005C49C(void)
{
    register s32 outer __asm__("$19");
    s32 batch;
    s32 i;
    register u8 *initialState __asm__("$8");
    u8 *state;
    register u32 outerOffset __asm__("$23");

    outer=0;
    outerOffset=0;
    initialState=D_800FF748;
    /* Retain the actual state pointer across the packet callbacks. */
    __asm__("" : "=r"(state) : "0"(initialState));
    D_8010A370 = -64;
    D_8010A372 = 64;
    D_8010A37A = 160;
    D_8010A378 = 160;
    D_8010A36C = 0;
    D_8010A376 = 0;
    D_8010A374 = 0;
    D_8010A384 = -48;
    D_8010A37C = -48;
    D_8010A386 = 0;
    D_8010A37E = 0;
    D_8010A388 = 0;
    D_8010A380 = 0;

    do {
        u32 batchOffset;
        batch=0;
        batchOffset=0x13B0;
        {
            register u8 *tableBase __asm__("$8")=D_800FF748;
            register u8 *tableRow __asm__("$2");
            u32 one;
            __asm__("" : "=r"(tableBase) : "0"(tableBase));
            tableRow=tableBase+outer;
            one=1;
            tableRow[0xAC20]=one;
        }
        /* Preserve the following state read after the indexed byte store. */
        __asm__ __volatile__("" : : : "memory");
        {
            register u8 *stateView __asm__("$8")=state;
            __asm__("" : "=r"(stateView) : "0"(stateView));
            *(u16 *)(stateView+0xAC44)=0x1000;
        }
        for(;batch<2;batch++) {
            u32 packetOuter;
            s32 batchX;
            u32 itemOffset;
            i=0;
            packetOuter=outerOffset;
            batchX=batch*64;
            itemOffset=0;
            do {
                u32 packetBase=(u32)*(u8 **)0x1F800190;
                u8 *packet;
                s32 column;
                s32 row;
                s32 row8;
                s32 width;
                register s32 height __asm__("$7");
                register s32 x __asm__("$3");
                register s32 y __asm__("$2");
                packetBase+=packetOuter;
                packetBase+=batchOffset;
                packet=(u8 *)(packetBase+itemOffset);
                func_800ADD94(packet);
                func_800ADCE0(packet,0);
                func_800ADCB8(packet,0);
                *(u16 *)(packet+0x1A)=func_800ADAD8(0,0,0x1C0,0);
                {
                    register s32 q __asm__("$3")=i;
                    if(i<0) q=i+7;
                    row=q>>3;
                }
                __asm__("" : "=r"(row) : "0"(row));
                row8=row*8;
                column=i-row8;
                __asm__("" : "=r"(row8), "=r"(column) : "0"(row8), "1"(column));
                if(column==7) {
                    __asm__("" : "=r"(column) : "0"(column));
                    width=7;
                } else width=8;
                height=row==4?7:8;
                __asm__("" : "=r"(width), "=r"(height) : "0"(width), "1"(height));
                itemOffset+=52;
                i++;
                x=column*8+batchX;
                y=row8-80;
                width+=x;
                *(volatile u8 *)(packet+0x0D)=y;
                *(volatile u8 *)(packet+0x19)=y;
                *(volatile u8 *)(packet+0x25)=height+y;
                *(volatile u8 *)(packet+0x31)=height+y;
                *(volatile u8 *)(packet+0x0C)=x;
                *(volatile u8 *)(packet+0x18)=width;
                *(volatile u8 *)(packet+0x24)=x;
                packet[0x30]=width;
            } while(i<40);
            batchOffset+=0x820;
        }
        outerOffset+=0x3AC0;
        outer++;
        {
            register u8 *stateView __asm__("$8")=state;
            __asm__("" : : "r"(stateView), "r"(outer));
            stateView+=2;
            state=stateView;
        }
    } while(outer<2);
    {
    register u8 *p __asm__("$6");
    outer=0;
    p=D_800FF748;
    for(;outer<40;outer++,p+=32) {
        s32 q,row8,col8;
        s32 x;
        s32 y;
        s32 x2;
        s32 y2;
        q=outer;
        if(outer<0) q=outer+7;
        row8=(q>>3)*8;
        col8=(outer-row8)*8;
        x=col8-32;
        y=row8-32;
        x2=col8-24;
        y2=row8-24;
        *(volatile s16 *)(p+0x83A4)=x;
        *(volatile s16 *)(p+0x83A6)=y;
        *(volatile s16 *)(p+0x83A8)=0;
        *(volatile s16 *)(p+0x83AC)=x2;
        *(volatile s16 *)(p+0x83AE)=y;
        *(volatile s16 *)(p+0x83B0)=0;
        *(volatile s16 *)(p+0x83B4)=x;
        *(volatile s16 *)(p+0x83B6)=y2;
        *(volatile s16 *)(p+0x83B8)=0;
        *(volatile s16 *)(p+0x83BC)=x2;
        *(volatile s16 *)(p+0x83BE)=y2;
        *(volatile s16 *)(p+0x83C0)=0;
        /* Keep the counter update after the last coordinate store. */
        __asm__ __volatile__("" : "=r"(outer) : "0"(outer) : "memory");
    }
    }
}
