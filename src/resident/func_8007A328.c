#include "common.h"
extern u8 D_800FF748[];
extern u8 D_800EF9C8;
extern s32 func_800537D0(u8 *);
extern void func_8009F62C(u32);
/* Raw no-argument call-site view: no outgoing setup is performed here. */
extern void func_8002283C();
extern void func_8004A2D0(void), func_80051810(void), func_8004F25C(void), func_8005965C(void);
/* Runtime-module body is unresolved; only this raw result/call view is known. */
extern s32 func_80189B24();
extern s32 func_8004F790(void);
extern void func_8004ED68(u32);
extern s32 func_8004FBC4(u32);
extern void func_800171DC(void), func_80050510(u32), func_800171C4(u32);
#define B(o) (*(u8 *)(scratch+(o)))
#define H(o) (*(u16 *)(scratch+(o)))
#define W(o) (*(s32 *)(scratch+(o)))
/* Partial byte/halfword/word views of existing guest storage. Record stride,
 * widths and branch thresholds are observed; complete layouts and gameplay
 * meanings remain unknown. Preserve callback chronology and scratch rereads. */
void func_8007A328(void)
{
    /* Aid A: preserve the measured allocation of the real scratch base. */
    register u8 *scratch __asm__("$18") = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *record = base+1000;
    s32 i = 0;
    u8 *cursor = base+0x77F;
    u8 code;
    u32 request;
    do {
        if (func_800537D0(record)) {
            switch (B(0x29A)) {
            case 3: cursor[-1]=0x2C; cursor[0]=0; break;
            case 4: cursor[-1]=0x2F; cursor[0]=0; break;
            case 9: cursor[-1]=0x2D; cursor[0]=0; break;
            case 12:
                if(cursor[-1]!=0) {cursor[-1]=0;cursor[0]=0;}
                break;
            }
        }
        i++;
        cursor+=1000;
        record+=1000;
    } while(i<22);
    switch(B(0x29A)) {
    case 3:func_8009F62C(3);break;
    case 4:func_8009F62C(1);break;
    case 9:func_8009F62C(4);break;
    case 12:func_8009F62C(32);break;
    }
    func_8002283C();
    func_8004A2D0();
    func_80051810();
    func_8004F25C();
    func_8005965C();
    if(B(0x2E1)==5 && func_80189B24()) return;
    if(func_8004F790()) {
        func_8004ED68(0);func_8004ED68(1);return;
    }
    if(H(0x294)!=0) {
        if(W(0x2C4)==0 && W(0x2C8)<180) {
            u32 mode=B(0x29A);
            if(mode!=9) {
                s32 distance;
                if(mode!=3) goto countdown;
                distance=(s16)H(0x2BC);
                if(distance<0) distance=-distance;
                if(distance>=6544) goto countdown;
            }
            request=10;
            goto callRequest;
        }
countdown:
        {
            u16 remaining=H(0x294);
            if(remaining!=0) {H(0x294)=remaining-1;return;}
        }
    }
    if(!func_8004FBC4(0))return;
    B(0x2C2)=0;
    base[0xAC76]=0;
    func_800171DC();
    switch(B(0x29A)) {
    case 3:
    {
        u8 index=B(0x2AD);
        record=base+(u8)(index%24U)*1000;
        if(record[0x39A]!=0)func_80050510(0);
        else func_80050510(1);
        return;
    }
    case 4:
    default:
        func_80050510(1);
        if(B(0x2E1)!=5) {
            s32 distance=(s16)H(0x2BE);
            if(distance<0)distance=-distance;
            if(distance<4853 && W(0x2B0)==11) {
                u32 key=B(0x2AA);
                if(key==1 || key==12) {request=11;code=3;goto requestEleven;}
            }
        }
        return;
    case 9:
    {
        u32 state=W(0x2B0);
        if(state==4 || state==13 || state==9 || state==10) {
            s32 distance=(s16)H(0x2BE);
            if(distance<0)distance=-distance;
            if(distance<2231) {request=11;code=2;goto requestEleven;}
        }
        return;
    }
    case 12:
        request=11;code=1;goto requestEleven;

    }
requestEleven:
    B(0x2A1)=0;
    B(0x2C2)=0;
    B(0x1EC)=0;
    D_800EF9C8=code;
    goto callRequest;
callRequest:
    func_800171C4(request);
}
