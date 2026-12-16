#include "common.h"

/* Partial native guest access views, not recovered complete record layouts.
 * All reached pointers, indexed bank/table addresses and aligned half/word
 * accesses require valid mapped storage. The signed partner remainder is not
 * assumed nonnegative, and side/selector bytes are not assumed binary.
 * Signed-half differences fit s32; their squares/sums wrap as u32 before the
 * observed signed comparison. Callback boundaries and aliasing reloads matter.
 * Reached 4840C -> 484F8 -> 4BAA4 state-1 ground division requires scratchB8
 * != -1 (native BREAK 7 on the zero magnitude of B8+1); no default is added.
 * Direct random divisors are 2/5. Reached transitive signed remainders also
 * exclude INT_MIN % -1: 4E5A8 -> 5C7A0 can supply -1 when its bound's signed
 * low half is -2. Native BREAK 6 is preserved as a domain prerequisite.
 * The 5B36C coordinate helper normalizes its
 * two bounded magnitudes before dividing by their nonzero maximum; 9462C
 * divides by a masked shortest distance plus 64, always 64..192.
 * Empty tied outputs retain initialized values consumed by the following
 * real operation; bindings are measured matching aids.
 */
typedef struct {
    u8 unknown[2]; s16 half2; u8 unknown4[2]; s16 half6;
    u8 unknown8[0x38A]; u8 byte392; u8 unknown393[5]; u8 byte398;
    u8 unknown399[0x1B]; u8 byte3B4;
} Resident4840CView;
typedef struct {
    u8 before2[2]; u16 half2; u8 between4[2]; u16 half6; u32 word8;
    u8 betweenC[4]; u32 word10; u8 between14[0x12]; u16 half26;
    u8 between28[0x37C]; u8 copied3A4; u8 between3A5[5]; u8 phase3AA;
} RecordView;
extern u8 D_800FF748[], D_800C6CF0[], D_800C6D0C[], D_8010C328[];
extern u32 func_8005BD1C(u8 *);
extern void func_8004840C(Resident4840CView *);
extern void func_8003EA64(u8 *,s32);
extern void func_8005BA30(u8 *,u32,u32),func_8005653C(u8 *,s32);
extern u32 func_8005B36C(s32,s32,s32,s32),func_8005B7CC(u32,u32,u32);
extern s32 func_8001E6B8(s32),func_8004E5A8(u32);
extern u32 func_8004E410(u8 *);
extern void func_8005B864(RecordView *,u16);
extern s32 func_8009462C(u8 *,u32,u32,s32,s32);
#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define S(o) (*(s16 *)(record+(o)))
#define W(o) (*(u32 *)(record+(o)))
#define HS(o) (*(s16 *)(scratch+(o)))
#define BS(o) (scratch[o])
#define WS(o) (*(u32 *)(scratch+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define PS(p,o) (*(s16 *)((p)+(o)))
#define PW(p,o) (*(u32 *)((p)+(o)))
#define SIDE_SELECTOR(side) ({ u8 *selectors=scratch; selectors+=(side)*2; selectors[0x31E]; })

