#include "common.h"

/* Offset views describe the observed actor and scratchpad storage. BALL is
 * reloaded where the native code reloads its pointer across potential calls.
 * Empty compiler constraints preserve scheduling and do not emit instructions;
 * the handoff contains the same C computation with those constraints removed. */
#define B(o) (actor[(o)])
#define H(o) (*(u16 *)(actor+(o)))
#define S(o) (*(s16 *)(actor+(o)))
#define SCR scratch
#define BALL (*(u8 *volatile *)(SCR+0x2f4))
#define SH(o) (*(s16 *)(SCR+(o)))
extern u32 func_8005BD1C(u8 *),func_8005B7CC(u32,u32,u32);
extern s32 func_8003D274(u8 *,u32),func_8001E6B8(s32);
extern u32 func_8003D99C(u8 *,u32,u32);
extern void func_8004B0F0(u8 *,u32,u32,u32),func_800AB620(s32);
extern void func_8002B5A4(u8 *,u32),func_8005707C(u8 *),func_8009462C(u8 *,u32,u32,u32,s32),func_800498AC(u8 *);

void func_8003B0C0(u8 *input)
{
    register u8 *actor=input;
    register u8 *scratch=(u8 *)0x1F800000;
    register u32 direction;
    switch (B(0x397)) {
    case 0: {
        u32 turn;

        func_8005BD1C(actor);
        turn=func_8005B7CC(B(0x3ab),B(0x3aa),12);
        B(0x3aa)=turn;
        H(0x26)=(448-(u8)turn)%256*16;
        H(2)+=H(0x3ca);
        H(4)+=H(0x3cc);
        H(6)+=H(0x3ce);
        if (B(0x390)>=5) {
            register u8 *argument __asm__("$4")=actor;
            register u32 check __asm__("$5")=0;
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_3D274_CALL)
            /* This call site sets a2 to zero; the recovered callee uses a0/a1. */
            register u32 native_a2 __asm__("$6")=0;
            __asm__("" : "=r"(argument), "=r"(check), "=r"(native_a2) : "0"(argument), "1"(check), "2"(native_a2));
#else
            __asm__("" : "=r"(argument), "=r"(check) : "0"(argument), "1"(check));
#endif
            B(0x397)++;
            H(0x3cc)=S(0x3cc)>>1;
            if ((u8)func_8003D274(argument,check) && (u32)(SH(0xf2)-SH(0x4e)+255)<447) {
                s32 amount,noise;
                register u8 *ball;
                {
                    register u8 *ball0=BALL;
                    register u16 px __asm__("$3")=*(u16 *)(SCR+0xf0);

                    *(u16 *)(ball0+2)=px;
                }
                __asm__ __volatile__("" : : : "memory");
                if (SH(0x4e)>=-55) {
                    register s32 clamp=-40;
                    __asm__("" : "=r"(clamp) : "0"(clamp));
                    *(s16 *)(BALL+4)=clamp;
                }
                else *(u16 *)(BALL+4)=SH(0x4e);
                *(u16 *)(BALL+6)=*(u16 *)(SCR+0xf4);
                direction=func_8003D99C(actor,B(0x3b2),1);
                amount=(s32)((u32)func_8001E6B8(8)+140u);
                noise=(s32)((u32)func_8001E6B8(6)+4u);
                func_8004B0F0(actor,(u8)direction,amount,noise);
                BALL[0x396]=4;
                *(u16 *)(BALL+0x3ca)=(u8)(direction-B(0x3aa))<=128;
                ball=BALL;
                noise=func_8001E6B8(2);
                {
                    register s32 value=(s32)(9u-(u32)noise);
                    register u32 facing=B(0x3aa);
                    register u32 raw=facing-direction;
                    register u32 diff=(u8)raw;
                    register s32 weight;

                    if (diff>128) {
                        register s32 reverse=(u8)(direction-facing);

                        weight=reverse>>6;
                    }
                    else weight=(s32)diff>>6;
                    {
                        register s32 final=(s32)((u32)value-(u32)weight);
                        __asm__("" : "=r"(final) : "0"(final));
                        *(u16 *)(ball+0x3c8)=(u16)final;
                    }
                }
                func_800AB620(0x507);
                B(0x3ab)=direction;
                func_8002B5A4(actor,11);
                func_8005707C(actor);
            }
        }
        break;
    }
    case 1:

        func_8005BD1C(actor);
        H(2)+=H(0x3ca);
        H(4)-=H(0x3cc);
        H(6)+=H(0x3ce);
        H(0x3ca)=S(0x3ca)*9/10;
        H(0x3ce)=S(0x3ce)*9/10;
        if (B(0x390)>=15) H(4)=0;
        if (B(0x390)==25) { B(0x396)=0; B(0x397)=0; }
        break;
    }
    if (B(0x390)>=6) {
        s32 r=func_8001E6B8(4);
        func_8009462C(actor,12,BALL[0x3a4]+128,0,(s32)(0u-4u-(u32)r));
    }
    func_800498AC(actor);
}