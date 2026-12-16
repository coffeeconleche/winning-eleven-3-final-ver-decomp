/* Native actor and scratchpad views. Helper callbacks can change the current
 * scratch pointer, so the accesses follow the measured reload order. The
 * signed strength view uses the target's 32-bit integer conversion behavior.
 *
 * The PsyQ-only high-word calculation retains the compiler's signed / 12
 * sequence; the ordinary division branch is its reference behavior. Its
 * magnitude is an initialized byte, and the product is an input to the empty
 * high-register capture. Other empty constraints retain measured scheduling
 * and allocation; they emit no instructions or extra data.
 */
#include "common.h"
extern u8 D_8010C32C[];
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32), func_8001E6B8(s32);
extern s32 func_80052C6C(u8 *);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_8005BA30(u8 *,u32,u32),func_8005BA78(u8 *,u32,u32),func_8004B0F0(u8 *,u32,u32,u32);
#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define BALL (*(u8 **)0x1F8002F4)
#define STAT ((s32)((*(u32 *)(D_8010C32C+B(0x392)*12+B(0x398)*264)>>12)&15))
void func_8004D464(u8 *record, u32 direction, u32 approach, u32 strengthRaw) {
    register u32 chosen;
    u32 dir = direction;
    register u32 app = approach;
    s32 strength=(s32)strengthRaw;
    s32 n;
    u32 hit;
    register s32 diff = 0;
    n = func_8001E694(B(0x3AA),104);
    {
        register s32 result =n;
        register u32 value __asm__("$3")=H(2);
        register u8 *slot;
        
        slot=(u8 *)0x1F800000;
        slot=*(u8 **)(slot+0x2F4);
        __asm__("" : "=r"(slot) : "0"(slot));
        value+=(u32)result;
        *(u16 *)(slot+2)=value;
    }
    {
        register u8 *slot  = (u8 *)0x1F800000;
        slot = *(u8 **)(slot+0x2F4);
        *(u16 *)(slot+4) += 32;
        __asm__ volatile("" : : : "memory");
    }
    {
        register u8 *slot = (u8 *)0x1F800000;
        slot = *(u8 **)(slot+0x2F4);
        __asm__("" : "=r"(chosen) : "0"(dir));
        if (*(s16 *)(slot+4)>=-31) *(s16 *)(slot+4)=-32;
    }
    {
        register u8 *scratch __asm__("$21") = (u8 *)0x1F800000;
#undef BALL
#define BALL (*(u8 **)(scratch+0x2F4))
        __asm__("" : : "r"(scratch));
        n = func_8001E5A4(B(0x3AA),104);
        {
            register s32 result =n;
            register u8 *actor =record;
            {
                register u32 value =H(6);
                register u8 *slot;
                
                slot=(u8 *)0x1F800000;
                slot=*(u8 **)(slot+0x2F4);
                
                value+=(u32)result;
                *(u16 *)(slot+6)=value;
                hit=func_80052C6C(actor);
            }
        }
        if ((u8)hit && (H(0x38E)==1 || H(0x38E)==13)) {
            n=func_8001E6B8((9-STAT)*2)+4;
            {
                register u8 *slot = (u8 *)0x1F800000;
                slot=*(u8 **)(slot+0x2F4);
                {
                    register u32 delta =(u32)dir-slot[0x3A4];
                    diff=delta-128;
                }
            }
            if ((u8)diff > 128) {
#if defined(_PSYQ) && defined(__GNUC__) && __GNUC__ == 2 && defined(__mips__)
                register s32 factor =0x2AAAAAAB;
                register s32 magnitude __asm__("$2");
                s32 high;
                register s32 sign __asm__("$2");
                long long product;
                magnitude=(u8)(0U-(u32)diff);
                __asm__("" : "=r"(magnitude) : "0"(magnitude));
                product=(long long)magnitude*factor;
                sign=magnitude>>31;
                __asm__("" : "=h"(high) : "x"(product));
                strength=(u32)n+((high>>1)-sign);
#else
                strength=(u32)n+(s32)(u8)(0U-(u32)diff)/12;
#endif
            } else {
                s32 magnitude=(u8)diff;
                strength=(u32)n+magnitude/12;
            }
        } else {
            if (*(s16 *)(BALL+4)<-191 && !(u8)func_80052C6C(record)) {
                func_8005BA30(record,0x22,0);
                strength=(u32)strength-18;
                *(u32 *)(record+0x3A0)=0x30;
                B(0x396)=14;
                B(0x397)=32;
            } else {
                strength=(u32)strength+4;
                if (!(u8)func_80052C6C(record)) {
                    func_8005BA78(record,4,B(0x390));
                    B(0x396)=3;
                    B(0x397)=2;
                }
            }
            strength=(u32)strength+func_8001E6B8((9-STAT)*2);
            if (*(u32 *)(record+0x3A0)<=32) chosen=func_8005B7CC((u8)app,B(0x3AA),40);
            else chosen=func_8005B7CC((u8)app,B(0x3AA),16);
            if (strength<59) strength=58;
            B(0x3D1)=2;
        }
        n=func_8001E6B8((9-STAT)*2);
        func_8004B0F0(record,(u8)chosen,strength,n-8);
        *(u8 *)(scratch+0x2A9)=B(0x38D);
        BALL[0x3B0]=4;
        BALL[0x3B2]=4;
    }
}
