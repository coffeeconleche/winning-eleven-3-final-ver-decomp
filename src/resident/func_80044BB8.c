#include "common.h"

extern u32 func_8005BD1C(u8 *);
extern void func_80049F90(u8 *);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_80048AD8(u8 *, u32, u32, u32);
extern void func_800479B8(u8 *, u32);
extern u32 func_80045504(u8 *, u32);
extern void func_8005B908(u8 *);
#define B(n) (*(u8 *)(actor+(n)))
#define H(n) (*(s16 *)(actor+(n)))
#define UH(n) (*(u16 *)(actor+(n)))
#define W(n) (*(u32 *)(actor+(n)))
#define SB(n) (*(u8 *)(scratch+(n)))
#define SH(n) (*(s16 *)(scratch+(n)))
#define SUH(n) (*(u16 *)(scratch+(n)))
#define SW(n) (*(u32 *)(scratch+(n)))
void func_80044BB8(u8 *actor)
{
    /* The retail frame leaves eight bytes between the argument area
     * and saved registers. Their original purpose is unknown. */
    struct {
        u32 reserved[2];
    } frame;
    register u8 *scratch = (u8 *)0x1F800000;
    register s32 target __asm__("$19");
    register s32 x;
    register s32 z;
    register s32 z_copy __asm__("$18");
    s32 dx, dz;
    register u32 angle __asm__("$20");
    s32 goal;
    register u32 distance;
    u32 state;
    B(0x3A7) = 1;
    B(0x3D1) = 1;
    func_8005BD1C(actor);
    if (SW(0x2B0)==3 && SH(0x31C) < 8) {
        func_80049F90(actor);
    } else {
        target = 0x3300;
        angle = func_8005B36C(H(2), H(6), (s16)SUH(0x36), (s16)SUH(0x66));
        if (B(0x399)==0) target=-0x3300;

        {
            register u32 shifted = (u32)target<<16;

            x = (s32)shifted>>16;
        }
        z = H(0x3C6);
        dx = H(2)-x;
        dz = H(6)-z;
        distance = func_800B1128((u32)dx*(u32)dx+(u32)dz*(u32)dz);
        z_copy = z;
        __asm__("" : "=r"(z_copy) : "0"(z_copy));
        state = B(0x397);
        if (state!=0) {
            if (state==1) goto state_one;
            goto after_state;
        }
        {
            if (distance < 0x80) {
                if (UH(0x38E)!=1) func_8005BA30(actor, 1, 0);
                B(0x3AA) = func_8005B7CC((u8)angle, B(0x3AA), 0x10);
                B(0x397) = 1;
            } else if (distance < 0x200) {
                goal = func_8005B36C(H(2), H(6), x, z);
                func_80048AD8(actor, (u8)goal, (u8)angle, (u16)distance);
            } else {
                SUH(0xF8) = target;
                SUH(0xFC) = z_copy;
                func_800479B8(actor, 1);
            }
        }
        goto after_state;
state_one:
        {
            B(0x3AA) = func_8005B7CC((u8)angle, B(0x3AA), 0x10);
            if (W(0x3A0) < 0x13) W(0x3A0) = 0;
            else W(0x3A0) = W(0x3A0)-0x12;
        }
after_state:
        if ((!B(0x39A) || SB(0x328)) && SW(0x2B0)==4 && (s16)SUH(0x31C)>=16) {
            u16 val = *(u16 *)(scratch+0x12+B(0x398)*2);
            UH(0x3D4) = val;
            UH(0x3D6) = val;
        }
        func_80045504(actor, 0x13);
    }
    func_8005B908(actor);

    /* Reserve the measured space without emitting a stack access. */
    __asm__ volatile ("" : "=m"(frame));
}