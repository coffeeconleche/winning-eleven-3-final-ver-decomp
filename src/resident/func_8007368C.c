#include "common.h"

extern u8 D_800FF748[], D_800E7660[], D_800EF788[], D_8010A5D8[];
extern u8 D_8010C538, D_8010C1D0, D_800E6CC0[];
extern u8 timer __asm__("D_800E6CC0+2");
extern void func_8001CEE0(u8, u16, u32, s16, s16, u8, u8, s16);
extern u8 *func_8001D004(u32);
extern u32 func_800219F4(u8 *, u32, u32);
extern void func_8005A100(u32);
extern s32 func_8006F934(u32, s32, s32, u32);
extern s32 func_8006F87C(u32, s32, s32, u32);
extern s32 func_8006FA84(u32, u32);
/* Matching-only GCC 2.7.2.SN16 scalar-union view, NOT a guest layout.
 * This compiler mislowers the first scalar field to MFHI. On ordinary
 * little-endian C that field would be the LOW word: do not use this view
 * unchanged in a host/native port. No product storage is emitted here.
 *
 * Correct portable reference for a loaded byte x:
 *   q = ((unsigned long long)x * 0xCCCCCCCDU) >> 35;
 *   r = x - q * 10U;
 * M/2^35 = 1/10 + 1/(5*2^35); the added term cannot carry the quotient
 * for any unsigned32 x. All 256 native byte inputs were checked.
 * Preserve both independent loads: packet writes may alias lookup bytes.
 */
typedef union {
    unsigned long long full;
    struct { u32 high, low; } words;
}
MatchingProduct64;

#define B(o) scratch[o]
/* Actual side-word boundary before XOR; this is not an extra read. */
#define SELECT(n) ({ register u32 side __asm__("$4") = B(0x2E0); u32 selector; __asm__("" : "=r"(side) : "0"(side)); selector = i ^ side; (u8)selector + (n); })
#define H(p, o) (*(u16 *)((p)+(o)))

/* Partial packet/bank views only; full layouts and screen meaning unknown.
 * Native row/column ranges are 0..1 / 0..2, animation index 0..7. Side is
 * an unrestricted byte: preserve the native OR versus addition accesses.
 * The conditional result[8] stack stores are retained without invented
 * initialization or reads. Helpers must return native-valid guest pointers.
 */
