/* Record and scratch offsets are partial views of native storage. The caller's
 * second argument is not read. Empty asm identities and register bindings
 * reproduce the measured compiler allocation and emit no instructions. */
#include "common.h"

extern u8 D_800FF748[];
extern s32 func_8005CE14(u32);
extern u8 func_80052D90(u8 *);
extern void func_80055AD4(u8 *);
extern u32 func_8004E410(u8 *);
extern s32 func_8001E694(u32, s32);
extern s32 func_8001E5A4(u32, s32);
extern s32 func_8004E5A8(u32);
extern void func_800951C4(u8 *, u32, s32, u32);
extern s32 func_80052C6C(u8 *);
extern s32 func_8001E6B8(s32);
#define B(o) (record[(o)])
#define H(o) (*(s16 *)(record + (o)))
#define UH(o) (*(u16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))
#define SB(o) (scratch[(o)])
#define SH(o) (*(s16 *)(scratch + (o)))
#define SUH(o) (*(u16 *)(scratch + (o)))
#define SW(o) (*(u32 *)(scratch + (o)))
#define CURRENT (*(u8 **)(scratch + 0x2F4))
u32 func_8004DEFC(u8 *input)
{
    register u8 *record = input;
    register u8 *base = D_800FF748;
    register u8 *scratch __asm__("$19") = (u8 *)0x1F800000;
    u8 *selected;
    register u32 limit __asm__("$17");
    register u32 direction __asm__("$16");
    u32 adjustment;
    s32 height, component;
    if (SB(0x2A9) != 0) goto failure;
    if (SB(0x2CF + B(0x398)) == 0) {
        if (B(0x38D) == SB(0x2AA)) goto failure;
        if (SW(0x2B0) == 1) {
            if (B(0x38D) == SB(0x31E + B(0x399) * 2)) goto failure;
            {
                u32 observed = (u8)func_8005CE14(B(0x38D));
                if (B(0x38D) == observed) goto failure;
            }
        }
        { register u8 *ptr __asm__("$19") = scratch;
          register u32 raw;
          register s32 firstHeight;
          __asm__ volatile("" : "=r"(ptr) : "0"(ptr));
          raw = *(u16 *)(ptr + 0x31C);
          __asm__ volatile("" : "=r"(raw) : "0"(raw));
          firstHeight = (s16)raw;
          if (firstHeight >= 32) goto failure;
          { register s32 low = firstHeight < 13;
            limit = low ? 0x2800 : 0x9000; } }
    } else {
        height = SH(0x31C);
        if (height >= 32) goto failure;
        if (B(0x38D) == SB(0x2AC)) goto failure;
        limit = 0x2800;
        if (height >= 17) { register s32 term __asm__("$3") = (32 - height) * 768;
            register u32 top __asm__("$2") = 0x9000;
            limit = top - term; }
    }
    { register u32 pass __asm__("$2") = limit < *(u32 *)(CURRENT + 0x3A0);
      if (!pass) goto failure; }
    { register u32 rawGate __asm__("$2") = *(u8 *)(scratch + 0x2A9);
      register u32 gate;
      gate = (u8)rawGate;
      if (gate != 0) {
        register u32 offset = B(0x398);
        register u8 *ptr;
        ptr = scratch + offset;
        if (ptr[0x2CF] == 1) {
        { register u32 q = gate / 24;
          register u32 rem;
          rem = (u8)(gate - q * 24);
          selected = base + rem * 1000; }
        if (!(u8)func_80052D90(selected)) {
            selected[0x396] = 16;
            selected[0x397] = 0;
        }
    }
    }
    }
    if (SW(0x2B0) == 4) {
        { register u32 side = B(0x399);
          register s32 v = H(2);
          if (side != 0) {
            register s32 neg = -v;
            if (neg < -0x23E1) goto adjust;
          } else {
            register s32 cmp = v < -0x23E1;
            if (cmp) goto adjust;
          }
          goto skip_adjust;
adjust:   func_80055AD4(record);
skip_adjust:; }
    }
    direction = func_8004E410(record);
    if (SW(0x2B0) == 11) {
        { register u32 val = 12;
          SUH(0x31C) = val; }
        { register u8 *ball = CURRENT;
          register u32 f;
          register u32 o;
          register u32 v __asm__("$4");
          register u32 d;
          f = B(0x3A4); o = ball[0x3A4]; v = W(0x3A0);
          { register u32 raw = f - o;
            d = (u8)raw; }
          if (d <= 128) adjustment = (v*d)>>9;
          else { register u32 rev = (u8)(o-f);
             __asm__ volatile("" : "=r"(rev) : "0"(rev)); adjustment=(v*rev)>>9; } }
    } else {
        { register u8 *ball = CURRENT;
          register u32 f;
          register u32 o;
          register u32 v __asm__("$4");
          register u32 d;
          f = B(0x3A4); o = ball[0x3A4]; v = W(0x3A0);
          { register u32 raw = f - o;
            d = (u8)raw; }
          if (d <= 128) adjustment = (v*d)>>8;
          else { register u32 rev = (u8)(o-f);
             __asm__ volatile("" : "=r"(rev) : "0"(rev)); adjustment=(v*rev)>>8; } }
        SUH(0x31C) = 0;
    }
    direction = (u8)direction;
    component = func_8001E694(direction, 104);
    { register u32 arg __asm__("$4") = direction;
      register s32 scale __asm__("$5") = 104;
      register u32 coord __asm__("$3") = UH(2);
      register u8 *ball __asm__("$6") = CURRENT;
      __asm__ volatile("" : : "r"(arg));
      *(u16 *)(ball + 2) = coord + (u32)component;
      component = func_8001E5A4(arg, scale); }
    { register u32 arg __asm__("$4") = direction;
      register u32 coord __asm__("$3") = UH(6);
      register u8 *ball __asm__("$5") = CURRENT;
      __asm__ volatile("" : : "r"(coord));
      *(u16 *)(ball + 6) = coord + (u32)component;
      component = func_8004E5A8(arg); }
    func_800951C4(record, direction, component, adjustment);
    SW(0x2B0) = 11;
    { register u8 *slot __asm__("$2") = scratch + B(0x398);
      slot[0x2CF] = 1; }
    CURRENT[0x3B0] = 2;
    CURRENT[0x3B2] = 2;
    if (!(u8)func_80052C6C(record)) {
        B(0x3D0) = (u32)func_8001E6B8(4) + 4U;
        B(0x396) = 14;
        B(0x397) = 64;
    }
    return 1;
failure:
    return 0;
}
