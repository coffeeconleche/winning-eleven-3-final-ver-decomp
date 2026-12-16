#include "common.h"

/* Absolute scratchpad views. The pointer at 0x2F4 can change in callbacks. */
extern u8 pad2CF[] __asm__("0x1F8002CF");
extern u8 pad31E[] __asm__("0x1F80031E");
extern u8 pad31F[] __asm__("0x1F80031F");
extern u8 *scratchRef __asm__("0x1F8002F4");
extern u8 D_800FF748[];

extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_80068FC0(u8 *, u32, u32);
extern void func_8005D28C(u8 *);

/* Empty tied operands and fixed registers reproduce the PsyQ allocation and
 * scheduling. Every tied input is initialized; the memory barrier retains
 * the original branch and load ordering. See the proof directory for
 * individually compiled omission controls. */
void func_8005CFB8(u8 *input)
{
    register u8 *r = input;
    register u8 *s;
    register u8 *base __asm__("$18");
    register u8 *p __asm__("$17");
    u32 x;
    register s32 step __asm__("$18");
    u32 team, angle, z;
    s32 dx, dz;
    register u32 result __asm__("$17");
    register s32 narrow __asm__("$16");
    register u32 oldz __asm__("$3");

    {
        register u32 idx = r[0x398];
        base = D_800FF748;
        s = (u8 *)0x1f800000;
        if (pad2CF[idx] == 0) {
            if (r[0x38d] != pad31F[r[0x399] * 2])
                goto fallback;
            angle = (*(u8 **)(s + 0x2f4))[0x3a4];
            dx = func_8001E694(angle, 0xa00);
            {
                register u8 *ref = scratchRef;
                register u32 xx;
                xx = (u32)*(u16 *)(ref + 2) + (u32)dx;
                angle = ref[0x3a4];
                dz = func_8001E5A4(angle, 0xa00);
                result = xx;
                __asm__("" : "=r"(xx) : "0"(xx));
                narrow = (s16)xx;
                ref = scratchRef;
                oldz = *(u16 *)(ref + 6);
            }
            goto clamp_ready;
        }
    }
    team = r[0x399];
    if (r[0x38d] != pad31E[team * 2])
        goto fallback;
    {
        register u32 off __asm__("$2") = (pad31F[(team ^ 1) * 2] % 24U) * 1000U;
        p = (u8 *)((u32)base + off);
    }
    {
        register u32 ball = (*(u8 **)(s + 0x2f4))[0x3a4];
        register u32 aim = p[0x399] * 128U;
        register u32 raw = aim - ball;
        register u32 d;
        d = raw & 255;
        if (d <= 128)
            goto forward_angle;
        {
            register s32 near = (s32)((ball - aim) & 255) < 65;
            if (!near)
                goto far_path;
            __asm__ volatile("" ::: "memory");
            goto near_path;
        }
    forward_angle:
        {
            register s32 near = (s32)d < 65;
            if (!near)
                goto far_path;
        }
    near_path:;
    }
    {
        {
            register s32 px = *(s16 *)(p + 2);
            register u32 dir = p[0x399];
            register s32 pz = *(s16 *)(p + 6);
            register s32 gx;
            gx = -0x3320;
            if (!dir)
                gx = 0x3320;
            angle = func_8005B36C(px, pz, gx, 0);
        }
        step = 0x600;
        goto project;
    }
far_path:
    {
        u8 *ref = *(u8 **)(s + 0x2f4);
        {
            register u32 dir __asm__("$2") = p[0x399];
            register s32 px = *(s16 *)(ref + 2);
            register s32 pz = *(s16 *)(ref + 6);
            register s32 gx;
            gx = -0x3320;
            if (!dir)
                gx = 0x3320;
            angle = func_8005B36C(px, pz, gx, 0);
        }
        {
            register u32 t __asm__("$3") = r[0x399] ^ 1;
            __asm__("" : "=r"(t) : "0"(t));
            team = t;
        }
        {
            register u32 ix = team * 2;
            register u8 *addr;
            addr = s + ix;
            {
                register u32 phase = angle & 255, width = 16;
                {
                    register u32 off __asm__("$2") = (addr[0x31e] % 24U) * 1000U;
                    p = (u8 *)((u32)base + off);
                }
                step = 0xa00;
                angle = func_8005B7CC(phase, p[0x3ab], width);
            }
        }
        p = *(u8 **)(s + 0x2f4);
    }
project:
    {
        register u32 phase = angle & 255;
        dx = func_8001E694(phase, step);
        x = (u32)*(u16 *)(p + 2) + (u32)dx;
        dz = func_8001E5A4(phase, step);
        oldz = *(u16 *)(p + 6);
        result = x;
        {
            register u32 tmp = x;
            __asm__("" : "=r"(tmp) : "0"(tmp));
            narrow = (s16)tmp;
        }
    }
clamp_ready:
    {
        z = oldz + (u32)dz;
        if (narrow >= 0x32e1)
            result = 0x32e0;
        if ((s16)result < -0x32e0)
            result = (u32)-0x32e0;
        func_80068FC0(r, (s16)result, (s16)z);
        return;
    }
fallback:
    func_8005D28C(r);
}
