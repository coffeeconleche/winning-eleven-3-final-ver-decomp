#include "common.h"

/* The fields are observed offsets, not complete actor or team structures.
 * Empty compiler constraints retain native scheduling and emit no opcodes;
 * the handoff includes a constraint-free reference implementation. */
#define B(p,o) ((p)[o])
#define S(p,o) (*(s16 *)((p)+(o)))
#define SCR ((u8 *)0x1F800000)
extern u8 D_800FF748[];
extern u32 func_8005B36C(s32,s32,s32,s32);
extern s32 func_8001E6B8(s32),func_8001E730(s16);

u32 func_80052720(u8 *input,u8 *opponent)
{
    register u8 *actor=input;
    register u8 *other=opponent;
    register u8 *base=D_800FF748;
    register u8 *p,*end;
    register s32 count;
    s32 angle,dist,z;
    register u32 one;
    register s32 flag;
    if (*(u32 *)(SCR+0x2b0)==4) goto zero_exit;
    if (SCR[0x29a]!=1) goto zero_exit;
    if (B(actor,0x38d)==1) goto zero_exit;
    if (B(actor,0x38d)==12) { one=0; goto one_exit; }
    if (B(actor,0x399)==B(other,0x399)) goto zero_exit;
    count=0;

    {
        register u8 *partial=base+B(actor,0x398)*22;

        p=partial+0x88a5;
    }
    end=p+16;
    do { if (*p) ++count; ++p; } while ((s32)p<(s32)end);
    {
        register s32 below=count<4;

        if (!below) {
            register u32 team=B(actor,0x398);
            register u32 who=B(actor,0x392);
            register u8 *table;

            {
                register u32 offset=team*22;
                table=(u8 *)(offset+(u32)base);

            }
            {
                register u32 displacement=0x88a5;

                table+=displacement;

                flag=1;
                if (!table[who]) goto flag_one;
            }
        }
    }
    {
        register u32 state __asm__("$2")=SCR[0x2e1];
        __asm__("" : "=r"(state) : "0"(state));
        {
            register u32 expected __asm__("$3")=3;
            __asm__("" : "=r"(state), "=r"(expected) : "0"(state), "1"(expected));
            flag=0;
            if ((u8)state!=expected) goto have_flag;
            flag=1;
        }
    }
flag_one:
    __asm__ __volatile__("" : : "r"(flag));
have_flag:
    angle=func_8005B36C(S(actor,2),S(actor,6),S(other,2),S(other,6));
    {
        register s32 facing=(s32)B(other,0x3aa)-8;

        if ((u8)((u32)angle-(u32)facing)>128) {
            angle=func_8005B36C(S(actor,2),S(actor,6),S(other,2),S(other,6));
            facing=(s32)B(other,0x3aa)-8;

            dist=(s32)((u32)facing-(u32)angle);
        } else {
            angle=func_8005B36C(S(actor,2),S(actor,6),S(other,2),S(other,6));
            facing=(s32)B(other,0x3aa)-8;

            dist=(s32)((u32)angle-(u32)facing);
        }
    }
    switch ((u8)dist>>4) {
    case 0:
        if (flag) return 1;
        if (func_8001E6B8(4)!=0) goto result2;
        {
            register u32 team=B(actor,0x398);
            register u32 who=B(actor,0x392);
            register u8 *table;

            {
                register u32 offset=team*22;
                table=(u8 *)(offset+(u32)base);

            }
            {
                register u32 displacement=0x88a5;

                table+=displacement;

                {
                    register u32 entry __asm__("$3")=table[who];

                    if (!entry) return 3;
                }
            }
        }
    result2:
        __asm__ __volatile__("" : : "r"(flag));
        return 2;
    case 1: case 2:
        switch (func_8001E6B8(8)) {
        case 0: case 2: case 6: goto shared_one;
        default: if (!flag) return 2; goto shared_one;
        }
    shared_one:
        __asm__ __volatile__("" : : "r"(flag));
        return 1;
    case 3: case 4: case 5:
        if (!(u8)func_8001E730(60)) goto area;
        if (flag) goto shared_one;
        {
            register s32 random __asm__("$3")=func_8001E6B8(12);

            if (random) return 1;
            __asm__ __volatile__("" : : "r"(random));
            return 2;
        }
    case 6: case 7: case 8:
    default:
        if ((u8)func_8001E730(50)) return 1;
    area:
        {
            register u32 side=B(actor,0x399);
            register s32 x=S(actor,2);

            if (side) {
                register s32 opposite=-x;

                if (opposite>=0x23e3) goto z_check;
                {
                    register u32 zero=0;

                    return zero;
                }
            }
            {
                register s32 test=x<0x23e3;

                if (test) goto zero_exit;
            }
        }
    z_check:
        {
            register s32 height=S(actor,6);

            if (height<0) { __asm__ __volatile__("" : : "r"(height)); height=-height; }
            {
                register s32 test=height<0x12f4;

                if (test) {
                    one=1;
                    goto one_exit;
                }
            }
        }
    zero_exit:
        one=0;
    one_exit:

        return one;
    }
}