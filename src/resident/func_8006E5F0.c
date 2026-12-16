#include "common.h"

extern u8 D_800FF748[];
extern void func_8005BA78(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern s32 func_800494C0(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_80048AD8(u8 *, u32, u32, u32);
extern void func_800479B8(u8 *, u32);
extern void func_8005B908(u8 *);

#define B(o) record[o]
#define H(o) (*(u16 *)(record+(o)))
#define S(o) (*(s16 *)(record+(o)))
#define W(o) (*(u32 *)(record+(o)))
#define SB(o) (((u8 *)((u32)scratch+(u32)(o)))[0])
#define SH(o) ((s16)scratch[(o)/2])
#define CURRENT (*(u8 **)((u8 *)scratch+0x2F4))

/* Flat native PS1 access views require mapped, aligned record/scratch/row
 * addresses and valid actual byte-indexed tables; aliases remain possible.
 * Word products and sums wrap. B1128 retains its native valid-lookup domain
 * for high-bit inputs; no nonnegative gameplay bound is assumed. Reached
 * 479B8 paths inherit the native nontrapping prerequisite record[3B5] != 2
 * for its signed divisor record[3B5]-2, with no added guard or default. */
void func_8006E5F0(u8 *input)
{
    u8 *record = input;
    register u8 *baseUse __asm__("s0");
    u16 *scratch;
    register u8 *other __asm__("s2");
    u32 heading, distance;
    u32 difference;
    u32 nearest;
    register u32 squareX __asm__("a1");
    register u32 squareZ __asm__("v1");
    register s32 dx __asm__("v1");
    s32 dz;
    s32 goal,vertical;
    register s32 delta __asm__("v0");
    u16 captured;
    u32 state;
    baseUse=D_800FF748;
    B(0x3A7)=1;
    B(0x3D1)=1;
    H(0x3AE)-=2;
    scratch=(u16 *)0x1F800000;
    switch (B(0x397)) {
    case 0:
        func_8005BA78(record,38,B(0x390));
        H(4)=0;
        B(0x397)++;
    case 1:
        func_8005BD1C(record);
        if (B(0x3B2)==1) {
            {
                u8 *indexed=(u8 *)scratch;
                register u32 offset __asm__("v0");
                indexed+=(B(0x399)^1)*2;
                offset=((indexed[0x31E]%24U)&255)*1000;
                other=baseUse+offset;
            }
            {
                s32 x=*(s16 *)(other+2);
                s32 z=*(s16 *)(other+6);
                goal=0x33A0;
                if (B(0x399)==0) goal=-0x33A0;
                heading=func_8005B36C(x,z,goal,0);
            }
            if (((func_8005B36C(*(s16 *)(other+2),*(s16 *)(other+6),S(2),S(6))-heading)&255)>=129)
                difference=heading-func_8005B36C(*(s16 *)(other+2),*(s16 *)(other+6),S(2),S(6));
            else
                difference=func_8005B36C(*(s16 *)(other+2),*(s16 *)(other+6),S(2),S(6))-heading;
            dx=S(2);
            dx-=*(s16 *)(other+2);
            dx=(s32)((u32)dx+*(u32 *)(other+8)*4U);
            squareX=(u32)dx*(u32)dx;
            dz=S(6);
            dz-=*(s16 *)(other+6);
            dz=(s32)((u32)dz+*(u32 *)(other+16)*4U);
            squareZ=(u32)dz*(u32)dz;
            distance=func_800B1128(squareX+squareZ);
            if ((difference&255)>=5) difference=5;
            distance=(distance*((difference&255)+4U))/10U;
            difference=heading&255;
            scratch[0xF8/2]=*(u16 *)(other+2)+*(u32 *)(other+8)*4U+func_8001E694(difference,distance);
            scratch[0xFC/2]=*(u16 *)(other+6)+*(u32 *)(other+16)*4U+func_8001E5A4(difference,distance);
        }
        captured=scratch[0xF8/2];
        if ((s16)captured>=0x3300) *(s16 *)((u8 *)scratch+0xF8)=0x3300;
        else if ((s16)captured<=-0x3300) *(s16 *)((u8 *)scratch+0xF8)=-0x3300;
        delta=S(2);
        delta-=SH(0xF8);
        squareX=(u32)delta*(u32)delta;
        delta=S(6);
        delta-=SH(0xFC);
        squareZ=(u32)delta*(u32)delta;
        distance=squareX+squareZ;
        nearest=(u32)func_800494C0(record);
        if (S(0x3BE)==0) {
            if (SH(0x5E)<-352) {
                u8 *current=CURRENT;
                delta=S(2);
                delta-=*(s16 *)(current+2);
                squareX=(u32)delta*(u32)delta;
                delta=S(6);
                delta-=*(s16 *)(current+6);
                squareZ=(u32)delta*(u32)delta;
                if ((s32)(squareX+squareZ)<=0x3FFFFF) {
                    state=36;
                    goto changeState;
                }
            }
            if (SB(0x2A9) && SB(0x2CF+B(0x398))==1 && distance<=0x8FFFFU) {
                if (((B(0x3AA)-func_8005B36C(S(2),S(6),*(s16 *)(CURRENT+2),*(s16 *)(CURRENT+6)))&255)>=129) {
                    if ((s32)((func_8005B36C(S(2),S(6),*(s16 *)(CURRENT+2),*(s16 *)(CURRENT+6))-B(0x3AA))&255)<40) goto state13;
                } else {
                    if ((s32)((B(0x3AA)-func_8005B36C(S(2),S(6),*(s16 *)(CURRENT+2),*(s16 *)(CURRENT+6)))&255)<40) goto state13;
                }
            }
            if (distance<=0x23FFFU && SH(0x4E)>=-127) {
                vertical=*(s32 *)(CURRENT+12);
                if (vertical<0) vertical=(s32)(0U-(u32)vertical);
                if (vertical<0x1700 && nearest>0x40000U) {
                    state=10;
                    goto changeState;
                }
            }
        }
        goto movement;
    state13:
        state=13;
    changeState:
        B(0x396)=state;
        B(0x397)=0;
        break;
    movement:
        if (SB(0x2A9)) {
            if (SB(0x2AC)!=B(0x38D) || nearest<=distance+0x40000U) goto ordinaryMove;
            func_800479B8(record,0);
        } else {
            heading=func_8005B36C(S(2),S(6),SH(0x36),SH(0x66));
            distance=func_800B1128(distance);
            if (distance<64) {
                func_8005BA30(record,14,15);
                B(0x3AA)=func_8005B7CC(heading&255,B(0x3AA),16);
                if (W(0x3A0)<19) W(0x3A0)=0;
                else W(0x3A0)-=18;
                *(u16 *)(CURRENT+0x3DC)=2;
            } else {
                u32 localDifference;
                nearest=func_8005B36C(S(2),S(6),SH(0xF8),SH(0xFC));
                localDifference=nearest-heading;
                if ((localDifference&255)>=129) localDifference=heading-nearest;
                if ((distance<256 && (localDifference&255)>=48) || (distance<768 && (localDifference&255)>=96))
                    func_80048AD8(record,nearest&255,heading&255,distance&65535);
                else {
                ordinaryMove:
                    func_800479B8(record,1);
                }
            }
        }
        break;
    }
    if ((H(0x3D4)&scratch[(B(0x398)*2+0x32)/2])==0 || (SB(0x29A)&255)!=1) {
        B(0x396)=130;
        B(0x397)=0;
    }
    func_8005B908(record);
}