void func_8003E204(u8 *record)
{
    u32 initialByte=1;
    __asm__("" : "=r"(initialByte) : "0"(initialByte));
    {
    u8 *scratch =(u8 *)0x1F800000;
    register u8 *base __asm__("$18")=D_800FF748;
    register u8 *other __asm__("$18");
    register s32 aim __asm__("$16");
    s32 adjustment ;
    s32 result ;
    u32 delta;
    u32 heading ;
    {
        register u32 previousHalf __asm__("$2")=H(0x3AE);
        B(0x3A7)=initialByte;
        H(0x3AE)=previousHalf-3;
    }
    switch(B(0x397)) {
    case 0:
        func_8005BD1C(record);
        B(0x3D1)=0;
        if (!B(0x390)) {
            func_8005BA30(record,0x26,15);
            if (B(0x38D)==BS(0x2A8) || B(0x38D)!=SIDE_SELECTOR(B(0x399))) {
                B(0x396)=1; B(0x397)=0;
            } else { B(0x396)=27; B(0x397)=1; }
        }
        W(0x3A0)+=9;
        if (W(0x3A0)>=37) W(0x3A0)=36;
        break;
    case 16:
        func_8005BD1C(record);
        func_8004840C((Resident4840CView *)record);
        aim=func_8005B36C(S(2),S(6),HS(0xF8),HS(0xFC));
        other=base+(s16)((s16)H(0x3C2)%24)*1000;
        if (BS(0x2A9)) {
            u8 *ball=BALL;
            s32 bx ;
            s32 bz;
            s32 x,z;
            u32 square1,square2,square3,square4;
            bx=PS(ball,2); x=S(2)-bx;
            square1=(u32)x*(u32)x;
            bz=PS(ball,6); z=S(6)-bz;
            square2=(u32)z*(u32)z;
            x=PS(other,2)-bx;
            square3=(u32)x*(u32)x;
            z=PS(other,6)-bz;
            square4=(u32)z*(u32)z;
            if ((s32)(square1+square2)>=(s32)(square3+square4+0x9000)) {
                register u32 low __asm__("$4")=aim&255;
                if (!B(0x3AC)) aim=low+6;
                else aim=low-6;
            }
        }
        {
            u32 current=B(0x3AA);
            delta=(aim-current)&255;
            if (delta>=129 ? (s32)((current-aim)&255)<25 : (s32)delta<25) {
                W(0x3A0)+=S(0x3C6)/4;
                if ((u32)S(0x3C6)<W(0x3A0)) W(0x3A0)=S(0x3C6);
            } else {
                u32 previous=W(0x3A0);
                register u32 reduced __asm__("$2");
                if(previous>=51) reduced=previous-16;
                else reduced=34;
                W(0x3A0)=reduced;
            }
        }
        {
            u8 *ball=BALL;
            s32 bx ;
            s32 bz;
            s32 x,z;
            u32 square1,square2,square3,square4;
            bx=PS(ball,2); x=S(2)-bx;
            square1=(u32)x*(u32)x;
            bz=PS(ball,6); z=S(6)-bz;
            square2=(u32)z*(u32)z;
            x=PS(other,2)-bx;
            square3=(u32)x*(u32)x;
            z=PS(other,6)-bz;
            square4=(u32)z*(u32)z;
            {
                u32 predicate =(s32)(square1+square2)>(s32)(square3+square4);
                result=predicate^1;
            }
        }
        if (result) {
            u32 otherPower;
            u32 limit ;
            B(0x3AA)=func_8005B7CC(aim&255,B(0x3AA),12);
            limit=S(0x3C6);
            otherPower=PW(other,0x3A0);
            if (otherPower>=limit) H(0x3C6)=otherPower;
        } else if (B(0x390)<5) B(0x3AA)=func_8005B7CC(aim&255,B(0x3AA),2);
        func_8003EA64(record,1);
        if (B(0x396)!=16 && B(0x390)==0) {
            func_8005BA30(record,0x26,1);
            if (B(0x38D)==BS(0x2AA)) { B(0x396)=27; B(0x397)=1; }
            else if (result) { B(0x396)=15; B(0x397)=0; }
            else {
                B(0x3D0)=func_8001E6B8(5)+4;
                B(0x3D1)=2; B(0x397)=17;
                func_8005653C(record,1);
            }
        }
        break;
    case 17:
        func_8005BD1C(record);
        if (!B(0x3D0)) {
            if (B(0x39A)) {
                u32 selector=BS(0x328)&255;
                if (selector) {
                    u8 *ball=BALL;
                    s32 x=S(2)-PS(ball,2);
                    s32 z=S(6)-PS(ball,6);
                    if ((s32)((u32)x*(u32)x+(u32)z*(u32)z)<=0x10000) goto case17_end;
                }
                {
                    u32 next=PW(BALL,0x3A0) ? D_800C6D0C[selector] : 8;
                    __asm__("" : "=r"(next) : "0"(next));
                    B(0x3D0)=next;
                }
            }
case17_end:
            B(0x396)=1; B(0x397)=0;
        }
        break;
    case 32:
        func_8005BD1C(record);
        func_8003EA64(record,2);
        W(0x3A0)=(D_800C6CF0[B(0x390)]*S(0x3C6))/28;
        if (!B(0x390)) {
            if (B(0x38D)==BS(0x2AA) && !BS(0x2A9)) {
                func_8005BA30(record,0x26,15);
                if (B(0x38D)==SIDE_SELECTOR(B(0x399))) { B(0x396)=27; B(0x397)=1; }
                else { B(0x396)=1; B(0x397)=0; }
            } else {
                u32 timer, header;
                func_8005653C(record,0);
                func_8005BA30(record,1,0);
                timer=func_8001E6B8(5)+12;
                header=*(u32 *)(D_8010C328+B(0x392)*12+B(0x398)*264);
                B(0x397)=48;
                B(0x3D0)=timer-(header>>28);
            }
            W(0x3A0)=0;
        }
        break;
    case 48:
        B(0x3AA)=func_8005B7CC(func_8005B36C(S(2),S(6),HS(0x3C),HS(0x6C))&255,B(0x3AA),16);
        func_8005BD1C(record);
        {
            u32 speed=W(0x3A0);
            if (speed<19) W(0x3A0)=0;
            else W(0x3A0)=speed-18;
        }
        if (!B(0x3D0)) {
            if (B(0x39A)) {
                u32 next=PW(BALL,0x3A0) ? D_800C6D0C[BS(0x328)&255] : 2;
                __asm__("" : "=r"(next) : "0"(next));
                B(0x3D0)=next;
            }
            B(0x396)=0; B(0x397)=0;
        }
        break;
    }
    func_8005B864((RecordView *)record,(u16)W(0x3A0));
    if (!BS(0x2A9)) {
        adjustment=-48;
        if (!S(0x3CC)) {
            if (WS(0x2B0)==1) heading=func_8004E410(record);
            else {
                if (func_8001E6B8(2)) goto toward_heading;
                {
                    u32 current=B(0x3AA), toward=BALL[0x3A4];
                    delta=(current-toward)&255;
                    if (delta>=129 ? (s32)((toward-current)&255)<49 : (s32)delta<49) {
toward_heading:
                    {
                    u32 current=B(0x3AA), toward;
                    u32 reverse;
                    register u32 opposite __asm__("$2");
                    register u32 forward __asm__("$2");
                    u32 shortArc ;
                    register u32 source __asm__("$4");
                    u32 target ;
                    u32 half ;
                    u8 *ball ;
                    __asm__("" : "=r"(current) : "0"(current));
                    ball=BALL;
                    toward=ball[0x3A4];
                    reverse=current+128;
                    source=current&255;
                    opposite=toward+128;
                    target=opposite&255;
                    forward=toward-reverse;
                    half=forward&255;
                    shortArc=half<129;
                    half >>= 1;
                    if (!shortArc) {
                        u32 backward =(reverse-toward)&255;
                        half=backward>>1;
                    }
                    heading=func_8005B7CC(source,target,half);
                    }
                    } else {
                    u32 raw =BALL[0x3A4];
                    heading=raw-128;
                    }
                }
            }
            adjustment=0;
        } else {
            u32 raw =BALL[0x3A4];
            heading=raw-128;
        }
        heading &= 255;
        func_8009462C(record,12,heading,adjustment,func_8004E5A8(heading));
    }
    }
}
