#include "common.h"
/* Native matching requires the registry-selected gcc272-dos profile
   (-quiet -O2 -G0) and its pinned compiler/actual-DOS-CPP receipts.
   The ordinary branch still requires mapped 32-bit PS1 guest memory and
   helper/CPU ABI adapters; it is not a standalone portable native port. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_REFERENCE)
#define WE3_D82C_PINNED 1
#else
#define WE3_D82C_PINNED 0
#endif
#if WE3_D82C_PINNED
#define WE3_BIND(r) __asm__(r)
#define WE3_ASM(args...) __asm__(args)
#define WE3_ASM_VOL(args...) __asm__ volatile(args)
#else
#define WE3_BIND(r)
/* Every removed output is an initialized identity. Defining MODE transfers
   and the scalar-union workaround live only in the guarded target branch. */
#define WE3_ASM(args...) do { } while (0)
#define WE3_ASM_VOL(args...) do { } while (0)
#endif
/* Pinned CC1 scalar-union quirk: offset0 below projects MFHI even though
   ordinary little-endian part.low means the low word. This is not portable
   union arithmetic. Reference is n%24U for all 256 byte inputs; the actual
   fresh MULTU V1,V0 -> MFHI T0 producer has only counter-zero between them. */
#if WE3_D82C_PINNED
#define ROW_INDEX(p,counter) ({ \
    register u32 numerator WE3_BIND("$3")=*(u8 *)(p); \
    register s32 magic WE3_BIND("$2"); \
    union { unsigned long long full; struct { u32 low,high; } part; } product; \
    register u32 quotient WE3_BIND("$4"); \
    WE3_ASM("" : "=r"(numerator) : "0"(numerator) : "$2"); \
    magic=-1431655765; \
    WE3_ASM("" : "=r"(magic) : "0"(magic),"r"(numerator)); \
    numerator=(u8)numerator; \
    product.full=(unsigned long long)numerator*(u32)magic; \
    WE3_ASM("" : "=x"(product.full) : "0"(product.full),"r"(counter)); \
    (counter)=0; \
    quotient=product.part.low>>4; WE3_ASM("" : : "r"(quotient),"r"(counter)); \
    (u8)(numerator-quotient*24U); \
})
#else
#define ROW_INDEX(p,counter) ({ u32 n=*(u8 *)(p); (counter)=0; n%24U; })
#endif
#define OBS_HALF(v) ({ u32 h=(u16)(v); WE3_ASM("" : "=r"(h) : "0"(h)); h; })
#define OPAQUE_BOOL(v) ({ register u32 b WE3_BIND("$2")=(v); WE3_ASM("" : "=r"(b) : "0"(b)); b; })
#define RAW_BYTE_VOL(p) ({ register u32 raw WE3_BIND("$2")=*(volatile u8 *)(p); WE3_ASM("" : "=r"(raw) : "0"(raw)); raw; })
#define RAW_BYTE(p) ({ register u32 raw WE3_BIND("$2")=*(u8 *)(p); WE3_ASM("" : "=r"(raw) : "0"(raw)); raw; })
#define BYTE_CMP(p,k,rr,kr) ({ register u32 raw WE3_BIND(rr)=*(u8 *)(p); register u32 bound WE3_BIND(kr); WE3_ASM("" : "=r"(raw) : "0"(raw)); bound=(k); WE3_ASM("" : : "r"(bound)); (u8)raw==bound; })
#define BYTE_CMP_PRE(p,k,rr,kr) ({ register u32 bound WE3_BIND(kr)=(k); register u32 raw WE3_BIND(rr); WE3_ASM_VOL("" : : "r"(bound)); raw=*(u8 *)(p); WE3_ASM("" : "=r"(raw) : "0"(raw)); (u8)raw==bound; })
#define M2C_FIELD(p,t,o) (*(t)((u8 *)(p)+(o)))
#if WE3_D82C_PINNED
/* Matching CPU transport views, not recovered historical C declarations.
   Known current narrow/void APIs are selected for ordinary reference. */
s32 func_800174E0(s32, s32, s32);           /* extern */
void func_8001CEE0(s32,s32,s32,s32,s32,s32,s32,s32);

void *func_8001D004(s32);                   /* extern */
s32 func_8004FB68(s32);                         /* extern */
s32 func_8004FBC4(s32);                         /* extern */
s32 func_8004FD14(s32);                     /* extern */
s32 func_8005C49C();                            /* extern */
s32 func_8005CE14(u32);                              /* extern */
s32 func_8006FA84(s32, s32);           /* extern */
s32 func_8006FAF4(s32, s32, s32);       /* extern */
s32 func_8006FB90(s32, s32, s32);          /* extern */
s32 func_8006FEA8();                            /* extern */
s32 func_8006FF48(s32);                     /* extern */
s32 func_800729CC();                            /* extern */
s32 func_80072A2C();                            /* extern */
s32 func_800AB620(s32);                     /* extern */
s32 func_8011ECE4(s32);                             /* extern */
s32 func_80120314(void);                  /* extern */
s32 func_8012051C(s32, s32, s32); /* extern */
s32 func_8012059C(s32);                         /* extern */
s32 func_80120698(s32);                         /* extern */
s32 func_80120A58(s32);                         /* extern */
s32 func_801211E8(s32, s32);                    /* extern */
s32 func_8012153C(s32);                         /* extern */
s32 func_80121670(s32);                         /* extern */
s32 func_8012199C(s32, u8);                     /* extern */
s32 func_80121A2C(s32);                     /* extern */
#else
/* Verified current project APIs below. Helpers whose historical API is
   still unrecovered retain the caller's measured word-transport view;
   these declarations are not claims about historical source types. */