u32 func_8007368C(void)
{
    u8 result[8];
    u8 finished=0;
    u8 all=1;
    u32 i, j;
    u8 *scratch=(u8 *)0x1F800000;
    u8 *p;
    u8 *base=D_800FF748;
    switch(D_8010C538) {
    case 0:
        func_8001CEE0(26, 127, 0, -128, 0, 7, 0, ((u8 *)((u32)scratch|B(0x2E0)))[0x334]);
        func_8001CEE0(27, 128, 0, 128, 0, 7, 0, ((u8 *)((u32)scratch+(B(0x2E0)^1)))[0x334]);
        func_8001CEE0(28, 125, 0, -128, 0, 10, 0, ((u8 *)((u32)scratch|B(0x2E0)))[0x334]);
        func_8001CEE0(29, 126, 0, 128, 0, 10, 0, ((u8 *)((u32)scratch+(B(0x2E0)^1)))[0x334]);
        func_8001CEE0(30, 123, 0, -128, 0, 6, 0, ((u8 *)((u32)scratch|B(0x2E0)))[0x334]);
        func_8001CEE0(31, 124, 0, 128, 0, 6, 0, ((u8 *)((u32)scratch+(B(0x2E0)^1)))[0x334]);
        func_8001CEE0(32, 129, 0, -128, 0, 10, 0, ((u8 *)((u32)scratch|B(0x2E0)))[0x334]);
        func_8001CEE0(33, 130, 0, 128, 0, 10, 0, ((u8 *)((u32)scratch+(B(0x2E0)^1)))[0x334]);
        for(i=0;(u8)i<2;i++) {
            if(((u8 *)((u32)scratch+(u8)i))[0x334]) {
                p=func_8001D004(SELECT(123));
                func_800219F4(p, B(0x2DD+(u8)i), 0);
                {
                    u8 *rowBase=D_800E7660;
                    p=func_8001D004(SELECT(129));
                    {
                        u32 rowIndex=(u8)i;
                        u8 *row=rowBase+rowIndex*3;
                        u32 stride=rowIndex*88;
                        p[4]=0;
                        for(j=0;(u8)j<3;j++) {
                            register u8 *first __asm__("$2");
                            u8 *third;
                            register u32 rowEntry __asm__("$17");
                            u8 *second;
                            if((u8)j<((u8 *)((u32)scratch+rowIndex))[0x334]) {
                                first=(u8 *)((u8)j*12U+(u32)func_8001D004(SELECT(127)));
                                rowEntry=(u32)(row+(u8)j);
                                first[3]=(*(u8 *)rowEntry/11U)*64+(rowIndex<<7);
                                first[4]=(u8)(*(u8 *)rowEntry%11U)*16;
                                first[10]=8;
                                {
                                    u8 *secondBase=func_8001D004(SELECT(125));
                                    register u32 magic __asm__("$5");
                                    {
                                        u32 lookupIndex=*(u8 *)rowEntry*4U;
                                        lookupIndex+=stride;
                                        {
                                            MatchingProduct64 product;
                                            u32 decimal=D_800EF788[lookupIndex];
                                            __asm__ __volatile__("" : "=r"(decimal) : "0"(decimal));
                                            magic=0xCCCCCCCDU;
                                            product.full=(unsigned long long)decimal*magic;
                                            second=(u8 *)((u8)j*24U+(u32)secondBase);
                                            second[3]=(u8)(product.words.high>>3)*8;
                                        }
                                    }
                                    {
                                        u32 lookupIndex=*(u8 *)rowEntry*4U;
                                        lookupIndex+=stride;
                                        {
                                            MatchingProduct64 product;
                                            u32 decimal=D_800EF788[lookupIndex];
                                            product.full=(unsigned long long)decimal*magic;
                                            second[15]=(u8)(decimal-(product.words.high>>3)*10U)*8;
                                        }
                                    }
                                }
                                second[10]=22;
                                second[22]=22;
                                third=(u8 *)((u8)j*12U+(u32)func_8001D004(SELECT(129)));
                                third[34]=151;
                            } else {
                                rowEntry=91;
                                first=(u8 *)((u8)j*12U+(u32)func_8001D004(SELECT(127)));
                                first[10]=rowEntry;
                                second=(u8 *)((u8)j*24U+(u32)func_8001D004(SELECT(125)));
                                second[10]=rowEntry;
                                second[22]=rowEntry;
                                third=(u8 *)((u8)j*12U+(u32)func_8001D004(SELECT(129)));
                                third[34]=rowEntry;
                            }
                        }
                    }
                }
            }
        }
        D_8010C1D0=0;
        func_8005A100(1);
        D_8010C538++;
        break;
    case 1:
        if(D_8010C1D0++<4) {
            for(i=0;(u8)i<4;i++) {
                p=base+(0x61D0+(u8)i*80);
                if(p[4])H(p, 16)+=32;
                p=base+(0x61F8+(u8)i*80);
                if(p[4])H(p, 16)-=32;
            }
        } else {
            timer=0;
            D_8010C538++;
        }
        break;
    case 2:
        if(timer++<33)break;
        for(i=0;(u8)i<8;i++) {
            u32 animationIndex=(u8)i;
            if(((u8 *)((u32)scratch+(animationIndex&1)))[0x334]) {

                s32 value=func_8006F934(SELECT(26), 4096, 0, 1536);
                all&=value;
                result[animationIndex]=value;
            }
        }
        if(!all)break;
        for(i=0;(u8)i<2;i++) {
            if(((u8 *)((u32)scratch+(u8)i))[0x334]) {
                {
                    u8 *rowBase=D_8010A5D8;
                    p=func_8001D004(SELECT(129));
                    {
                        u32 rowIndex=(u8)i;
                        u8 *row=rowBase+rowIndex*3;
                        u32 stride=rowIndex*88;
                        p[4]=8;
                        for(j=0;(u8)j<3;j++) {
                            u8 *first;
                            u8 *third;
                            u8 *second;
                            if((u8)j<((u8 *)((u32)scratch+rowIndex))[0x334]) {
                                first=(u8 *)((u8)j*12U+(u32)func_8001D004(SELECT(127)));
                                first[3]=(row[(u8)j]/11U)*64+(rowIndex<<7);
                                first[4]=(u8)(row[(u8)j]%11U)*16;
                                {
                                    u8 *secondBase=func_8001D004(SELECT(125));
                                    register u32 magic __asm__("$5");
                                    {
                                        u32 lookupIndex=row[(u8)j]*4U;
                                        lookupIndex+=stride;
                                        {
                                            MatchingProduct64 product;
                                            u32 decimal=D_800EF788[lookupIndex];
                                            __asm__ __volatile__("" : "=r"(decimal) : "0"(decimal));
                                            magic=0xCCCCCCCDU;
                                            product.full=(unsigned long long)decimal*magic;
                                            second=(u8 *)((u8)j*24U+(u32)secondBase);
                                            second[3]=(u8)(product.words.high>>3)*8;
                                        }
                                    }
                                    {
                                        u32 lookupIndex=row[(u8)j]*4U;
                                        lookupIndex+=stride;
                                        {
                                            MatchingProduct64 product;
                                            u32 decimal=D_800EF788[lookupIndex];
                                            product.full=(unsigned long long)decimal*magic;
                                            second[15]=(u8)(decimal-(product.words.high>>3)*10U)*8;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        D_8010C538++;
        break;
    case 3:
        for(i=0;(u8)i<8;i++) {
            u32 animationIndex=(u8)i;
            if(((u8 *)((u32)scratch+(animationIndex&1)))[0x334]) {

                s32 value=func_8006F87C(SELECT(26), 4096, 4096, 1536);
                all&=value;
                result[animationIndex]=value;
            }
        }
        if(all) {
            D_8010C1D0=0;
            timer=0;
            D_8010C538++;
        }
        break;
    case 4:
        if(timer++<41)break;
        if(D_8010C1D0++<4) {
            for(i=0;(u8)i<4;i++) {
                p=base+(0x61D0+(u8)i*80);
                if(p[4])H(p, 16)-=32;
                p=base+(0x61F8+(u8)i*80);
                if(p[4])H(p, 16)+=32;
            }
        }else finished=1;
        break;
    }
    if(finished) {
        for(i=0;(u8)i<8;i++)func_8006FA84((u8)i+26, 0);
        D_8010C538=0;
        B(0x333)=0;
        for(i=0;(u8)i<2;i++) {
            ((u8 *)((u32)scratch+(u8)i))[0x334]=0;
            {
                u8 *newRow, *oldRow;
                j=0;
                newRow=D_8010A5D8+(u8)i*3;
                oldRow=D_800E7660+(u8)i*3;
                for(;(u8)j<3;j++) {
                    newRow[(u8)j]=0;
                    oldRow[(u8)j]=0;
                }
            }
        }
        timer=0;
        return 1;
    }
    return 0;
}
