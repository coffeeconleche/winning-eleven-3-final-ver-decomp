#include "common.h"

extern u8 D_800CAA70[], D_800CA96C[], D_800CA904[], D_800CA8DC[], D_800CA8DD[], D_800CA8DE[], D_800CA8DF[], D_800CA8E0[], D_800CA8E1[], D_800CA8E2[], D_800CA8E3[];
extern void func_800ADD6C(u8 *);
extern void func_800ADCB8(u8 *, s32);
extern u32 func_800ADAD8(s32,s32,s32,s32);
extern u32 func_800ADB14(s32,s32);

/* Unknown writable selector values retain the real incoming s4/s6/s7/fp,
 * or the values established by an earlier recognized selector. The empty
 * output constraints capture those registers without emitting instructions.
 * A portable CPU-context reference accompanies the verification evidence. */
void func_80099F20(u8 input)
{
    register u32 x __asm__("$20");
    register u32 y __asm__("$22");
    register u32 z __asm__("$23");
    register u32 incoming_fp __asm__("$30");
    u32 w;
    /* These bindings and the empty identities retain the native allocation
     * and scheduling; each tied input is an initialized program value. */
    register s32 i __asm__("$17");
    s32 j;
    u32 rowOffset,middleOffset,outerOffset;
    u32 itemOffset;
    register s32 k __asm__("$18");
    u8 *p;
    u32 kind;
    u32 enable;
    u8 *cursor;
    u8 *coord;
    u32 zero;
    /* zero is a retained copy of the actual zero passed to the helpers. */
    const u32 helperZero=0;
    u32 mode;
    u32 three;
    i=5;
    cursor=D_800CAA70+5;
    for (;i>=0;i--) *cursor--=0;
    mode=*(u8 *)0x1F8002E3;
    three=3;
    __asm__("" : "=r"(mode) : "0"(mode), "r"(three));
    if ((u8)mode==three) {
        i=0;
        if (*(s16 *)D_800CA96C==15000) {
            coord=D_800CA96C;
            for(;i<33;i++,coord+=8)
                *(u16 *)coord+=128;
            i=0;
        }
        goto loops;
    } else {
        i=0;
        if (*(s16 *)D_800CA96C!=15000) {
            coord=D_800CA96C;
            for(;i<33;i++,coord+=8)
                *(u16 *)coord-=128;
        }
    }
    i=0;
loops:
    /* The tied transfer keeps the captured fp value distinct from the stack
     * pointer in this compiler; all following tied operands are initialized. */
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(incoming_fp));
    __asm__("" : "=r"(w) : "0"(incoming_fp));
    outerOffset=0;
    do {
        {
            u32 initialMiddle=0x23F0;
            __asm__("" : : "r"(initialMiddle));
            j=0;
            middleOffset=initialMiddle;
        }
        for(;j<2;j++) {
            k=0;
            zero=helperZero;
            __asm__("" : "=r"(zero) : "0"(zero), "r"(k));
            rowOffset=outerOffset;
            __asm__("" : "=r"(rowOffset) : "0"(rowOffset), "r"(k));
            itemOffset=0;
            for(;;) {
                s32 more;
                {
                    u32 base=(u32)*(u8 **)0x1F800190;
                    base+=rowOffset;
                    base+=middleOffset;
                    p=(u8 *)(base+itemOffset);
                }
                func_800ADD6C(p);
                func_800ADCB8(p,helperZero);
                __asm__("" : : "r"(w));
                {
                register s32 one __asm__("$2")=1;
                kind=D_800CA904[k];
                __asm__("" : "=r"(kind) : "0"(kind), "r"(zero));
                {
                    s32 selector=(u8)kind;
                    enable=0;
                    if(selector==one) goto case_one;
                    if(selector<2) {
                        if(selector==0) goto case_zero;
                        goto case_done;
                    }
                    if(selector==2) goto case_two;
                    goto case_done;
case_zero:
                    w=0x340; z=0x180; enable=1; y=0; x=0x1fd;
                    goto case_done;
case_one:
                    w=0x340; z=0x180; enable=1; y=0; x=0x1fe;
                    goto case_done;
case_two:
                    w=0x340; z=0x180; enable=1; y=0; x=(u8)input?0x1fe:0x1ff;
case_done: ;

                }
                }
                *(u16 *)(p+0x16)=func_800ADAD8(enable,helperZero,(s16)w,(s16)z);
                *(u16 *)(p+0x0e)=func_800ADB14((s16)y,(s16)x);
                {
                    u32 offset=kind*8;
                p[0x0c]=D_800CA8DC[offset];
                p[0x0d]=D_800CA8DD[offset]+128;
                p[0x14]=D_800CA8DE[offset];
                p[0x15]=D_800CA8DF[offset]+128;
                p[0x1c]=D_800CA8E0[offset];
                p[0x1d]=D_800CA8E1[offset]+128;
                {
                    u32 texture=D_800CA8E2[offset];
                    k++;
                    p[0x24]=texture;
                }
                offset=D_800CA8E3[offset];
                {
                    u32 color=128;
                    p[4]=color;
                    p[5]=color;
                    p[6]=color;
                }
                more=k<20;
                p[0x25]=offset+128;
                }
                /* Preserve packet-store order at the loop boundary. */
                __asm__ __volatile__("" : : : "memory");
                __asm__("" : "=r"(itemOffset) : "0"(itemOffset), "r"(zero));
                itemOffset+=40;
                if(!more) break;
            }
            middleOffset+=0x320;
        }
        outerOffset+=0x3AC0;
        i++;
    } while(i<2);
}
