#include "common.h"
extern u8 D_800EF838, D_800E81FC;
extern u16 D_800E6B86;
extern u8 D_800FF748[];
extern void func_80051810(void),func_8005891C(void),func_800860DC(void);
extern void func_8002283C(u32,u32,u32,u32);
extern s32 func_8004FBC4(u32),func_8004FB68(u32),func_800525A4(void),func_80086BF8(void),func_8001E6B8(s32);
extern void func_8004FD14(u32),func_8001723C(u32),func_800B53D8(u32),func_8001722C(u32),func_800171C4(u32),func_800171DC(void),func_800171FC(u32),func_800AB620(s32),func_800B6D78(void);
extern void func_8005BA30(u8 *,u32,u32);
extern void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
extern void func_8001CDAC(u8,u16,u32,u16,u16,u8,u8,u16,u16,u16,u16,u8,u8,u8,u32,u16);
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define SH(p,o) (*(s16 *)((u8 *)(p)+(o)))
/* GCC 2.7.2's target register-pair order places the high word first here.
 * The signed reciprocal is exact for every s32 input; the reference branch
 * uses C's truncating division and does not depend on register-pair layout. */
#ifdef WE3_REFERENCE_DIVISION
#define DIV11(x) ((x) / 11)
#else
union product11 {
    long long wide;
    struct {
        s32 high;
        u32 low;
    } parts;
};
#define DIV11(x) ((({ register union product11 prod; prod.wide=(long long)(x)*magic; prod.parts.high; })>>1)-((x)>>31))
#endif
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
void func_80084D44(void) {
    register u8 *base __asm__("$19");
    register u8 *scratch __asm__("$20")=(u8 *)0x1F800000;
    register s32 flag __asm__("$16"), i;
    s32 t, r;
    register u8 *record;
    u32 mode;
    register s32 sound;
    register u32 oldstate;
    func_80051810();
    base=D_800FF748;
    switch(D_800EF838) {
    case 0:
        if(!func_8004FBC4(0)) return;
        oldstate=D_800EF838;
        base[0]=0;
        H(scratch,0x294)=0;
        goto advance_loaded;
    case 1:
        record=base;
        i=23;
        do {
            *record=0;
            i--;
            record+=1000;
        } while(i>=0);
        if(B(scratch,0x2E1)==4) goto reset;
        mode=D_800E81FC;
        if(mode<2 || mode==2) func_8005891C();
        /* The assembly-backed helper also observes record in $s2. */
        func_800860DC();
        goto advance;
    case 2:
        if(!func_8004FB68(0)) return;
        /* The preceding helper leaves these physical argument registers live;
         * func_8002283C consumes the same four values without reloading them. */
        {
            register u32 a0 __asm__("$4"),a1 __asm__("$5"),a2 __asm__("$6"),a3 __asm__("$7");
            __asm__ volatile ("" : "=r"(a0),"=r"(a1),"=r"(a2),"=r"(a3));
            func_8002283C(a0,a1,a2,a3);
        }
        if(!func_800525A4()) {
            if(B(scratch,0x2E2)!=4) return;
            {
                register u32 old __asm__("$2")=H(scratch,0x294);
                register u32 next =old+1;
                H(scratch,0x294)=next;
                if(old<0x65) return;
            }
        }
        switch(D_800E81FC) {
        case 4:
        case 5:
            func_8004FD14(1);
            func_8001723C(B(scratch,0x2DF)+1);
            W(scratch,0x32C)=0x400;
            func_800B53D8(0x400);
            func_8001722C(2);
            H(scratch,0x294)=0;
            return;
        case 0:
        case 1:
        case 2:
            oldstate=D_800EF838;
            base[0xABDA]=0;
            base[0xABD8]=0;
            H(scratch,0x294)=0;
            D_800EF838=oldstate+1;
            H(scratch,0x294)=0;
            return;
        case 3:
            func_8001723C(4);
            func_800171C4(8);
        default:
            /* Keep the reset path distinct from the case 4/5 call tail. */
            __asm__("" : : : "memory");
            H(scratch,0x294)=0;
            return;
        }
    case 3:
        /* $s4 retains the scratchpad base for the assembly-backed helper. */
        if(!(u8)func_80086BF8() && !(B(scratch,0x2E2)==4 && H(scratch,0x294)>=0x65)) return;
        H(scratch,0x294)=0;
        base[0xAC21]=0;
        base[0xAC20]=0;
        func_8004FD14(0);
        {
            /* Retain the observed byte reads and branch allocation. */
            register u32 raw __asm__("$2")=B(scratch,0x2E1);
            register u32 firstmode;

            firstmode=(u8)raw;
            flag=0;
            if(firstmode==0 || (u32)(raw-3)<2) {
                reset:
                D_800EF838=0;
                func_800171DC();
                return;
            }
            if(firstmode==1) {
                register u32 kind =base[0x8F22];
                if(((kind==0x1D && (base[0x8F1F]&0x40)) || (kind==0xE && !(base[0x8F1F]&0x40))) && base[0xABA8]==1) flag=1;
            }
            raw=B(scratch,0x2E1);

            {
                register u32 secondmode =(u8)raw;
                if(secondmode==2) {
                    register u32 flags =base[0x8F1F];
                    if(!(flags&0x40)) {
                        register u32 one =1;
                        register u32 masked =flags&0xCF;
                        if(masked==one && base[0xABA8]==masked) flag=1;
                    }
                    else if(D_800E81FC==1) {
                        register u32 masked =flags&0x60;
                        if(masked!=0x40 || (base[0x8F23]==secondmode && base[0xABA8]==0)) flag=1;
                    }
                }
            }
        }
        if(!flag) goto finish;
        func_800AB620(0x11);
        sound=0xF;
        goto sound_call;
    case 4:
        {
            s32 slot;
            /* Each row is 1000 bytes; the tested window selects six of 22 rows. */
            r=func_8004FBC4(0);
            record=base+1000;
            if(!r) return;
            i=0;
            {
                register s32 magic =0x2e8ba2e9;
                base+=0x40E;
                B(scratch,0x2F2)=2;
                B(scratch,0x1E8)=1;
                do {
                    t=B(scratch,0x2E0)*11;
                    if(i>=t && i<t+6) {
                        {
                            register s32 quotient =DIV11(i);
                            slot=i-quotient*11;
                        }
                        if(slot==0) {
                            SH(base,-0x24)=0;
                            SH(base,-0x20)=-0x1E00;
                        }
                        else {
                            if(slot<3) SH(base,-0x24)=-func_8001E6B8(0x50)-slot*0x120;
                            else {
                                register s32 rng =func_8001E6B8(0x50);
                                register s32 idx =slot-3;
                                register s32 quotient =DIV11(idx);
                                idx-=quotient*11;
                                {
                                    register s32 diff =0x500-idx*256;
                                    {
                                        register s32 out =diff-rng;
                                        SH(base,-0x24)=out;
                                    }
                                }
                            }
                            r=func_8001E6B8(0x20);
                            {
                                register s32 raw2 =func_8001E6B8(0x80);
                                register s32 scaled =r*0x30;
                                {
                                    register s32 sum =raw2+0x2100;
                                    {
                                        register s32 result =scaled-sum;
                                        SH(base,-0x20)=result;
                                    }
                                }
                            }
                        }
                        B(base,0x384)=func_8001E6B8(0x20)+0x30;
                        t=0x1C0-B(base,0x384);
                        SH(base,0)=(t%256)*16;
                        switch(i-DIV11(i)*11) {
                        case 1:
                        case 4:
                            {
                                func_8005BA30(record,0x33,0xF);
                                break;
                            }
                        case 0:
                            {
                                func_8005BA30(record,0x37,0x1B);
                                break;
                            }
                        case 3:
                            {
                                func_8005BA30(record,0x3C,0x10);
                                break;
                            }
                        case 2:
                            {
                                func_8005BA30(record,0x38,0xD);
                                break;
                            }
                        case 5:
                            {
                                func_8005BA30(record,0x48,0);
                                break;
                            }
                        }
                        *record=1;
                    }
                    else *record=0;
                    i++;
                    base+=1000;
                    record+=1000;
                } while(i<22);
            }
            func_8001CEE0(1,0x9E,0,0,-16,7,0,1);
            func_8001CDAC(2,4,0x60000000,0,0,6,0,0x7000,0x7000,0,0,0,0,0,0,1);
            H(scratch,0x294)=0;
            W(scratch,0x198)=0;
            W(scratch,0x19C)=2;
            __asm__("" : : : "memory");
            /* Preserve the writes before the callback. */
        func_800B6D78();
            sound=0x201;
            sound_call:
            func_800AB620(sound);
            advance:
            oldstate=D_800EF838;
            advance_loaded:
            D_800EF838=oldstate+1;
            return;
        }
    case 5:
        flag=0;
        if(base[0x5E26]<10) {
            base[0x5E26]+=8;
            flag=1;
        }
        if(base[0x5E27]<0x23) {
            base[0x5E27]+=8;
            flag=1;
        }
        if(base[0x5E28]<0x37) {
            base[0x5E28]+=8;
            flag=1;
        }
        if(!flag) {
            __asm__("" : "=r"(flag) : "0"(flag));
            func_8004FB68(0);
        }
        if(func_800525A4()) goto finish;
        {
            register u32 old __asm__("$2")=H(scratch,0x294);
            register u32 next =old+1;
            H(scratch,0x294)=next;
            if(old<0x259 || D_800E6B86) return;
        }
        finish:
        func_800171FC(4);
        D_800EF838=0;
        return;
    default:
        return;
    }
}
