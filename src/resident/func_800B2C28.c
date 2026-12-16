#include "types.h"
/* Scalar guest-access view; no original full vertex layout is asserted. */
typedef struct {
    u32 a __attribute__((packed));
    u32 b __attribute__((packed));
} Vertex8;
extern u8 D_8010C1B8;
extern s32 func_800B2EC8(void *, void *, void *, void *, void *, void *, void *, void *, u32 *, u32 *, u32 *);
extern void func_800B2EA8(void *, void *, void *, void *);
extern u32 func_800B2F80(u32, void *, u32, void *);
/* Each copy reads both packed scalar words before either destination write. */
/* PS1 GCC matching contract: SRLV uses the low five count bits. The raw
 * matching expression is not portable C for counts outside 0..31.
 * Modern/portable builds retain the correct full-word masked reference. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__== 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_R3000_MATCHING 1
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_R3000_MATCHING 0
#define WE3_SHIFT_COUNT32(n) ((u32)(n) & 31U)
#endif
u32 func_800B2C28(u8 *source, Vertex8 *verticesArg, u32 unused, u32 packetArg, u32 count, u32 shift, u32 *context, u8 *workArg)
{
    u8 *work=workArg;
    Vertex8 *vertices=verticesArg;
    u32 packet=packetArg;
    struct {
        u32 fog, depth, flags, command;
    } result;
    u8 *p0=work+0x18;
    u8 *p1=work+0x30;
    u8 *p2=work+0x48;
    u8 *p3=work+0x60;
    u8 *subdivision;
    register u8 *arg0 __asm__("$4");
    register u8 *arg1 __asm__("$5");
    register u8 *arg2 __asm__("$6");
    register u8 *arg3 __asm__("$7");
    u32 i;
    register u32 countNow __asm__("$8");
    register u32 loopContinue __asm__("$2");
    {
        register u32 commandWord __asm__("$8")=0x2C800000;

        commandWord|=0x8080;
        result.command=commandWord;
    }
    {
        register u8 *subview __asm__("$8")=(u8 *)((u32)work+0x78U);
        __asm__("" : "=r"(subview) : "0"(subview));
        subdivision=subview;
    }
    *(u8 **)(work+0xF0)=p0;
    *(u8 **)(work+0xF4)=p1;
    *(u8 **)(work+0xF8)=p2;
    *(u8 **)(work+0xFC)=p3;
    __asm__("" : "=r"(vertices), "=r"(work) : "0"(vertices), "1"(work));

    countNow=count;
    __asm__("" : "=r"(countNow) : "0"(countNow));
    if(countNow!=0){
        i=0;
        do {
            {
                u32 index=*(u16 *)(source+0x16);
                Vertex8 *v;
                u32 lo;
                register u32 hi __asm__("$5");
                __asm__("" : "=r"(p0) : "0"(p0), "r"(index));
                arg0=p0;

                index<<=3;
                v=(Vertex8 *)(index+(u32)vertices);
                lo=v->a;
                hi=v->b;
                __asm__("" : "=r"(lo) : "0"(lo));
                ((Vertex8 *)p0)->a=lo;
                ((Vertex8 *)p0)->b=hi;
            }
            {
                u32 index=*(u16 *)(source+0x18);
                Vertex8 *v;
                u32 lo;
                register u32 hi __asm__("$6");
                __asm__("" : "=r"(p1) : "0"(p1));
                arg1=p1;

                index<<=3;
                v=(Vertex8 *)(index+(u32)vertices);
                lo=v->a;
                hi=v->b;
                __asm__("" : "=r"(lo) : "0"(lo));
                ((Vertex8 *)p1)->a=lo;
                ((Vertex8 *)p1)->b=hi;
            }
            {
                u32 index=*(u16 *)(source+0x1A);
                Vertex8 *v;
                u32 lo;
                register u32 hi __asm__("$7");
                __asm__("" : "=r"(p2) : "0"(p2));
                arg2=p2;

                index<<=3;
                v=(Vertex8 *)(index+(u32)vertices);
                lo=v->a;
                hi=v->b;
                __asm__("" : "=r"(lo) : "0"(lo));
                ((Vertex8 *)p2)->a=lo;
                ((Vertex8 *)p2)->b=hi;
            }
            do {
                u32 index=*(u16 *)(source+0x1C);
                Vertex8 *v;
                u32 lo;
                register u32 hi __asm__("$8");
                __asm__("" : "=r"(p3) : "0"(p3));
                arg3=p3;

                index<<=3;
                v=(Vertex8 *)(index+(u32)vertices);
                lo=v->a;
                hi=v->b;
                __asm__("" : "=r"(lo) : "0"(lo));
                ((Vertex8 *)p3)->a=lo;
                ((Vertex8 *)p3)->b=hi;
            } while(0);
            if(func_800B2EC8(arg0,arg1,arg2,arg3,p0+0x10,p1+0x10,p2+0x10,p3+0x10,&result.fog,&result.depth,&result.flags)>0){
                register u32 base __asm__("$4");
                u32 order;
                register u32 mode __asm__("$2");
                register u32 depthWord __asm__("$2");
                register u32 *contextView __asm__("$8");
                register u32 commandView __asm__("$8");
                register u32 shiftWord __asm__("$8");
                func_800B2EA8(p0+0x14,p1+0x14,p2+0x14,p3+0x14);
                contextView=context;

                depthWord=(u16)result.depth;
                base=contextView[2];
                order=contextView[1];
                commandView=result.command;

                *(u32 *)(work+0x10)=commandView;
                shiftWord=shift;
                __asm__("" : : "r"(shiftWord));
                depthWord-=base;

                depthWord>>=WE3_SHIFT_COUNT32(shiftWord);
                depthWord<<=2;

                order+=depthWord;
                mode=D_8010C1B8;
                *(u32 *)(work+0x14)=order;
                work[0x13]=source[3]|(mode<<1);
                *(u16 *)(work+0xC)=*(u16 *)(source+6);
                *(u16 *)(work+0xE)=*(u16 *)(source+0xA);
                *(u32 *)(p0+8)=*(u32 *)(source+4);
                {
                    u32 attr;
                    register u32 zeroDepth __asm__("$6");
#if WE3_R3000_MATCHING
                    register u32 initialDepth __asm__("$0");
#endif
                    attr=*(u32 *)(source+8);
                    __asm__("" : : "r"(attr));
                    arg1=work;

                    *(u32 *)(p1+8)=attr;
                    attr=*(u32 *)(source+0xC);
#if WE3_R3000_MATCHING
                    /* Architectural constant output: R3000 register 0 always defines
                     * exactly zero. This constructor is the first C definition;
                     * it is not a mutable-register identity or incoming residue. */
                    __asm__("" : "=r"(initialDepth));
                    zeroDepth=initialDepth;
#else
                    zeroDepth=0;
#endif
                    *(u32 *)(p2+8)=attr;

                    *(u32 *)(p3+8)=*(u32 *)(source+0x10);
                    packet=func_800B2F80(packet,arg1,zeroDepth,subdivision);
                }
            }
            countNow=count;
            __asm__("" : : "r"(countNow));
            i++;
            loopContinue=i<countNow;
            source=(u8 *)((u32)source+0x20U);
        } while(loopContinue);
    }
    return packet;
}
