#include "common.h"

extern u8 D_800C7CA4[];
extern u8 D_800FF748[];
#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2 && !defined(WE3_PORTABLE_REFERENCE)
#define MATCH_REG(r) __asm__(r)
#define MATCH_KEEP(v) __asm__("" : "=r"(v) : "0"(v))
#define MATCH_COPY(d, s) __asm__("" : "=r"(d) : "0"(s))
#define MATCH_USE(v) __asm__("" : : "r"(v))
#define MATCH_USE_VOLATILE(v) __asm__ __volatile__("" : : "r"(v))
#define FIELD_DIV(a, b) ((a) / (b))
extern u8 scratch_mode __asm__("0x1F8002E6");
extern s16 scratch_timer __asm__("0x1F8002EE");
extern u16 field_offset __asm__("0x1F80028A");
#else
#define MATCH_REG(r)
#define MATCH_KEEP(v) ((void)0)
#define MATCH_COPY(d, s) ((d) = (s))
#define MATCH_USE(v) ((void)(v))
#define MATCH_USE_VOLATILE(v) ((void)(v))
static s32 field_div_reference(s32 value, u8 divisor)
{
    if (divisor == 0) __builtin_trap();
    return value / divisor;
}
#define FIELD_DIV(a, b) field_div_reference((a), (b))
#define scratch_mode (*(u8 *)0x1F8002E6U)
#define scratch_timer (*(s16 *)0x1F8002EEU)
#define field_offset (*(u16 *)0x1F80028AU)
#endif

#define B0(o) (*(u8 *)(0x1F800000U + (o)))
#define H0(o) (*(u16 *)(0x1F800000U + (o)))
#define SH0(o) (*(s16 *)(0x1F800000U + (o)))
#define B(o) (*(u8 *)(scratch + (o)))
#define H(o) (*(u16 *)(scratch + (o)))
#define SH(o) (*(s16 *)(scratch + (o)))
#define W(o) (*(u32 *)(scratch + (o)))
#define P(o) (*(u8 **)(scratch + (o)))
#define PH(p,o) (*(s16 *)((u8 *)(p) + (o)))
#define PUH(p,o) (*(u16 *)((u8 *)(p) + (o)))
#define T(o) PH(table,(o))
#define O(o) (*(u32 *)((u8 *)out + (o)))
#define MIX4(a,b) ((s32)((u32)(a) * 4U + (u32)(b)) / 5)
#define MIX3(a,b) ((s32)((u32)(a) * 3U + (u32)(b) * 2U) / 5)
#define ROW(i) ((u8 *)((u32)actors + (u32)(u8)((i) % 24U) * 1000U))

/* The matching register, identity and input constraints use initialized values.
 * Their reference definitions preserve the C values and pointer assignments.
 * Scratch and table accesses retain the original target addresses and widths. */
