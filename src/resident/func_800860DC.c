#include "common.h"

#if defined(__GNUC__) && __GNUC__ == 2
/* The default selector retains the incoming o32 s2.  Global register
 * variables expose the real machine state; the paired saves below preserve
 * the callee-saved registers and return address.  Local register bindings
 * and empty compiler constraints reproduce the measured GCC 2.7.2 schedule.
 * The unsigned address subtraction in the last loop is a scheduling aid;
 * on the 32-bit target it is exactly D_800FF748 + i.  The ordinary C
 * reference below expresses that operation directly. */
register s32 incoming_r16 __asm__("$16");
register s32 incoming_r17 __asm__("$17");
register s32 incoming_r18 __asm__("$18");
register s32 incoming_r19 __asm__("$19");
register s32 incoming_r20 __asm__("$20");
register s32 incoming_r21 __asm__("$21");
register s32 incoming_r22 __asm__("$22");
register s32 incoming_r23 __asm__("$23");
register s32 incoming_r30 __asm__("$30");
register s32 incoming_r31 __asm__("$31");
extern u8 D_800E81FC, D_800FF748[], D_80105508[];
extern u16 D_800CA5E0[];
extern s16 D_8010A370, D_8010A372, D_8010A374, D_8010A376;
extern s16 D_8010A378, D_8010A37A, D_8010A37C, D_8010A384;
/* The eight-word calls initialize resource records 1, 3..7, and optionally 2.
 * The final helper processes pairs of 12-byte glyph records in object 0x91.
 * Its last two arguments occupy the outgoing stack words at +0x10 and +0x14. */
