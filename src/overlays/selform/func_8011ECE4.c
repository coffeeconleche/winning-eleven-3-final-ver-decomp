#include "common.h"
extern u8 D_800FF748[], D_80123020[], D_8012304A[], D_80122358[];
extern u8 D_800EF789[], D_800EF78B[];
extern u8 D_800CA30C[];
extern u8 D_80122340[], D_80122341[], D_80122342[], D_80122343[];
extern u8 D_8012234C[], D_80122350[], D_80122354[];
extern u8 D_800CA2F8[], D_800CA2FC[];
extern u8 D_80123048, D_80123049, D_80123011;
extern u16 D_8010A5A4;
extern u16 *D_80123044;
extern u8 *func_8001D004(u32);
extern u32 func_8006EC80(u32);
extern void func_800AB620(u32);
extern void func_8006FAF4(u32,u32,u32), func_8006FA84(u32,u32);
extern void func_8006F528(u32,u8 *,u32,u32), func_8006FB90(u32,u32,u32);
extern s32 func_8006F714(u32,u8 *,u32), func_8006F624(u32,u8 *,u32);
extern void func_8012051C(u32,u32,u32),func_8012059C(u32),func_80120698(u32);
extern void func_80120974(u32),func_80120A58(u32),func_801211E8(u32,u32);
extern void func_80121670(u32),func_8012199C(u32,u8);
extern u8 func_80121A2C(u32);
/* GCC 2 matching constraints observe initialized native values only. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_REFERENCE)
#define WE3_BIND(reg) __asm__(reg)
#define MATCH_ASM __asm__
#define WE3_NATIVE_MATCH 1
#else
#define WE3_BIND(reg)
#define MATCH_ASM(ignored...) ((void)0)
#define WE3_NATIVE_MATCH 0
#endif

#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define S(p,o) (*(s16 *)((u8 *)(p)+(o)))

#if WE3_NATIVE_MATCH && !defined(WE3_PORTABLE_DIVISION)
#define MULTIPLE5(N) ({ \
    register s32 numerator WE3_BIND("$4")=(N); \
    register s32 magic WE3_BIND("$2")=0x66666667; \
    signed long long product=(signed long long)numerator*magic; \
    register s32 sign WE3_BIND("$2")=numerator>>31; \
    s32 hardwareHigh; \
    register s32 high WE3_BIND("$9"); \
    register s32 quotient WE3_BIND("$3"); \
    MATCH_ASM("" : "=h"(hardwareHigh) : "x"(product),"r"(sign)); \
    high=hardwareHigh; \
    MATCH_ASM("" : : "r"(high)); \
    quotient=(high>>1)-sign; \
    MATCH_ASM("" : : "r"(quotient)); \
    numerator==quotient*5; \
})
#define SLOT_MATCH(SAVED,SCRATCH) ({ \
    register u32 numerator WE3_BIND("$3")=(SCRATCH)[0x2AD]; \
    unsigned long long product; \
    register u32 compared WE3_BIND("$2"); \
    u32 hardwareHigh; \
    register u32 high WE3_BIND("$9"); \
    register u32 quotient WE3_BIND("$3"); \
    MATCH_ASM("" : "=r"(numerator) : "0"(numerator) : "$2"); \
    { register u32 scopedMagic WE3_BIND("$2")=0xAAAAAAABU; \
      product=(unsigned long long)numerator*scopedMagic; } \
    MATCH_ASM("" : "=x"(product) : "0"(product) : "$2","memory"); \
    compared=(SCRATCH)[0x2E0]; \
    MATCH_ASM("" : "=r"(compared) : "0"(compared)); \
    compared=(u8)((SAVED)^compared); \
    MATCH_ASM("" : "=h"(hardwareHigh) : "x"(product),"r"(compared)); \
    high=hardwareHigh; \
    MATCH_ASM("" : : "r"(high)); \
    quotient=(u8)(high>>3); \
    MATCH_ASM("" : : "r"(quotient)); quotient==compared; \
})
#else
#define MULTIPLE5(N) ((s32)(N)%5==0)
#define SLOT_MATCH(SAVED,SCRATCH) ((u8)((SCRATCH)[0x2AD]/12)==(u8)((SAVED)^(SCRATCH)[0x2E0]))
#endif

/*
 * SELFORM controller/menu update. Addresses and integer pointer arithmetic
 * follow the PS1 32-bit mapped-memory model; all selector narrowing is explicit.
 * The matching branch keeps actual register epochs, repeated accesses and the
 * initialized MULT/HI projections. The other branch uses ordinary C arithmetic.
 */
