#include "common.h"

/* Only observed actor fields and guest scratch locations are described.
 * Register bindings and empty asm identities reproduce GCC 2.7 scheduling;
 * they leave C values unchanged. The portable reference removes those hints.
 * BALL is reloaded for each access because calls can change the scratch pointer.
 */
#define B(o) (actor[(o)])
#define H(o) (*(u16 *)(actor + (o)))
#define SH(o) (*(s16 *)(actor + (o)))
#define SCRATCH scratch
#define BALL (*(u8 *volatile *)(SCRATCH + 0x2F4))
#define S16(o) (*(s16 *)(SCRATCH + (o)))
extern u8 D_8010C32C[], D_8010C330[];
extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32,u32,u32);
/* Callee currently consumes two words; a2=1 is observed at this site. */
extern s32 func_8003D274(u8 *,u32);
extern s32 func_8005C7A0(u32),func_8001E6B8(s32),func_8002B1E4(u8 *);
extern u32 func_8003D99C(u8 *,u32,u32);
extern void func_8004B0F0(u8 *,u32,s32,s32);
extern void func_800AB620(s32),func_8004B278(void),func_8002B5A4(u8 *,u32),func_8005707C(u8 *);
extern void func_80049A94(u8 *,u32,u32,s32,s32);

void func_8003C0E8(u8 *actor)
{
    register u8 *scratch=(u8 *)0x1F800000;
    register u32 angle;
    register s32 amount, final __asm__("$16");
    s32 side_x;
    u32 index;
    func_8005BD1C(actor);
    if (B(0x397) != 0) goto later;
    {
        register u32 turn=func_8005B7CC(B(0x3ab),B(0x3aa),40);
        B(0x3aa)=turn;
        H(0x26)=(s32)(448-(u8)turn)%256 * 16;
    }
    H(2)+=H(0x3ca);
    H(6)+=H(0x3ce);
    if (B(0x390)<7) return;
    {
        register u8 *argument __asm__("$4")=actor;
        register u32 check=1;
        register u32 state;
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_3D274_CALL)
        register u32 native_a2 __asm__("$6");
#endif
        __asm__("" : "=r"(argument), "=r"(check) : "0"(argument), "1"(check));
        state=B(0x397);
        __asm__("" : "=r"(state) : "0"(state));
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_3D274_CALL)
        /* The native call sets a2=1; the recovered callee consumes only a0/a1.
         * The portable reference is the same two-argument call without this input. */
        native_a2=1;
        __asm__("" : : "r"(native_a2), "r"(state));
#endif
        B(0x397)=state+1;
        if (!(u8)func_8003D274(argument,check)) return;
    }
    side_x=SH(2);
    if (B(0x399)) {
        if (-side_x >= 0x1990) goto alternate;
        __asm__ __volatile__("" : : "r"(side_x));
    } else {
        if (side_x >= 0x1990) goto alternate;
    }
    {
        s32 wobble=func_8005C7A0(8);
        angle=func_8005B7CC((B(0x399)*128+(u32)wobble)&255,B(0x3aa),36);
        {
            register s32 sample __asm__("$2")=func_8005C7A0(8);
            register s32 bound=8;
            register u32 increment;
            __asm__("" : "=r"(sample), "=r"(bound) : "0"(sample), "1"(bound));
            final=sample;
            increment=(u32)func_8001E6B8(bound);
            final=(s16)final;
            increment+=112u;
            amount=(s32)((u32)final+increment);
        }
        final=(s32)((u32)func_8001E6B8(4)+28u);
        func_8004B0F0(actor,(u8)angle,amount,final);
        BALL[0x3b2]=8;
        BALL[0x396]=4;
        *(u16 *)(SCRATCH+0x31c)=(u8)(B(0x399)^1);
        func_800AB620(0x507);
        func_8004B278();
        func_80049A94(actor,1,1,S16(0x2b4),S16(0x2b6));
        return;
    }
alternate:
    if (func_8001E6B8(3)) {
        amount=(s32)((u32)func_8001E6B8(4)+176u);
        if (func_8001E6B8(3)) {
            index=B(0x392)*12+B(0x398)*264;
            {
                register s32 sample=func_8001E6B8(13-(s32)((*(u32 *)(D_8010C32C+index)>>4)&15));
                register u8 *argument __asm__("$4")=actor;
                register u32 increment;

                final=sample;
                increment=(u32)func_8002B1E4(argument)+10u;

                final=(s32)((u32)final+increment);
            }
        } else {
            final=(s32)((u32)func_8001E6B8(4)+4u);
        }
    } else {
        amount=(s32)((u32)func_8001E6B8(4)+184u);
        final=(s32)((u32)func_8001E6B8(4)-15u);
    }
    index=B(0x392)*12+B(0x398)*264;
    {
        register u32 field=B(0x3ac);
        if (field!=((*(u32 *)(D_8010C330+index)>>4)&1)) {
            register u32 numerator=(u32)amount<<8;

            amount=numerator/272u;
        }
    }
    angle=func_8003D99C(actor,B(0x3ab),1);
    func_8004B0F0(actor,(u8)angle,amount,final);
    *(u16 *)(BALL+0x3ca)=B(0x3b1);
    {
        s32 noise=func_8001E6B8(3);
        *(u16 *)(BALL+0x3c8)=(u16)((u32)noise+5u);
    }
    BALL[0x396]=4;
    func_800AB620(0x507);
    func_8002B5A4(actor,2);
    func_8005707C(actor);
    return;
later:
    if (B(0x390)==0x1c) {
        B(0x396)=0;
        B(0x397)=0;
    }
}
