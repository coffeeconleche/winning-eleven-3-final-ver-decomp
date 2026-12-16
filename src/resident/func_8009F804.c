#include "common.h"

extern void func_8005A85C(u8 *, s16 *, s16 *);
extern void func_800A0B60(u8 *, s16 *, s16 *);

/* The aggregate carries the reference Z value; GCC reserves its argument slot.
 * Empty constraints retain live values in the original compiler's registers. */
typedef struct { s32 x; } AbsArg;
static __inline__ s32 abs_value(AbsArg arg) {
    s32 sign = arg.x;
    register s32 out __asm__("$2") = arg.x;
    if (sign < 0) { register s32 t __asm__("$2") = out;
       out = -t; }
    return out;
}
void func_8009F804(u8 *record_arg, u32 mode_arg)
{
    register u8 *record __asm__("$18") = record_arg;
    register s16 *camz __asm__("$19") = (s16 *)0x1F8000FC;
    register u32 mode __asm__("$20") = mode_arg;
    register u8 *scratch = (u8 *)0x1F800000;
    register s16 direction;
    register s32 refz; s32 refx, signz, absz, value;
    register s32 d;

    __asm__("" : "=r"(record), "=r"(camz), "=r"(mode) : "0"(record), "1"(camz), "2"(mode));
    func_8005A85C(record_arg, (s16 *)0x1F8000F8, (s16 *)0x1F8000FC);
    direction = -1;
    if (record[0x399] == 0) direction = 1;
    { register u8 *ptr = *(u8 **)(scratch + 0x2F4);
       refz = *(s16 *)(ptr + 6);  }
    absz = abs_value((AbsArg){ refz });
    if (absz < 0x8B6) goto far;
    { register s32 sign = *camz < 0 ? -1 : 1;

      if (refz < 0) {
        register s32 minus = -1;

        if (sign != minus) goto far;
        goto close;
      }
      if (sign == 1) goto close;
    }
far:
    { register u32 flag __asm__("$2") = (u8)mode;

      if (flag == 0) (*(s16 *)(scratch + 0xFC)) = direction * 4852;
      else (*(s16 *)(scratch + 0xFC)) = -(direction * 4852); }
    { register u32 side = record[0x399];
      register u8 *ptr = *(u8 **)(scratch + 0x2F4);

      *(s16 *)(scratch + 0xF8) = (*(s16 *)(ptr + 2) + *(s16 *)(scratch + 0x30C + side * 2U)) / 2; }
    goto finish;
close:
    {
        if ((record[0x3DA] % 10U) < 4U) {
            { register u32 flag __asm__("$2") = (u8)mode;

              if (flag == 0) *(u16 *)(scratch + 0xFC) = direction * 6290;
              else *(s16 *)(scratch + 0xFC) = -(direction * 6290); }
        } else {
            { register u32 raw = *(u16 *)(scratch + 0xFC);
              register s32 result;

              { register s32 shifted = (s32)(raw << 16);

                result = 0x1B61;
                if (shifted < 0) result = -0x1B61; }

              *(s16 *)(scratch + 0xFC) = result; }
        }
        { register u32 shifted = (u32)(u16)direction << 16;
          register u32 side = record[0x399];
          register u32 x; u8 *ptr;
          __asm__("" : "=r"(shifted), "=r"(side) : "0"(shifted), "1"(side));
          d = (s32)shifted >> 16;
          __asm__("" : "=r"(d) : "0"(d));
          { s32 offset;
            x = *(u16 *)(scratch + 0x30C + side * 2U);
            offset = d * 512;
            x -= offset;
            __asm__("" : "=r"(x) : "0"(x)); }
          *(u16 *)(scratch + 0xF8) = x;
          ptr = *(u8 **)(scratch + 0x2F4);
          refx = *(s16 *)(ptr + 2);
          value = (s16)x - refx; }
        if (value < 0) value = -value;
        { register s32 r __asm__("$3") = refx;

          if (value < 0x500) { register s32 rx __asm__("$4") = r;
            __asm__("" : "=r"(rx) : "0"(rx));
            { register s32 sum __asm__("$2") = rx + d * 1024;

              *(s16 *)(scratch + 0xF8) = sum; } } }
        { register u32 raw = *(u16 *)(scratch + 0xF8);
          register u8 *ptr = *(u8 **)(scratch + 0x2F4);

          value = (s16)raw; refx = *(s16 *)(ptr + 2); }
        if (value < 0) value = -value;
        if (refx < 0) refx = -refx;
        { register u32 flag __asm__("$3") = refx < value;

          if (flag) func_800A0B60(record, (s16 *)((u32)scratch | 0xF8), (s16 *)((u32)scratch | 0xFC)); }
    }
finish:
    { register u8 *ptr = *(u8 **)(scratch + 0x2F4);
      register s32 x;
       x = *(s16 *)(ptr + 2);

      if (x < 0) x = -x;
       refx = x; }
    if (refx >= 0x23E3) {
        { register s32 d = (s16)direction;
          register s32 t;

          t = d * 15;
          *(s16 *)(scratch + 0xF8) = (t * 256 - t) * 2; }
        { register u8 *ptr = *(u8 **)(scratch + 0x2F4);
          register s32 v;
           v = *(s16 *)(ptr + 6);
           signz = v < 0 ? -1 : 1; }
        if (signz == ((*(s16 *)(scratch + 0xFC)) < 0 ? -1 : 1)) {
            { register u32 raw = *(u16 *)(scratch + 0xFC);
              register s32 result;

              { register s32 shifted = (s32)(raw << 16);

                result = 0x12F4;
                if (shifted < 0) result = -0x12F4; }

              *(s16 *)(scratch + 0xFC) = result; }
        }
    }
}