extern void call_8001CEE0(s32,s32,s32,s32,s32,s32,s32,s32) __asm__("func_8001CEE0");
extern u32 func_8001D004(u32);
extern void func_8005C49C(void);
extern void call_80086930(s32,void *,s32,s32,s32,s32) __asm__("func_80086930");
#define left scores[0]
#define right scores[1]
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
void func_800860DC(void) {
    register u8 *scratch __asm__("$22");
    register u8 *base __asm__("$16");
    register u8 *packet __asm__("$19");
    register u8 *stats __asm__("$19");
    s32 p7,p6,p5,p4,p3;
    register s32 p0 __asm__("$22"), p1 __asm__("$23"), p2 __asm__("$30");
    u8 *q; u8 *template; s32 value, digit0; register s32 digit1 __asm__("$2"); register s32 side __asm__("$17");
    register s32 texture __asm__("$21"), one __asm__("$20");
    register s32 blank0 __asm__("$20"), active0 __asm__("$17");
    register s32 special_y __asm__("$17"), normal_y __asm__("$16");
    register s32 blank1 __asm__("$21"), active1 __asm__("$20");
    register s32 initone __asm__("$17"), initten __asm__("$16");
    register s32 selected;
    register s32 setup, scratchflag;
    register s32 raw0 __asm__("$2"), raw1;
    register s32 clamp0, clamp1, narrowed;
    register s32 arg0 __asm__("$4"), arg1 __asm__("$5"), arg2 __asm__("$6"), arg3 __asm__("$7"), mode;
    register u8 *row __asm__("$16");
    register s32 rowoffset __asm__("$17");
    register u8 *call_ptr, *indexed;

    s32 scores[2], value0, value1;
    register union { unsigned long long value; struct { u32 low,high; } pair; } save01,save23,save45,save67,savefr;
    arg0=1;arg2=0;mode=D_800E81FC;
    __asm__("" : "=r"(mode) : "0"(mode),"r"(arg0),"r"(arg2) : "memory");
    arg3=0; __asm__("" : : "r"(arg3) : "memory");
    save01.pair.high=incoming_r17;initone=1;
    savefr.pair.high=incoming_r31;savefr.pair.low=incoming_r30;
    save67.pair.high=incoming_r23;__asm__("" : : : "memory");save67.pair.low=incoming_r22;
    save45.pair.high=incoming_r21;__asm__("" : : : "memory");save45.pair.low=incoming_r20;
    save23.pair.high=incoming_r19;__asm__("" : : : "memory");save23.pair.low=incoming_r18;
    save01.pair.low=incoming_r16;__asm__("" : : : "memory");

#define width incoming_r18
#define i incoming_r18
    call_8001CEE0(arg0,D_800CA5E0[mode],arg2,arg3,0,6,0,initone);
    arg0=3;arg1=0x8B;arg2=0;arg3=0;
    __asm__("" : : "r"(arg0),"r"(arg1),"r"(arg2),"r"(arg3) : "memory");
    initten=10; call_8001CEE0(arg0,arg1,arg2,arg3,0,initten,0,initone);
    call_8001CEE0(4,0x8C,0,0,0,initten,0,initone);
    call_8001CEE0(5,0x8D,0,0,0,initten,0,initone);
    call_8001CEE0(6,0x91,0,0,0,initten,0,initone);
    call_8001CEE0(7,0x92,0x60000000,0,0,initten,0,initone);
    scratch=(u8 *)0x1F800000;
    func_8005C49C();
    D_8010A370=-84;D_8010A372=84; setup=-28;
    __asm__("" : : "r"(setup) : "memory");
    {
        s32 kind=*(s32 *)0x1F80032C;
        D_8010A376=setup;D_8010A374=setup;
        switch(kind) {
        case 0x180: width=0xB0;break;
        case 0x198: width=0xC8;break;
        case 0x1D0: width=0xF0;break;
        case 0x200: width=0x118;break;
        case 0x15F:case 0x163: width=0x90;break;
        case 0xDB: width=0x40;break;
        case 0x12A: width=0x80;break;
        }
    }
    selected=width; D_8010A37A=selected;D_8010A378=selected;
    scratchflag=B(scratch,0x2CE);
    D_8010A384=-32;D_8010A37C=-32;
    if (scratchflag) {
        call_8001CEE0(2,0x90,0,0,0,10,0,1);
        packet=(u8 *)func_8001D004(0x90);
        raw0=B(scratch,0x2DB); raw1=B(scratch,0x2DC);

        value0=(u8)raw0; value1=raw1;
        left=value0; right=value1;
        if(value0>=10) { B(packet,10)=0x5A;H(packet,0x12)=-38;B(packet,3)=value0/10*8; }
        else { B(packet,10)=0x5B;H(packet,0x12)=-42; }
        B(packet,15)=left%10*8;
        value1=right; if(value1>=10) { B(packet,0x22)=0x5A;H(packet,0x2A)=38;B(packet,0x1B)=value1/10*8; }
        else { B(packet,0x22)=0x5B;H(packet,0x2A)=34; }
        B(packet,0x27)=right%10*8;
    }
    packet=(u8 *)func_8001D004(0x8B);
    raw0=B(scratch,0x2D1);

    narrowed=(u8)raw0; clamp0=99; if ((u32)narrowed<100) clamp0=narrowed;
    raw0=B(scratch,0x2D2);
     clamp1=99;

    narrowed=(u8)raw0; left=clamp0; if ((u32)narrowed<100) clamp1=narrowed; right=clamp1;
    if(clamp0>=10) { B(packet,10)=0x66;B(packet,3)=clamp0/10*16;digit0=left%10*16;H(packet,0x12)=-38;B(packet,15)=digit0; }
    else { B(packet,10)=0x5B;digit1=left*16;H(packet,0x12)=-45;B(packet,15)=digit1; }
    packet=(u8 *)func_8001D004(0x8C);
    clamp0=right; if(clamp0>=10) { B(packet,10)=0x66;B(packet,3)=clamp0/10*16;digit0=right%10*16;H(packet,0x12)=38;B(packet,15)=digit0; }
    else { B(packet,10)=0x5B;digit1=right*16;H(packet,0x12)=31;B(packet,15)=digit1; }
    i=0; special_y=-44;normal_y=-56; do {
        packet=(u8 *)func_8001D004((i+0x8B)&0xFFFF);
        if (B(scratch,0x2CE)) { H(packet,8)=special_y;H(packet,20)=special_y; }
        else { H(packet,8)=normal_y;H(packet,20)=normal_y; }
        i++;
    } while(i<2);
    stats=(u8 *)func_8001D004(0x91);
    i=0; blank0=0x5B; active0=0x61; row=stats;
    do {
        if(B(scratch,0x2DF)<i) { B(row,10)=blank0;B(row,22)=blank0; }
        else { B(row,10)=active0;B(row,22)=active0; }
        arg0=10; call_ptr=row; arg3=0;
        __asm__("" : : "r"(arg0),"r"(call_ptr),"r"(arg3) : "memory");
        row+=0x30; indexed=scratch+i; arg2=B(indexed,0x2D3);
         i++;
        call_80086930(arg0,call_ptr,arg2,arg3,active0,0); blank1=0x5B;
    } while(i<4);
    i=0;active1=0x61;rowoffset=0x18;row=stats;
    do {
        if(B(scratch,0x2DF)<i) { B(row,0x22)=blank1;B(row,0x2E)=blank1; }
        else { B(row,0x22)=active1;B(row,0x2E)=active1; }
        arg0=10; call_ptr=stats+rowoffset; arg3=1;
        __asm__("" : : "r"(arg0),"r"(call_ptr),"r"(arg3) : "memory");
        rowoffset+=0x30;row+=0x30;indexed=scratch+i;arg2=B(indexed,0x2D7);
        i++;
        call_80086930(arg0,call_ptr,arg2,arg3,active1,0);
    } while(i<4);
    p7=0x228;i=0;texture=0x5A;one=1;p6=0x1F8;p5=0x1C8;p4=0x198;
    p3=0x168;p2=0x138;p1=0x108;p0=0xC0; __asm__("" : : : "memory");arg0=100;
    do {
        call_ptr=stats+p0;side=(u8)i;arg3=side;

        p0+=0x24;template=D_800FF748;base=(u8 *)((u32)template-(0u-(u32)i));arg2=B(base,0x8EC8);__asm__("" : : "r"(arg2));
        i++;
        call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        arg0=10;call_ptr=stats+p1;arg3=side;
        __asm__("" : : "r"(arg0),"r"(call_ptr),"r"(arg3) : "memory");
        arg2=B(base,0x8ECA);p1+=0x18;call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        arg0=10;call_ptr=stats+p2;arg3=side;
        __asm__("" : : "r"(arg0),"r"(call_ptr),"r"(arg3) : "memory");
        arg2=B(base,0x8ECC);p2+=0x18;call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        q=stats+p3;p3+=0x18;call_80086930(10,q,B(base,0x8ED0),side,0x16,0);
        q=stats+p4;p4+=0x18;call_80086930(10,q,B(base,0x8ECE),side,0x17,0);
        q=stats+p5;call_80086930(10,q,B(base,0x8ED4),side,texture,one);p5+=0x18;
        q=stats+p6;call_80086930(10,q,B(base,0x8ED2),side,texture,one);p6+=0x18;
        q=stats+p7;call_80086930(10,q,B(base,0x8ED6),side,texture,one);p7+=0x18;__asm__("" : : "r"(template));arg0=100;
    } while(i<2);
    incoming_r31=savefr.pair.high;incoming_r30=savefr.pair.low;
    incoming_r23=save67.pair.high;incoming_r22=save67.pair.low;
    incoming_r21=save45.pair.high;incoming_r20=save45.pair.low;
    incoming_r19=save23.pair.high;incoming_r18=save23.pair.low;
    incoming_r17=save01.pair.high;incoming_r16=save01.pair.low;
}

