#include "common.h"
/* Pinned PS1 compiler aids are disabled in the ordinary host/reference view. */
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2
#define WE3_REG(R) __asm__(R)
#define WE3_AID(ARGS...) __asm__(ARGS)
#else
#define WE3_REG(R)
#define WE3_AID(ARGS...) ((void)0)
#endif
#define RECORD_PTR(COUNTER,BUFFER) ({ \
    register u32 recordOffset WE3_REG("$3")=((COUNTER)&0xFFU)*12U; \
    WE3_AID("" : "=r"(recordOffset) : "0"(recordOffset)); \
    recordOffset+=(u32)(BUFFER); \
    (u8*)recordOffset; \
})
#define SIDE_OFFSET() ({register u32 sideOffset WE3_REG("$2")=(u32)var_s4*8U;WE3_AID("" : "=r"(sideOffset) : "0"(sideOffset));sideOffset;})
#define SIDE_WORD(O) ({ \
    register u32 sideOffset WE3_REG("$2")=SIDE_OFFSET(); \
    register u8 *sideAddress WE3_REG("$2"); \
    sideAddress=(u8*)((u32)scratch+sideOffset); \
    WE3_AID("" : "=r"(sideAddress) : "0"(sideAddress)); \
    F(sideAddress,u16*,O); \
})
#define SIDE_SAMPLE(O) ({register u32 sideButtons WE3_REG("$2")=SIDE_WORD(O);WE3_AID("" : "=r"(var_s4) : "0"(var_s4));sideButtons;})
#define SIGNED_HALF(O,R) ({ \
    register s32 rawHalf WE3_REG(R)=F(scratch,u16*,O); \
    WE3_AID("" : "=r"(rawHalf) : "0"(rawHalf)); \
    rawHalf=(s16)rawHalf; \
    WE3_AID("" : "=r"(rawHalf) : "0"(rawHalf)); \
    rawHalf; \
})
#define CLOCK_EQ_REF(REF) ({ \
    register s32 rawClock WE3_REG("$2")=F(scratch,u16*,0x288); \
    register u32 referenceClock WE3_REG("$3")=(REF); \
    WE3_AID("" : "=r"(rawClock) : "0"(rawClock), "r"(referenceClock)); \
    (s32)(s16)rawClock==(s32)referenceClock; \
})
#define BYTE_ROW_ADDRESS(T) ({ \
    register s32 byteRow WE3_REG("$3")=F(scratch,u16*,0x288); \
    WE3_AID(""); \
    byteTable=(T); \
    WE3_AID("" : "=r"(byteRow) : "0"(byteRow), "r"(byteTable)); \
    byteRow=(s16)byteRow; \
    WE3_AID("" : "=r"(byteRow) : "0"(byteRow)); \
    (u8*)((u32)byteRow*22U+(u32)byteTable+(u32)var_s1); \
})
#define BYTE_ROW_CAPTURE(T,ARG,O) ({ \
    register s32 byteRow WE3_REG("$3")=F(scratch,u16*,0x288); \
    ARG=F(base,u8*,O); \
    byteTable=(T); \
    WE3_AID("" : "=r"(byteRow) : "0"(byteRow), "r"(byteTable), "r"(ARG)); \
    byteRow=(s16)byteRow; \
    WE3_AID("" : "=r"(byteRow) : "0"(byteRow)); \
    (u8*)((u32)byteRow*22U+(u32)byteTable+(u32)var_s1); \
})
#define NATIVE_BYTE_EQ(OFFSET,VALUE) ({ \
    register s32 byteValue WE3_REG("$2"); \
    register s32 compareValue WE3_REG("$3")=(VALUE); \
    byteValue=F(scratch,u8*,OFFSET); \
    WE3_AID("" : "=r"(byteValue) : "0"(byteValue)); \
    byteValue &= 0xFF; \
    WE3_AID("" : "=r"(byteValue) : "0"(byteValue), "r"(compareValue)); \
    byteValue==compareValue; \
})
#define F(P,T,O) (*(T)((u8 *)(P)+(O)))
/* Matching-only packed8 exception: ISO C does not define partial-overlap
* aggregate assignment. The pinned PS1 code must read both complete source
* words before either store. The host branch snapshots exactly eight bytes
* before any store, for arbitrary overlap and alignment. */
struct NativeCopyPair {
    u32 first;
    u32 second;
} __attribute__((packed));
extern void func_800171DC(void),func_80051810(void),func_80089C08(u8*),func_800AB620(s32);
extern u8 *func_8001D004(u32);
extern void func_800477A0(u8*,u8),func_8005BA30(u8*,u32,u32),func_800882D8(u32),func_800989C8(s16*,u8);
/* 525A4 has a separately audited opaque native call-context obligation.
* Whole-function equality preserves that context; no parameters are invented. */
extern s32 func_8004FB68(u32),func_800525A4(void);
extern u8 D_800E6D68,D_800E6D69,D_800EF9C8,D_800FB5A8,D_8010556D,D_8010A323;
extern u16 D_800F0EE0,D_8010C2A0;
extern u8 D_800EF9D0[];
extern u8 D_800F0450[];
extern u8 D_800F20B8[];
extern u8 D_800F2B10[];
extern u8 D_800FB5D0[];
extern u8 D_800FB6C0[];
extern u8 D_800FCB60[];
extern u8 D_800FCC50[];
extern u8 D_800FE0F0[];
extern u8 D_800FE1E0[];
extern u8 D_800FF748[];
extern u8 D_800E7DF8[];
/* Full initialized unsigned product, projected from actual HI only.
* Complete-domain identities and ordinary references:012-reciprocal-proof.json.
* The template emits no opcode; x supplies the complete LO/HI input pair. */
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define UREM(N,D,M,S) ({ \
    register u32 numerator WE3_REG("$3")=(N); \
    register u32 magic WE3_REG("$2"); \
    unsigned long long product; \
    u32 hardwareHigh; \
    register u32 high WE3_REG("$8"); \
    register u32 quotient WE3_REG("$4"); \
    WE3_AID("" : "=r"(numerator) : "0"(numerator)); \
    magic=(M); \
    product=(unsigned long long)numerator*magic; \
    WE3_AID("" : "=h"(hardwareHigh) : "x"(product)); \
    high=hardwareHigh; \
    WE3_AID("" : : "r"(high)); \
    quotient=high>>(S); \
    WE3_AID("" : : "r"(quotient)); \
    numerator-quotient*(D); \
})
#else
#define UREM(N,D,M,S) ((u32)(N)%(D))
#endif
/* Complete signed120 reciprocal, full initialized signed product. */
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define SREM120_PREPARED(N,NR,QR,MAGIC) ({ \
    register s32 signedNumerator __asm__(NR)=(N); \
    signed long long signedProduct; \
    s32 signedHardwareHigh; \
    register s32 signedHigh WE3_REG("$8"); \
    register s32 signedQuotient __asm__(QR); \
    register s32 signedSign WE3_REG("$2"); \
    WE3_AID("" : "=r"(signedNumerator) : "0"(signedNumerator)); \
    signedProduct=(signed long long)signedNumerator*(MAGIC); \
    signedSign=signedNumerator>>31; \
    WE3_AID("" : "=h"(signedHardwareHigh) : "x"(signedProduct), "r"(signedSign)); \
    signedHigh=signedHardwareHigh; \
    WE3_AID("" : : "r"(signedHigh)); \
    signedQuotient=((signedHigh+signedNumerator)>>6)-signedSign; \
    WE3_AID("" : : "r"(signedQuotient)); \
    signedNumerator-=signedQuotient*120; \
    WE3_AID("" : : "r"(signedNumerator)); \
    signedNumerator; \
})
#define SREM120(N,NR,MR,QR) ({register s32 preparedMagic __asm__(MR)=-2004318071;SREM120_PREPARED(N,NR,QR,preparedMagic);})
#define SREM120_LOADED(N,NR,QR,MAGIC,RAW,SIGNED) ({ \
    register s32 signedNumerator __asm__(NR)=(N); \
    signed long long signedProduct; \
    s32 signedHardwareHigh; \
    register s32 signedHigh WE3_REG("$8"); \
    register s32 signedQuotient __asm__(QR); \
    register s32 signedSign WE3_REG("$2"); \
    WE3_AID("" : "=r"(signedNumerator) : "0"(signedNumerator)); \
    signedProduct=(signed long long)signedNumerator*(MAGIC); \
    RAW=F(scratch,u16*,0x288); \
    WE3_AID("" : "=r"(RAW) : "0"(RAW)); \
    SIGNED=(s16)(RAW); \
    signedSign=signedNumerator>>31; \
    WE3_AID("" : "=h"(signedHardwareHigh) : "x"(signedProduct), "r"(signedSign), "r"(SIGNED)); \
    signedHigh=signedHardwareHigh; \
    WE3_AID("" : : "r"(signedHigh)); \
    signedQuotient=((signedHigh+signedNumerator)>>6)-signedSign; \
    WE3_AID("" : : "r"(signedQuotient)); \
    signedNumerator-=signedQuotient*120; \
    WE3_AID("" : : "r"(signedNumerator)); \
    signedNumerator; \
})
#define SREM120_NEW_SAMPLE(N,NR,MR,QR,RAW,SIGNED) ({ \
    register s32 preparedMagic __asm__(MR)=-2004318071; \
    SREM120_LOADED(N,NR,QR,preparedMagic,RAW,SIGNED); \
})
#else
#define SREM120(N,NR,MR,QR) ((s32)(N)%120)
#define SREM120_PREPARED(N,NR,QR,MAGIC) ((s32)(N)%120)
#define SREM120_LOADED(N,NR,QR,MAGIC,RAW,SIGNED) (RAW=F(scratch,u16*,0x288),SIGNED=(s16)(RAW),(s32)(N)%120)
#define SREM120_NEW_SAMPLE(N,NR,MR,QR,RAW,SIGNED) SREM120_LOADED(N,NR,QR,0,RAW,SIGNED)
#endif
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define CLOCK_FORWARD(UPDATE) ({ \
    register u32 bits WE3_REG("$2")=F(scratch,u16*,0x288); \
    register s32 magic WE3_REG("$3")=-2004318071; \
    register s32 n WE3_REG("$4"); \
    signed long long product; \
    s32 hardwareHigh; \
    register s32 high WE3_REG("$8"); \
    register s32 sign WE3_REG("$2"); \
    register s32 q WE3_REG("$3"); \
    bits=(bits+1U)<<16; \
    WE3_AID("" : "=r"(bits) : "0"(bits)); \
    n=(s32)bits>>16; \
    product=(signed long long)n*magic; \
    if(UPDATE){ \
        register u32 timeout WE3_REG("$3"); \
        D_800E6D68=0; \
        timeout=0xF0; \
        sign=(s32)bits>>31; \
        WE3_AID("" : : "r"(timeout)); \
        D_800FB5A8=timeout; \
        WE3_AID(""); \
    } else{ \
        sign=(s32)bits>>31; \
    } \
    WE3_AID("" : "=h"(hardwareHigh) : "x"(product), "r"(sign)); \
    high=hardwareHigh; \
    WE3_AID("" : : "r"(high)); \
    q=((high+n)>>6)-sign; \
    WE3_AID("" : : "r"(q)); \
    n-=q*120; \
    WE3_AID("" : : "r"(n)); \
    n; \
})
#else
#define CLOCK_FORWARD(UPDATE) ({s32 n=(s16)(u16)(F(scratch,u16*,0x288)+1U);if(UPDATE){D_800E6D68=0;D_800FB5A8=0xF0;}n%120;})
#endif
#define CLOCK_FORWARD_CHECK() ({ \
    register u32 reloadedClock WE3_REG("$2"); \
    register u32 timeout WE3_REG("$3"); \
    WE3_AID(""); \
    reloadedClock=F(scratch,u16*,0x288); \
    WE3_AID(""); \
    timeout=0xF0; \
    WE3_AID("" : : "r"(timeout)); \
    D_800FB5A8=timeout; \
    (s16)reloadedClock!=D_8010C2A0; \
})
#define CLOCK_MARK_RUNNING() do { \
    register u32 timeout WE3_REG("$3"); \
    D_800E6D68=0; \
    timeout=0xF0; \
    WE3_AID("" : : "r"(timeout)); \
    D_800FB5A8=timeout; \
} while(0)
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define UREM_TIMEOUT_BYTE(DELTA,D,M,S) ({ \
    register u32 numerator WE3_REG("$3"); \
    register u32 magic WE3_REG("$2"); \
    unsigned long long product; \
    register u32 timeout WE3_REG("$2"); \
    u32 hardwareHigh; \
    register u32 high WE3_REG("$8"); \
    register u32 quotient WE3_REG("$4"); \
    WE3_AID(""); \
    numerator=F(scratch,u8*,0x2AE); \
    WE3_AID("" : "=r"(numerator) : "0"(numerator)); \
    magic=(M); \
    numerator=(u8)(numerator+(DELTA)); \
    product=(unsigned long long)numerator*magic; \
    timeout=0xF0; \
    D_800FB5A8=timeout; \
    WE3_AID(""); \
    WE3_AID("" : "=h"(hardwareHigh) : "x"(product), "r"(timeout)); \
    high=hardwareHigh; \
    WE3_AID("" : : "r"(high)); \
    quotient=high>>(S); \
    WE3_AID("" : : "r"(quotient)); \
    numerator-quotient*(D); \
})
#else
#define UREM_TIMEOUT_BYTE(DELTA,D,M,S) ({u32 n=(u8)(F(scratch,u8*,0x2AE)+(DELTA));D_800FB5A8=0xF0;n%(D);})
#endif
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
#define NEXT_MODE_BYTE() ({ \
    register u32 numerator WE3_REG("$3"); \
    register u32 magic WE3_REG("$2"); \
    unsigned long long product; \
    u32 hardwareHigh; \
    register u32 high WE3_REG("$8"); \
    register u32 quotient WE3_REG("$4"); \
    WE3_AID(""); \
    numerator=F(scratch,u8*,0x2F2); \
    WE3_AID(""); \
    magic=0xAAAA0000U; \
    WE3_AID("" : "=r"(magic) : "0"(magic), "r"(numerator)); \
    magic|=0xAAABU; \
    numerator+=1U; \
    numerator&=0xFFU; \
    product=(unsigned long long)numerator*magic; \
    WE3_AID("" : "=h"(hardwareHigh) : "x"(product)); \
    high=hardwareHigh; \
    WE3_AID("" : : "r"(high)); \
    quotient=high>>1; \
    WE3_AID("" : : "r"(quotient)); \
    numerator-quotient*3U; \
})
#else
#define NEXT_MODE_BYTE() ((u32)(u8)(F(scratch,u8*,0x2F2)+1U)%3U)
#endif
/* The actual input is a sign-extended native halfword, including -32768.
* Keep its magnitude in a full word. The negative-path identity preserves
* the initialized copy and emits no instruction; it reads no incoming GPR. */
static __inline__ s32 magnitude_of_halfword(s32 value) {
    register s32 testedValue WE3_REG("$4")=value;
    if(testedValue>=0)return testedValue;
    {
        register s32 negativeValue WE3_REG("$2")=testedValue;
        WE3_AID("" : "=r"(negativeValue) : "0"(negativeValue));
        return -negativeValue;
    }
}
void func_80088460(void) {
    s32 initialFlags = *(s32 *)0x1F800290;
    register u8 *base WE3_REG("$16");
    register u8 *scratch WE3_REG("$18");
    register u8 *tableX WE3_REG("$23");
    register u8 *tableY WE3_REG("$22");
    register u8 *tableZ WE3_REG("$21");
    register u8 *byteTable WE3_REG("$4");
    register s16 *setupBall WE3_REG("$4");
    register u32 setupReset WE3_REG("$5");
    register u32 ballSelector WE3_REG("$5");
    register s32 coordinateWord WE3_REG("$2");
    register u32 comparisonMask WE3_REG("$4");
    register u32 sampledButtons WE3_REG("$2");
    register u32 modeToggleButtons WE3_REG("$2");
    register s32 temp_a0_3 WE3_REG("$4");
    s16 temp_v0_5;
    register s32 temp_v1_11 WE3_REG("$3");
    register s32 temp_v1_4 WE3_REG("$3");
    register s32 temp_v1_6 WE3_REG("$3");
    register s32 temp_v1_9 WE3_REG("$3");
    register s32 var_a0_6 WE3_REG("$4");
    register s32 referenceRemainder WE3_REG("$4");
    register s32 comparisonClock WE3_REG("$5");
    u32 actorWordArg,actorByteArg;
    signed long long clockProduct;
    register u32 clockBits WE3_REG("$2");
    register s32 clockMagic7 WE3_REG("$7");
    register s32 var_v0_11 WE3_REG("$2");
    register s32 var_v0_13 WE3_REG("$2");
    register s32 var_v0_14 WE3_REG("$2");
    register s32 var_v0_15 WE3_REG("$2");
    register s32 temp_a0 WE3_REG("$4");
    register u32 coordinateAddress WE3_REG("$2");
    register u8 *temp_a1 WE3_REG("$5");
    register u8 *temp_a1_2 WE3_REG("$5");
    register u8 *temp_a1_3 WE3_REG("$5");
    register u8 *temp_a1_4 WE3_REG("$5");
    register s32 temp_v0_2 WE3_REG("$2");
    register s32 temp_v0_4 WE3_REG("$2");
    s32 temp_v1;
    register s32 temp_v1_3 WE3_REG("$3");
    register s32 var_a0 WE3_REG("$4");
    register s32 var_a0_2 WE3_REG("$4");
    register s32 var_a0_3 WE3_REG("$4");
    register s32 var_a0_4 WE3_REG("$4");
    register s32 var_a0_5 WE3_REG("$4");
    register s32 var_a0_7 WE3_REG("$4");
    s32 var_hi;
    register s32 var_s1 WE3_REG("$17");
    register s32 var_s4 WE3_REG("$20");
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_12;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    register s32 var_v1_2 WE3_REG("$3");
    register s32 var_v1_3 WE3_REG("$3");
    register s32 var_v1_4 WE3_REG("$3");
    register s32 var_v1 WE3_REG("$3");
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_v1_13;
    u16 temp_v1_14;
    u16 temp_v1_16;
    u16 var_v0_3;
    u16 var_v0_5;
    register u8 *temp_v1_2 WE3_REG("$3");
    register u8 *var_s3 WE3_REG("$19");
    u8 temp_v1_8;
    register u8 *temp_a0_2 WE3_REG("$4");
    register u8 *positiveSideAddress WE3_REG("$2");
    register u8 *temp_a1_5 WE3_REG("$5");
    register u8 *temp_v1_10 WE3_REG("$3");
    register u8 *temp_v1_12 WE3_REG("$3");
    register u8 *temp_v1_15 WE3_REG("$3");
    register u8 *temp_v1_5 WE3_REG("$3");
    register u8 *temp_v1_7 WE3_REG("$3");
    WE3_AID("" : : "r"(initialFlags));
    var_v1 = 0x3B;
    WE3_AID("" : "=r"(var_v1) : "0"(var_v1), "r"(initialFlags));
    base = D_800FF748;
    scratch = (u8 *)0x1F800000;
    if ((initialFlags >> 3) & 1) {
        var_v1 = 0x5B;
    }
    D_8010556D = var_v1;
    WE3_AID("" : "=r"(base) : "0"(base));
    var_s4 = 0;
    if (F(scratch, u8 *, 0x2e2) == 1) {
        register u32 selectedModel WE3_REG("$3");
        register u32 referenceModel WE3_REG("$2");
        register u32 selectedOffset WE3_REG("$2");
        selectedOffset = (UREM(F(scratch, u8 *, 0x2ad),24U,0xAAAAAAABU,4) & 0xFFU) * 1000U;
        WE3_AID("" : "=r"(selectedOffset) : "0"(selectedOffset));
        var_s3 = (u8 *)(selectedOffset + (u32)base);
        selectedModel = F(var_s3, u8 *, 0x398);
        WE3_AID("" : "=r"(selectedModel) : "0"(selectedModel));
        referenceModel = D_8010A323;
        var_s4 = selectedModel ^ referenceModel;
    }
    func_8004FB68(0);
    WE3_AID("" : "=r"(scratch) : "0"(scratch));
    setupBall = F(scratch,s16**,0x2F4);
    setupReset = 1;
    WE3_AID("" : "=r"(setupBall) : "0"(setupBall), "r"(setupReset));
    var_s3 = (u8 *)((u32)base + 0x3E8U);
    var_s1 = 0;
    WE3_AID("" : "=r"(var_s1) : "0"(var_s1));
    tableX = D_800FB6C0;
    tableY = D_800FCC50;
    tableZ = D_800FE1E0;
    func_800989C8(setupBall, setupReset);
    base = (u8 *)((u32)base + 0x795U);
    do {
        temp_a0 = var_s1 * 2;
        if (*var_s3 != 0) {
            coordinateAddress = SIGNED_HALF(0x288,"$3") * 0x2C + (u32)tableX;
            WE3_AID("" : "=r"(coordinateAddress) : "0"(coordinateAddress));
            F(base, u16 *, -0x3AB) = *(u16 *)(temp_a0 + coordinateAddress);
            coordinateAddress = SIGNED_HALF(0x288,"$3") * 0x2C + (u32)tableY;
            WE3_AID("" : "=r"(coordinateAddress) : "0"(coordinateAddress));
            F(base, u16 *, -0x3A9) = *(u16 *)(temp_a0 + coordinateAddress);
            coordinateAddress = SIGNED_HALF(0x288,"$3") * 0x2C + (u32)tableZ;
            WE3_AID("" : "=r"(coordinateAddress) : "0"(coordinateAddress));
            temp_a0 += coordinateAddress;
            WE3_AID("" : "=r"(temp_a0) : "0"(temp_a0));
            F(base, u16 *, -0x3A7) = *(u16 *)temp_a0;
            F(base,u8*,-3)=*BYTE_ROW_ADDRESS(D_800F20B8);
            F(base,s16*,-0x1F)=*BYTE_ROW_ADDRESS(D_800F2B10);
            F(base,u8*,-0x1D)=*BYTE_ROW_CAPTURE(D_800F0450,actorWordArg,-0x1F);
            F(base,u8*,-1)=*BYTE_ROW_CAPTURE(D_800EF9D0,actorByteArg,-0x1D);
            func_8005BA30(var_s3,actorWordArg,actorByteArg);
            temp_v1 = 0x1C0 - F(base, u8 *, -3);
            var_v0 = temp_v1;
            if (temp_v1 < 0) {
                var_v0 = temp_v1 + 0xFF;
            }
            F(base, s16 *, -0x387) = (s16) ((temp_v1 % 256) * 0x10);
            func_80089C08(var_s3);
            if (F(base, u8 *, 0x25) != 0) {
                F(base, s8 *, 0) = 0;
            }
        }
        var_s1 += 1;
        base = (u8 *)((u32)base + 0x3E8U);
        var_s3 = (u8 *)((u32)var_s3 + 0x3E8U);
    } while (var_s1 < 0x16);
    coordinateWord=F(scratch,u16*,0x288);
    temp_v1_2=F(scratch,u8**,0x2F4);
    WE3_AID("" : "=r"(temp_v1_2) : "0"(temp_v1_2), "r"(coordinateWord));
    coordinateWord=*(u16*)((u32)D_800FB5D0+(u32)((s32)(s16)coordinateWord*2));
    F(temp_v1_2,u16*,2)=coordinateWord;
    coordinateWord=F(scratch,u16*,0x288);
    temp_v1_2=F(scratch,u8**,0x2F4);
    WE3_AID("" : "=r"(temp_v1_2) : "0"(temp_v1_2), "r"(coordinateWord));
    coordinateWord=*(u16*)((u32)D_800FCB60+(u32)((s32)(s16)coordinateWord*2));
    F(temp_v1_2,u16*,4)=coordinateWord;
    coordinateWord = F(scratch, u16 *, 0x288);
    temp_v1_2 = F(scratch, u8 **, 0x2F4);
    WE3_AID("" : "=r"(temp_v1_2) : "0"(temp_v1_2), "r"(coordinateWord));
    coordinateWord = *(u16 *)((u32)D_800FE0F0 + (u32)((s32)(s16)coordinateWord * 2));
    ballSelector = 0;
    F(temp_v1_2, u16 *, 6) = coordinateWord;
    {
        register s32 copyOffset WE3_REG("$2");
#if !defined(_PSYQ) || !defined(__mips__) || !defined(_MIPSEL) || !defined(__GNUC__) || __GNUC__!=2 || defined(WE3_PORTABLE_COPY)
        u8 *source;
        u32 first,second;
#endif
        copyOffset = F(scratch, u16 *, 0x288);
        temp_v1_2 = F(scratch, u8 **, 0x2F4);
        WE3_AID("" : "=r"(temp_v1_2) : "0"(temp_v1_2), "r"(copyOffset));
        copyOffset = (s32)(s16)copyOffset * 8;
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_COPY)
        /* Pinned PS1 matching-only compiler form, approved after measured
        * defined-copy attempts. ISO C does NOT define partial-overlap
        * aggregate assignment. Acceptance requires emitted LWL/LWR reads
        * of BOTH complete words before EITHER SWL/SWR store, independently
        * checked for all alignments/overlaps. The reference below is the
        * defined eight-byte snapshot operation; no bounds are assumed. */
        *(struct NativeCopyPair *)(temp_v1_2+0x24) = *(struct NativeCopyPair *)((u32)D_800E7DF8+(u32)copyOffset);
#else
        source = (u8 *)((u32)D_800E7DF8+(u32)copyOffset);
        first = (u32)source[0] | ((u32)source[1]<<8) | ((u32)source[2]<<16) | ((u32)source[3]<<24);
        second = (u32)source[4] | ((u32)source[5]<<8) | ((u32)source[6]<<16) | ((u32)source[7]<<24);
        temp_v1_2[0x24]=first;
        temp_v1_2[0x25]=first>>8;
        temp_v1_2[0x26]=first>>16;
        temp_v1_2[0x27]=first>>24;
        temp_v1_2[0x28]=second;
        temp_v1_2[0x29]=second>>8;
        temp_v1_2[0x2A]=second>>16;
        temp_v1_2[0x2B]=second>>24;
#endif
    }
    func_8005BA30(F(scratch, u8 **, 0x2F4), ballSelector, 0U);
    func_800477A0(F(scratch, u8 **, 0x2F4), 2);
    func_80051810();
    switch (D_800EF9C8) {
    case 0:
        temp_v1_3 = var_s4 * 8;
        WE3_AID("" : "=r"(temp_v1_3) : "0"(temp_v1_3));
        sampledButtons = F((temp_v1_3 + 0x1F800000), u16 *, 0x234);
        comparisonMask = 0x2000U;
        WE3_AID("" : "=r"(comparisonMask) : "0"(comparisonMask), "r"(sampledButtons));
        if ((sampledButtons & 0x2000) == comparisonMask) {
            D_800E6D69 = 0;
        }
        if ((F(temp_v1_3+0x1F800000,u16*,0x236)&0x2000)==comparisonMask) goto first_records;
        temp_v1_4=F((u8*)0x1F800000,s16*,0x288);
        if (temp_v1_4==D_800F0EE0) goto first_records;
        WE3_AID("" : "=r"(var_s4) : "0"(var_s4));
        if (temp_v1_4!=D_8010C2A0) goto first_records_done;
    first_records:
        temp_a1 = func_8001D004(0x3E);
        var_a0 = 0;
        do {
            temp_v1_5 = RECORD_PTR(var_a0,temp_a1);
            WE3_AID("" : "=r"(temp_v1_5) : "0"(temp_v1_5), "r"(var_a0));
            var_a0 += 1;
            F(temp_v1_5, s8 *, 0xA) = 0x16;
        } while ((u32) (var_a0 & 0xFF) < 6U);
    first_records_done:
        var_v1_2=var_s4*8;
        sampledButtons = F((var_v1_2 + 0x1F800000), u16 *, 0x234);
        comparisonMask = 0x8000U;
        WE3_AID("" : "=r"(comparisonMask) : "0"(comparisonMask), "r"(sampledButtons));
        if ((sampledButtons & 0x8000) == comparisonMask) {
            D_800E6D69 = 0;
        }
        if (((F((var_v1_2 + 0x1F800000), u16 *, 0x236) & 0x8000) == comparisonMask) || (temp_v1_6 = F((u8 *)0x1F800000, s16 *, 0x288), (temp_v1_6 == D_800F0EE0)) || (temp_v1_6 == D_8010C2A0)) {
            temp_a1_2 = func_8001D004(0x3E);
            var_a0_2 = 0;
            do {
                temp_v1_7 = RECORD_PTR(var_a0_2,temp_a1_2);
                WE3_AID("" : "=r"(temp_v1_7) : "0"(temp_v1_7), "r"(var_a0_2));
                var_a0_2 += 1;
                F(temp_v1_7, s8 *, 0xA) = 0x16;
            } while ((u32) (var_a0_2 & 0xFF) < 6U);
        }
        if (F(scratch, u32 *, 0x290) & 1) {
            if ((CLOCK_EQ_REF(D_8010C2A0)) || (!(SIDE_SAMPLE(0x230) & 0x2000) && (D_800E6D68 == 0)) || (func_800882D8(0x2000), F(scratch, u16 *, 0x288) = CLOCK_FORWARD(0), CLOCK_FORWARD_CHECK()) || (D_800E6D68 == 0) || (!NATIVE_BYTE_EQ(0x2e2,4))) {
                if (!CLOCK_EQ_REF(D_800F0EE0)) {
                    if (SIDE_SAMPLE(0x230) & 0x8000) {
                        D_800E6D68 = 0;
                        func_800882D8(0x8000);
                        {
                            register u32 decreasedClock WE3_REG("$2")=F(scratch,u16*,0x288);
                            if (decreasedClock==0) decreasedClock=0x77;
                            else decreasedClock-=1;
                            WE3_AID("" : "=r"(decreasedClock) : "0"(decreasedClock));
                            F(scratch,u16*,0x288)=decreasedClock;
                        }
                        D_800FB5A8 = 0xF0;
                        goto block_40;
                    }
                } else {
                block_40:
                }
                goto block_41;
            }
            goto block_138;
        }
    block_41:
        modeToggleButtons=SIDE_SAMPLE(0x234);
        var_v1_3=var_s4*8;
        if (modeToggleButtons & 0x100) {
            temp_v1_8 = NEXT_MODE_BYTE();
            temp_v0_2 = temp_v1_8 & 0xFF;
            WE3_AID("" : "=r"(temp_v0_2) : "0"(temp_v0_2));
            F(scratch, u8 *, 0x2f2) = temp_v1_8;
            if (temp_v0_2 == 0) goto first_mode_done;
            if (temp_v0_2 < 0) goto first_mode_observed;
            if (temp_v0_2 >= 3) goto first_mode_done;
            if (SIGNED_HALF(0x2EA,"$2")<0x1C00) F(scratch,u16*,0x2EA)=0x1C00U;
        first_mode_observed:
            WE3_AID("");
        first_mode_done:
            var_v1_3=var_s4*8;
        }
        sampledButtons = F((var_v1_3 + 0x1F800000), u16 *, 0x234);
        comparisonMask = 0x20U;
        WE3_AID("" : "=r"(comparisonMask) : "0"(comparisonMask), "r"(sampledButtons));
        if ((sampledButtons & 0x20) == comparisonMask) {
            D_800E6D69 = 0;
        }
        if (((F((var_v1_3 + 0x1F800000), u16 *, 0x236) & 0x20) == comparisonMask) || (temp_v1_9 = F((u8 *)0x1F800000, s16 *, 0x288), (temp_v1_9 == D_800F0EE0)) || (temp_v1_9 == D_8010C2A0)) {
            temp_a1_3 = func_8001D004(0x3E);
            var_a0_3 = 0;
            do {
                temp_v1_10 = RECORD_PTR(var_a0_3,temp_a1_3);
                WE3_AID("" : "=r"(temp_v1_10) : "0"(temp_v1_10), "r"(var_a0_3));
                var_a0_3 += 1;
                F(temp_v1_10, s8 *, 0xA) = 0x16;
            } while ((u32) (var_a0_3 & 0xFF) < 6U);
        }
        if (!CLOCK_EQ_REF(D_8010C2A0)) {
            if (SIDE_SAMPLE(0x234) & 0x20) {
                func_800882D8(0x20);
                F(scratch,u16*,0x288)=CLOCK_FORWARD(1);
            }
        }
        var_v1_4=var_s4*8;
        sampledButtons = F((var_v1_4 + 0x1F800000), u16 *, 0x234);
        comparisonMask = 0x80U;
        WE3_AID("" : "=r"(comparisonMask) : "0"(comparisonMask), "r"(sampledButtons));
        if ((sampledButtons & 0x80) == comparisonMask) {
            D_800E6D69 = 0;
        }
        if (((F((var_v1_4 + 0x1F800000), u16 *, 0x236) & 0x80) == comparisonMask) || (temp_v1_11 = F((u8 *)0x1F800000, s16 *, 0x288), (temp_v1_11 == D_800F0EE0)) || (temp_v1_11 == D_8010C2A0)) {
            temp_a1_4 = func_8001D004(0x3E);
            var_a0_4 = 0;
            do {
                temp_v1_12 = RECORD_PTR(var_a0_4,temp_a1_4);
                WE3_AID("" : "=r"(temp_v1_12) : "0"(temp_v1_12), "r"(var_a0_4));
                var_a0_4 += 1;
                F(temp_v1_12, s8 *, 0xA) = 0x16;
            } while ((u32) (var_a0_4 & 0xFF) < 6U);
        }
        if (!CLOCK_EQ_REF(D_800F0EE0)) {
            if (SIDE_SAMPLE(0x234) & 0x80) {
                func_800882D8(0x80);
                {
                    register u32 decreasedClock WE3_REG("$2")=F(scratch,u16*,0x288);
                    D_800E6D68=0;
                    if (decreasedClock==0) decreasedClock=0x77;
                    else decreasedClock-=1;
                    WE3_AID("" : "=r"(decreasedClock) : "0"(decreasedClock));
                    F(scratch,u16*,0x288)=decreasedClock;
                }
                D_800FB5A8 = 0xF0;
                goto block_71;
            }
        }
    block_71:
        temp_a0_2 = (u8 *)((u32)scratch + SIDE_OFFSET());
        WE3_AID("" : "=r"(temp_a0_2) : "0"(temp_a0_2));
        WE3_AID("" : "=r"(var_s4) : "0"(var_s4));
        if (F(temp_a0_2, u16 *, 0x230) & 8) {
            register u32 angle WE3_REG("$2")=F(scratch,u8*,0x2e7);
            register u32 timeout WE3_REG("$3")=0xF0;
            WE3_AID("" : : "r"(timeout));
            D_800FB5A8=timeout;
            F(scratch,u8*,0x2e7)=angle + 2;
        }
        if (F(temp_a0_2, u16 *, 0x230) & 4) {
            register u32 angle WE3_REG("$2")=F(scratch,u8*,0x2e7);
            register u32 timeout WE3_REG("$3")=0xF0;
            WE3_AID("" : : "r"(timeout));
            D_800FB5A8=timeout;
            F(scratch,u8*,0x2e7)=angle - 2;
        }
        temp_v0_4 = F(scratch, u8 *, 0x2f2);
        WE3_AID("" : "=r"(temp_v0_4) : "0"(temp_v0_4));
        temp_v0_4 &= 0xFF;
        WE3_AID("" : "=r"(temp_v0_4) : "0"(temp_v0_4));
        {
            register u32 modeHeight WE3_REG("$3");
            register s32 modeTest WE3_REG("$2");
            if (temp_v0_4 != 0) {
                if (temp_v0_4 < 0) goto negative_mode;
                if (temp_v0_4 >= 3) goto block_92;
                goto positive_mode;
            }
            if (F(temp_a0_2,u16*,0x230)&0x1000) {
                modeHeight=F(scratch,u16*,0x2EA);
                WE3_AID("" : "=r"(modeHeight) : "0"(modeHeight));
                if ((s16)modeHeight>=0x1201) {
                    modeTest=modeHeight-0x100;
                    WE3_AID("" : "=r"(modeTest) : "0"(modeTest));
                    F(scratch,u16*,0x2EA)=modeTest;
                    D_800FB5A8=0xF0;
                }
            }
            if (!(SIDE_SAMPLE(0x230)&0x4000)) goto negative_mode;
            modeHeight=F(scratch,u16*,0x2EA);
            WE3_AID("" : "=r"(modeHeight) : "0"(modeHeight));
            modeTest=(s16)modeHeight<0x3200;
            goto common_height_increment;
        positive_mode:
            positiveSideAddress=(u8*)((u32)scratch+(u32)var_s4*8U);
            if (F(positiveSideAddress,u16*,0x230)&0x1000) {
                modeHeight=F(scratch,u16*,0x2EA);
                WE3_AID("" : "=r"(modeHeight) : "0"(modeHeight));
                if ((s16)modeHeight>=0x1C01) {
                    modeTest=modeHeight-0x100;
                    WE3_AID("" : "=r"(modeTest) : "0"(modeTest));
                    F(scratch,u16*,0x2EA)=modeTest;
                    D_800FB5A8=0xF0;
                }
            }
            if (!(SIDE_SAMPLE(0x230)&0x4000)) goto block_92;
            modeHeight=F(scratch,u16*,0x2EA);
            WE3_AID("" : "=r"(modeHeight) : "0"(modeHeight));
            modeTest=(s16)modeHeight<0x3400;
        common_height_increment:
            if (modeTest) {
                modeTest=modeHeight+0x100;
                WE3_AID("" : "=r"(modeTest) : "0"(modeTest));
                F(scratch,u16*,0x2EA)=modeTest;
                D_800FB5A8=0xF0;
            }
        negative_mode:
            WE3_AID("");
        block_92:
            ;
        }
        temp_v1_15 = (u8 *)((u32)scratch + SIDE_OFFSET());
        WE3_AID("" : "=r"(temp_v1_15) : "0"(temp_v1_15));
        if (F(temp_v1_15, u16 *, 0x230) & 0x10) {
            D_800E6D68 = 1;
            D_800FB5A8 = 0xF0;
        }
        if (F(temp_v1_15, u16 *, 0x230) & 0x40) {
            temp_v1_16 = F(temp_v1_15, u16 *, 0x234);
            D_800E6D68 = 0;
            D_800FB5A8 = 0xF0;
            if (temp_v1_16 & 1) {
                F(scratch, u16 *, 0x288) = (u16) D_800F0EE0;
                return;
            }
            if (temp_v1_16 & 2) {
                F(scratch, u16 *, 0x288) = (u16) D_8010C2A0;
                return;
            }
            goto block_102;
        }
        if (F(temp_v1_15, u16 *, 0x234) & 2) {
            F(scratch, u8 *, 0x2ae) = (u8) (UREM_TIMEOUT_BYTE(1,23U,0xB21642C9U,4));
        }
    block_102:
        temp_a1_5 = (u8 *)((u32)scratch + SIDE_OFFSET());
        WE3_AID("" : "=r"(temp_a1_5) : "0"(temp_a1_5));
        if (F(temp_a1_5, u16 *, 0x234) & 1) {
            F(scratch, u8 *, 0x2ae) = (u8) (UREM_TIMEOUT_BYTE(0x16,23U,0xB21642C9U,4));
        }
        {
            register u32 remainingTimeout WE3_REG("$2");
            register u32 exitButtons WE3_REG("$3");
            remainingTimeout=D_800FB5A8;
            WE3_AID("");
            exitButtons=F(temp_a1_5,u16*,0x234);
            remainingTimeout-=1U;
            exitButtons &= 0x800;
            WE3_AID("" : "=r"(exitButtons) : "0"(exitButtons));
            D_800FB5A8=remainingTimeout;
            if (exitButtons) {
                func_800AB620(0x528);
                goto block_138;
            }
        }
        goto timeout_check;
    case 1:
        {
            u32 temp_a2;
            if ((func_800525A4() != 0) || (referenceRemainder=SREM120_NEW_SAMPLE(D_800F0EE0 + 0x58,"$4","$2","$3",comparisonClock,comparisonClock), comparisonClock == referenceRemainder)) {
                func_800171DC();
            }
            clockMagic7=-2004318071;
            {
                s32 referenceDeltaRemainder=SREM120_LOADED(D_800F0EE0 + 0x39,"$5","$3",clockMagic7,temp_a2,var_a0_5);
                var_a0_5 -= referenceDeltaRemainder;
            }
            if (var_a0_5 < 0) {
                var_a0_5 = -var_a0_5;
            }
            if ((var_a0_5 >= 4) || ((F(scratch, u32 *, 0x290) & 1) == 0)) {
                clockBits = (temp_a2 + 1U) << 16;
                WE3_AID("" : "=r"(clockBits) : "0"(clockBits));
                var_a0_6 = (s32)clockBits >> 16;
                clockProduct=(signed long long)var_a0_6*clockMagic7;
                goto finish_clock;
            }
            break;
        }
    case 4:
        {
            u32 temp_a2_2;
            if ((func_800525A4() != 0) || (CLOCK_EQ_REF(D_8010C2A0))) {
                func_800171DC();
            }
            clockMagic7=-2004318071;
            {
                s32 referenceDeltaRemainder=SREM120_LOADED(D_800F0EE0 + 0x68,"$5","$3",clockMagic7,temp_a2_2,var_a0_7);
                var_a0_7 -= referenceDeltaRemainder;
            }
            if (var_a0_7 < 0) {
                var_a0_7 = -var_a0_7;
            }
            if ((var_a0_7 >= 0x10) || ((F(scratch, u32 *, 0x290) & 1) == 0)) {
                clockBits = (temp_a2_2 + 1U) << 16;
                WE3_AID("" : "=r"(clockBits) : "0"(clockBits));
                var_a0_6 = (s32)clockBits >> 16;
                clockProduct=(signed long long)var_a0_6*clockMagic7;
                goto finish_clock_observed;
            }
            break;
        }
    case 2:
    case 3:
        if (func_800525A4()!=0) {
            func_800171DC();
        } else {
            referenceRemainder=SREM120_NEW_SAMPLE(D_800F0EE0+0x48,"$4","$2","$3",comparisonClock,comparisonClock);
            if (comparisonClock==referenceRemainder) func_800171DC();
        }
        temp_a0_3 = F(F(scratch, u8 **, 0x2F4), s16 *, 2);
        var_v0_14=magnitude_of_halfword(temp_a0_3);
        if ((var_v0_14 < 0x3421) && (!NATIVE_BYTE_EQ(0x2f2,0xFF))) {
            var_v0_15 = temp_a0_3 - 0x3320;
            if (temp_a0_3 < 0) {
                var_v0_15 = temp_a0_3 + 0x3320;
            }
            if (var_v0_15 < 0) {
                var_v0_15 = -var_v0_15;
            }
            if ((s32)(s16)var_v0_15 < 0x101) {
                goto block_134;
            }
            goto block_135;
        }
    block_134:
        if (!(F(scratch, u32 *, 0x290) & 1)) {
        block_135:
            clockBits = ((u32)F(scratch, u16 *, 0x288) + 1U) << 16;
            WE3_AID("" : "=r"(clockBits) : "0"(clockBits));
            var_a0_6 = (s32)clockBits >> 16;
            {
                register s32 clockMagic WE3_REG("$3")=-2004318071;
                clockProduct=(signed long long)var_a0_6*clockMagic;
            }
            goto finish_clock_observed;
        }
        break;
    default:
        goto timeout_check;
    }
    return;
finish_clock_observed:
    WE3_AID("");
finish_clock:
    {
        s32 highWord;
        register s32 high WE3_REG("$8");
        register s32 sign WE3_REG("$2")=(s32)clockBits>>31;
        register s32 quotient WE3_REG("$3");
#if defined(_PSYQ) && defined(__mips__) && defined(_MIPSEL) && defined(__GNUC__) && __GNUC__==2 && !defined(WE3_PORTABLE_DIVISION)
        WE3_AID("" : "=h"(highWord) : "x"(clockProduct));
        high=highWord;
        WE3_AID("" : : "r"(high));
        quotient=((high+var_a0_6)>>6)-sign;
        WE3_AID("" : : "r"(quotient));
        F(scratch,u16*,0x288)=var_a0_6-quotient*120;
#else
        F(scratch,u16*,0x288)=var_a0_6%120;
#endif
    }
    return;
timeout_check:
    if (D_800FB5A8 == 0) {
    block_138:
        func_800171DC();
    }
}