s32 func_800174E0(u32,s32,s32);
void func_8001CEE0(u8,u16,u32,s16,s16,u8,u8,s16);
void *func_8001D004(s32);
s32 func_8004FB68(u32);
s32 func_8004FBC4(u32);
void func_8004FD14(u32);
s32 func_8005C49C(void); /* Unrecovered return view, ignored here. */
s32 func_8005CE14(u32);
s32 func_8006FA84(u32,u32);
s32 func_8006FAF4(u32,u32,u32);
s32 func_8006FB90(u32,u32,u32);
void func_8006FEA8(void);
void func_8006FF48(u32);
void func_800729CC(void);
void func_80072A2C(void);
s32 func_800AB620(s32); /* Unrecovered caller word view. */
s32 func_8011ECE4(u32);
void func_80120314(void);
void func_8012051C(u8,u8,u32);
void func_8012059C(u8);
void func_80120698(u8);
s32 func_80120A58(s32); /* Unrecovered caller word view. */
void func_801211E8(u8,u32);
void func_8012153C(u8);
void func_80121670(u32);
void func_8012199C(u32,u8);
u8 func_80121A2C(u8);
#endif
#if WE3_D82C_PINNED
/* Pinned GCC2 PS1 CPU context adapter, not a recovered C prototype or
   ISO-C call-type equivalence. O32 places the two real zero words in the
   A2/A3 double pair, leaving an A1 alignment hole. The consumed A1 is
   explicitly initialized and observed in the final argument expression.
   It is deliberately absent from this alias's compiler formal call usage;
   the initialized physical A1 contract must be preserved through JAL. */
typedef char SelectorAdapterWordSizes[sizeof(s32)==4 && sizeof(double)==8 ? 1 : -1];
extern void SelectorCallExplicitA1(s32,double,s32,s32,s32,s32)
    __asm__("func_8001CEE0");
#endif
extern u8 D_800CA300[];
extern u8 D_800FF740;
extern u8 D_800FF748[];
extern u8 D_8010A321;
extern s8 D_8010A368;
extern s8 D_8010A369;
extern u8 D_8010C1D0;
extern u8 D_80122340[];
extern u8 D_80122341[];
extern u8 D_80122342[];
extern u8 D_80122343[];
extern u8 D_80123010;
extern s8 D_80123011;
extern u8 D_80123020[];
extern u8 D_80123030[];
extern void *D_80123044;
extern u8 D_80123048;
extern u8 D_80123049;
extern u8 D_8012304A[];

