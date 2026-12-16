#include "common.h"

#if defined(__GNUC__) && __GNUC__ == 2
/* The state-2 selector's default retains the caller's incoming s4.  These
 * global register variables are real machine inputs, not C locals with
 * indeterminate values.  The compiler does not preserve a global register,
 * so the function saves and restores the incoming o32 callee-saved registers
 * and return address explicitly. */
register u32 incoming_r16 __asm__("$16");
register u32 incoming_r17 __asm__("$17");
register u32 incoming_r18 __asm__("$18");
register u32 incoming_r19 __asm__("$19");
register u32 incoming_r20 __asm__("$20");
register u32 incoming_r21 __asm__("$21");
register u32 incoming_r22 __asm__("$22");
register u32 incoming_r31 __asm__("$31");

extern u8 D_800FF748[], D_800F0FF0[];
extern u8 D_8010A322;
extern u16 D_8010A5A4;
extern u8 D_800CA5F0[], D_800CA5F4[];
extern void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
/* The target helper narrows its arguments.  All values passed here are in
 * range; the word-argument alias expresses the observed o32 call layout. */
extern void call_8001CEE0(s32,s32,s32,s32,s32,s32,s32,s32) __asm__("func_8001CEE0");
extern u32 func_8001D004(u32);
extern s32 func_8004FB68(s32), func_8004FBC4(s32), func_800525A4(void);
extern u16 func_8006EC80(u32);
extern s32 func_8006F624(u32,u8 *,u32), func_8006F714(u32,u8 *,u32);
extern s32 func_8006FA84(u32,u32);
extern void func_800873DC(u32,u8), func_800AB620(s32);
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))
#define ROW_DISP(x) ((x)*18)
#define limit incoming_r20
s32 func_80086BF8(void) {
    register u8 *base __asm__("$19");
    register u8 *scratch __asm__("$22");
    register s32 i __asm__("$18");
    register s32 outcome __asm__("$2");
    s32 selection, temp;
    register s32 offset __asm__("$17");
    register s32 command __asm__("$4");
    u8 *ptr;
    register u8 *records __asm__("$21");
    u16 count, current;
    register s32 mode;

    /* Actual incoming ABI state, restored at the common return below. */
    struct { u32 s0,s1,s2,s3,s4,s5,s6,ra; } saved;
    mode=D_8010A322;

    saved.s3=incoming_r19; base=D_800FF748;
    saved.s6=incoming_r22; scratch=(u8 *)0x1F800000;
    saved.s2=incoming_r18; i=1;
    saved.ra=incoming_r31;
    saved.s5=incoming_r21;
    saved.s4=incoming_r20;
    saved.s1=incoming_r17;
    saved.s0=incoming_r16;

    if (mode == i) goto state1;
    if (mode < 2) {
        register s32 zero =0;
        if (mode == 0) goto state0;

        { outcome=zero; goto return_outcome; }
    }
    if (mode == 2) goto state2;
    if (mode == 3) goto state3;
    { register s32 zero =0;

      { outcome=zero; goto return_outcome; } }
state0:
    {


        outcome=func_8004FBC4(0); if (!outcome) goto return_outcome;
        i=0;

        {
            register u32 blank  = 0xFF;
            register u8 *record_base  = D_800F0FF0;
            register s32 col  = 0;

            do {
                register u32 row_index0  = i & 0xFF;
                register u32 tripled = row_index0*3;
                register u32 row;
                register u32 nine ;
                register u32 displacement;
                register u8 *record;

                row=tripled*32;
                nine=row_index0*9;

                nine=nine*2;
                __asm__("" : "=r"(nine) : "0"(nine));
                displacement=nine;
                record = (u8 *)((u32)displacement+(u32)record_base);
                H(D_800F0FF0,displacement+10)=0;
                H(D_800F0FF0,displacement)=0;
                H(D_800F0FF0,displacement+6)=0;
                H(D_800F0FF0,displacement+8)=0;
                do {
                    register u32 n =col & 0xFF;
                    register u32 idx;
                    register u8 *cell __asm__("$3");

                    idx=n*3;

                    cell=base + (idx + row);

                    if (B(cell,0x88FF) != blank) {
                        H(record,10)=H(D_800F0FF0,displacement+10)+1;
                    }
                    col++;
                } while ((u32)(col & 0xFF)<32);
                i++;
                col=0;
            } while ((u32)(i & 0xFF)<2);
        }
        {
            register u32 counter __asm__("$2")=B(base,0xABDA);

            counter++;
            B(base,0xABDA)=counter;
        }
        { outcome=0; goto return_outcome; }
    }
state1:
    {
        register s32 two __asm__("$17");
        register s32 display __asm__("$16");

        call_8001CEE0(1,0x89,0,0,0,6,0,i);
        { register s32 a0 =9;
          register s32 a1 =0x94;
          register s32 a2 =0;
          register s32 a3 =-24;
          __asm__("" : "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3)
                         : "0"(a0), "1"(a1), "2"(a2), "3"(a3));
          two=2; display=7;
          call_8001CEE0(a0,a1,a2,a3,two,display,0,i);
        }
        call_8001CEE0(10,0x95,0,-44,two,display,0,i);
        { register s32 a0 =11;
          register s32 a1 =0x96;
          register s32 a2 =0;
          register s32 a3 =26;
          __asm__("" : "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3)
                         : "0"(a0), "1"(a1), "2"(a2), "3"(a3));
          display=9;
          call_8001CEE0(a0,a1,a2,a3,two,display,0,i);
        }
        call_8001CEE0(12,0x97,0,4,two,display,0,i);
        { register s32 a0 =14;
          register s32 a1 =0x9C;
          register s32 a2 =0;
          register s32 a3 =-34;
          __asm__("" : "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3)
                         : "0"(a0), "1"(a1), "2"(a2), "3"(a3));
          display=10;
          call_8001CEE0(a0,a1,a2,a3,two,display,0,i);
        }
        call_8001CEE0(15,0x9D,0,-54,two,display,0,i);
        call_8001CEE0(0x20,0x98,0x50000000,0,0,display,0,0);
        { register s32 a0 =0x21;
          register s32 a1 =0x99;
          register s32 color =0x50000000;

          call_8001CEE0(a0,a1,color,0,0,display,0,H(D_800F0FF0,10)>=6); }
        call_8001CEE0(0x22,0x9A,0x50000000,0,0,display,0,0);
        { register s32 a0 =0x23;
          register s32 a1 =0x9B;
          register s32 color =0x50000000;

          call_8001CEE0(a0,a1,color,0,0,display,0,H(D_800F0FF0,28)>=6); }
        func_8006FA84(5,0);
        ptr=((u8 *)func_8001D004(0x91));
        { register u32 second =0x92;
          __asm__("" : "=r"(second) : "0"(second));
          display=0xFF;
          ptr[0xB4]=display;
          ((u8 *)func_8001D004(second))[0x24]=display;
        }
        func_800873DC(0,0);
        func_800873DC(1,0);
        {
            register u32 next __asm__("$2")=D_8010A322;

            next++;
            D_8010A322=next;
        }
        { outcome=0; goto return_outcome; }
    }
state2:
    {
        register s32 off2 __asm__("$16");

        outcome=func_8004FB68(0); if (!outcome) goto return_outcome;
        /* Cases outside 0..4 consume the caller's s4 low byte. */
        limit=incoming_r20;

        selection=*(u8 *)0x1F8002E2;
        if (selection != i) {
            if (selection < 2) { i=0; if (selection == 0) goto set_zero; goto have_selection; }
            else { i=0; if (selection >= 5) goto have_selection; }
set_zero: limit=0; goto init_i;
        } else { limit=1; }
init_i: i=0;
have_selection:
        records=D_800F0FF0;

        { register u32 index __asm__("$17")=i & 0xFF;
        do {
            if ((limit & 0xFF) >= index) D_8010A5A4=func_8006EC80(index);
            if (D_8010A5A4 != 0x1000) {
                if (D_8010A5A4 == 0x4000) {
                off2=ROW_DISP(index);
                count=H(D_800F0FF0,off2+10);
                if (count>=6) {
                    current=H(D_800F0FF0,off2);
                    if (current < (s32)count-5) {
                        register u32 next =current+1;
                        register u8 *entry =(u8 *)((u32)off2+(u32)records);

                        H(entry,0)=next;
                        func_800873DC(index,B(D_800F0FF0,off2));
                        if (H(D_800F0FF0,off2)==H(D_800F0FF0,off2+10)-5)
                            func_8006FA84(index*2+0x21,0);
                        command=index*2+0x20;
                        goto changed;
                    }
                }
                }
            } else {
                off2=ROW_DISP(index);
                if (H(D_800F0FF0,off2+10)>=6) {
                    {
                    register u32 cur __asm__("$2")=H(D_800F0FF0,off2);
                    register u8 *entry;

                    if (cur!=0) {
                        cur--;
                        entry=(u8 *)((u32)off2+(u32)records);

                        H(entry,0)=cur;
                        func_800873DC(index,B(D_800F0FF0,off2));
                        if (!H(D_800F0FF0,off2)) func_8006FA84(index*2+0x20,0);
                        command=index*2+0x21;
changed:
                        func_8006FA84(command,1);
                        H(scratch,0x294)=0;
                        func_800AB620(0x50D);
                    }
                    }
                }
            }
            i++;
            index=i & 0xFF;
        } while ((u32)(i & 0xFF)<2);
        }
        if (func_800525A4()) B(base,0xABDA)++;
        i=0;
        do {
            { register u32 row_index =i & 0xFF;

            off2=ROW_DISP(row_index);
            if (H(D_800F0FF0,off2+6)==0)
                temp=func_8006F714(row_index+0x20,D_800CA5F0,4);
            else temp=func_8006F624(row_index+0x20,D_800CA5F4,4);
            if (temp) H(D_800F0FF0,off2+6)^=1;
            row_index=i & 0xFF;

            off2=ROW_DISP(row_index);
            if (H(D_800F0FF0,off2+8)!=0)
                temp=func_8006F714(row_index+0x22,D_800CA5F0,4);
            else temp=func_8006F624(row_index+0x22,D_800CA5F4,4);
            if (temp) H(D_800F0FF0,off2+8)^=1;
            }
            i++;
        } while ((u32)(i&0xFF)<2);
        { outcome=0; goto return_outcome; }
    }
state3:
    {

        ((u8 *)func_8001D004(0x91))[0xB4]=0;
        ((u8 *)func_8001D004(0x92))[0x24]=0;
        i=0;
        do {
            offset=(i&0xFF)*18;
            count=H(D_800F0FF0,offset+10);
            if (count!=0) {
                register u32 index3 __asm__("$16")=i&0xFF;
                if (count<5) {
                ptr=((u8 *)func_8001D004(index3+0x94));
                ptr[H(D_800F0FF0,offset+10)*24+12]=0;
                ptr=((u8 *)func_8001D004(index3+0x9C));
                ptr[H(D_800F0FF0,offset+10)*48-12]=0;
                ptr=((u8 *)func_8001D004(index3+0x96));
                ptr[H(D_800F0FF0,offset+10)*48-12]=0;
            }
            }
            i++;
        } while ((u32)(i&0xFF)<2);
        { outcome=1; goto return_outcome; }
    }
return_outcome:
    incoming_r31=saved.ra;
    incoming_r22=saved.s6;
    incoming_r21=saved.s5;
    incoming_r20=saved.s4;
    incoming_r19=saved.s3;
    incoming_r18=saved.s2;
    incoming_r17=saved.s1;
    incoming_r16=saved.s0;
    return outcome;
}