void func_80051A84(u32 *output)
{
    { register u32 *out  = output;
    /* Keep the generated division labels distinct in the resident aggregate. */
    MATCH_USE(out);

    { register u8 *actors MATCH_REG("$6") = D_800FF748;

    { u8 *scratch = (u8 *)0x1F800000;
    MATCH_USE_VOLATILE(scratch);
    { register u8 *table_base  = D_800C7CA4;
    { register s32 mode  = scratch_mode;
    { register s32 remaining MATCH_REG("$4") = scratch_timer;
    register u32 table_offset  = (u32)mode * 18U;
    register u8 *table ;
    register s32 v ;
    s16 x, z;
    s32 low_y, high_base_y, high_offset_y, high_tail_y;
    register s16 bound0;
    s16 bound1;
    register s32 bound2 ;
    register u16 ux2 MATCH_REG("$8");
    register u16 uz2 MATCH_REG("$7");
    register s32 direction MATCH_REG("$12");
    u16 ux, uz;
    s32 high_action;
    u8 *reference;

    table = (u8 *)((u32)table_base + table_offset);
    MATCH_KEEP(table);
    if (remaining != 0) { register s32 next MATCH_REG("$2") = remaining; MATCH_KEEP(next); *(u16 *)&scratch_timer = next - 1;  }

    if (mode < 0) return;
    if (mode >= 5) { high_action = 3; if (mode >= 8) return;  goto high_mode; }
    {
        B0(0x1EC) = 1;
        B0(0x2E7) = 64;
        switch (B0(0x2F2)) {
        case 0:
            { register u32 off0 MATCH_REG("$2") = (u32)(u8)(B0(0x2AC) % 24U) * 1000U;
              { register u8 *row0 MATCH_REG("$4") = (u8 *)(off0 + (u32)actors);
            if (row0[0x399] == 0) {
                field_offset += 48;
                if ((s16)field_offset >= T(0)) field_offset = T(0);
            } else {
                field_offset -= 48;
                if ((s16)field_offset <= -T(0)) field_offset = -T(0);
            }
              } }
            if (B(0x2A9) && H(0x2EE) == 0) {
                { register u32 rowoff MATCH_REG("$2") = (u32)(u8)(B(0x2A9) % 24U) * 1000U;

                  { register u8 *selected MATCH_REG("$4") = (u8 *)((u32)actors + rowoff);
                  { u16 actor_x = PUH(selected,2);
                    u16 offset_x = H(0x28A);
                    register u32 zval MATCH_REG("$7") = PUH(selected,6);
                    ux = actor_x + offset_x;
                    uz = zval; }
                  }
                }
            } else {
                { register u8 *selected  = P(0x2F4);
                  { u16 actor_x = PUH(selected,2);
                    u16 offset_x = H(0x28A);
                    register u32 zval  = PUH(selected,6);
                    ux = actor_x + offset_x;
                    uz = zval; }
                }
            }
            bound0 = T(14);
            if (bound0 < (s16)ux) ux = bound0;
            else if ((s16)ux < -bound0) ux = -bound0;
            {
                register s16 upper = T(10);
                register s16 signed_z = (s16)uz;
                register s32 copy = upper;
                register s32 exceeds ;

                exceeds = copy < signed_z;

                if (exceeds) {

                    uz = upper;
                } else {
                    s16 lower = T(12);
                    if (signed_z < lower) uz = lower;
                }
            }
            x = (s16)ux; z = (s16)uz;
            O(12) = MIX4(W(0x1FC), x);
            O(16) = MIX4(W(0x200), T(2));
            O(20) = MIX4(W(0x204), z);
            O(0) = MIX4(W(0x1F0), FIELD_DIV(x * 100, *(u8 *)(table + 16)));
            O(4) = MIX4(W(0x1F4), T(6));
            O(8) = MIX4(W(0x1F8), z - T(8));
            break;
        case 1:
            if (SH(0x2EE) != 0) {
                H(0x2EA) = 0;
                return;
            }
            { register u8 *selected  = P(0x2F4);

              { register s32 xoffset MATCH_REG("$3") = SH(0x28A);
                register s32 xactor  = PH(selected,2);
                register s32 xpoint  = SH(0x2B4);
                register s32 xresult;
                xresult = (xactor + xoffset + xpoint) >> 1;
                ux = xresult; }
              { register s32 zactor = PH(selected,6);
                register s32 zpoint = SH(0x2B6);
                register s32 zresult;
                zresult = (zactor + zpoint) / 2;
                uz = zresult; }
            }
            bound1 = T(14);
            if ((s16)ux > bound1) ux = bound1;
            else if ((s16)ux < -bound1) ux = -bound1;
            {
                register s16 upper = T(10);
                register s16 signed_z = (s16)uz;
                register s32 copy = upper;
                register s32 exceeds ;

                exceeds = copy < signed_z;

                if (exceeds) {

                    uz = upper;
                } else {
                    s16 lower = T(12);
                    if (signed_z < lower) uz = lower;
                }
            }
            x = (s16)ux; z = (s16)uz;
            O(12) = MIX4(W(0x1FC), x);
            O(16) = (s32)(W(0x200) + (u32)T(2)) >> 1;
            O(20) = MIX3(W(0x204), z);
            O(0) = MIX4(W(0x1F0), FIELD_DIV(x * 100, *(u8 *)(table + 16)));
            O(4) = (s32)(W(0x1F4) * 9U + (u32)T(6)) / 10;
            { register s16 distance_z  = T(8);
              u8 *moving = P(0x2F4);
              u16 saved_step = H(0x2EA);
              register u16 partial MATCH_REG("$3") = (u32)uz - (u32)distance_z;
               s16 raw_velocity;
              register s32 velocity;
              register s16 adjusted_z MATCH_REG("$7");
              s32 result_z;
              MATCH_KEEP(partial);

              raw_velocity = PH(moving,20);
              velocity = raw_velocity;

              MATCH_USE(raw_velocity);
              if (velocity < 0) velocity = -velocity;
              adjusted_z = (s16)(partial - saved_step);

              if (velocity >= 145 && B(0x2A0) == 0) H(0x2EA) = saved_step + 96;
              MATCH_USE(adjusted_z);
              result_z = MIX3(W(0x1F8), (s16)adjusted_z);
              O(8) = result_z;
              if ((u32)result_z < 0xFFFFB600U) O(8) = 0xFFFFB600U; }
            break;
        case 3:
            { register u8 *case_scratch ;
            if (B(0x29A) == 3 || B(0x29A) == 0) {
              ux2 = PUH(P(0x2F4),2);
              MATCH_COPY(case_scratch, scratch);
            } else {
              MATCH_COPY(case_scratch, scratch);
                v = T(0);
                { register u32 off3 MATCH_REG("$2") = (u32)(u8)(B(0x2AD) % 24U) * 1000U;
                  { register u8 *row3 MATCH_REG("$4") = (u8 *)(off3 + (u32)actors);
                    if (row3[0x399] != 0) v = -v; } }

                {

                  { u8 *selected = *(u8 **)(case_scratch + 0x2F4);
                    *(u16 *)(case_scratch + 0x28A) = v;
                    { register u16 actor_x MATCH_REG("$2") = PUH(selected,2);

                      ux2 = actor_x + v; } }
                }
            }
            uz2 = PUH((*(u8 **)(case_scratch + 0x2F4)),6);
            { s16 initial_bound = T(14);

              bound2 = initial_bound;
            { s32 signed_x = (s16)ux2;
              s32 greater = bound2 < signed_x;
              if (greater) ux2 = initial_bound;
              else {
                register s32 minus_bound  = -bound2;

                if (signed_x < minus_bound) ux2 = -initial_bound;
              }
            }
            }
            {
                register s16 upper = T(10);
                register s16 signed_z = (s16)uz2;
                register s32 copy = upper;
                register s32 exceeds ;

                exceeds = copy < signed_z;

                if (exceeds) {

                    uz2 = upper;
                } else {
                    s16 lower = T(12);
                    if (signed_z < lower) uz2 = lower;
                }
            }
            { register s32 final_x MATCH_REG("$3") = (s16)ux2;
              register s32 final_z MATCH_REG("$4") = (s16)uz2;

              O(12) = final_x;
              low_y = T(2);
              O(20) = final_z;
              O(16) = low_y;
              O(0) = FIELD_DIV(final_x * 100, *(u8 *)(table + 16));
              O(4) = T(6);
              O(8) = final_z - T(8);
              *(u16 *)(case_scratch + 0x2EA) = 0; }
            }
            break;
        }
    }
    return;
high_mode:
    {
        B(0x1EC) = high_action;
        { register u32 raw MATCH_REG("$2") = B(0x2E2);
          u32 state;

          state = (u8)raw;
          if (state == 1 || state == 4 || B(0x2E0) == 0) {
              direction = 1;
              B(0x2E7) = 0;
          } else {
              direction = -1;
              B(0x2E7) = 128;
          }
        }

        switch (B(0x2F2)) {
        case 0:
            { register u8 *selected  = P(0x2F4);

              ux = PUH(selected,2);
              z = PH(selected,6); }
            uz = z;
            { u16 clamped_z;
              if ((s16)uz > T(10)) clamped_z = T(10);
              else if ((s16)uz < T(12)) clamped_z = T(12);
              else clamped_z = uz;
              uz = clamped_z; }
            z = (s16)uz;
            goto smooth_other;
        case 1:
            if (H(0x2EE) != 0) return;
            {
              u16 raw_x = H(0x2B4);
              u8 *selected = P(0x2F4);
              ux = (u32)(PH(selected,2) + (s16)raw_x) >> 1;
              z = (PH(selected,6) + SH(0x2B6)) >> 1;
            }
            uz = z;
            { u16 clamped_z;
              if ((s16)uz > T(10)) clamped_z = T(10);
              else if ((s16)uz < T(12)) clamped_z = T(12);
              else clamped_z = uz;
              uz = clamped_z; }
            z = (s16)uz;
        smooth_other:
            x = (s16)ux;
            z = (s16)z;
            O(12) = MIX4(W(0x1FC), x);
            O(16) = MIX4(W(0x200), T(2));
            O(20) = MIX4(W(0x204), z);
            O(0) = MIX4(W(0x1F0), x + (s16)direction * T(4));
            O(4) = MIX4(W(0x1F4), T(6));
            O(8) = MIX4(W(0x1F8), z);
            break;
        case 3:
            { register u8 *ptr MATCH_REG("$2") = P(0x2F4);
              {  s16 initial = PH(ptr,6);
              { register s32 value = initial;
              { register s32 limit MATCH_REG("$2") = T(10);
              { register s16 replacement = limit;

              { register u16 result MATCH_REG("$7") = initial;

              if (replacement < value) goto high_clamp_assign;
              limit = T(12);
              replacement = limit;

              if (value < replacement) {
              high_clamp_assign:
                  result = replacement;
              }
              uz = result; z = (s16)uz; } } } } } }
            { register s32 final_z MATCH_REG("$4") = (s16)uz;
            O(12) = PH(P(0x2F4),2);
            reference = P(0x2F4);
            high_offset_y = T(2);
            high_base_y = PH(reference,4);
            O(20) = final_z;
            O(16) = high_base_y + high_offset_y;
            O(0) = PH(P(0x2F4),2) + (s16)direction * T(4);
            high_tail_y = T(6);
            O(8) = final_z;
            O(4) = high_tail_y;
            }
            break;
        }
    }
    }
    }
    }
    }
    }
    }

}