void func_8011D82C(void) {
    register s32 var_v0_4 WE3_BIND("$2");
    register u32 var_v0_6 WE3_BIND("$2");
    register s32 temp_a0 WE3_BIND("$4");
    register u32 temp_a0_3 WE3_BIND("$4");
    s32 temp_a0_4;
    register s32 temp_a2 WE3_BIND("$6");
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_v1_10;
    register u32 temp_v1_4 WE3_BIND("$3");
    register s32 temp_v1_5 WE3_BIND("$3");
    register u32 var_a0 WE3_BIND("$4");
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s0;
    register u32 var_s2 WE3_BIND("$18");
    register u32 state WE3_BIND("$3");
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v0_5;
    s8 var_v1_2;
    s8 var_v1_3;
    u16 temp_v1_9;
    register u32 temp_a1 WE3_BIND("$5");
    u32 temp_v1_7;
    u32 var_a3;
    u8 temp_v0_5;
    u32 temp_v0_6;
    u8 temp_v1_2;
    register u32 temp_v1_6 WE3_BIND("$3");
    u8 temp_v1_8;
    u8 var_v0_2;
    register u8 *temp_a0_2 WE3_BIND("$4");
    register u8 *temp_a1_2 WE3_BIND("$5");
    register void *temp_a3 WE3_BIND("$7");
    register void *temp_a3_2 WE3_BIND("$7");
    register void *temp_a3_3 WE3_BIND("$7");
    register void *temp_a3_4 WE3_BIND("$7");
    void *temp_v0;
    register void *temp_v0_2 WE3_BIND("$7");
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    register u8 *temp_v1_11 WE3_BIND("$3");
    register void *temp_v1_3 WE3_BIND("$3");
    void *var_a1_3;
    register u8 *var_v1 WE3_BIND("$3");

    register u8 *base WE3_BIND("$20");
    u8 *scratch;

    state=D_8010A321;
    WE3_ASM("" : "=r"(state) : "0"(state) : "$20");
    base=D_800FF748;
    WE3_ASM("" : "=r"(state) : "0"(state),"r"(base));
    scratch=(u8 *)0x1F800000;
    var_s2=1;
    if(state==var_s2) goto state1;
    if((s32)state<2) {
        var_s2=0;
        if(state==0) goto state0;
    } else {
        if(state==2) goto state2;
        if(state==3) goto state3;
    }
    return;
state0:
        do {
            var_v0 = (u16)var_s2;
            var_s2 += 1;
            temp_v1 = (var_v0 * 0x12) + D_80123020;
            D_80123044 = temp_v1;
            M2C_FIELD(temp_v1, s16 *, 0) = 0;
            M2C_FIELD(temp_v1, s16 *, 2) = 0;
            M2C_FIELD(temp_v1, s16 *, 4) = 0;
            M2C_FIELD(temp_v1, s16 *, 6) = 0;
            M2C_FIELD(temp_v1, s16 *, 8) = 0;
            M2C_FIELD(temp_v1, s16 *, 0xA) = 0;
            M2C_FIELD(temp_v1, s16 *, 0xC) = 0;
            M2C_FIELD(temp_v1, s16 *, 0xE) = 0xA;
            M2C_FIELD(temp_v1, s16 *, 0x10) = 0;
            *(D_8012304A + var_v0) = 0;
        } while ((u32) (var_s2 & 0xFFFF) < 2U);
        temp_v1_2 = *(u8 *)(scratch+0x1EC);
        var_v0_2 = M2C_FIELD(base, u8 *, 0xABD9) + 1;
        *(u8 *)(scratch+0x1EC) = 0;
        D_80123049 = 0;
        D_80123048 = 0;
        D_80123010 = temp_v1_2;
        goto block_136;
state1: {
        u32 submitMode;
        register u32 submitID WE3_BIND("$4");
        register u32 submitZero2 WE3_BIND("$6");
        register u32 submitZero3 WE3_BIND("$7");
        s32 firstNine;
        s32 seven;
        s32 lateNine;
        s32 negative256;
        register u32 tint WE3_BIND("$19");                                         /* switch 1 */
        WE3_ASM("" : "=r"(var_s2) : "0"(var_s2) : "$3");
        func_8001CEE0(1, 0x6A, 0x50000000, 0, 0, (firstNine=9), 0, var_s2);
        func_8001CEE0(2, 0x6B, 0x50000000, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(3, 0x1018, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(4, 0x1019, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(7, 0x101A, 0, 0, 0, 0xA, 0, 0);
        func_8001CEE0(8, 0x1009, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(9, 0x100A, 0, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0xA, 0x1004, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0xB, 0x1005, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0xC, 0x6E, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0xD, 0x6F, 0, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0xE, 0x70, 0, 0, 0, (seven=7), 0, var_s2);
        func_8001CEE0(0xF, 0x71, 0, 0, 0, seven, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0x10, 0x72, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0x11, 0x72, 0, 0x106, 0, firstNine, 0, 0);
        func_8001CEE0(0x12, 0x73, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0x13, 0x74, 0, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0x14, 0x1007, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0x15, 0x1008, 0, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0x16, 0x6C, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0x17, 0x6D, 0, 0, 0, firstNine, 0, *(u8 *)(scratch+0x2E1) != 5);
        func_8001CEE0(0x18, 0x75, 0, 0, 0, firstNine, 0, var_s2);
        func_8001CEE0(0x19, 0x76, 0, 0, 0, firstNine, *(u8 *)(scratch+0x2E1)==5 ? 0x5B : 0x33, 1);
        { register u32 submitSide WE3_BIND("$2")=*(u8 *)(scratch+0x2DF);
        WE3_ASM("" : "=r"(submitSide) : "0"(submitSide));
        var_a1 = 0x1001;
        if (!(submitSide & 1)) {
            var_a1 = 0x1000;
        }
        func_8001CEE0(0x1A, var_a1, 0, 0, 0, (lateNine=9), 0, 1); }
        var_a1_2 = 0x1000;
        if (!(*(u8 *)(scratch+0x2DF) & 1)) {
            var_a1_2 = 0x1001;
        }
        submitID=0x1B; submitZero2=0; submitZero3=0;
        submitMode=*(u8 *)(scratch+0x2E1);
        WE3_ASM("" : "=r"(submitMode) : "0"(submitMode),"r"(submitID),"r"(submitZero2),"r"(submitZero3) : "$18");
        var_s2 = 0;
        func_8001CEE0(submitID, var_a1_2, submitZero2, submitZero3, 0, lateNine, 0, ({ WE3_ASM_VOL("" : : "r"(submitMode)); submitMode != 5; }));
        func_8001CEE0(0x1C, 0x1006, 0, 0, 0, lateNine, 0, 1);
        submitMode=*(u8 *)(scratch+0x2E1);
        func_8001CEE0(0x1D, 0x1006, 0, 0x50, 0, lateNine, 0, submitMode != 5);
        func_8001CEE0(0x1E, 0x100B, 0, 0, (*(u8 *)(scratch+0x301) * 0x10) - 0x100, 9, 0, 1);
        func_8001CEE0(0x1F, 0x100B, 0, 0x90, (*(u8 *)(scratch+0x302) * 0x10) - 0x100, 9, 0, 1);
        func_8001CEE0(0x20, 0x100C, 0, 0, (*(u8 *)(scratch+0x303) * 0x10) - 0x100, 9, 0, 1);
        func_8001CEE0(0x21, 0x100C, 0, 0x90, (*(u8 *)(scratch+0x304) * 0x10) - 0x100, 9, 0, 1);
        func_8001CEE0(0x22, 0x100D, 0, 0, (negative256=-0x100), lateNine, 0, 1);
        func_8001CEE0(0x23, 0x100E, 0, 0, negative256, lateNine, 0, 1);
        func_8001CEE0(0x24, 0x100F, 0, 0, -4, lateNine, 0, 1);
        temp_a3 = func_8001D004(0x100F);
        do {
            temp_v1_3 = (u8 *)(((var_s2 & 0xFFFF) * 0xC) + (u32)temp_a3);
            WE3_ASM("" : : "r"(temp_v1_3));
            var_s2 += 1;
            M2C_FIELD(temp_v1_3, s16 *, 8) = -0x60;
        } while ((u32) (var_s2 & 0xFFFF) < 4U);
        temp_v1_4=RAW_BYTE(scratch+0x2E2)&0xFF;
        switch(temp_v1_4) {
        case 3: var_s2=0; break;
        case 4: var_s2=3; break;
        default: var_s2=RAW_BYTE_VOL(scratch+0x2E2)&0xFF; break;
        }
        WE3_ASM("" : "=r"(var_s2) : "0"(var_s2));
#if WE3_D82C_PINNED
        { register s32 selectorID WE3_BIND("$4")=0x25;
          register double selectorZeroPair WE3_BIND("$6")=0.0;
          register s32 selectorMinusTwo WE3_BIND("$2")=-2;
          s32 selectorNine=9;
          register u32 selectorOffset WE3_BIND("$3");
          u32 selectorKey;
          u32 selectorRaw;
          register u32 selectorArgument WE3_BIND("$5");
          WE3_ASM("" : "=r"(selectorMinusTwo) : "0"(selectorMinusTwo),"r"(selectorID),"r"(selectorZeroPair),"r"(selectorNine) : "$3");
          selectorOffset=(var_s2&0xFFFF)*2;
          WE3_ASM("" : "=r"(selectorOffset) : "0"(selectorOffset) : "$5");
          SelectorCallExplicitA1(selectorID,selectorZeroPair,selectorMinusTwo,selectorNine,0,
              ({ u32 selectorMode;
                 u32 modeTransport;
                 selectorRaw=*(u8 *)(scratch+0x2DF);
                 selectorMode=*(u8 *)(scratch+0x2E1);
                 WE3_ASM("" : "=r"(modeTransport) : "0"(selectorMode),"r"(selectorRaw));
                 selectorKey=(selectorRaw&1)+0x1010;
                 selectorArgument=selectorOffset+selectorKey;
                 WE3_ASM("" : "=r"(modeTransport) : "0"(modeTransport),"r"(selectorArgument));
                 modeTransport!=5; })); }
#else
        { u32 selectorRaw=*(u8 *)(scratch+0x2DF);
          u32 selectorMode=*(u8 *)(scratch+0x2E1);
          u32 selectorArgument=(var_s2&0xFFFFU)*2U+(selectorRaw&1U)+0x1010U;
          /* Ordinary true-eight-formal API reference. The native producer
             supplies the full byte domain; no Boolean selector bound. */
          func_8001CEE0((u8)0x25,(u16)selectorArgument,0,(s16)0,(s16)-2,
              (u8)9,(u8)0,(s16)(selectorMode!=5U)); }
#endif
        WE3_ASM_VOL("" : "=r"(scratch) : "0"(scratch));
        func_8001CEE0(0x26, 0x1003, 0, 0, 0, 9, 0, 1);
        func_8006FAF4(0x26, 0, (*(u8 *)(scratch+0x2DF) & 1) | 0x10);
        func_8001CEE0(0x27, 0x101B, 0, 0, 0, 9, 0, 1);
        func_8005C49C();
        M2C_FIELD(base, s16 *, 0xAC28) = -0xE4;
        M2C_FIELD(base, s16 *, 0xAC2A) = 0xE4;
        M2C_FIELD(base, s16 *, 0xAC2E) = -0xA4;
        M2C_FIELD(base, s16 *, 0xAC2C) = -0xA4;
        M2C_FIELD(base, s16 *, 0xAC3C) = -0x20;
        M2C_FIELD(base, s16 *, 0xAC34) = -0x20;
        temp_v1_5 = *(s32 *)(scratch+0x32C);
        switch(temp_v1_5) {
        case 0xD3: var_v0_4=0xE0; break;
        case 0x200: var_v0_4=0x2C8; break;
        case 0x400:
            var_v0_4=0x620;
            WE3_ASM_VOL("" : : "r"(var_v0_4));
            break;
        case 0x2C0: var_v0_4=0x400; break;
        case 0x150: var_v0_4=0x1A0; break;
        case 0xC7: var_v0_4=0xC8; break;
        default: goto widthDone;
        }
        M2C_FIELD(base, s16 *, 0xAC32)=var_v0_4;
        M2C_FIELD(base, s16 *, 0xAC30)=var_v0_4;
widthDone:
        if (BYTE_CMP(scratch+0x2E1,5,"$2","$3")) {
            M2C_FIELD(base, u8 *, 0xAC21) = 0;
        }
        temp_a2=RAW_BYTE(scratch+0x2A1)&0xFF;
        if(temp_a2==1) {
            temp_v1_6=*(u8 *)(scratch+0x2AD);
            WE3_ASM("" : "=r"(temp_v1_6) : "0"(temp_v1_6));
            temp_a1=temp_v1_6&0xFF;
            if(temp_a1!=0) {
                temp_a0=RAW_BYTE(scratch+0x29A)&0xFF;
                if(temp_a0==4 || temp_a0==2) {
                    register u32 sideBit WE3_BIND("$2");
                    register u8 *row WE3_BIND("$2");
                    register u32 compared WE3_BIND("$4");
                    register u8 *table WE3_BIND("$3");
                    register u32 tableIndex WE3_BIND("$3");
                    register u32 below WE3_BIND("$2")=temp_a1<12;
                    WE3_ASM("" : "=r"(below) : "0"(below),"r"(temp_a1));
                    if(!below) {
                        sideBit=scratch[0x2DF];
                        D_80123048=temp_v1_6-11;
                        if(sideBit&1) goto locateRow;
                        goto setSide;
foundRow:
                        { register u32 selectedValue WE3_BIND("$2")=var_s2+1;
                        WE3_ASM("" : "=r"(selectedValue) : "0"(selectedValue),"r"(var_s2));
                        D_80123048=selectedValue;
                        }
                        goto submitRow;
                    } else {
                        sideBit=scratch[0x2DF];
                        D_80123048=temp_v1_6;
                        if((sideBit&1)!=temp_a2) goto locateRow;
                    }
setSide:
                    D_80123049=1;
locateRow:
                    row=base+ROW_INDEX(scratch+0x2AD,var_s2)*1000;
                    tableIndex=row[0x398];
                    compared=row[0x392];
                    { register u32 tableBase WE3_BIND("$2")=tableIndex*22+(u32)base;
                    WE3_ASM("" : "=r"(tableBase) : "0"(tableBase),"r"(compared));
                    table=(u8 *)(tableBase+0x8E9C);
                    }
                    WE3_ASM("" : "=r"(table),"=r"(var_s2) : "0"(table),"1"(var_s2),"r"(compared));
lookupRow:
                    var_v0_5=(u16)var_s2;
                    if(table[var_v0_5]==compared) goto foundRow;
                    var_s2++;
                    if(OBS_HALF(var_s2)<11) goto lookupRow;
submitRow:
                    *(u16 *)(D_80123020+D_80123049*18)=D_80123048-1;
                    func_8006FA84(7,1);
                }
            }
        }
        if ((*(u8 *)(scratch+0x2A0) == 0) || (BYTE_CMP_PRE(scratch+0x2E1,5,"$2","$3"))) {
            WE3_ASM("" : : : "$4");
            func_8006FA84(0x24, 0);
            var_s2 = 0;
        } else {
            WE3_ASM("" : : : "$4");
            func_80121A2C(0);
            func_80121A2C(1);
            var_s2 = 0;
        }
        tint=0x5B;
        WE3_ASM("" : "=r"(var_s2) : "0"(var_s2),"r"(tint));
        var_s0 = var_s2 & 0xFF;
        do {
            func_80120A58(var_s0);
            func_80120698(var_s0);
            func_80121670(var_s0);
            temp_a0=scratch[0x2E0];
            temp_a1=var_s0;
            func_801211E8((var_s2 ^ temp_a0)&0xFF,temp_a1);
            func_8012059C(var_s0);
            temp_s1 = var_s2 & 0xFFFF;
            func_8012199C(var_s0, *(u8 *)(D_80123020 + (temp_s1 * 0x12)));
            temp_v0_2 = func_8001D004(temp_s1 + 0x6A);
            M2C_FIELD(temp_v0_2, u8 *, 0xA) = tint;
            M2C_FIELD(temp_v0_2, u8 *, 0x16) = 0xA;
            func_8012051C(var_s0, 0, 0x5E);
            func_8012051C(var_s0, 1, 0x5E);
            temp_a3_2 = func_8001D004(0x1004);
            if ((BYTE_CMP(scratch+0x2E1,5,"$3","$2")) && (temp_s1 != 0)) {
                M2C_FIELD(((temp_s1 * 0xC) + temp_a3_2), u8 *, 0xA) = tint;
            } else {
                M2C_FIELD((((var_s2 & 0xFFFF) * 0xC) + temp_a3_2), u8 *, 0xA) = 0x35;
            }
            temp_s0 = var_s2 & 0xFFFF;
            {
                register u32 triple WE3_BIND("$3")=temp_s0*3;
                register u32 firstValue WE3_BIND("$2");
                register u32 selected WE3_BIND("$2");
                temp_a0_2=base+temp_s0;
                WE3_ASM("" : "=r"(temp_a0_2) : "0"(temp_a0_2),"r"(triple));
                temp_a0_2+=0xABDC;
                WE3_ASM("" : "=r"(temp_a0_2) : "0"(temp_a0_2));
                selected=*temp_a0_2;
                temp_s1_2=triple*4;
                firstValue=D_80122340[selected*4];
                temp_a1_2=(u8 *)(temp_s1_2+(u32)temp_a3_2);
                M2C_FIELD(temp_a1_2,u8 *,1)=firstValue;
            }
            M2C_FIELD(temp_a1_2, u8 *, 3) = (u8) *(D_80122341 + (*temp_a0_2 * 4));
            M2C_FIELD(temp_a1_2, u8 *, 4) = (u8) *(D_80122342 + (*temp_a0_2 * 4));
            M2C_FIELD(temp_a1_2, s16 *, 6) = (s16) (*(D_80122343 + (*temp_a0_2 * 4)) + 0xFFC0 + (temp_s0 * 0x4E));
            temp_a3_3 = func_8001D004(0x1005);
            if ((BYTE_CMP(scratch+0x2E1,5,"$3","$2")) && (temp_s0 != 0)) {
                M2C_FIELD((u8 *)(temp_s1_2 + (u32)temp_a3_3), u8 *, 0xA) = tint;
            } else {
                M2C_FIELD((((var_s2 & 0xFFFF) * 0xC) + temp_a3_3), u8 *, 0xA) = 0x35;
            }
            temp_a0_3 = var_s2 & 0xFFFF;
            WE3_ASM("" : "=r"(temp_a0_3) : "0"(temp_a0_3));
            if (M2C_FIELD((temp_a0_3 + scratch), u8 *, 0x307) != 0) {
                var_v1 = (u8 *)((temp_a0_3 * 0xC) + (u32)temp_a3_3);
                M2C_FIELD(var_v1, u8 *, 1) = 0x30;
                M2C_FIELD(var_v1, u8 *, 3) = 0x80;
                M2C_FIELD(var_v1, u8 *, 4) = 0x20;
                WE3_ASM("" : "=r"(temp_a0_3) : "0"(temp_a0_3),"r"(var_v1) : "memory");
                var_v0_6 = (temp_a0_3 * 0x4E) - 0x3C;
            } else {
                var_v1 = (u8 *)((temp_a0_3 * 0xC) + (u32)temp_a3_3);
                M2C_FIELD(var_v1, u8 *, 1) = 0x20;
                M2C_FIELD(var_v1, u8 *, 3) = 0xE0;
                M2C_FIELD(var_v1, u8 *, 4) = 0x80;
                WE3_ASM("" : "=r"(temp_a0_3) : "0"(temp_a0_3),"r"(var_v1) : "memory");
                var_v0_6 = (temp_a0_3 * 0x4E) - 0x37;
            }
            M2C_FIELD(var_v1, s16 *, 6) = var_v0_6;
            var_s2 += 1;
            var_s0 = var_s2 & 0xFF;
        } while ((u32) (var_s2 & 0xFFFF) < 2U);
        temp_v1_7 = RAW_BYTE(scratch+0x2E2) & 0xFF;
        switch (temp_v1_7) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
        case 2:                                     /* switch 2 */
        case 3:                                     /* switch 2 */
            func_8012153C(1);
            break;
        case 1:                                     /* switch 2 */
            func_8006FA84(0x11, 1);
            func_8006FA84(0x1B, 1);
            if (BYTE_CMP(scratch+0x2A1,1,"$2","$3")) {
                temp_a0_4 = D_800FF740 == 0;
                *(u16 *)(D_80123030 + (-temp_a0_4 & 0x12)) = 1;
                func_8012153C(temp_a0_4);
            }
            break;
        case 4:                                     /* switch 2 */
            M2C_FIELD(func_8001D004(0x6B), u8 *, 0x16) = 0x5B;
            M2C_FIELD(func_8001D004(0x6A), u8 *, 0x16) = 0x5B;
            func_8006FA84(0x10, 0);
            func_8006FA84(0x1C, 0);
            func_8006FA84(0x1D, 0);
            *(u16 *)(scratch+0x294) = 0U;
            break;
        }
        var_v0_2 = M2C_FIELD(base, u8 *, 0xABD9) + 1;
        D_80123011 = 0;
        D_8010C1D0 = 0;
        goto block_136;
    }
state2:
        if (func_8004FB68(0) != 0) {
            temp_v1_8 = *(u8 *)(scratch+0x2E2);
            switch (temp_v1_8) {                    /* switch 3 */
            case 4:                                 /* switch 3 */
                if ((func_800174E0(0, 0, 0x800) != 0) || (func_800174E0(0, 0, 0x20) != 0)) {
                    func_800AB620(0x528);
                    M2C_FIELD(base, u8 *, 0xABD9) = (u8) (M2C_FIELD(base, u8 *, 0xABD9) + 1);
                }
                temp_v1_9 = *(u16 *)(scratch+0x294);
                if(temp_v1_9<0xC1U) {
                    *(u16 *)(scratch+0x294)=temp_v1_9+1;
                    break;
                }
                goto block_89;
            case 0:
            case 2:
            case 3:
                if(func_8011ECE4(0)&0xFF) {
block_89:
                    M2C_FIELD(base,u8 *,0xABD9)+=1;
                }
                break;
            case 1:                                 /* switch 3 */
                {
                register u32 confirmedOne WE3_BIND("$19");
                register u32 var_s1 WE3_BIND("$17");
                register u32 temp_s0_2 WE3_BIND("$16");
                register u32 temp_s0_3 WE3_BIND("$16");
                var_s2 = 0;
                confirmedOne=1;
                WE3_ASM("" : "=r"(var_s2) : "0"(var_s2),"r"(confirmedOne));
                var_s1 = var_s2 & 0xFFFF;
loop_91:
                temp_v0_3 = (var_s1 * 0x12) + D_80123020;
                { register u32 ready WE3_BIND("$3")=M2C_FIELD(temp_v0_3,u16 *,0x10);
                D_80123044 = temp_v0_3;
                if (ready == 0) {
                    temp_s0_2 = var_s2 & 0xFF;
                    temp_v1_10 = func_8011ECE4(temp_s0_2) & 0xFF;
                    WE3_ASM("" : "=r"(var_s1) : "0"(var_s1));
                    if(temp_v1_10==confirmedOne) goto choiceOne;
                    if(temp_v1_10==2) goto choiceTwo;
                    goto nextSide;
choiceOne:
                    if(*(u16 *)(D_80123030+(-OPAQUE_BOOL(var_s1==0)&0x12))) goto block_98;
                    goto block_99;
choiceTwo:
                    if(*(u16 *)(D_80123030+(-OPAQUE_BOOL(var_s1==0)&0x12))) goto block_98;
                    goto block_99;
block_98:
                    M2C_FIELD(base,u8 *,0xABD9)+=1;
                    goto nextSide;
block_99:
                    M2C_FIELD(D_80123044,s16 *,0x10)=confirmedOne;
                    func_8012153C(temp_s0_2);
nextSide:
                    var_s2+=1;
                    goto block_107;
                }
                if (func_800174E0(var_s1, 0, 0x40) != 0) {
                    M2C_FIELD(D_80123044, s16 *, 0x10) = 0;
                    temp_a3_4 = func_8001D004(var_s1 + 0x6A);
                    if (M2C_FIELD(D_80123044, u16 *, 0xC) != 0) {
                        M2C_FIELD(temp_a3_4, u8 *, 0xA) = 0xA;
                    }
                    if (M2C_FIELD(D_80123044, u16 *, 0xE) != 0x15) {
                        M2C_FIELD(temp_a3_4, u8 *, 0x16) = 0xA;
                    }
                    func_8006FA84(var_s1 + 0x10, 1);
                    func_8006FA84((*(u8 *)(scratch+0x2E0) ^ var_s1) + 0x1C, 1);
                    temp_s0_3 = var_s1 + 3;
                    func_8006FA84(temp_s0_3, 1);
                    { register u32 sound WE3_BIND("$4");
                    void *returned=func_8001D004(var_s1 + 0x1018);
                    sound=0x529;
                    WE3_ASM("" : "=r"(temp_s0_3) : "0"(temp_s0_3),"r"(sound));
                    temp_v1_11 = base+(temp_s0_3 * 0x28);
                    M2C_FIELD(temp_v1_11, void **, 0x5DCC) = returned;
                    M2C_FIELD(temp_v1_11, s16 *, 0x5DD0) = 0;
                    func_800AB620(sound);
                    }
                } else {
                    var_s2 += 1;
block_107:
                    { u32 more=OBS_HALF(var_s2)<2;
                    var_s1=var_s2&0xFFFF;
                    if (!more) {

                    } else {
                        goto loop_91;
                    }
                    }
                }
                }
                }
                break;
            }
            if (*(s32 *)(scratch+0x290) == ((*(s32 *)(scratch+0x290) / 5) * 5)) {
                {
                    register u32 capturedCount WE3_BIND("$3")=D_8010C1D0;
                    register u32 updatedCount WE3_BIND("$2");
                    if(capturedCount<11) {
                        updatedCount=capturedCount+1;
                        D_8010C1D0=updatedCount;
                        WE3_ASM("" : : "r"(capturedCount) : "memory");
                        var_s2=0;
                    } else {
                        updatedCount=0;
                        WE3_ASM("" : "=r"(updatedCount) : "0"(updatedCount));
                        D_8010C1D0=updatedCount;
                        WE3_ASM("" : : "r"(updatedCount) : "memory");
                        var_s2=0;
                    }
                }
                WE3_ASM("" : "=r"(var_s2) : "0"(var_s2));
                var_a0 = var_s2 & 0xFFFF;
                do {
                    register u32 var_s0_2 WE3_BIND("$16");
                    temp_v0_4 = (var_a0 * 0x12) + D_80123020;
                    var_s0_2 = M2C_FIELD(temp_v0_4, u16 *, 0xC);
                    D_80123044 = temp_v0_4;
                    var_a3 = var_s0_2 & 0xFFFF;
                    if ((u16) M2C_FIELD(temp_v0_4, u16 *, 0xE) >= var_a3) {
                        register u32 submittedSide WE3_BIND("$17")=var_a0;
                        var_a0_2 = submittedSide + 0x16;
                        do {
                            func_8006FB90(var_a0_2, var_a3 - M2C_FIELD(D_80123044, u16 *, 0xC), *(D_800CA300 + D_8010C1D0) * 0x10);
                            {
                                register u8 *current WE3_BIND("$2")=D_80123044;
                                WE3_ASM("" : "=r"(var_s0_2) : "0"(var_s0_2),"r"(current));
                                var_s0_2++;
                                var_a0_2=submittedSide+0x16;
                                if((u32)M2C_FIELD(current,u16 *,0xE)<(var_a3=(u16)var_s0_2)) break;
                            }
                        } while(1);
                    }
                    var_s2 += 1;
                    { u32 more=OBS_HALF(var_s2)<2;
                    var_a0=var_s2&0xFFFF;
                    if(!more) break;
                    }
                } while (1);
                if (!BYTE_CMP(scratch+0x2E2,4,"$2","$3")) {
                    var_a3 = (u32)M2C_FIELD(base, u8 **, 0x6394);
                    var_v1_2 = 0xC;
                    if (!(D_8010C1D0 & 3)) {
                        var_v1_2 = 0x5B;
                    }
                    M2C_FIELD(var_a3, u8 *, 0xA) = var_v1_2;
                    if (BYTE_CMP(scratch+0x2E2,1,"$2","$3")) {
                        var_v1_3 = 0xC;
                        if (!(D_8010C1D0 & 3)) {
                            var_v1_3 = 0x5B;
                        }
                        M2C_FIELD(var_a3, u8 *, 0x16) = var_v1_3;
                    }
                }
                func_8006FB90(7, 0, (((D_8010C1D0 % 3) & 0xFF) * 0x10) + 0x28);
                return;
            }
        }
        return;
state3:
        if (func_8004FBC4(0) != 0) {
            D_8010A369 = 0;
            D_8010A368 = 0;
            *(u8 *)(scratch+0x1EC) = (u8) D_80123010;
            func_8004FD14(1);
            func_8006FEA8();
            if (*(u8 *)(scratch+0x2A1) == var_s2) {
                func_8006FF48(0xC);
            }
            if (D_80123048 != 0) {
                var_s2 = 0;
                func_800729CC();
                {
                    register u32 oldRaw WE3_BIND("$2")=scratch[0x2AD];
                    register u32 oldSlot WE3_BIND("$16");
                    register u32 oldArgument WE3_BIND("$4");
                    register u8 *rowBase WE3_BIND("$2");
                    WE3_ASM("" : "=r"(oldRaw) : "0"(oldRaw));
                    oldArgument=oldRaw;
                    WE3_ASM("" : "=r"(oldRaw) : "0"(oldRaw),"r"(oldArgument));
                    oldSlot=(u8)oldRaw;
                    rowBase=base+(func_8005CE14(oldArgument)%24)*1000;
                    var_a1_3=rowBase+0x38D;
loop_131:
                {
                    register u32 lookupSide WE3_BIND("$3")=M2C_FIELD(var_a1_3,u8 *,0xB);
                    register u32 selected WE3_BIND("$4")=D_80123048;
                    register u8 *lookup WE3_BIND("$2")=(u8 *)(lookupSide*22+(u32)base);
                    WE3_ASM("" : "=r"(lookup) : "0"(lookup),"r"(selected));
                    lookup+=0x8E9C;
                    WE3_ASM("" : "=r"(lookup) : "0"(lookup));
                    lookup+=selected;
                    if(M2C_FIELD(var_a1_3,u8 *,5)==lookup[-1]) {
                    temp_v0_6 = M2C_FIELD(var_a1_3, u8 *, 0);
                    *(u8 *)(scratch+0x2AD) = temp_v0_6;
                    if (temp_v0_6 != oldSlot) {
                        func_80120314();
                    }
                } else {
                    var_s2 += 1;
                    var_a1_3 += 0x3E8;
                    if ((u32) (var_s2 & 0xFFFF) < 0xBU) {
                        goto loop_131;
                    }
                }
                }
                }
            }
            func_80072A2C();
            var_v0_2 = 1;
            M2C_FIELD(base, u8 *, 0xABD8) = 0;
            goto block_136;
        }
        return;
block_136:
    M2C_FIELD(base, u8 *, 0xABD9) = var_v0_2;
}
