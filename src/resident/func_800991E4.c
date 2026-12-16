#include "types.h"

/* Partial views of existing record/scratch storage, not new allocations.
 * The caller supplies a valid aligned record; fields retain native widths.
 * One-field constructors capture two actual coordinates consumed below.
 * Their historical temporary slots survive scalarization, but no local data
 * loads/stores remain in the matched function. Register identities below
 * preserve only initialized values subsequently used by real calculations.
 */

extern void func_80098428(void);
extern void func_800989C8(s16 *, u8);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern u16 D_800CA70C, D_800CA70E, D_800CA710;
extern s16 D_800E6D90, D_800E6D92, D_800E6D94;
extern s16 D_800E6DE8, D_800E6DEA, D_800E6DEC;
extern s16 D_800E6DF0, D_800E6DF2, D_800E6DF4;
extern s16 D_800E6DF8, D_800E6DFA, D_800E6DFC;
extern u8 D_800FF6A4;

typedef struct { s32 value; } Native991E4Magnitude;

#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
#define B(p,o) (*((u8 *)(p)+(o)))
#define P (*(u8 *volatile *)(scratch+0x2F4))
#define S(o) (*(s16 *)(scratch+(o)))
#define R(o) (*(volatile u16 *)(scratch+(o)))
#define T(o) (*(u16 *)(scratch+(o)))
#define C(o) (*(u8 *)(scratch+(o)))

