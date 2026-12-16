#include "common.h"

extern u8 D_8010C32F[];
extern u8 D_8001105C;
extern s32 func_8003D4E8(u8 *, s32);
extern u32 func_8005B36C(s32, s32, s32, s32);
/* Word-sized call view; the helper consumes the low byte of each scalar. */
extern void func_8005C2AC(u8 *, u32, u32, u32, u32);
extern u32 func_800B1128(u32);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_800494C0(u8 *);
extern s32 func_8001E730(s16);
extern s32 func_8005C454(s16 *, s16, s16);
extern u32 func_8003CEE4(u8 *, u32, u32, u32, u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);

/* Partial native views of the actor and scratchpad, not complete layouts. */
#define R16(o) (*(s16 *)(actor + (o)))
#define S16(o) (*(s16 *)(scratch + (o)))
#define U16(o) (*(u16 *)(scratch + (o)))
s32 func_80036438(u8 *input)
{
    register u8 *actor = input;
    register u8 *scratch = (u8 *)0x1F800000;
    u8 *current;
    register s32 skill __asm__("$21");
    register s32 heading __asm__("$22");
    register s32 side __asm__("$23");
    register s32 turn __asm__("$20");
    s32 angle;
    register s32 distance;
    register s32 maximum __asm__("$3");
    s32 dx, dz;
    register s32 lower __asm__("$17");
    u32 delta, length;

    /* Re-read the current actor after the direction helper below. */
    { u8 *first = *(u8 **)(scratch + 0x2F4);
      if (*(s32 *)(first + 0xC) < 0) goto failure; }
    /* This conservative clobber affects allocation and emits no code. */
    __asm__ volatile("" : : : "$4");
    { register u8 *arg = actor;
      u32 offset;
      offset = actor[0x392] * 12 + actor[0x398] * 264;
      { register s32 mode = 9;
        register s32 rawSkill __asm__("$2") = D_8010C32F[offset] & 15;
        skill = rawSkill - 6;
        heading = func_8003D4E8(arg, mode); } }
    current = *(u8 **)(scratch + 0x2F4);
    angle = func_8005B36C(R16(2), R16(6), *(s16 *)(current + 2), *(s16 *)(current + 6));
    { register u32 rawSide = (u8)(angle - heading) < 129;
      __asm__ volatile("" : "=r"(rawSide) : "0"(rawSide));
      side = rawSide; }
    turn = heading + ((u8)side ? 64 : -64);
    func_8005C2AC(actor, 43, 0, (u8)turn, side);
    { register u32 rawAngle = func_8005B36C(S16(0xF0), S16(0xF4), S16(0x46), S16(0x76));
      register u32 x1 __asm__("$3") = U16(0xF0);
      register u32 x2 __asm__("$4") = U16(0x46);
      register u32 square __asm__("$5");
      register u32 z1, z2;
      register u32 squareZ __asm__("$3");
      __asm__ volatile("" : "=r"(x1) : "0"(x1));
      /* The low words of the squared distances wrap independently. */
      dx = (s16)x1 - (s16)x2; square = (u32)dx * (u32)dx;
      z1 = U16(0xF4); z2 = U16(0x76);
      dz = (s16)z1 - (s16)z2; squareZ = (u32)dz * (u32)dz;
      angle = rawAngle;
      length = func_800B1128(square + squareZ); }
    { register u32 divisor6 = 6;
      distance = length / divisor6; }
    delta = (u8)(actor[0x3A4] - turn);
    { register s32 available __asm__("$5") = skill + 32;
      s32 penalty;
      if (delta > 128) { register s32 reverse = (u8)(turn - actor[0x3A4]);
        penalty = reverse >> 4; }
      else penalty = (s32)delta >> 4;
      maximum = available - penalty; }
    if (maximum < distance) distance = maximum;
    R16(0x3CA) = func_8001E694((u8)angle, distance);
    { register s32 value = func_8001E5A4((u8)angle, distance);
      register s32 factor = D_8001105C;
      /* The byte divisor is reloaded after the helper; zero traps natively. */
      R16(0x3CE) = value;
      { register u32 rawY = U16(0xF2);
        register u32 offset = factor * 2;
        R16(0x3CC) = (*(s16 *)(scratch + offset + 0x52) - (s16)rawY) / factor; } }
    if ((u32)func_800494C0(actor) > 0xC3FFU) goto low;
    if ((u8)func_8001E730(actor[0x3B8] - 60)) goto low;
    { register s32 neg __asm__("$2") = -skill;
      lower = neg + 1; }
    goto end_low;
low:
    { register s32 neg __asm__("$2") = -skill;
      lower = neg - 3; }
end_low:
    func_8005C454((s16 *)(actor + 0x3CC), 16, (s16)lower);
    /* The clamp helper can change the halfword; read it again here. */
    { register s32 x = R16(0x3CA);
      register u32 factor = D_8001105C;
      U16(0xF0) += x * factor;
      U16(0xF2) += R16(0x3CC) * factor;
      U16(0xF4) += R16(0x3CE) * factor; }
    if (!(u8)func_8003CEE4(actor, 8, 1, 1, 0x14400)) goto failure;
    func_8005BA30(actor, 43, 0);
    actor[0x3D1] = 0;
    actor[0x3AC] = side;
    actor[0x3AA] = func_8005B7CC((u8)turn, actor[0x3AA], 12);
    actor[0x3A4] = angle;
    R16(0x26) = ((448 - actor[0x3AA]) % 256) * 16;
    actor[0x3B0] = turn;
    actor[0x3AB] = heading;
    return 1;
failure:
    return 0;
}
