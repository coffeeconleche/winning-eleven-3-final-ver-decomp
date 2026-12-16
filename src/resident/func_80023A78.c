#include "common.h"

extern void func_8005BA30(u8 *,u32,u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern u32 func_8005B7CC(u32,u32,u32);
extern void func_80054A1C(u8 *);
extern void func_8005B908(u8 *);
extern void func_8005BA78(u8 *,u32,u32);
extern s32 func_8001E694(u32,s32);
extern s32 func_8001E5A4(u32,s32);

#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define U(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(u32 *)((u8 *)(p)+(o)))
#define BALL (*(u8 **)(scratch+0x2F4))
#define ANGLE(a,b) ((u8)((a)-(b))>128 ? (u8)((b)-(a)) : (u8)((a)-(b)))
#define SNAPSHOT currentX=H(actor,2); desiredX=H(actor,0x3BC); currentZ=H(actor,6); desiredZ=H(actor,0x3BE)
#define DISTANCE ((u32)(currentX-desiredX)*(u32)(currentX-desiredX)+(u32)(currentZ-desiredZ)*(u32)(currentZ-desiredZ))

/* Partial native guest/API views. On the executed division path byte3B5!=2
 * is required by this C view; native zero-divisor BREAK7 is not made total. */
void func_80023A78(u8 *inputActor)
{
    register u8 *actor __asm__("$17")=inputActor; u8 *scratch=(u8 *)0x1F800000;
    u32 heading, secondary, adjusted, lowHeading, result, speed;
    s32 currentX, currentZ, desiredX, desiredZ;
    u32 *table;

    __asm__("" : "=r"(actor) : "0"(actor));
    actor[0x3A7]=1;
    actor[0x3D1]=1;
    switch(actor[0x397]) {
    case 0:
        if(U(actor,0x38E)!=1) func_8005BA30(actor,1,0);
        W(actor,0x3A0)=0;
        if((actor[0x38D]&1)==(s32)W(scratch,0x290)%2) {
            u8 *ball;
            s32 actorX, ballX;
            heading=func_8005B36C(H(actor,2),H(actor,6),H(BALL,2),H(BALL,6));
            ball=BALL;
            if(H(ball,4)>=-0x19F && scratch[0x29A]==1 && scratch[0x2CF+actor[0x398]]==0) {
                actorX=H(actor,2); ballX=H(ball,2);
                if(actor[0x399] ? -ballX < -actorX : ballX < actorX) {
                    actor[0x3AB]=func_8005B7CC((actor[0x399]<<7)&128,(u8)heading,32);
                } else actor[0x3AB]=heading;
            } else actor[0x3AB]=heading;
            { register s32 requested __asm__("$6")=actor[0x3AB];
              register s32 facing __asm__("$5")=actor[0x3AA];
              register s32 difference __asm__("$4");
              s32 numerator;
              s32 quotient;
              difference=requested-facing;
              numerator=difference+256;
              quotient=numerator/256;
              heading=(u32)numerator-(u32)quotient*256U;
              if((u8)heading<=128) {
                  if((u8)heading<17) actor[0x3AA]=requested;
                  else { register s32 nextFacing __asm__("$2")=facing+32;
                      actor[0x3AA]=nextFacing; }
              } else {
                  if(256-(u8)heading<17) actor[0x3AA]=requested;
                  else { register s32 nextFacing __asm__("$2")=facing-32;
                      actor[0x3AA]=nextFacing; }
              }
            }
        }
        SNAPSHOT;
        actor[0x3A4]=actor[0x3AA];
        if((s32)DISTANCE>0x40000 && actor[0x3D0]==0) {
            heading=func_8005B36C(currentX,currentZ,desiredX,desiredZ);
            actor[0x3A4]=heading;
            func_8005BA30(actor,2,16);
            actor[0x397]=1;
        }
        break;
    case 1:
        actor[0x390]++;
        table=*(u32 **)(actor+0x18);
        if(table[actor[0x390]]==11) actor[0x390]=0;
        SNAPSHOT;
        { register u32 *frame __asm__("$2")=(*(u32 **)(actor+0x18))+actor[0x390];
          __asm__("" : "=r"(frame) : "0"(frame));
          W(actor,0x1C)=*frame; }
        if((s32)DISTANCE<0x1000) {
            u32 halfSpeed=W(actor,0x3A0);
            U(actor,0x3D8)=0;actor[0x397]=0;W(actor,0x3A0)=halfSpeed>>1;
            break;
        }
        heading=func_8005B36C(currentX,currentZ,desiredX,desiredZ);
        actor[0x3AB]=heading;
        secondary=func_8005B36C(H(actor,2),H(actor,6),H(BALL,2),H(BALL,6));
        if(!(W(actor,0x3A0)<32 && U(actor,0x38E)!=14)) {
            if(ANGLE(actor[0x3A4],heading)>=65) {
                if(U(actor,0x38E)!=14) {
                    func_80054A1C(actor);
                    actor[0x3AC]=(u8)(secondary-heading)<=128;
                    func_8005BA30(actor,14,2);
                }
                result=func_8005B7CC((u8)secondary,actor[0x3AA],40);
                speed=W(actor,0x3A0);
                actor[0x3AA]=result;
                if(speed<9) W(actor,0x3A0)=0;
                else W(actor,0x3A0)=speed-8U;
                if(W(actor,0x3A0)!=0) {func_8005B908(actor);return;}
                func_8005BA78(actor,2,actor[0x390]);
                actor[0x3A4]=heading;
            }
        }
        speed=secondary-heading;
        { register u32 near __asm__("$2")=(u8)speed<=128;
          adjusted=speed;
          if(!near) adjusted=heading-secondary; }
        if(U(actor,0x38E)==2 && (u8)adjusted>=16) adjusted-=8U;
        if(U(actor,0x38E)==27 && (u8)adjusted<81) adjusted+=8U;
        if((u8)adjusted<33 || (U(actor,0x38E)!=27 && ANGLE(heading,actor[0x3AA])>=32)) {
            func_8005BA78(actor,2,actor[0x390]);
            __asm__("");
            lowHeading=(u8)heading;
            actor[0x3AA]=func_8005B7CC(lowHeading,actor[0x3AA],12);
            actor[0x3A4]=func_8005B7CC(lowHeading,actor[0x3A4],24);
        } else {
            u32 flag;
            if((u8)adjusted<121) actor[0x3AC]=(u8)(heading-secondary)<=128;
            lowHeading=(u8)heading;
            result=func_8005B7CC(lowHeading,actor[0x3A4],24);
            flag=actor[0x3AC]; actor[0x3A4]=result;
            if(flag==0) heading=lowHeading+40U;
            else heading=lowHeading-40U;
            actor[0x3AA]=func_8005B7CC((u8)heading,actor[0x3AA],12);
            if(U(actor,0x38E)!=27) func_8005BA78(actor,27,actor[0x390]);
        }
        if(actor[0x3AA]==(u8)heading) {
            W(actor,0x3A0)+=12U;
            if(W(actor,0x3A0)>=49) W(actor,0x3A0)=48;
        } else {
            speed=W(actor,0x3A0);
            W(actor,0x3A0)=speed<51 ? 34 : speed-16U;
        }
        if((U(actor,0x3D4)&U(scratch,0x22+actor[0x398]*2))!=0 && W(actor,0x3A0)>=48) {
            func_8005BA78(actor,4,actor[0x390]);actor[0x397]=2;
        }
        break;
    case 2:
        actor[0x390]++;
        table=*(u32 **)(actor+0x18);
        if(table[actor[0x390]]==11) actor[0x390]=0;
        currentX=H(actor,2); currentZ=H(actor,6); desiredX=H(actor,0x3BC); desiredZ=H(actor,0x3BE);
        { register u32 *frame __asm__("$2")=(*(u32 **)(actor+0x18))+actor[0x390];
          __asm__("" : "=r"(frame) : "0"(frame));
          W(actor,0x1C)=*frame; }
        heading=func_8005B36C(currentX,currentZ,desiredX,desiredZ);
        { u32 facing=actor[0x3AA];
          register u32 raw __asm__("$4")=heading-facing;
          register u32 near __asm__("$2")=(u8)raw<=128;
          lowHeading=raw;
          if(!near) lowHeading=facing-heading; }
        if((u8)lowHeading<33) {
            s32 quotient;
            lowHeading=(u8)heading;
            actor[0x3AA]=func_8005B7CC(lowHeading,*(volatile u8 *)(actor+0x3AA),4);
            result=func_8005B7CC(lowHeading,actor[0x3A4],4);
            quotient=(s32)actor[0x3B4]/((s32)actor[0x3B5]-2);
            actor[0x3A4]=result;
            W(actor,0x3A0)+=(u32)quotient;
            if(actor[0x3B4]<W(actor,0x3A0)) W(actor,0x3A0)=actor[0x3B4];
            if(W(actor,0x3A0)<30) W(actor,0x3A0)=30;
        } else {
            func_8005BA78(actor,2,actor[0x390]);
            __asm__("");
            lowHeading=(u8)heading;
            actor[0x3AA]=func_8005B7CC(lowHeading,actor[0x3AA],12);
            actor[0x3A4]=func_8005B7CC(lowHeading,actor[0x3A4],24);
        }
        { s32 dx=H(actor,2)-H(actor,0x3BC);
          u32 squareX=(u32)dx*(u32)dx;
          s32 dz=H(actor,6)-H(actor,0x3BE);
          u32 squareZ=(u32)dz*(u32)dz;
        if((s32)(squareX+squareZ)<0x1000) {U(actor,0x3D8)=0;actor[0x397]=0;}
        else if((U(actor,0x3D4)&U(scratch,0x22+actor[0x398]*2))==0) {
            func_8005BA78(actor,2,actor[0x390]);U(actor,0x3D8)=0;actor[0x397]=1;
        } }
        break;
    }
    W(actor,8)=func_8001E694(actor[0x3A4],(s32)W(actor,0x3A0));
    W(actor,0x10)=func_8001E5A4(actor[0x3A4],(s32)W(actor,0x3A0));
    U(actor,0x26)=((0x1C0-actor[0x3AA])%256)*16;
    U(actor,2)=(u32)U(actor,2)+W(actor,8);
    U(actor,6)=(u32)U(actor,6)+W(actor,0x10);
    if(scratch[0x29A]!=1 || scratch[0x2FC]!=0) {
        actor[0x396]=1;actor[0x397]=5;return;
    }
    if(actor[0x38D]==scratch[0x2A9] || (actor[0x39A]!=2 && (actor[0x38D]==scratch[0x240] || actor[0x38D]==scratch[0x241]))) {
        if(U(actor,0x38E)==1) actor[0x396]=0; else actor[0x396]=1; actor[0x397]=0;
    }
}
