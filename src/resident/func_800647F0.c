#include "common.h"

extern u8 D_8010C1ED;
extern u8 D_8010C1D8[];
extern u8 D_800C84F0[], D_800C84A8[], D_800C84B0[];
extern u8 D_800FF748[];
extern s32 func_8001E6B8(s32);
extern void func_80064B44(u8 *);
extern u32 func_800653D4(u8 *,u32,u32);
extern s32 func_8005CE14(u32);
extern u32 func_8005B36C(s32,s32,s32,s32);
extern void func_800666DC(u8 *,u32,u32,u32);
extern u32 func_8005E09C(u8 *,u32,u32);

#define H(p,n) (*(s16 *)((p)+(n)))
#define UH(p,n) (*(u16 *)((p)+(n)))

/* An unrecognized selector uses the actual incoming s2 value. The empty
 * output constraint captures that register without emitting instructions.
 * The portable CPU-context reference accompanies the verification evidence. */
void func_800647F0(u8 *input)
{
    register u8 *candidate __asm__("$16");
    u8 *actor = input;
    u8 *state = D_8010C1D8;
    u8 *scratch = (u8 *)0x1F800000;
    register u32 bound __asm__("$18");
    s32 kind;
    u32 choice,side,heading,angle,mode;
    u8 *list;
    s32 z;

    mode=D_8010C1ED;
    /* Preserve the observed setup order; these are initialized operands and
     * the conservative s0 clobber emits no instruction. */
    __asm__("" : : "r"(mode), "r"(state), "r"(scratch) : "$16");
    candidate=D_800FF748;
    if(mode!=0) {
        if(mode==1) goto state_one;
        return;
    }

    __asm__("" : "=r"(bound));
    kind=D_800C84F0[(u8)(scratch[0x2DD+actor[0x398]]/10u)];
    switch(kind) {
    case 0:bound=6;break;
    case 20:bound=8;break;
    case 10:bound=10;break;
    default:break;
    }
    if(func_8001E6B8((u8)bound)==0) {
        z=H(actor,6);
        if(z<0)z=-z;
        if(z>0x1600) {
            state[0x15]=1;
            return;
        }
    }
    func_80064B44(actor);
    list=D_800C84B0;
    if(actor[0x399]==0)list=D_800C84A8;
    choice=func_800653D4(list,3,2);
    if(actor[0x396]!=2) {
        register s32 delta __asm__("$3");
        side=(u32)actor[0x399]<<7;
        heading=actor[0x3AA];
        {
            register u32 raw __asm__("$2")=side-heading;
            delta=raw&255;
        }
        if((u32)delta>128) {
            s32 other=(heading-side)&255;
            if(other<40)goto search;
            goto normal;
        }
        {
            register s32 forward __asm__("$2")=delta<40;
            if(!forward)goto normal;
        }
search:
        bound=0;
        {
            u32 offset=(u8)func_8005CE14(actor[0x38D])*1000;
            offset+=(u32)candidate;
            candidate=(u8 *)(offset+0x2A9D);
        }
        do {
            angle=func_8005B36C(H(actor,2),H(actor,6),
                               H(candidate,-0x38B),H(candidate,-0x387));
            {
                register u32 shifted __asm__("$3")=(u32)actor[0x399]<<7;
                /* Keep the shifted side in the register used by the original. */
                __asm__("" : "=r"(shifted) : "0"(shifted));
                side=shifted;
            }
            if(((angle-side)&255)>128) {
                s32 turn;
                angle=func_8005B36C(H(actor,2),H(actor,6),
                                   H(candidate,-0x38B),H(candidate,-0x387));
                turn=(((u32)actor[0x399]<<7)-angle)&255;
                if(turn<48)goto found;
                goto next;
            }
            {
                s32 turn;
                angle=func_8005B36C(H(actor,2),H(actor,6),
                                   H(candidate,-0x38B),H(candidate,-0x387));
                turn=(angle-((u32)actor[0x399]<<7))&255;
                if(turn>=48)goto next;
            }
found:
            func_800666DC(actor,*candidate,255,UH(scratch,0x1A+actor[0x398]*2));
            return;
next:
            bound++;
            candidate-=1000;
        } while((u8)bound<10);
        state[0x14]=2;
        state[0x15]=0;
        state[3]--;
        return;
    }
normal:
    choice=(u8)choice;
    if(choice==255)state[0x15]=1;
    else func_8005E09C(actor,choice,0);
    return;
state_one:
    z=H(actor,6);
    if(z<0)z=-z;
    if(z>0x1600) {
        state[0x14]=2;
        state[0x15]=32;
    } else {
        state[0x14]=2;
        state[0x15]=0;
    }
}
