#include "common.h"

/* The offsets are observed actor and scratchpad views, not complete types.
 * Empty compiler constraints preserve instruction scheduling without emitting
 * instructions. A constraint-free reference is retained in the handoff. */
#define B(o) (actor[(o)])
#define SH(o) (*(s16 *)(actor+(o)))
#define UH(o) (*(u16 *)(actor+(o)))
#define SCR scratch
#define BALL (*(u8 *volatile *)(SCR+0x2f4))
extern s32 func_80052BF4(u8 *);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_80039DD0(u8 *),func_8003BC84(u8 *);
extern s32 func_8003F2B8(u8 *);
extern u32 func_8003A4A8(u8 *),func_8003ACA8(u8 *),func_8003B430(u8 *);
extern s32 func_80035944(u8 *);

u32 func_80039A5C(u8 *input)
{
    register u8 *actor __asm__("$17")=input;
    register u8 *scratch __asm__("$20")=(u8 *)0x1F800000;
    register u16 x __asm__("$21"),depth;
    register u16 z;
    register u32 direction;
    register u32 angle;
    register u32 result __asm__("$16");
    s32 sx,sz,dx;
    s32 delta;
    u8 a;
    if ((u8)func_80052BF4(actor)) goto ready;
early_return:
    return B(0x396);
ready:
    x=*(u16 *)(SCR+0x46);
    depth=*(u16 *)(SCR+0x5e);
    z=*(u16 *)(SCR+0x76);
    __asm__("" : "=r"(x), "=r"(depth), "=r"(z) : "0"(x), "1"(depth), "2"(z));
    {
        register u32 side=B(0x399);
        register s32 coord=SH(2);

        {
            register s32 test;
            if (side) {
                register s32 opposite=-coord;

                test=opposite<0x1990;
            } else {
                test=coord<0x1990;
            }
            if (test) goto check_mask;
        }
    }
    sz=SH(6);
    if ((sz<0?-sz:sz)>=0x16f5) {
    check_mask:
        if (!(UH(0x3d6)&*(u16 *)(SCR+0x12+B(0x398)*2))) goto early_return;
        {
            register s32 d __asm__("$3")=(s16)depth;

            return d < -0x160 ? 0x25 : 0x2a;
        }
    }
    {
        register u32 sample=(u8)func_8005B36C(SH(2),sz,(s16)x,(s16)z);
        __asm__("" : "=r"(sample) : "0"(sample));
        direction=sample>>4;
    }
    if (B(0x399)) {
        register s32 base=(u8)direction;
        register s32 plus=base+8;
        register s32 temp;

        temp=plus;
        if (plus<0) temp=base+23;
        temp&=0x30;
        direction=plus-temp;
    }
    {
        u8 *ball=BALL;
        register u32 side __asm__("$2")=*(volatile u8 *)(actor+0x399);
        register s32 bx=*(s16 *)(ball+2);
        register s32 bz=*(s16 *)(ball+6);
        register s32 goal;
        __asm__ __volatile__("" : "=r"(side), "=r"(bx), "=r"(bz) : "0"(side), "1"(bx), "2"(bz));
        goal=-0x3320;
        if (!side) goal=0x3320;
        angle=func_8005B36C(bx,bz,goal,0);
    }
    {
    register u32 selector=(u8)direction;
    __asm__("" : "=r"(angle), "=r"(selector) : "0"(angle), "1"(selector));
    switch (selector) {
    case 7: case 8:
        __asm__ __volatile__("" : : "r"(selector));


        a=BALL[0x3a4];
        delta=(u8)(angle-a);
        if ((u32)delta<=128) {
            register s32 low=delta<49;

            if (low) goto depth_7;
        } else {
            register s32 reverse=(u8)(a-angle);

            if (reverse<49) {
                register u32 shifted=(u32)depth<<16;

                goto depth_7;
            }
        }
        if ((u8)func_80039DD0(actor)) { result=0x20; goto result_return; }
    depth_7:
        {
            register u32 s=(u32)depth<<16;
            register s32 d;

            d=(s32)s>>16;

            if (d < -0x160) { result=func_80035944(actor); goto result_return; }
        }
        goto fallback;
    case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 12:
        __asm__ __volatile__("" : : "r"(selector));


        {
            register u32 s=(u32)depth<<16;
            register s32 d;

            d=(s32)s>>16;

            if (d < -0x160) { result=func_80035944(actor); goto result_return; }
        }
        a=BALL[0x3a4];
        delta=(u8)(angle-a);
        if ((u32)delta<=128) {
            register s32 low=delta<33;

            if (low) goto fallback;
        } else {
            register s32 reverse=(u8)(a-angle);

            if (reverse<33) { __asm__ __volatile__("" : : "r"(depth)); goto fallback; }
        }
        if ((u8)func_8003BC84(actor)) { result=0x1e; goto result_return; }
        if (func_8003F2B8(actor)) { result=0x0d; goto result_return; }
        if ((u8)func_8003A4A8(actor)) { result=0x1f; goto result_return; }
        goto fallback;
    case 0: case 1: case 2: case 13: case 14: case 15:
        __asm__ __volatile__("" : : "r"(selector));


        {
        register u32 shifted=(u32)depth<<16;
        register s32 d;

        d=(s32)shifted>>16;

        if (d < -0x160) { result=func_80035944(actor); goto result_return; }
        if ((u8)func_8003BC84(actor)) { result=0x1e; goto result_return; }
        {
            register u32 shifted_x __asm__("$3")=(u32)x<<16;

            dx=SH(2)-((s32)shifted_x>>16);
        }
        if (dx<0) dx=-dx;
        if (dx>640) {
            register u32 shifted_again=(u32)depth<<16;

            {
                register s32 condition=d < -160;

                if (condition) goto use_b430;
            }
        }
        {
            register s32 d2=(s16)depth;

            if (d2 < -239) goto use_b430;
        }
        if ((u8)func_8003ACA8(actor)) { result=0x29; goto result_return; }
        goto check_f2b8;
    use_b430:
        if ((u8)func_8003B430(actor)) { result=0x21; goto result_return; }
    check_f2b8:
        if (func_8003F2B8(actor)) { result=0x0d; goto result_return; }
        }
        goto fallback;
    }
    }
    /* The byte result shifted by four is 0..15; the alternate rotation is
     * modulo 16. Every reachable selector therefore took one of the cases. */
    goto result_return;
fallback:
    result=B(0x396);
result_return:
    return (u8)result;
}