#undef limit
#else
/* Reference interface: scratch is a mapped scratchpad and incoming_s4 is the
 * value present in the caller's saved register at entry.  The target compiler
 * version below takes this input directly from the machine register. */
#include <stddef.h>
extern unsigned char D_800FF748[], D_800F0FF0[], D_8010A322;
extern unsigned char D_800CA5F0[], D_800CA5F4[];
extern unsigned short D_8010A5A4;
extern void func_8001CEE0(unsigned char, unsigned short, unsigned int,
                          short, short, unsigned char, unsigned char, short);
extern unsigned int func_8001D004(unsigned int);
extern int func_8004FB68(int), func_8004FBC4(int), func_800525A4(void);
extern unsigned short func_8006EC80(unsigned int);
extern int func_8006F624(unsigned int, unsigned char *, unsigned int);
extern int func_8006F714(unsigned int, unsigned char *, unsigned int);
extern int func_8006FA84(unsigned int, unsigned int);
extern void func_800873DC(unsigned int, unsigned char);
extern void func_800AB620(int);

/* The PS1 records are little-endian; byte operations avoid host aliasing and
 * alignment assumptions in this reference implementation. */
static unsigned int ref_read16(const unsigned char *p)
{
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8);
}

static void ref_write16(unsigned char *p, unsigned int value)
{
    p[0]=(unsigned char)value;
    p[1]=(unsigned char)(value >> 8);
}

