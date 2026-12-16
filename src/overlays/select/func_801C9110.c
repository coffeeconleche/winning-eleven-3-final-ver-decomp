#include "common.h"

/*
 * These register bindings and empty value constraints preserve measured
 * captures and scheduling. They emit no instructions or memory accesses.
 * WE3_801C9110_REFERENCE removes them, leaving the same C calculations,
 * state updates, helper calls and return values.
 */
#ifdef WE3_801C9110_REFERENCE
#define BIND(r)
#define MATCH_VALUE(v) ((void)0)
#define MATCH_USE(v) ((void)0)
#else
#define BIND(r) __asm__(r)
#define MATCH_VALUE(v) __asm__ ("" : "=r"(v) : "0"(v))
#define MATCH_USE(v) __asm__ ("" : : "r"(v))
#endif

extern u8 D_801DA5C8;
/* Access views: the row reloads reproduce the measured byte accesses. */
extern u8 D_801D8DFD;
extern volatile u8 D_801D8DFE;
extern void func_800AB620(s32);
u32 func_801C9110(u32 key, u32 silent)
{
    register u32 current BIND("$3");
    register u32 quiet;
    register u32 row BIND("$4");
    register u32 col;
    register u32 narrowed_col;
    register u32 raw_col;
    register u32 fourteen;
    register u32 test BIND("$2");
    register u32 quiet_byte;
    register u32 delta;
    register u32 next BIND("$2");
    register s32 code;
    current=key;
    quiet=silent;
    /* Recursive direction steps change the state; their return is discarded. */
    if((key&15)==0){
        register s32 high=key&0xF000;
        switch(high){
        case 0x3000:func_801C9110(0x1000,1);current=0x2000;break;
        case 0x6000:func_801C9110(0x2000,1);current=0x4000;break;
        case 0xC000:func_801C9110(0x4000,1);current=0x8000;break;
        case 0x9000:func_801C9110(0x8000,1);current=0x1000;break;
        }
    }
    if(D_801DA5C8!=1){
        code=(u16)current;
        if(code==0x1000) goto n_1000;
        if(code<0x1001){
            if(code==0x10) goto ret4;
            if(code<0x11){
                if(code==1) goto ret16;
                goto shared2;
            }
            if(code==0x40) goto ret1;
            if(code<0x41) goto shared20;
            goto shared80;
        }
        if(code==0x4000) goto n_4000;
        if(code<0x4001){
            if(code==0x2004) goto ret17;
            if(code>=0x2005) goto shared2008;
            if(code==0x2000) goto n_2000;
            return 0;
        }
        if(code==0x8004) goto ret16;
        if(code>0x8004) goto shared8008;
        if(code==0x8000) goto n_8000;
        return 0;
    n_1000:
            next=D_801D8DFE;
            if(next!=0)next--;else next=5;
            goto setrow;
    n_4000:
            row=D_801D8DFE;
            MATCH_VALUE(row);
            col=(u8)row;
            if(col==5)goto rowzero;
            next=row+1;goto setrow;
    n_8000: {
            register u32 left_row BIND("$5");
            left_row=D_801D8DFE;
            if(left_row==0){
                col=D_801D8DFD;
                test=col<2;
                if(test){next=14;goto setcol;}
                test=col<4;
                if(test){goto colzero;}
                test=col<8;
                if(test){next=2;goto setcol;}
                test=col<12;
                if(test){next=4;goto setcol;}
                next=8;goto setcol;
            }
            col=D_801D8DFD;
            narrowed_col=(u8)col;
            if(narrowed_col==0){
                MATCH_USE(narrowed_col);
                next=14;goto setcol;
            }
            if(left_row==5){
                test=narrowed_col<13;
                if(test)goto minus0;
                next=12;goto setcol;
            }
            delta=col-7;
            test=delta<2;
            if(!test)goto minus0;
            next=col-2;goto setcol;
minus0:
            next=D_801D8DFD;
            next--;goto setcol;
        }
    n_2000:
            /* Capture the zero result present at the branch target. */
            next=0;
            MATCH_USE(next);
            row=D_801D8DFE;
            fourteen=14;
            if(row==0){
                col=D_801D8DFD;
                test=col<2;
                if(test){next=2;goto setcol;}
                test=col<4;
                if(test){next=4;goto setcol;}
                test=col<8;
                if(test){next=8;goto setcol;}
                test=col<12;
                if(test){
                    next=12;
                    MATCH_USE(next);
                    goto setcol;
                }
                goto colzero;
            }
            raw_col=D_801D8DFD;
            col=(u8)raw_col;
            if(col==fourteen){goto colzero;}
            if(row!=5)goto n_right_nonlast;
            test=col<13;
            goto checkcol;
n_right_nonlast:
            if(col==6) {
                next=raw_col+2;
                goto setcol;
            }
            goto colplus;

    }else{
        code=(u16)current;
        if(code==0x1000) goto s_1000;
        if(code<0x1001){
            if(code==0x10) goto ret4;
            if(code<0x11){
                if(code==1) goto ret16;
shared2:        if(code==2)goto ret17;
                MATCH_USE(code);
                return 0;
            }
            if(code==0x40) goto ret1;
            if(code<0x41){
shared20:       if(code==0x20)goto ret2;
                return 0;
            }
shared80:   if(code==0x80)goto ret3;
            return 0;
        }
        if(code==0x4000) goto s_4000;
        if(code<0x4001){
            if(code==0x2004) goto ret17;
            if(code<0x2005){
                if(code==0x2000) goto s_2000;
                return 0;
            }
shared2008: if(code==0x2008)goto ret17;
            return 0;
        }
        if(code==0x8004) goto ret16;
        if(code<=0x8004){
            if(code==0x8000) goto s_8000;
            return 0;
        }
shared8008: if(code==0x8008)goto ret16;
        return 0;
    s_1000:
            next=D_801D8DFE;
            if(next!=0)next--;else next=5;
            goto setrow;
    s_4000:
            row=D_801D8DFE;
            MATCH_VALUE(row);
            col=(u8)row;
            if(col==5){rowzero:D_801D8DFE=0;goto changed;}
            next=row+1;
setrow:
            D_801D8DFE=next;goto changed;
    s_8000:
            row=D_801D8DFE;
            if(row==0){
                col=D_801D8DFD;
                test=col<2;
                if(test){next=14;goto setcol;}
                test=col<4;
                if(test){goto colzero;}
                test=col<8;
                if(test){next=2;goto setcol;}
                test=col<12;
                if(test){next=4;goto setcol;}
                next=8;goto setcol;
            }
            col=D_801D8DFD;
            if(col==0){
                MATCH_USE(col);
                next=14;goto setcol;
            }
            if(row==5){
                test=col<11;
                if(test)goto minus1;
                next=10;goto setcol;
            }
            test=col<13;
            if(test)goto minus1;
            next=11;goto setcol;
minus1:
            next=D_801D8DFD;
            MATCH_VALUE(next);
            next--;goto setcol;
    s_2000:
            /* Capture the zero result present at the branch target. */
            next=0;
            MATCH_USE(next);
            row=D_801D8DFE;
            fourteen=14;
            if(row==0){
                col=D_801D8DFD;
                test=col<2;
                if(test){next=2;goto setcol;}
                test=col<4;
                if(test){next=4;goto setcol;}
                test=col<8;
                if(test){next=8;goto setcol;}
                test=col<12;
                if(test){next=12;goto setcol;}
                goto colzero;
            }
            col=D_801D8DFD;
            if(col==fourteen){goto colzero;}
            if(row==5) test=col<11;
            else test=col<12;
checkcol:
            if(test)goto colplus;
colzero:
            D_801D8DFD=0;goto changed;
colplus:
            next=D_801D8DFD+1;goto setcol;

    }

setcol:
    D_801D8DFD=next;
changed:
    quiet_byte=(u8)quiet;
    if(quiet_byte==0)func_800AB620(0x50D);
    return 0;
ret1: return 1;
ret2: return 2;
ret3: return 3;
ret4: return 4;
ret16: return 16;
ret17: return 17;
}
