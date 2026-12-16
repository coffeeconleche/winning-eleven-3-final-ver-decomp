#include "common.h"

/*
 * Observed PSX scratchpad and actor views. Signed narrowing and shifts below
 * use the target compiler's two's-complement behavior. A portable reference
 * for a signed halfword is low16 < 0x8000 ? low16 : low16 - 0x10000;
 * signed 32-bit order is unsigned order after xor with 0x80000000.
 *
 * The two by-value square arguments are the actual coordinate differences;
 * their inlining gives the observed frame. Empty constraints keep initialized
 * inputs and products live and do not emit instructions.
 */

extern u8 D_8010C330[];
#define H(p,o) (*(s16 *)((p)+(o)))
#define UH(p,o) (*(u16 *)((p)+(o)))
#define W(p,o) (*(u32 *)((p)+(o)))
typedef struct { s32 value; } SquareArg;
static __inline__ u32 square(SquareArg v) { return (u32)((long long)v.value * v.value); }
#define SQUARE(x) ((u32)((long long)(x) * (x)))
#define SCRATCH ((u8 *)0x1F800000)
#define INDEX(p) ((u32)(p)[0x398] * 264U + (u32)(p)[0x392] * 12U)

u32 func_8003CEE4(u8 *actor_arg, u32 selector_arg, u32 height_arg, u32 mode_arg, u32 max_arg)
{
    register u8 *actor = actor_arg;
    register u32 selector __asm__("$12") = selector_arg;
    register u32 heightMode = height_arg;
    register u32 mode __asm__("$14") = mode_arg;
    register u32 maxDistance = max_arg;
    register u8 *scratch;
    u8 *reference;
    register s32 direction __asm__("$7");
    s32 x, z;
    register s32 x1 __asm__("$7"), z1 __asm__("$6");
    u16 height;
    u32 first, second, actorFirst, actorSecond, attributes;
    register u32 i;

    __asm__("" : "=r"(actor), "=r"(selector), "=r"(heightMode), "=r"(mode), "=r"(maxDistance) : "0"(actor), "1"(selector), "2"(heightMode), "3"(mode), "4"(maxDistance));
    direction = H(actor, 2);
    if (actor[0x399]) direction = -direction;
    scratch = SCRATCH;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    { register u32 m __asm__("$2") = scratch[0x29A];

      if ((u8)m != 1) return 0; }
    if (H(scratch, 0x4E + (u8)selector * 2U) < -0x330) return 0;
    reference = *(u8 **)(scratch + 0x2F4);
    if (H(reference, 0x3DC) == 2 && (scratch + actor[0x398])[0x2CF] == 1) {
        { register u32 scaled __asm__("$2") = (u32)direction << 16;
          s32 d;
          d = (s32)scaled >> 16;
          if (d < -0x23E1) return 0;
          if (d >= -0x3020) return 0;
        }
    }
    if (scratch[0x2AA] != actor[0x38D]) {
        if (W(scratch, 0x2B0) != 11) {
            register u32 raw = UH(scratch, 0x31C);
            __asm__("" : "=r"(raw) : "0"(raw));
            if ((s16)raw < 7) return 0;
        }
    }
    i = (u8)selector;

    i *= 2U;
    { register u32 raw = UH(scratch, 0xF0);
      x1 = H(scratch, 0x36 + i);
      __asm__("" : "=r"(raw), "=r"(x1) : "0"(raw), "1"(x1)); x = (s16)raw; }
    { register u32 raw = UH(scratch, 0xF4);
      z1 = H(scratch, 0x66 + i);
      __asm__("" : "=r"(raw), "=r"(z1) : "0"(raw), "1"(z1)); z = (s32)((u32)raw << 16); }
    { register u32 a __asm__("$11"); register u32 b __asm__("$8"); register u32 xp; u32 zp;
      { register s32 delta __asm__("$2") = x - x1;
        __asm__("" : "=r"(delta) : "0"(delta));
        a = square((SquareArg){delta}); }
      __asm__("" : "=r"(a), "=r"(z) : "0"(a), "1"(z));
      z = (s32)z >> 16;
      { register s32 deltaZ __asm__("$2") = z - z1;
        __asm__("" : "=r"(deltaZ) : "0"(deltaZ));
        b = square((SquareArg){deltaZ}); }

      xp = SQUARE(x - H(scratch, 0x38 + i));
      zp = SQUARE(z - H(scratch, 0x68 + i));
      __asm__("" : "=r"(xp), "=r"(zp) : "0"(xp), "1"(zp));
      { register u32 sum = a + b;
        __asm__("" : "=r"(sum) : "0"(sum)); first = sum; }
      second = xp + zp; }
    { u32 isNear = first <= 0x2400U;
      height = UH(scratch, 0x4E + i);
      if (isNear) goto near; }
    if ((u8)mode == 0) return 0;
    { register u32 gt __asm__("$2") = first > maxDistance;
      if (gt) return 0; }
    reference = *(u8 **)(scratch + 0x2F4);
    if ((W(reference, 0x3A0) >> 8) < 0x30) return 0;
    { register u32 flag __asm__("$2") = (u8)heightMode;

      { register u32 shifted = (u32)height << 16;
        if (flag != 0) {
          register u32 rawY = UH(scratch, 0xF2);
          __asm__("" : "=r"(rawY), "=r"(shifted) : "0"(rawY), "1"(shifted));
          if (((s32)shifted >> 16) >= (s16)rawY + 0x60) return 0;
        }
      } }

    if (first >= second) return 0;
    {
        register s32 px __asm__("$5"), pz __asm__("$4");
        register s32 dx __asm__("$2");
        register u32 p1;
        u32 p2;
        px = H(actor, 2);
        pz = H(actor, 6);
        dx = px - (s16)x1;
        p1 = SQUARE(dx);
        dx = pz - (s16)z1;
        p2 = SQUARE(dx);
        actorFirst = p1 + p2;
        { register u32 idx __asm__("$2") = (u8)selector * 2U;
          s32 next;
          next = H(scratch + idx, 0x38);
          px -= next;
          { register u32 part __asm__("$3") = SQUARE(px);
            register u32 last __asm__("$8");

            __asm__("" : "=r"(part), "=r"(pz) : "0"(part), "1"(pz));
            pz -= H(scratch + idx, 0x68);
            last = SQUARE(pz);

            actorSecond = part + last; }
        }
        /* Keep the two initialized actor-distance products live. */
        __asm__ volatile("" : : "r"(p1), "r"(p2));
    }
    if ((s32)actorFirst >= (s32)actorSecond) return 0;
    attributes = *(u32 *)(D_8010C330 + INDEX(actor));
    if ((s16)height <= -((s32)(((attributes >> 11) & 127) + 100) * 592) / 180 - 256) return 0;
    { register u32 raw = UH(scratch, 0xF2);
       __asm__("" : "=r"(raw) : "0"(raw));
       if ((s16)raw - (s16)height >= 0x200) return 0; }
    { register u32 flag __asm__("$3") = (u8)mode;

      if (flag == 255) goto success; }
    { u8 status = (scratch + actor[0x398])[0x2CF];
      if (status == 1) goto success;
      if (status != 0) goto failure; }
    reference = *(u8 **)(scratch + 0x2F4);
    if (actor[0x3B4] < (W(reference, 0x3A0) >> 8)) goto success;
failure: return 0;
near:
    { register u32 flag __asm__("$3") = (u8)heightMode;

      if (flag != 1) goto success; }
    { register u32 shifted = (u32)height << 16;
      register u32 raw = UH(scratch, 0xF2);
      register s32 h;
      s32 delta;
      __asm__("" : "=r"(raw), "=r"(shifted) : "0"(raw), "1"(shifted));
      h = (s32)shifted >> 16;

      delta = (s16)raw - h;
      if (delta < 0) delta = -delta;
      return delta < 0x80; }
success: return 1;
}