s32 func_8011ECE4(u32 arg) {
    register u32 saved WE3_BIND("$18");
    register u32 side;
    register u32 other;
    register u32 raw;
    register u8 *base WE3_BIND("$23");
    register u8 *scratch;
    register s32 key;
    register u32 i;
    {
        register u32 incoming WE3_BIND("$6")=arg;
        u32 pad;
        saved=incoming;
        side=(u8)saved;
        pad=*(u8 *)0x1F8002E0;
        D_80123044=(u16 *)(D_80123020+side*18);
        MATCH_ASM("" : "=r"(incoming) : "0"(incoming));
        other=pad^incoming;
        raw=func_8006EC80(side);
    }
    base=D_800FF748;
    D_8010A5A4=raw;
    scratch=(u8 *)0x1F800000;
    if (D_8012304A[side]) {
        key=(u16)raw;
        if (key==0x4000 || key==0x1000 || key==0x8000 || key==0x2000 || key==0x20 || key==0x40) return 0;
    }
    key=D_8010A5A4;
    switch (key) {
    case 0x4000: {
            register u16 *r=D_80123044;
            register u32 current=r[0];
            if ((u16)current==r[7]) {
                if ((u16)current<21) {
                    register u32 selected=(u8)saved;
                    r[6]++;
                    r[7]++;
                    r[0]++;
                    func_80120A58(selected);
                    {
                        register u32 id WE3_BIND("$4")=selected+1;
                        u16 first;
                        u8 third;
                        if (D_80123044[7]==21) {
                            first=1;
                            third=91;
                        }
                        else {
                            first=0;
                            third=10;
                        }
                        MATCH_ASM("" : : "r"(id),"r"(first),"r"(third));
                        func_8006FAF4(id,first,third);
                    }
                    goto changed;
                }
            }
            else {
                r[0]=current+1;
                goto changed;
            }
            break;
        }
    case 0x1000: {
            register u16 *r=D_80123044;
            register u32 current WE3_BIND("$2")=r[0];
            register u32 minimum WE3_BIND("$4")=r[6];
            if ((u16)current==minimum) {
                if ((u16)current) {
                    register u32 decrement=minimum-1;
                    MATCH_ASM("" : : "r"(decrement));
                    {
                        register u32 selected=(u8)saved;
                        r[6]=decrement;
                        r[7]--;
                        r[0]--;
                        func_80120A58(selected);
                        {
                            register u32 id WE3_BIND("$4")=selected+1;
                            u16 first;
                            u8 third;
                            if (!D_80123044[6]) {
                                first=0;
                                third=91;
                            }
                            else {
                                first=1;
                                third=10;
                            }
                            MATCH_ASM("" : : "r"(id),"r"(first),"r"(third));
                            func_8006FAF4(id,first,third);
                        }
                        goto changed;
                    }
                }
            }
            else {
                r[0]=current-1;
                goto changed;
            }
            break;
        }
    case 0x8000: {
            u16 *r=D_80123044;
            if (r[6]) {
                register u8 *packet WE3_BIND("$6");
                r[6]=0;
                r[0]=0;
                r[7]=10;
                packet=func_8001D004((u8)saved+106);
                packet[10]=91;
                packet[22]=10;
                func_800AB620(0x50D);
            }
            break;
        }
    case 0x2000: {
            u16 *r=D_80123044;
            if (r[6]<11) {
                register u8 *packet WE3_BIND("$6");
                r[6]=11;
                r[7]=21;
                r[0]=21;
                packet=func_8001D004((u8)saved+106);
                packet[10]=10;
                packet[22]=91;
                func_800AB620(0x50D);
            }
            break;
        }
    case 4: {
            register u8 *p=scratch+(u8)saved;
            register u8 *field=p+0x2FD;
            register u32 value=*field;
            register u32 next;
            if (value<19) {
                next=value+1;
                p[0x2FD]=next;
            }
            else next=0;
            *field=next;
            goto changed;
        }
    case 8: {
            register u8 *p=scratch+(u8)saved;
            register u8 *field=p+0x2FD;
            register u32 value=*field;
            register u32 next;
            if (value) {
                next=value-1;
                p[0x2FD]=next;
            }
            else next=19;
            *field=next;
            goto changed;
        }
    case 0x80: {
            register u32 initialSide WE3_BIND("$2")=(u8)saved;
            register u8 *prefix WE3_BIND("$2")=(u8 *)((u32)base+initialSide);
            register u32 displacement WE3_BIND("$3")=0xABDC;
            register u8 *field WE3_BIND("$5")=(u8 *)((u32)prefix+displacement);
            register u32 value WE3_BIND("$3");
            register u8 *packet WE3_BIND("$6");
            register u32 selected;
            register u32 next WE3_BIND("$2");
            u32 stride;
            MATCH_ASM("" : "=r"(field) : "0"(field));
            value=*field;
            MATCH_ASM("" : : "r"(value));
            if (value<2) {
                next=value+1;
                MATCH_ASM("" : : "r"(next));
                *field=next;
            }
            else next=0;
            MATCH_ASM("" : : "r"(next));
            *field=next;
            packet=func_8001D004(0x1004);
            selected=(u8)saved;
            stride=selected*3;
            field=base+selected+0xABDC;
            packet=(u8 *)(stride*4+(u32)packet);
            packet[1]=D_80122340[*field*4];
            packet[3]=D_80122341[*field*4];
            packet[4]=D_80122342[*field*4];
            {
                u32 position=D_80122343[*field*4]+0xFFC0;
                MATCH_ASM("" : : "r"(position));
                H(packet,6)=position+selected*78;
            }
            func_801211E8((u8)other,selected);
            func_8012199C(selected,*(u8 *)D_80123044);
            goto changed;
        }
    case 0x10: {
            register u8 *packet WE3_BIND("$6")=func_8001D004(0x1005);
            register u8 *dest WE3_BIND("$3");
            s32 position;
            register u32 selected=(u8)saved;
            register u8 *p=scratch+selected;
            register u32 value=p[0x307]^1;
            p[0x307]=value;
            if (value) {
                dest=(u8 *)(selected*12+(u32)packet);
                dest[1]=48;
                dest[3]=128;
                dest[4]=32;
                MATCH_ASM("" : "=r"(selected) : "0"(selected) : "memory");
                position=selected*78-60;
            }
            else {
                dest=(u8 *)(selected*12+(u32)packet);
                dest[1]=32;
                dest[3]=224;
                dest[4]=128;
                MATCH_ASM("" : "=r"(selected) : "0"(selected) : "memory");
                position=selected*78-55;
            }
            H(dest,6)=position;
            goto changed;
        }
    case 0x100: {
            register u32 selected WE3_BIND("$3")=(u8)saved;
            register u32 id WE3_BIND("$4")=selected+3;
            if (!D_80122358[selected]) {
                u32 state;
                ((volatile u8 *)D_8012304A)[selected]^=1;
                state=((volatile u8 *)D_8012304A)[selected];
                D_80122358[selected]=8;
                func_8006FA84(id,state^1);
            }
            goto changed;
        }
    case 1: {
            register u32 selected=(u8)saved;
            if (D_8012304A[selected] && !D_80122358[selected]) {
                register u8 *p=scratch+selected;
                register u8 *field=p+0x301;
                register u32 value,next;
                if (p[0x301]!=p[0x303]) func_8012051C(selected,0,95);
                MATCH_ASM("" : : : "memory");
                value=p[0x301];
                {
                    register u8 *field7 WE3_BIND("$7")=field;
                    if (value<7) {
                        next=value+1;
                        p[0x301]=next;
                    }
                    else next=0;
                    *field7=next;
                }
                selected=(u8)saved;
                {
                    register u32 second WE3_BIND("$5")=0;
                    register u32 code WE3_BIND("$6")=94;
                    u32 row=selected+30;
                    MATCH_ASM("" : "=r"(row) : "0"(row),"r"(second),"r"(code));
                    H((u8 *)((u32)base+row*40),0x5DD2)=((u8 *)((u32)scratch+selected))[0x301]*16;
                }
                func_8012051C(selected,0,94);
                goto changed;
            }
            break;
        }
    case 2: {
            register u32 selected=(u8)saved;
            if (D_8012304A[selected] && !D_80122358[selected]) {
                register u8 *p=scratch+selected;
                register u8 *field=p+0x303;
                register u32 value,next;
                if (p[0x301]!=p[0x303]) func_8012051C(selected,1,95);
                value=p[0x303];
                {
                    register u8 *field7 WE3_BIND("$7")=field;
                    if (value<7) {
                        next=value+1;
                        p[0x303]=next;
                    }
                    else next=0;
                    *field7=next;
                }
                selected=(u8)saved;
                {
                    register u32 second WE3_BIND("$5")=1;
                    register u32 code WE3_BIND("$6")=94;
                    u32 row=selected+32;
                    register u32 displacement WE3_BIND("$2");
                    register u8 *lookupCursor WE3_BIND("$2");
                    MATCH_ASM("" : "=r"(row) : "0"(row),"r"(second),"r"(code) : "memory");
                    displacement=row*40;
                    MATCH_ASM("" : "=r"(displacement) : "0"(displacement));
                    lookupCursor=(u8 *)((u32)base+displacement);
                    H(lookupCursor,0x5DD2)=((u8 *)((u32)scratch+selected))[0x303]*16;
                }
                func_8012051C(selected,1,94);
                goto changed;
            }
            break;
        }
changed:
        func_800AB620(0x50D);
        break;
    case 0x20: {
            register u16 *r=D_80123044;
            u32 sharedSide;
            u32 attributeSide;
            u32 flagsSide;
            register u32 rejectSide WE3_BIND("$4");
            if (!r[1]) {
                u32 current=r[0];
                r[1]=1;
                r[5]=current;
                goto confirmed;
            }
            if (scratch[0x2A0]==1 && scratch[0x2E1]!=5) {
                register u32 selected2 WE3_BIND("$16")=(u8)saved;
                if (scratch[0x29A] || scratch[0x2DF] || (*(u32 *)(scratch+0x2D0)&0xFFFF00)) {
                    u32 count=func_80121A2C(selected2);
                    register u32 fewer WE3_BIND("$2")=(u8)count<3;
                    register u32 postSide WE3_BIND("$5");
                    MATCH_ASM("" : : "r"(fewer) : "$5");
                    postSide=(u8)saved;
                    if (fewer) {
                        sharedSide=postSide;
                        goto eligibility_ready;
                    }
                    MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    {
                        register u16 *r2 WE3_BIND("$6")=D_80123044;
                        register u32 current WE3_BIND("$5")=r2[0];
                        if (current>=11) {
                            u32 eleven=selected2*11;
                            u8 *row=(u8 *)(eleven*2+(u32)base);
                            u32 displacement=0x8E9C;
                            register u32 offset WE3_BIND("$2");
                            row=(u8 *)((u32)row+displacement);
                            offset=row[current]*4+eleven*8;
                            if (!(*(volatile u8 *)((u32)D_800EF78B+(offset)))) {
                                rejectSide=(u8)saved;
                                goto rejected;
                            }
                        }
                        current=r2[5];
                        if (current>=11) {
                            u32 eleven=selected2*11;
                            u8 *row=(u8 *)(eleven*2+(u32)base);
                            u32 displacement=0x8E9C;
                            register u32 offset WE3_BIND("$2");
                            register u32 permittedSide WE3_BIND("$5");
                            row=(u8 *)((u32)row+displacement);
                            offset=row[current]*4+eleven*8;
                            offset=(*(volatile u8 *)((u32)D_800EF78B+offset));
                            permittedSide=(u8)saved;
                            if (offset) {
                                sharedSide=permittedSide;
                                goto eligibility_ready;
                            }
                            MATCH_ASM("" : "=r"(saved) : "0"(saved));
                            rejectSide=(u8)saved;
                            goto rejected;
                        }
                        MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    }
                }
            }
            sharedSide=(u8)saved;
eligibility_ready:
            {
                register u32 selected WE3_BIND("$5")=sharedSide;
                register u32 eleven WE3_BIND("$3")=selected*11;
                register u8 *rowBase WE3_BIND("$2")=(u8 *)(eleven*2+(u32)base);
                register u16 *r2 WE3_BIND("$8")=D_80123044;
                register u32 displacement WE3_BIND("$4");
                register u32 current WE3_BIND("$6");
                register u8 *map WE3_BIND("$7");
                register u32 flags WE3_BIND("$3");
                register u32 offset WE3_BIND("$2");
                register u32 chosen WE3_BIND("$4");
                MATCH_ASM("" : "=r"(r2) : "0"(r2) : "$4");
                displacement=0x8E9C;
                current=r2[0];
                map=(u8 *)((u32)rowBase+displacement);
                offset=map[current];
                MATCH_ASM("" : "=r"(offset),"=r"(eleven) : "0"(offset),"1"(eleven),"r"(map),"r"(current));
                flags=eleven*8;
                offset=offset*4+flags;
                if ((*(volatile u8 *)((u32)D_800EF78B+offset))&16) {
                    rejectSide=selected;
                    goto rejected;
                }
                chosen=r2[5];
                offset=map[chosen];
                MATCH_ASM("" : : "r"(offset),"r"(map),"r"(chosen));
                offset=offset*4+flags;
                if ((*(volatile u8 *)((u32)D_800EF78B+offset))&16) {
                    MATCH_ASM("" : : "r"(chosen));
                    rejectSide=selected;
                    goto rejected;
                }
                if (chosen==current) {
                    MATCH_ASM("" : : "r"(current));
                    rejectSide=selected;
                    goto rejected;
                }
                if (D_80123048) {
                    if (chosen!=D_80123048-1) {
                        register u32 prepared WE3_BIND("$2")=(u8)saved;
                        flagsSide=prepared;
                        goto flags_ready;
                    }
                    {
                        register u32 narrowed WE3_BIND("$2")=(u8)saved;
                        MATCH_ASM("" : : "r"(narrowed));
                        MATCH_ASM("" : "=r"(saved) : "0"(saved));
                        if (current>=11) {
                            register u32 prepared WE3_BIND("$2")=(u8)saved;
                            flagsSide=prepared;
                            goto flags_ready;
                        }
                        {
                            register u32 narrowed2 WE3_BIND("$2")=(u8)saved;
                            MATCH_ASM("" : : "r"(narrowed2),"r"(current));
                            MATCH_ASM("" : "=r"(saved) : "0"(saved));
                            if (D_80123049==selected) {
                                attributeSide=(u8)saved;
                                goto attributes_ready;
                            }
                        }
                    }
                }
                MATCH_ASM("" : "=r"(saved) : "0"(saved));
                {
                    register u32 prepared WE3_BIND("$2")=(u8)saved;
                    MATCH_ASM("" : "=r"(prepared) : "0"(prepared));
                    flagsSide=prepared;
                }
flags_ready:
                {
                    register u32 selected2 WE3_BIND("$2");
                    register u32 eleven2 WE3_BIND("$3");
                    register u8 *map2 WE3_BIND("$4");
                    register u16 *r3 WE3_BIND("$6");
                    register u32 displacement2 WE3_BIND("$5");
                    register u32 offset2 WE3_BIND("$2");
                    register u32 flags2 WE3_BIND("$3");
                    selected2=flagsSide;
                    MATCH_ASM("" : : "r"(selected2));
                    MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    eleven2=selected2*11;
                    map2=(u8 *)(eleven2*2+(u32)base);
                    r3=D_80123044;
                    displacement2=0x8E9C;
                    offset2=r3[0];
                    map2=(u8 *)((u32)map2+displacement2);
                    offset2=map2[offset2];
                    MATCH_ASM("" : "=r"(offset2),"=r"(eleven2) : "0"(offset2),"1"(eleven2));
                    flags2=eleven2*8;
                    offset2=offset2*4+flags2;
                    offset2=(*(volatile u8 *)((u32)D_800EF789+offset2));
                    switch (offset2) {
                    case 0: {
                            offset2=r3[5];
                            offset2=map2[offset2];
                            offset2=offset2*4+flags2;
                            offset2=(*(volatile u8 *)((u32)D_800EF789+offset2));
                            rejectSide=(u8)saved;
                            if (offset2) goto rejected;
                            MATCH_ASM("" : "=r"(saved) : "0"(saved));
                            attributeSide=(u8)saved;
                            goto attributes_ready;
                        }
                    default: {
                            offset2=r3[5];
                            offset2=map2[offset2];
                            offset2=offset2*4+flags2;
                            if (!(*(volatile u8 *)((u32)D_800EF789+offset2))) {
                                MATCH_ASM("" : : "r"(map2));
                                rejectSide=(u8)saved;
                                goto rejected;
                            }
                            attributeSide=(u8)saved;
                            goto attributes_ready;
                        }
                    }
                }
            }
attributes_first:
            attributeSide=(u8)saved;
attributes_ready:
            {
                register u32 selected2 WE3_BIND("$3")=attributeSide;
                register u8 *row WE3_BIND("$2")=(u8 *)(selected2*22+(u32)base);
                register u32 attributesOffset WE3_BIND("$4")=0x88A5;
                register u16 *r2 WE3_BIND("$5")=D_80123044;
                register u32 mapOffset WE3_BIND("$3")=0x8E9C;
                register u32 chosen WE3_BIND("$7")=r2[5];
                register u8 *map WE3_BIND("$6")=(u8 *)((u32)row+mapOffset);
                register u32 mapped WE3_BIND("$3")=map[chosen];
                register volatile u8 *attributes WE3_BIND("$4")=(u8 *)((u32)row+attributesOffset);
                u32 firstAttribute=attributes[mapped];
                if ((firstAttribute>=2 && r2[0]>=11) || (attributes[map[r2[0]]]>=2 && chosen>=11)) {
                    MATCH_ASM("" : : "r"(chosen),"r"(map),"r"(attributes));
                    rejectSide=(u8)saved;
                    goto rejected;
                }
            }
            if ((u32)(scratch[0x2E1]-1)<2) {
                register u32 selected2 WE3_BIND("$5")=(u8)saved;
                register u8 *rowBase WE3_BIND("$2")=(u8 *)(selected2*22+(u32)base);
                register u16 *r2 WE3_BIND("$7")=D_80123044;
                register u32 displacement WE3_BIND("$4")=0x8E9C;
                register u32 current WE3_BIND("$3")=r2[5];
                register u8 *map WE3_BIND("$6")=(u8 *)((u32)rowBase+displacement);
                register u32 keyByte WE3_BIND("$2")=map[current];
                register u32 amount WE3_BIND("$3");
                register u32 row WE3_BIND("$4");
                register u8 *field1 WE3_BIND("$3");
                register u32 secondAmount WE3_BIND("$2");
                register u32 secondKey WE3_BIND("$3");
                register u8 *field2 WE3_BIND("$2");
                MATCH_ASM("" : "=r"(keyByte) : "0"(keyByte) : "memory");
                amount=keyByte*3;
                MATCH_ASM("" : "=r"(amount) : "0"(amount) : "$2","memory");
                row=((u8 *)((u32)scratch+selected2))[0x2DD];
                MATCH_ASM("" : "=r"(row) : "0"(row));
                amount*=2;
                row*=132;
                amount+=row;
                field1=(u8 *)((u32)base+amount);
                MATCH_ASM("" : "=r"(field1) : "0"(field1));
                if (field1[0x93A9]==1) goto forbidden;
                secondAmount=r2[0];
                secondKey=map[secondAmount];
                MATCH_ASM("" : : "r"(secondKey),"r"(map));
                secondAmount=secondKey*6+row;
                field2=(u8 *)((u32)base+secondAmount);
                MATCH_ASM("" : "=r"(field2) : "0"(field2));
                if (field2[0x93A9]!=1) goto attributes_last;
forbidden:
                MATCH_ASM("" : : "r"(row));
                rejectSide=selected2;
                goto rejected;
            }
attributes_last:
            {
                register u32 selected2 WE3_BIND("$7")=(u8)saved;
                register u8 *row=(u8 *)(selected2*22+(u32)base);
                register volatile u8 *attributes=row+0x88A5;
                register u8 *map=row+0x8E9C;
                register u16 *r2=D_80123044;
                register u32 chosen=r2[5];
                if ((attributes[map[chosen]]>=2 || attributes[map[r2[0]]]>=2) && (chosen==D_80123048-1 || r2[0]==D_80123048-1)) {
                    if (!D_80123048) goto exchange;
                    rejectSide=D_80123049;
                    if (rejectSide==selected2) {
rejected:
                        func_80120974(rejectSide);
                        func_800AB620(0x512);
                        goto case20_end;
                    }
                }
            }
            if (D_80123048 && D_80123049==(u8)saved && D_80123044[0]<11) {
                if (D_80123044[5]==D_80123048-1) {
                    D_80123048=D_80123044[0]+1;
                    func_80120974(D_80123049);
                    goto confirmed;
                }
            }
exchange:
            {
                register u32 selected2=(u8)saved;
                register u8 *map=(u8 *)(selected2*22+(u32)base+0x8E9C);
                register u16 *r2=D_80123044;
                register u32 first=r2[0];
                register u32 second=r2[5];
                register u8 *p=map+first;
                register u32 old WE3_BIND("$16");
                register u32 replacement;
                r2[1]=0;
                replacement=map[second];
                old=*p;
                *p=replacement;
                MATCH_ASM("" : : "r"(old));
                map[D_80123044[5]]=old;
                if (D_80123048 && D_80123049==selected2 && D_80123044[0]==D_80123048-1 && D_80123044[5]<11) D_80123048=D_80123044[5]+1;
            }
            {
                register u32 selectedFinal WE3_BIND("$16")=(u8)saved;
                if (scratch[0x2A0]==1 && scratch[0x2E1]!=5 && (scratch[0x29A] || scratch[0x2DF] || (*(u32 *)(scratch+0x2D0)&0xFFFF00))) {
                    func_80121A2C((u8)saved);
                    MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    selectedFinal=(u8)saved;
                }
                func_80121670(selectedFinal);
                func_80120A58(selectedFinal);
                func_80120698(selectedFinal);
                func_801211E8((u8)other,selectedFinal);
            }
confirmed:
            func_800AB620(0x528);
            break;
case20_end:
            break;
        }
    case 0x40: func_800AB620(0x529);
        if (!D_80123044[1]) return 1;
        func_80120974((u8)saved);
        break;
    case 0x800: {
            register u32 selected3 WE3_BIND("$3")=(u8)saved;
            MATCH_ASM("" : : "r"(selected3));
            if (D_8012304A[selected3]) func_8006FA84(selected3+3,1);
            func_800AB620(0x528);
            return 2;
        }
    }
    key=D_8010A5A4;
    if (key==0x1000 || key==0x4000) func_80120698((u8)saved);
    key=D_8010A5A4;
    if (key==0x8000 || key==0x2000) {
        register u32 selected=(u8)saved;
        func_80120698(selected);
        func_80120A58(selected);
    }
    key=D_8010A5A4;
    if (key==4 || key==8) {
        u32 selected=(u8)saved;
        register u16 *r WE3_BIND("$5");
        register u32 index WE3_BIND("$7");
        func_8012059C(selected);
        func_801211E8((u8)other,selected);
        r=D_80123044;
        i=r[6];
        MATCH_ASM("" : "=r"(i) : "0"(i));
        index=(u16)i;
        if (index<=r[7]) {
            u32 eleven=selected*11;
            u8 *row=(u8 *)(eleven*2+(u32)base);
            u32 flags=eleven*8;
            u8 *scratchRow=scratch+selected;
            register u32 small WE3_BIND("$2")=index<11;
rows_loop:
            {
                register u32 id WE3_BIND("$4")=selected+12;
                register u32 value WE3_BIND("$6");
                u32 position;
                if (!small) {
                    u32 displacement=0x8E9C;
                    u8 *mapping=(u8 *)((u32)row+displacement);
                    register u32 mapped WE3_BIND("$2")=mapping[index];
                    register u32 minimum WE3_BIND("$5")=r[6];
                    mapped=mapped*4+flags;
                    value=(*(volatile u8 *)((u32)D_800EF789+(mapped)));
                    position=index-minimum;
                    value*=16;
                }
                else {
                    u32 team=scratchRow[0x2FD];
                    u8 *table=D_800CA30C;
                    u8 *entry=(u8 *)(team*11+(u32)table+index);
                    u16 *record=D_80123044;
                    value=*entry;
                    {
                        register u32 minimum WE3_BIND("$5")=record[6];
                        value*=16;
                        position=index-minimum;
                    }
                }
                MATCH_ASM("" : : "r"(id),"r"(index));
                i++;
                func_8006FB90(id,position,value);
            }
            r=D_80123044;
            {
                u32 end=r[7];
                index=(u16)i;
                if (index<=end) {
                    small=index<11;
                    goto rows_loop;
                }
            }
        }
        {
            register u32 selected2 WE3_BIND("$16")=(u8)saved;
            func_80121670(selected2);
            func_8012199C(selected2,*(u8 *)D_80123044);
        }
    }
    if (D_80123044[1]) {
        u16 *r=D_80123044;
        if (r[5]!=r[0] && MULTIPLE5(*(s32 *)(scratch+0x290))) {
            u32 blink=r[2]^1;
            r[2]=blink;
            if (blink) {
                u32 chosen=r[5], minimum=r[6];
                if (chosen>=minimum && chosen<=r[7]) func_8006FAF4((u8)saved+14,chosen-minimum,11);
                func_8006FAF4((u8)saved+26,D_80123044[5],22);
            }
            else {
                u32 chosen=r[5], minimum=r[6];
                if (chosen>=minimum && chosen<=r[7]) func_8006FAF4((u8)saved+14,chosen-minimum,8);
                func_8006FAF4((u8)saved+26,D_80123044[5],23);
            }
        }
    }
    if (D_80123044[1]) {
        u32 selected=(u8)saved;
        func_8006F528(selected+16,D_8012234C,3,1);
        func_8006F528((u8)other+28,D_80122350,2,2);
        if (D_80123048 && selected==D_80123049 && MULTIPLE5(*(s32 *)(scratch+0x290)) && D_80123044[5]==D_80123048-1) {
            func_8006FAF4(7,0,D_80122354[D_80123011]);
            D_80123011 = !D_80123011 ? (D_80123011++, D_80123011) : 0;
        }
    }
    {
        s32 result;
        register u32 tailSide WE3_BIND("$3");
        if (!D_80123044[3]) result=func_8006F714((u8)saved+1,D_800CA2F8,4);
        else result=func_8006F624((u8)saved+1,D_800CA2FC,4);
        tailSide=(u8)saved;
        if (result) {
            D_80123044[3]^=1;
            MATCH_ASM("" : "=r"(saved) : "0"(saved) : "memory");
            tailSide=(u8)saved;
        }
        MATCH_ASM("" : : "r"(tailSide));
        i=0;
        if (D_80122358[tailSide]) {
            register u32 selected WE3_BIND("$5")=tailSide;
            register u32 loopBase WE3_BIND("$6")=selected+12;
            MATCH_ASM("" : "=r"(loopBase) : "0"(loopBase));
            do {
                register u32 offset WE3_BIND("$3")=((u16)i*2+loopBase)*40+0x5DC0;
                register u8 *p WE3_BIND("$4")=(u8 *)((u32)base+offset);
                if (p[4]) {
                    register u32 direction WE3_BIND("$2")=((volatile u8 *)D_8012304A)[selected];
                    s32 x;
                    MATCH_ASM("" : : "r"(direction) : "memory");
                    x=S(p,18);
                    if (direction) direction=x+32;
                    else direction=x-32;
                    MATCH_ASM("" : : "r"(direction));
                    S(p,18)=direction;
                }
                i++;
            }
            while ((u16)i<7);
            MATCH_ASM("" : "=r"(saved) : "0"(saved) : "memory");
            {
                register u32 side2 WE3_BIND("$3")=(u8)saved;
                register u32 offset WE3_BIND("$2")=side2*40+0x5DE8;
                register u8 *p WE3_BIND("$4")=(u8 *)((u32)base+offset);
                if (p[4]) {
                    register u32 direction WE3_BIND("$2")=((volatile u8 *)D_8012304A)[side2];
                    s32 x;
                    MATCH_ASM("" : : "r"(direction) : "memory");
                    x=S(p,18);
                    if (direction) direction=x+32;
                    else direction=x-32;
                    MATCH_ASM("" : : "r"(direction));
                    S(p,18)=direction;
                }
            }
            {
                register u8 *packet WE3_BIND("$6")=func_8001D004(0x100F);
                register u32 side2 WE3_BIND("$2")=(u8)saved;
                register u8 *r WE3_BIND("$3")=(u8 *)(side2*12+(u32)packet);
                register u32 direction WE3_BIND("$2");
                register s32 x WE3_BIND("$4");
                MATCH_ASM("" : : "r"(r));
                direction=((volatile u8 *)D_8012304A)[side2];
                MATCH_ASM("" : : "r"(direction) : "memory");
                x=S(r,8);
                MATCH_ASM("" : : "r"(x));
                if (direction) direction=x+32;
                else direction=x-32;
                MATCH_ASM("" : : "r"(direction));
                S(r,8)=direction;
                MATCH_ASM("" : "=r"(saved) : "0"(saved) : "memory");
                side2=(u8)saved;
                r=(u8 *)(side2*12+(u32)packet);
                {
                    register u8 *nextRecord WE3_BIND("$4")=r+24;
                    register s32 secondX WE3_BIND("$3");
                    MATCH_ASM("" : "=r"(nextRecord) : "0"(nextRecord));
                    direction=((volatile u8 *)D_8012304A)[side2];
                    MATCH_ASM("" : : "r"(direction) : "memory");
                    secondX=S(r,32);
                    MATCH_ASM("" : : "r"(secondX));
                    if (direction) direction=secondX+32;
                    else direction=secondX-32;
                    MATCH_ASM("" : : "r"(direction));
                    S(nextRecord,8)=direction;
                }
            }
            MATCH_ASM("" : "=r"(saved) : "0"(saved) : "memory");
            {
                register u32 side2 WE3_BIND("$4")=(u8)saved;
                register u32 offset WE3_BIND("$2")=side2*2+(u32)base;
                register u8 *r WE3_BIND("$5");
                register u32 direction WE3_BIND("$2");
                s32 x;
                MATCH_ASM("" : "=r"(offset) : "0"(offset));
                r=(u8 *)(offset+0xAC2C);
                MATCH_ASM("" : : "r"(r),"r"(side2));
                direction=((volatile u8 *)D_8012304A)[side2];
                MATCH_ASM("" : : "r"(direction) : "memory");
                x=S(r,0);
                if (direction) direction=x+64;
                else direction=x-64;
                MATCH_ASM("" : : "r"(direction));
                S(r,0)=direction;
            }
            MATCH_ASM("" : "=r"(saved) : "0"(saved) : "memory");
            i=0;
            selected=(u8)saved;
            loopBase=selected+30;
            MATCH_ASM("" : "=r"(loopBase) : "0"(loopBase));
            do {
                register u32 offset WE3_BIND("$3")=((u16)i*2+loopBase)*40+0x5DC0;
                register u8 *p WE3_BIND("$4")=(u8 *)((u32)base+offset);
                if (p[4]) {
                    register u32 direction WE3_BIND("$2")=((volatile u8 *)D_8012304A)[selected];
                    s32 x;
                    MATCH_ASM("" : : "r"(direction) : "memory");
                    x=S(p,18);
                    if (direction) direction=x+32;
                    else direction=x-32;
                    MATCH_ASM("" : : "r"(direction));
                    S(p,18)=direction;
                }
                i++;
            }
            while ((u16)i<3);
            {
                register u32 decrementSide WE3_BIND("$3");
                if (SLOT_MATCH(saved,scratch)) {
                    register u32 direction WE3_BIND("$2");
                    s32 x;
                    MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    direction=((volatile u8 *)D_8012304A)[(u8)saved];
                    MATCH_ASM("" : : "r"(direction) : "memory");
                    x=S(base,0x5EEA);
                    if (direction) direction=x+32;
                    else direction=x-32;
                    MATCH_ASM("" : : "r"(direction));
                    S(base,0x5EEA)=direction;
                    MATCH_ASM("" : "=r"(saved) : "0"(saved));
                    decrementSide=(u8)saved;
                }
                else decrementSide=(u8)saved;
                MATCH_ASM("" : : "r"(decrementSide));
                D_80122358[decrementSide]--;
            }
        }
        return 0;
    }
}
