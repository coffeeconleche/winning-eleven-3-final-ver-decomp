#include "common.h"

extern u8 D_800FF748[];
extern s32 func_8001E6B8(s32);
extern s32 func_8005C7A0(u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B61C(u32,u32,u32,u32);
extern u32 func_800B1128(u32);
extern u32 func_80049D94(u8 *);
extern void func_800676C4(u32,s16,s16,u8);
extern void func_80056B5C(u8 *);
extern void func_8004B0F0(u8 *,u32,u32,u32);
extern void func_800AB620(s32);
extern void func_8004B278(void);
extern void func_80089D00(u8 *,u32,s32,s32);
extern void func_80049A94(u8 *,u32,u32,s32,s32);
typedef struct {
    u8 unknown[2]; s16 half2; u8 unknown4[2]; s16 half6;
    u8 unknown8[0x391]; u8 byte399;
} Resident533F4View;
typedef struct {
    u8 unknown[2]; s16 half2; u8 unknown4[0x395]; u8 byte399;
} Resident56C60View;
extern s32 func_800533F4(Resident533F4View *,u32,u32,u32);
extern void func_80056C60(Resident56C60View *);

#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
#define B(p,o) (*((u8 *)(p)+(o)))
#define P (*(u8 **)(scratch+0x2F4))
#define S(o) (*(s16 *)(scratch+(o)))
#define T(o) (*(u16 *)(scratch+(o)))
#define V(o) (*(u32 *)(scratch+(o)))

/* Caller records are initialized rows1..22; scratch descriptor is preceding
 * row0. Preflight proves zero3C2 remains zero on paths with no partner capture.
 * Signed remainder and valid computed guest-address prerequisites are retained.
 * Every reached helper retains its valid-memory and nontrapping domain;
 * ground-contact 4BAA4 requires scratch B8+1 != 0 on each reached division.
 * Matching bindings and empty output captures retain actual consumed values.
 * No incoming saved register, fabricated pointer default or noalias assumption.
 */
void func_800391B8(u8 *record)
{
    u8 *bank=D_800FF748;
    u8 *scratch=(u8 *)0x1F800000;
    u8 *partner;
    u8 *descriptorRecord;
    s32 oriented, x, z, angle, vertical, sample, factor;
    s32 targetX,targetZ;
    u32 distance, speed, quotient, squared, dx, heading;
    s32 difference;
    u16 savedX,savedZ;
    u8 selection;
    s32 link;
    link=H(record,0x3C2);

    if (link==0) {
        {
            u32 side=B(record,0x399);
            /* B04 */         register s32 initialX __asm__("$5")=H(record,2);
            /* I02 */         __asm__ ("" : "=r"(side) : "0"(side));
            oriented=-initialX;
            if (!side) oriented=initialX;
        }
        /* I03 */         __asm__ ("" : "=r"(record) : "0"(record));
        if ((s16)oriented>=0x23E3) {
            s32 localZ, spread;
            {
                s32 argumentX=H(record,2);
                u8 side=B(record,0x399);
                s32 argumentZ=H(record,6);
                s32 goal=-0x28F0;
                if (!side) goal=0x28F0;
                {
                    s32 actualAngle=func_8005B36C(argumentX,argumentZ,goal,0);
                    angle=actualAngle;
                }
            }
            angle+=func_8005C7A0(20);
            x=H(record,2);
            dx=(u32)(B(record,0x399)?x+0x28F0:x-0x28F0);
            localZ=H(record,6);
            squared=(u32)localZ*(u32)localZ;
            {
                u32 combined=dx*(u32)(B(record,0x399)?x+0x28F0:x-0x28F0)+squared;
                u32 actualDistance=func_800B1128(combined);
                distance=actualDistance;
            }
            spread=func_8001E6B8(16)+32;
            speed=distance/40u+(u32)spread;
            vertical=(s32)(distance/480u)-10;
            oriented=4;
            goto afterJitter;
        }
        if ((s16)oriented>=-0x1109 && B(record,0x396)!=37 && B(record,0x396)!=40) {
            u16 partnerZ;
            /* B07 */             register s32 offset __asm__("$4");
            s32 facing;
            offset=func_8001E6B8(512)+768;
            {
                u32 side=B(record,0x399);
                s32 coordinate=H(record,2);
                oriented=side?coordinate-offset:coordinate+offset;
            }
            func_800676C4(B(record,0x399),(s16)oriented,H(record,6),0);
            selection=(u8)func_80049D94(record);
            partner=(u8 *)((u32)bank+(u8)(selection%24u)*1000u);
            /* I07 */             __asm__ ("" : "=r"(partner), "=r"(record) : "0"(partner), "1"(record));
            {
                u32 squareX;
                /* B12 */         register u32 squareZ __asm__("$3");
                {
                    s32 sourceX=H(record,2);
                    s32 partnerX=H(partner,2);
                    /* B15 */         register s32 deltaX __asm__("$2");
                    /* I08 */         __asm__ ("" : "=r"(sourceX) : "0"(sourceX));
                    deltaX=sourceX-partnerX;
                    squareX=(u32)deltaX*(u32)deltaX;
                }
                {
                    s32 sourceZ=H(record,6);
                    s32 partnerZ=H(partner,6);
                    /* B18 */         register s32 deltaZ __asm__("$2");
                    /* I09 */         __asm__ ("" : "=r"(sourceZ) : "0"(sourceZ));
                    deltaZ=sourceZ-partnerZ;
                    squareZ=(u32)deltaZ*(u32)deltaZ;
                }
                {
                    u32 actualDistance;
                    /* I10 */             __asm__ ("" : "=r"(squareX) : "0"(squareX));
                    actualDistance=func_800B1128(squareX+squareZ);
                    distance=actualDistance;
                }
            }
            {
                /* Preserve the native unsigned LHU separately from the signed LH.
                 * This consumed value constructor leaves a natural dead stack slot;
                 * no object load/store remains in the emitted instructions. */
                struct { u16 value; } snapshot={*(volatile u16 *)(partner+6)};
                partnerZ=snapshot.value;
            }
            if ((u8)(func_8005B36C(H(record,2),H(record,6),
                H(partner,2),H(partner,6))-
                (B(record,0x399)<<7))>=129u) {
                facing=(B(record,0x399)<<7)-
                func_8005B36C(H(record,2),H(record,6),
                    H(partner,2),H(partner,6));
            } else {
                facing=func_8005B36C(H(record,2),H(record,6),
                    H(partner,2),H(partner,6))-
                (B(record,0x399)<<7);
            }
            if ((u8)facing>=96u) {
                {
                    s32 argumentX=H(record,2);
                    u8 side=B(record,0x399);
                    s32 argumentZ=H(record,6);
                    s32 goal=-0x3320;
                    if (!side) goal=0x3320;
                    {
                        s32 actualAngle=func_8005B36C(argumentX,argumentZ,goal,0);
                        s32 jitterLimit=32;
                        /* I12 */                 __asm__ ("" : "=r"(jitterLimit) : "0"(jitterLimit));
                        oriented=actualAngle;
                        angle=oriented+func_8005C7A0(jitterLimit);
                    }
                }
                vertical=func_8001E6B8(8)+4;
                oriented=3;
            } else {
                offset=func_8001E6B8(1024)+1024;
                {
                    u32 side=B(record,0x399);
                    /* B22 */                 register s32 coordinate __asm__("$3")=H(partner,2);
                    oriented=side?coordinate-offset:coordinate+offset;
                }
                angle=func_8005B36C(H(record,2),H(record,6),(s16)oriented,(s16)partnerZ);
                quotient=distance>>8;
                vertical=(s32)quotient-10;
                speed=(distance>>6)+56u;
                squared=distance*distance;
                if ((u8)func_800533F4((Resident533F4View *)record,
                    (u8)angle,16,squared)) {
                    {
                        s32 random=func_8001E6B8(4);
                        s32 base=(s32)quotient-2;
                        vertical=base+random;
                    }
                }
                U(record,0x3C2)=B(partner,0x38D);
                oriented=4;
            }
        } else {
            {
                u32 side=B(record,0x399);
                /* B26 */             register s32 initialX __asm__("$5")=H(record,2);
                /* I15 */             __asm__ ("" : "=r"(side) : "0"(side));
                oriented=-initialX;
                if (!side) oriented=initialX;
            }
            /* I16 */             __asm__ ("" : "=r"(record) : "0"(record));
            if ((s16)oriented>=-0x22E1) {
                {
                    s32 argumentX=H(record,2);
                    u8 side=B(record,0x399);
                    s32 argumentZ=H(record,6);
                    s32 goal=-0x3320;
                    if (!side) goal=0x3320;
                    {
                        s32 actualAngle=func_8005B36C(argumentX,argumentZ,goal,0);
                        s32 jitterLimit=16;
                        /* I17 */                 __asm__ ("" : "=r"(jitterLimit) : "0"(jitterLimit));
                        oriented=actualAngle;
                        angle=oriented+func_8005C7A0(jitterLimit);
                    }
                }
            } else {
                z=H(record,6);
                if (B(record,0x399)?z>0:z<0) {
                    s32 spread=func_8001E6B8(12)+8;
                    angle=(B(record,0x399)<<7)-spread;
                } else {
                    s32 spread=func_8001E6B8(12)+8;
                    angle=(B(record,0x399)<<7)+spread;
                }
            }
            vertical=func_8001E6B8(5)+14;
            {
                s32 choice=func_8001E6B8(5);
                if (choice==3) goto modeOne;
                oriented=0;
                if (choice<4) goto modeChosen;
                if (choice==4) goto modeTwo;
                goto modeChosen;
            modeOne:
                oriented=1;
                goto modeChosen;
            modeTwo:
                oriented=2;
            modeChosen:;
            }
        }
        angle+=func_8005C7A0(8);
    afterJitter:
        {
            s32 randomVertical;
            /* B29 */         register s32 baseVertical __asm__("$3");
            switch (oriented) {
            case 0:
                speed=func_8001E6B8(8)+104;
                randomVertical=func_8001E6B8(4);
                baseVertical=vertical-1;
                goto applyVertical;
            case 1:
                oriented=func_8001E6B8(16);
                speed=oriented*3+108;
                vertical-=oriented+func_8001E6B8(4);
                break;
            case 2:
                oriented=func_8001E6B8(8);
                {
                    u32 product=(u32)oriented*4u;
                    speed=100u-product;
                }
                {
                    s32 base=vertical-4;
                    vertical=base+oriented;
                }
                break;
            case 3:
                speed=func_8001E6B8(32)+64;
                randomVertical=func_8001E6B8(6);
                baseVertical=vertical-2;
            applyVertical:
                vertical=baseVertical+randomVertical;
                break;
            }
        }
        heading=B(record,0x3A4);
        difference=(u8)(heading-angle);
        if (difference>=129u) factor=256-((s32)((angle-heading)&255)>>2);
        else factor=256-(difference>>2);
        if (H(record,4)==0) factor-=12;
        {
            s32 descriptorX=H(P,2);
            if ((B(record,0x399)?-descriptorX>=-0x23E2:descriptorX>=-0x23E2) &&
                B(record,0x39B)) factor-=func_8001E6B8(32);
        }
        speed=(speed*(u32)factor)>>8;
        if (speed>=136u) speed=136;
        func_80056B5C(record);
        descriptorRecord=record;
    } else {
        partner=(u8 *)((u32)((s16)(link%24)*1000)+(u32)bank);
        /* I22 */             __asm__ ("" : "=r"(partner), "=r"(record) : "0"(partner), "1"(record));
        {
            u32 squareX;
            /* B33 */         register u32 squareZ __asm__("$3");
            {
                s32 sourceX=H(record,2);
                s32 partnerX=H(partner,2);
                /* B36 */         register s32 deltaX __asm__("$2");
                /* I23 */         __asm__ ("" : "=r"(sourceX) : "0"(sourceX));
                deltaX=sourceX-partnerX;
                squareX=(u32)deltaX*(u32)deltaX;
            }
            {
                s32 sourceZ=H(record,6);
                s32 partnerZ=H(partner,6);
                /* B39 */         register s32 deltaZ __asm__("$2");
                /* I24 */         __asm__ ("" : "=r"(sourceZ) : "0"(sourceZ));
                deltaZ=sourceZ-partnerZ;
                squareZ=(u32)deltaZ*(u32)deltaZ;
            }
            {
                /* B40 */             register u32 actualDistance __asm__("$18");
                /* I25 */             __asm__ ("" : "=r"(squareX) : "0"(squareX));
                actualDistance=func_800B1128(squareX+squareZ);
                /* I26 */             __asm__ ("" : "=r"(actualDistance) : "0"(actualDistance));
                distance=actualDistance;
            }
        }
        targetX=(s16)(U(partner,2)+(W(partner,8)<<4));
        targetZ=(s16)(U(partner,6)+(W(partner,0x10)<<4));
        angle=func_8005B61C(S(0x36),S(0x66),targetX,targetZ);
        speed=distance/52u+48u;
        quotient=distance/480u;
        vertical=(s32)quotient-10;
        squared=distance*distance;
        if ((u8)func_800533F4((Resident533F4View *)record,
            (u8)angle,12,squared)) {
            {
                s32 random=func_8001E6B8(4);
                s32 base=(s32)quotient-4;
                vertical=base+random;
            }
        }
        func_80056C60((Resident56C60View *)record);
        descriptorRecord=record;
        if (speed>=136u) speed=136;
    }
    func_8004B0F0(descriptorRecord,(u8)angle,speed,(u32)vertical);
    B(P,0x3B2)=4;
    sample=func_8001E6B8(2);
    U(P,0x3CA)=sample;
    sample=func_8001E6B8(3);
    U(P,0x3C8)=12-sample;
    B(P,0x396)=4;
    T(0x31C)=(u8)(B(record,0x399)^1);
    func_800AB620(0x508);
    func_8004B278();
    {
        /* B43 */     register s32 helperX __asm__("$6");
        /* B44 */     register s32 helperZ __asm__("$7");
        u8 *helperRecord=record;
        u32 helperSelection;
        if (H(record,0x3C2)) {
            V(0x2B0)=8;
            {
                u16 actualX=U(partner,2);
                u16 actualZ=U(partner,6);
                savedX=actualX;
                savedZ=actualZ;
            }
            helperX=(s16)T(0x2B4);
            helperSelection=B(partner,0x38D);
            helperZ=(s16)T(0x2B6);
        } else {
            helperSelection=0;
            {
                /* B47 */         register u16 actualX __asm__("$16")=T(0x2B4);
                /* B48 */         register u16 actualZ __asm__("$19")=T(0x2B6);
                savedX=actualX;
                savedZ=actualZ;
            }
            helperX=(s16)savedX;
            helperZ=(s16)savedZ;
        }
        func_80089D00(helperRecord,helperSelection,helperX,helperZ);
    }
    func_80049A94(record,1,1,(s16)savedX,(s16)savedZ);
    B(record,0x3AB)=angle;
}
