#include "common.h"
extern u8 D_800FF748[];
extern u32 D_8010C330[];
extern void func_80098428(void);
extern void func_800729CC(u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern void func_80078CE4(u8 *, u32);
extern void func_8004ED68(u32), func_800A3920(void), func_800676C4(u32, s32, s32, u32);
extern void func_8005B864(u8 *, u32), func_8004ED28(u32);
extern void func_80096050(void), func_80051810(void), func_800204D8(void), func_80089BD8(void), func_800171DC(void);
/* func_80098428 has no C arguments; its final helper leaves $a0-$a3 live. */
void func_80083F68(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *actor; register u8 *opponent; register u32 one; register u8 *base;
    register u32 angle __asm__("$2"); u32 index;
    s32 z;
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
    register u32 out0 __asm__("$4"), out1 __asm__("$5"), out2 __asm__("$6"), out3 __asm__("$7");
#else
    u32 out0, out1, out2, out3;
#endif
    func_80098428();
    base = D_800FF748; __asm__("" : "=r"(base) : "0"(base));
    if (*(u16 *)(scratch + 0x334)) {
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
        /* Capture the four initialized registers left by func_80098428. */
        __asm__ volatile("" : "=r"(out0), "=r"(out1), "=r"(out2), "=r"(out3));
#else
        out0 = 3; out1 = 0x1F8; out2 = 6; out3 = 0;
#endif
        func_800729CC(out0, out1, out2, out3);
    }
    { register s32 count = 0; register u32 dash = 45;
      u8 *p;
      p = base + 0x77F;
      do { count++; p[-1] = dash; p[0] = 0; p += 1000; } while (count < 22); }
    if (*(s16 *)(scratch + 0x2BC) > 0) {
        (*(s16 **)(scratch + 0x2F4))[1] = 0x2E08;
        scratch[0x2AD] = 12;
    } else {
        (*(s16 **)(scratch + 0x2F4))[1] = -0x2E08;
        scratch[0x2AD] = 1;
    }
    (*(s16 **)(scratch + 0x2F4))[2] = -32;
    if (*(s16 *)(scratch + 0x2BE) > 0) (*(s16 **)(scratch + 0x2F4))[3] = 0x8B6;
    else (*(s16 **)(scratch + 0x2F4))[3] = -0x8B6;
    actor = base + (scratch[0x2AD] % 24U) * 1000U;
    func_8005BA30(actor, 0x2F, 0);
    index = actor[0x392] * 12U + actor[0x398] * 264U;
    { register u32 bits = *(u32 *)((u8 *)D_8010C330 + index);
      one = 1; actor[0x397] = one;
      __asm__ volatile("" : "=r"(bits) : "0"(bits) : "memory");
      actor[0x3AC] = (bits >> 4) & 1; }
    { register u8 *r = *(u8 **)(scratch + 0x2F4);
      angle = func_8005B36C(*(s16 *)(r + 2), *(s16 *)(r + 6), 0, 0); }
    { register u8 *r = *(u8 **)(scratch + 0x2F4);
      register u8 *a;
       a = actor;
      actor[0x3AB] = angle; r[0x3A4] = angle;
      (*(u8 **)(scratch + 0x2F4))[0x396] = 0;
      func_80078CE4(a, angle & 255U); }
    *((u8 *)((u32)scratch + (u32)actor[0x398]) + 0x2CF) = one;
    *((u8 *)((u32)scratch + (u32)(actor[0x398] ^ 1U)) + 0x2CF) = 0;
    func_8004ED68(0);
    func_8004ED68(1);
    func_800A3920();
    { register u8 *r = *(u8 **)(scratch + 0x2F4);
      register u32 side = actor[0x399];
      register s32 vz; register s32 vx;
      register s32 dist;
      vz = *(s16 *)(r + 6); vx = *(s16 *)(r + 2);
      dist = 0x2100;
      if (vz < 0) dist = -0x2100;
      func_800676C4(side, vx, dist, 0); }
    { register s32 x = 0x22E2;
      register u32 off __asm__("$2");
      register u8 *r; register s32 sign;
      { register u32 k = actor[0x399] * 2U;
        off = (*((u8 *)((u32)scratch + k) + 0x322) % 24U) * 125U; }
      __asm__ volatile("" : "=r"(off) : "0"(off) : "memory");
      r = *(u8 **)(scratch + 0x2F4); off *= 8U; sign = *(s16 *)(r + 2);
      opponent = (u8 *)((u32)base + off);
      if (sign < 0) x = -0x22E2;
      *(s16 *)(opponent + 2) = x; }
    z = *(s16 *)(*(u8 **)(scratch + 0x2F4) + 6);
    *(s16 *)(opponent + 6) = (z * 15) / 10;
    { register u8 *r = *(u8 **)(scratch + 0x2F4);
      angle = func_8005B36C(*(s16 *)(opponent + 2), *(s16 *)(opponent + 6), *(s16 *)(r + 2), *(s16 *)(r + 6)); }
    opponent[0x3AA] = angle;
    *(u32 *)(opponent + 0x3A0) = 0;
    func_8005B864(opponent, 0);
    scratch[0x2AE] = opponent[0x38D];
    func_8004ED28(5);
    func_80096050();
    func_80051810();
    func_800204D8();
    scratch[0x1EC] = 0;
    *(u16 *)(scratch + 0x2B8) = 0x7FFF;
    func_80089BD8();
    func_800171DC();
}