int func_80086BF8_reference(unsigned int incoming_s4, unsigned char *scratch)
{
    unsigned int i, j, offset, count, current, limit, selection;
    int result;
    unsigned char *ptr;

    switch (D_8010A322) {
    case 0:
        if (!func_8004FBC4(0)) return 0;
        for (i=0; i<2; i++) {
            offset=i*18;
            ref_write16(D_800F0FF0+offset+10,0);
            ref_write16(D_800F0FF0+offset,0);
            ref_write16(D_800F0FF0+offset+6,0);
            ref_write16(D_800F0FF0+offset+8,0);
            for (j=0; j<32; j++) {
                if (D_800FF748[0x88FF+i*96+j*3]!=0xFF)
                    ref_write16(D_800F0FF0+offset+10,
                                ref_read16(D_800F0FF0+offset+10)+1);
            }
        }
        D_800FF748[0xABDA]++;
        return 0;
    case 1:
        func_8001CEE0(1,0x89,0,0,0,6,0,1);
        func_8001CEE0(9,0x94,0,-24,2,7,0,1);
        func_8001CEE0(10,0x95,0,-44,2,7,0,1);
        func_8001CEE0(11,0x96,0,26,2,9,0,1);
        func_8001CEE0(12,0x97,0,4,2,9,0,1);
        func_8001CEE0(14,0x9C,0,-34,2,10,0,1);
        func_8001CEE0(15,0x9D,0,-54,2,10,0,1);
        func_8001CEE0(0x20,0x98,0x50000000,0,0,10,0,0);
        func_8001CEE0(0x21,0x99,0x50000000,0,0,10,0,
                      ref_read16(D_800F0FF0+10)>=6);
        func_8001CEE0(0x22,0x9A,0x50000000,0,0,10,0,0);
        func_8001CEE0(0x23,0x9B,0x50000000,0,0,10,0,
                      ref_read16(D_800F0FF0+28)>=6);
        func_8006FA84(5,0);
        ptr=(unsigned char *)(size_t)func_8001D004(0x91); ptr[0xB4]=0xFF;
        ptr=(unsigned char *)(size_t)func_8001D004(0x92); ptr[0x24]=0xFF;
        func_800873DC(0,0);
        func_800873DC(1,0);
        D_8010A322++;
        return 0;
    case 2:
        if (!func_8004FB68(0)) return 0;
        limit=incoming_s4;
        selection=scratch[0x2E2];
        if (selection==1) limit=1;
        else if (selection<5) limit=0;
        for (i=0; i<2; i++) {
            if ((limit & 0xFF)>=i) D_8010A5A4=func_8006EC80(i);
            offset=i*18;
            if (D_8010A5A4==0x4000) {
                count=ref_read16(D_800F0FF0+offset+10);
                if (count>=6) {
                    current=ref_read16(D_800F0FF0+offset);
                    if (current<count-5) {
                        ref_write16(D_800F0FF0+offset,current+1);
                        func_800873DC(i,D_800F0FF0[offset]);
                        if (ref_read16(D_800F0FF0+offset)==
                            ref_read16(D_800F0FF0+offset+10)-5)
                            func_8006FA84(i*2+0x21,0);
                        func_8006FA84(i*2+0x20,1);
                        ref_write16(scratch+0x294,0);
                        func_800AB620(0x50D);
                    }
                }
            } else if (D_8010A5A4==0x1000 &&
                       ref_read16(D_800F0FF0+offset+10)>=6) {
                current=ref_read16(D_800F0FF0+offset);
                if (current!=0) {
                    ref_write16(D_800F0FF0+offset,current-1);
                    func_800873DC(i,D_800F0FF0[offset]);
                    if (!ref_read16(D_800F0FF0+offset))
                        func_8006FA84(i*2+0x20,0);
                    func_8006FA84(i*2+0x21,1);
                    ref_write16(scratch+0x294,0);
                    func_800AB620(0x50D);
                }
            }
        }
        if (func_800525A4()) D_800FF748[0xABDA]++;
        for (i=0; i<2; i++) {
            offset=i*18;
            if (!ref_read16(D_800F0FF0+offset+6))
                result=func_8006F714(i+0x20,D_800CA5F0,4);
            else result=func_8006F624(i+0x20,D_800CA5F4,4);
            if (result) ref_write16(D_800F0FF0+offset+6,
                                    ref_read16(D_800F0FF0+offset+6)^1);
            if (ref_read16(D_800F0FF0+offset+8))
                result=func_8006F714(i+0x22,D_800CA5F0,4);
            else result=func_8006F624(i+0x22,D_800CA5F4,4);
            if (result) ref_write16(D_800F0FF0+offset+8,
                                    ref_read16(D_800F0FF0+offset+8)^1);
        }
        return 0;
    case 3:
        ptr=(unsigned char *)(size_t)func_8001D004(0x91); ptr[0xB4]=0;
        ptr=(unsigned char *)(size_t)func_8001D004(0x92); ptr[0x24]=0;
        for (i=0; i<2; i++) {
            offset=i*18;
            count=ref_read16(D_800F0FF0+offset+10);
            if (count!=0 && count<5) {
                ptr=(unsigned char *)(size_t)func_8001D004(i+0x94);
                ptr[ref_read16(D_800F0FF0+offset+10)*24+12]=0;
                ptr=(unsigned char *)(size_t)func_8001D004(i+0x9C);
                ptr[(int)ref_read16(D_800F0FF0+offset+10)*48-12]=0;
                ptr=(unsigned char *)(size_t)func_8001D004(i+0x96);
                ptr[(int)ref_read16(D_800F0FF0+offset+10)*48-12]=0;
            }
        }
        return 1;
    default:
        return 0;
    }
}

#endif