void func_800991E4(u8 *p)
{
    s32 selector=*(s16 *)0x1F8000E0;
    register u8 *scratch __asm__("$17")=(u8 *)0x1F800000;
    switch (selector) {
    case 12:
    {
        s32 x, z, t, a, b;
        u8 *q;
        u8 *q0;
        u8 *q1;
        u8 *q2;

        u8 *initial;
        u8 *limitRecord,*scaledRecord,*heightRecord;
        initial=P;
        {
        Native991E4Magnitude initialCoordinate={H(initial,2)};
        s32 initialMagnitude=initialCoordinate.value;
        if (__builtin_abs(initialMagnitude)>=0x3321) {
            Native991E4Magnitude lateralCoordinate={H(initial,6)};
            z=lateralCoordinate.value;
            if (__builtin_abs(z)>=0x372) {
                t=0x371;
                if (z<0) t=-0x371;
                H(initial,6)=t;
            }
            limitRecord=P;
            x=H(limitRecord,2);
            if (__builtin_abs(x)>=0x3626) {
                U(p,0x26)+=T(0xC2);
                S(0xC2)=(s16)T(0xC2)*8/10;
                T(0xBE)+=(s16)T(0xC6)/25;
                scaledRecord=P;
                if (H(scaledRecord,4)>=-63) {
                    S(0xC6)=(s16)T(0xC6)*18/20;
                    S(0xBE)=(s16)T(0xBE)*18/20;
                }
            } else {
                t=0x3625;
                if (x<0) t=-0x3625;
                H(limitRecord,2)=t;
            }
            heightRecord=P;
            if (H(heightRecord,4)<-0x29E) {
                H(heightRecord,4)=-0x29E;
                W(p,0xC)=0u-W(p,0xC);
            }
        }
        }
        q0=P; U(q0,2)+=T(0xBE);
        q1=P; U(q1,6)+=T(0xC2);
        q2=P; x=H(q2,2);
        if (__builtin_abs(x)>=0x3706) {
            t=0x3705;
            if (x<0) t=-0x3705;
            H(q2,2)=t;
        }
        if (!T(0xBE) && !T(0xC2)) {
            q2=P;
            if (H(q2,4)>=-32) W(q2,0xC)=(s32)(W(q2,0xC)<<3)/10;
        }
        func_800989C8((s16 *)p,0);
        break;
    }
    case 13:
    {
        s32 x, z, t, a, b;
        u8 *q;
        u32 cx,cy,cz;
        u16 xDelta;
        u8 *q0;
        u8 *q1;
        u8 *q2;
        u8 *q3;
        u8 *q4;
        u8 *q5;

        if (__builtin_abs(H(P,6))>=0x3B2) {
            a=(s16)T(0xBE)*7/10;
            S(0xBE)=a;
            U(p,0x26)+=a;
            T(0xC2)+=(s16)T(0xCA)/10;
        }
        q0=P;
        if (H(q0,4)<-0x29E) {
            H(q0,4)=-0x29E;
            W(p,0xC)=0u-W(p,0xC);
        }
        q1=P; z=H(q1,6);
        if (__builtin_abs(z)<0x3F2) {
            t=0x3F2;
            if (z<0) t=-0x3F2;
            H(q1,6)=t;
            R(0xC2)=0;
            R(0xCA)=0;
            q1=P;
        }
        xDelta=T(0xBE);
        U(q1,2)+=xDelta;
        q2=P; U(q2,6)+=T(0xC2);
        q3=P; z=H(q3,6);
        if (__builtin_abs(z)>=0x493) {
            t=0x492;
            if (z<0) t=-0x492;
            H(q3,6)=t;
        }
        if (!T(0xBE) && !T(0xC2)) {
            q3=P;
            if (H(q3,4)<-32) goto horizontalClamp;
            W(q3,0xC)=(s32)(W(q3,0xC)<<3)/10;
        }
        q3=P;
horizontalClamp:
        q4=q3; x=H(q4,2);
        if (__builtin_abs(x)<0x3365) {
            t=0x3365;
            if (x<0) t=-0x3365;
            H(q4,2)=t;
        }
        q5=P; x=H(q5,2);
        if (__builtin_abs(x)>=0x35A6) {
            t=0x35A5;
            if (x<0) t=-0x35A5;
            H(q5,2)=t;
        }
        cx=D_800CA70C; cy=D_800CA70E; cz=D_800CA710;
        D_800E6D90=cx; D_800E6D92=cy; D_800E6D94=cz;
        func_800989C8((s16 *)p,0);
        break;
    }
    case 10:
    {
        s32 x, z, t, a, b;
        u8 *q;
        register u32 capturedHorizontal __asm__("$3");
        u32 reflectedHorizontal;
        u8 *bounceRecord;
        u8 *q0;

        C(0xDE)=1;
        if (__builtin_abs(H(p,2))<0x32E0) break;
        if (__builtin_abs(H(p,6))>=0x393) {
            S(0xE0)=13;
            W(p,8)=func_8001E694(B(p,0x3A4),W(p,0x3A0)>>8);
            b=func_8001E5A4(B(p,0x3A4),W(p,0x3A0)>>8);
            capturedHorizontal=W(p,8);
            W(p,0x10)=b;
            S(0xC0)=0;
            S(0xBE)=capturedHorizontal;
            S(0xC2)=(s32)W(p,0x10)/3;
            reflectedHorizontal=W(p,8);
            S(0xC8)=0;
            S(0xC6)=0u-reflectedHorizontal;
            a=(s32)W(p,0x10);
            t=(s32)(0u-(u32)a)/2;
            if (a<0) t+=5; else t-=5;
            bounceRecord=p;

            S(0xCA)=t;
            W(p,0x3A0)=0;
            func_800989C8((s16 *)bounceRecord,0);
            W(p,0xC)=(s32)W(p,0xC)/2;
            break;
        }
        q0=P;
        if (__builtin_abs(H(q0,2))<0x35A6) goto bounceHeight;
            S(0xE0)=12;
            W(p,8)=func_8001E694(B(p,0x3A4),W(p,0x3A0)>>8);
            b=func_8001E5A4(B(p,0x3A4),W(p,0x3A0)>>8);
            capturedHorizontal=W(p,8);
            W(p,0x10)=b;
            S(0xC0)=0;
            S(0xBE)=(s32)capturedHorizontal/3;
            S(0xC2)=W(p,0x10);
            a=(s32)W(p,8);
            t=(s32)(0u-(u32)a)/2;
            if (a<0) t+=5; else t-=5;
        bounceRecord=p;
            S(0xC6)=t;
            S(0xC8)=0;
            t=0u-W(p,0x10);
        S(0xCA)=t;
        W(p,0x3A0)=0;
        func_800989C8((s16 *)bounceRecord,0);
        W(p,0xC)=(s32)W(p,0xC)/2;
        break;
bounceHeight:
        if (H(p,4)<-0x29E) {
            H(p,4)=-0x29E;
            S(0xD0)=0;
            S(0xC0)=0;
            W(p,0xC)=0u-W(p,0xC);
        }
        break;
    }
    case 0:
    {
        s32 x, z, t, a, b;
        u8 *q;
        u8 state=*(u8 *)(scratch+0x29A);
        if (state==1) C(0xDE)=2;
        break;
    }
    case 2:
    {
        s32 x, z, t, a;
        u32 b;
        u8 *q;
        u8 *q0;

        a=B(P,0x3A4);
        b=(u8)(0-a);
        if (b>=129u) {
            if ((s8)a<32) goto angleSpeed;
        } else if ((s32)b<32) goto angleSpeed;
        a=B(P,0x3A4);
        b=(128-a)&255;
        if (b>=129u) {
            if (((a+128)&255)<32) goto angleSpeed;
        } else if ((s32)b<32) goto angleSpeed;
        goto anglePlace;
angleSpeed:
        if (W(P,0x3A0)>0x9800) {
            S(0xE0)=0;
            break;
        }
anglePlace:
        D_800E6DEA=-0x226;
        H(p,4)=-0x246;
        x=H(P,2);
        D_800E6DEC=0x3320-__builtin_abs(x);
        if (__builtin_abs(H(p,6))>=0x372) W(p,0x3A0)=0;
        W(p,0x3A0)=W(p,0x3A0)*13u/20u;
        if (!W(p,0x3A0)) W(P,0xC)=0;
        if (H(p,2)>0) t=-U(p,6);
        else t=U(p,6);
        D_800E6DE8=t;
        q0=P; x=H(q0,2);
        if (__builtin_abs(x)<0x3365) {
            t=0x3365;
            if (x<0) t=-0x3365;
            H(q0,2)=t;
            q0=P; x=H(q0,2);
        }
        if (__builtin_abs(x)>=0x35A6) {
            t=0x35A5;
            if (x<0) t=-0x35A5;
            H(q0,2)=t;
        }
        break;
    }
    case 4:
    {
        s32 x, z, t, b;
        s32 a;
        s32 sideZ;
        s32 boundZ,tailZ;
        u8 *q;
        u8 *q0;
        u8 *q1;
        u8 *responseRecord,*speedRecord,*verticalRecord;
        u8 *reflected;
        u8 *q2;
        u8 *q3;

        q0=P;
        C(0xDE)=0;
        if (H(q0,4)<-0x25E) H(q0,4)=-0x25E;
        q1=P;
        if (H(q1,4)>=-32) {
            sideZ=H(q1,6);
            if (__builtin_abs(sideZ)<0x392) {
                a=0x40;
                if (sideZ>0) {
                    B(q1,0x3A4)=0-*(u8 *)(q1+0x3A4);
                    reflected=P;

                } else {
                    B(q1,0x3A4)=0-*(u8 *)(q1+0x3A4);
                    reflected=P;
                    __asm__ volatile ("" : "=r"(reflected) : "0"(reflected));
                    a=0xC0;
                }
                t=func_8005B7CC(B(reflected,0x3A4),a,16);
                responseRecord=P; B(responseRecord,0x3A4)=t;
                speedRecord=P; W(speedRecord,0x3A0)/=10u;
                verticalRecord=P; W(verticalRecord,0xC)=(s32)W(verticalRecord,0xC)/2;
            }
        }
        q2=P; x=H(q2,2);
        if (__builtin_abs(x)>=0x3586) {
            t=0x3585;
            if (x<0) t=-0x3585;
            H(q2,2)=t;
            q2=P;
        }
        boundZ=H(q2,6);
        if (__builtin_abs(boundZ)<0x362) {
            t=0x362;
            if (boundZ<0) t=-0x362;
            H(q2,6)=t;
        }
        q3=P; x=H(q3,2);
        if (__builtin_abs(x)<0x3365) {
            t=0x3365;
            if (x<0) t=-0x3365;
            H(q3,2)=t;
            q3=P;
        }
        tailZ=H(q3,6); b=__builtin_abs(tailZ);
        if (b<0x3D2) {
            if (D_800FF6A4==1) {
                D_800E6DFC=0x3320-U(p,2);
                t=U(p,6);
            } else if (D_800FF6A4==2) {
                D_800E6DF4=U(p,2)+0x3320;
                D_800E6DF0=-U(p,6);
                D_800E6DF2=U(p,4);
                break;
            } else if (D_800FF6A4==3) {
                D_800E6DF4=0x3320-U(p,2);
                D_800E6DF0=U(p,6);
                D_800E6DF2=U(p,4);
                break;
            } else if (D_800FF6A4==4) {
                D_800E6DFC=U(p,2)+0x3320;
                t=-U(p,6);
            } else break;
            D_800E6DF8=t;
            D_800E6DFA=U(p,4);
        } else {
            if (b<0x3D3 && __builtin_abs(H(q3,2))<0x3646) break;
            func_80098428();
        }
        break;
    }
    case 5:
    {
        s32 x, z, a, b;
        register s32 t __asm__("$2");
        u8 *q;
        register s32 oldHeight __asm__("$2");
        register s32 oldX __asm__("$2");
        if (H(p,2)>0) {
            z=H(p,6);
            H(p,2)=0x3500;
            if (__builtin_abs(z)>=0x393) H(p,6)=z>0?0x392:-0x392;
        } else {
            z=H(p,6);
            H(p,2)=-0x3500;
            if (__builtin_abs(z)>=0x393) H(p,6)=z>0?0x392:-0x392;
        }
        oldHeight=H(p,4);
        __asm__ volatile ("" : "=r"(oldHeight) : "0"(oldHeight));
        a=oldHeight;
        t=a;
        __asm__ volatile ("" : "=r"(oldHeight) : "0"(oldHeight));
        if (oldHeight>=-64) t=-64;
        else t=a+5;
        H(p,4)=t;
        D_800E6D92=*(volatile u16 *)(p+4);
        oldX=H(p,2);
        __asm__ volatile ("" : "=r"(oldX) : "0"(oldX));
        x=oldX;
        if (oldX>0) {
            D_800E6D94=0x3360-x;
            t=U(p,6);
        } else {
            D_800E6D94=x+0x3360;
            t=-U(p,6);
        }
        D_800E6D90=t;
        break;
    }
    }
}