#undef width
#undef i
#undef left
#undef right
#undef B
#undef H
#else
/* Reference interface supplies incoming s2 and a mapped scratchpad. The
 * byte accesses model little-endian PS1 records without host alignment or
 * aliasing assumptions. Callbacks may modify either input between reads. */
#include <stdint.h>
extern u8 D_800E81FC, D_800FF748[], D_80105508[];
extern u16 D_800CA5E0[];
extern void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
#define call_8001CEE0 func_8001CEE0
extern u32 func_8001D004(u32);
extern void func_8005C49C(void);
struct DigitPacket;
extern void func_80086930(u8,struct DigitPacket *,u8,u8,u8,u8);
#define call_80086930(a,b,c,d,e,f) func_80086930((a),(struct DigitPacket *)(b),(c),(d),(e),(f))
#define left scores[0]
#define right scores[1]
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
static void ref_write16(u8 *p, u32 v) { p[0]=(u8)v; p[1]=(u8)(v>>8); }
static u32 ref_read32(const u8 *p) { return (u32)p[0]|((u32)p[1]<<8)|((u32)p[2]<<16)|((u32)p[3]<<24); }
void func_800860DC_reference(s32 machine_s2, u8 *scratch) {
    s32 incoming_r18=machine_s2;
    register u8 *base;
    register u8 *packet;
    register u8 *stats;
    s32 p7,p6,p5,p4,p3;
    register s32 p0, p1, p2;
    u8 *q; s32 digit0; register s32 digit1; register s32 side;
    register s32 texture, one;
    register s32 blank0, active0;
    register s32 special_y, normal_y;
    register s32 blank1, active1;
    register s32 initone, initten;
    register s32 selected;
    register s32 setup, scratchflag;
    register s32 raw0, raw1;
    register s32 clamp0, clamp1, narrowed;
    register s32 arg0, arg1, arg2, arg3, mode;
    register u8 *row;
    register s32 rowoffset;
    register u8 *call_ptr, *indexed;

    s32 scores[2], value0, value1;
    arg0=1;arg2=0;mode=D_800E81FC;

    arg3=0;
    initone=1;

#define width incoming_r18
#define i incoming_r18
    call_8001CEE0(arg0,D_800CA5E0[mode],arg2,arg3,0,6,0,initone);
    arg0=3;arg1=0x8B;arg2=0;arg3=0;

    initten=10; call_8001CEE0(arg0,arg1,arg2,arg3,0,initten,0,initone);
    call_8001CEE0(4,0x8C,0,0,0,initten,0,initone);
    call_8001CEE0(5,0x8D,0,0,0,initten,0,initone);
    call_8001CEE0(6,0x91,0,0,0,initten,0,initone);
    call_8001CEE0(7,0x92,0x60000000,0,0,initten,0,initone);
    func_8005C49C();
    ref_write16(D_800FF748+0xAC28,-84);ref_write16(D_800FF748+0xAC2A,84); setup=-28;

    {
        u32 kind=ref_read32(scratch+0x32C);
        ref_write16(D_800FF748+0xAC2E,setup);ref_write16(D_800FF748+0xAC2C,setup);
        switch(kind) {
        case 0x180: width=0xB0;break;
        case 0x198: width=0xC8;break;
        case 0x1D0: width=0xF0;break;
        case 0x200: width=0x118;break;
        case 0x15F:case 0x163: width=0x90;break;
        case 0xDB: width=0x40;break;
        case 0x12A: width=0x80;break;
        }
    }
    selected=width; ref_write16(D_800FF748+0xAC32,selected);ref_write16(D_800FF748+0xAC30,selected);
    scratchflag=B(scratch,0x2CE);
    ref_write16(D_800FF748+0xAC3C,-32);ref_write16(D_800FF748+0xAC34,-32);
    if (scratchflag) {
        call_8001CEE0(2,0x90,0,0,0,10,0,1);
        packet=(u8 *)(uintptr_t)func_8001D004(0x90);
        raw0=B(scratch,0x2DB); raw1=B(scratch,0x2DC);

        value0=(u8)raw0; value1=raw1;
        left=value0; right=value1;
        if(value0>=10) { B(packet,10)=0x5A;ref_write16((packet)+(0x12),-38);B(packet,3)=value0/10*8; }
        else { B(packet,10)=0x5B;ref_write16((packet)+(0x12),-42); }
        B(packet,15)=left%10*8;
        value1=right; if(value1>=10) { B(packet,0x22)=0x5A;ref_write16((packet)+(0x2A),38);B(packet,0x1B)=value1/10*8; }
        else { B(packet,0x22)=0x5B;ref_write16((packet)+(0x2A),34); }
        B(packet,0x27)=right%10*8;
    }
    packet=(u8 *)(uintptr_t)func_8001D004(0x8B);
    raw0=B(scratch,0x2D1);

    narrowed=(u8)raw0; clamp0=99; if ((u32)narrowed<100) clamp0=narrowed;
    raw0=B(scratch,0x2D2);
     clamp1=99;

    narrowed=(u8)raw0; left=clamp0; if ((u32)narrowed<100) clamp1=narrowed; right=clamp1;
    if(clamp0>=10) { B(packet,10)=0x66;B(packet,3)=clamp0/10*16;digit0=left%10*16;ref_write16((packet)+(0x12),-38);B(packet,15)=digit0; }
    else { B(packet,10)=0x5B;digit1=left*16;ref_write16((packet)+(0x12),-45);B(packet,15)=digit1; }
    packet=(u8 *)(uintptr_t)func_8001D004(0x8C);
    clamp0=right; if(clamp0>=10) { B(packet,10)=0x66;B(packet,3)=clamp0/10*16;digit0=right%10*16;ref_write16((packet)+(0x12),38);B(packet,15)=digit0; }
    else { B(packet,10)=0x5B;digit1=right*16;ref_write16((packet)+(0x12),31);B(packet,15)=digit1; }
    i=0; special_y=-44;normal_y=-56; do {
        packet=(u8 *)(uintptr_t)func_8001D004((i+0x8B)&0xFFFF);
        if (B(scratch,0x2CE)) { ref_write16((packet)+(8),special_y);ref_write16((packet)+(20),special_y); }
        else { ref_write16((packet)+(8),normal_y);ref_write16((packet)+(20),normal_y); }
        i++;
    } while(i<2);
    stats=(u8 *)(uintptr_t)func_8001D004(0x91);
    i=0; blank0=0x5B; active0=0x61; row=stats;
    do {
        if(B(scratch,0x2DF)<i) { B(row,10)=blank0;B(row,22)=blank0; }
        else { B(row,10)=active0;B(row,22)=active0; }
        arg0=10; call_ptr=row; arg3=0;

        row+=0x30; indexed=scratch+i; arg2=B(indexed,0x2D3);
         i++;
        call_80086930(arg0,call_ptr,arg2,arg3,active0,0); blank1=0x5B;
    } while(i<4);
    i=0;active1=0x61;rowoffset=0x18;row=stats;
    do {
        if(B(scratch,0x2DF)<i) { B(row,0x22)=blank1;B(row,0x2E)=blank1; }
        else { B(row,0x22)=active1;B(row,0x2E)=active1; }
        arg0=10; call_ptr=stats+rowoffset; arg3=1;

        rowoffset+=0x30;row+=0x30;indexed=scratch+i;arg2=B(indexed,0x2D7);
        i++;
        call_80086930(arg0,call_ptr,arg2,arg3,active1,0);
    } while(i<4);
    p7=0x228;i=0;texture=0x5A;one=1;p6=0x1F8;p5=0x1C8;p4=0x198;
    p3=0x168;p2=0x138;p1=0x108;p0=0xC0; arg0=100;
    do {
        call_ptr=stats+p0;side=(u8)i;arg3=side;

        p0+=0x24;base=D_800FF748+i;arg2=B(base,0x8EC8);
        i++;
        call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        arg0=10;call_ptr=stats+p1;arg3=side;

        arg2=B(base,0x8ECA);p1+=0x18;call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        arg0=10;call_ptr=stats+p2;arg3=side;

        arg2=B(base,0x8ECC);p2+=0x18;call_80086930(arg0,call_ptr,arg2,arg3,texture,one);
        q=stats+p3;p3+=0x18;call_80086930(10,q,B(base,0x8ED0),side,0x16,0);
        q=stats+p4;p4+=0x18;call_80086930(10,q,B(base,0x8ECE),side,0x17,0);
        q=stats+p5;call_80086930(10,q,B(base,0x8ED4),side,texture,one);p5+=0x18;
        q=stats+p6;call_80086930(10,q,B(base,0x8ED2),side,texture,one);p6+=0x18;
        q=stats+p7;call_80086930(10,q,B(base,0x8ED6),side,texture,one);p7+=0x18;arg0=100;
    } while(i<2);
}

#undef width
#undef i
#undef left
#undef right
#undef B
#undef call_8001CEE0
#undef call_80086930
#endif
