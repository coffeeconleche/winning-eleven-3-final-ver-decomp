#include "common.h"

extern u8 D_800FF748[];
extern s32 func_8001E694(u32 phase, s32 scale);
extern s32 func_8001E5A4(u32 phase, s32 scale);
extern u32 func_800B1128(u32 squared);

/* Native scratch/record access views, not portable objects or recovered field
 * names. Unsigned products, sums and negations preserve the native low words;
 * casts and arithmetic right shifts interpret those words on the PS1 target.
 * The ground division has the original fault domain: vertical word -1 makes
 * its denominator zero. That native trap input is outside this C view's
 * defined domain; no new guard or result is invented for it. */
#define B(o) (*(u8 *)(scratch + (o)))
#define H(o) (*(u16 *)(scratch + (o)))
#define S(o) (*(s16 *)(scratch + (o)))
#define W(o) (*(u32 *)(scratch + (o)))
#define V(o) (*(s32 *)(scratch + (o)))

void func_8004BAA4(u16 tick)
{
    u8 state = *(u8 *)0x1F8000B0;
    u8 *base = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *record;
    u8 heading;
    s32 divisor;
    u32 ratio;
    u32 magnitude;
    u32 speed;

    switch (state) {
    case 4:
        if (W(0xB8) != 0 || (s16)H(0xFA) != -32) {
            B(0xB0) = 1;
        } else {
            B(0xB0) = 2;
        }
        break;
    case 1:
        if ((u8)B(0xB2) != 0 && (s32)tick % (s32)(u8)B(0xB2) == 0) {
            if (B(0xB3)) {
                ++B(0xB1);
            } else {
                --B(0xB1);
            }
        }
        H(0xF8) += func_8001E694(B(0xB1), (s32)W(0xB4)) >> 8;
        H(0xFA) += V(0xB8) >> 8;
        H(0xFC) += func_8001E5A4(B(0xB1), (s32)W(0xB4)) >> 8;
        if ((s16)H(0xFA) >= -32) {
            u32 before;

            /* Wrap before taking magnitude, including the INT_MIN bit pattern.
             * The quotient's subsequent comparison is deliberately signed. */
            divisor = (s32)(W(0xB8) + 1U);
            before = W(0xB4);
            if (divisor < 0) {
                divisor = (s32)(0U - (u32)divisor);
            }
            ratio = before / (u32)divisor;
            if ((s32)ratio >= 9) {
                ratio = 8;
            }
            switch ((u8)B(0xBC)) {
            case 0:
                W(0xB4) -= (W(0xB4) * (64U - ratio * 4U)) >> 8;
                W(0xB8) -= (s32)(W(0xB8) * (96U - ratio * 4U)) / 256;
                break;
            case 1:
                W(0xB4) -= (W(0xB4) * (64U - ratio * 4U)) >> 7;
                W(0xB8) -= (s32)(W(0xB8) * (64U - ratio * 4U)) / 240;
                break;
            case 2:
                B(0xBC) = 0;
                W(0xB4) -= (W(0xB4) * (64U - ratio * 4U)) / 272U;
                W(0xB8) -= (s32)(W(0xB8) * (96U - ratio * 4U)) / 288;
                break;
            case 3:
                B(0xBC) = 0;
                W(0xB4) -= (W(0xB4) * (64U - ratio * 4U)) / 288U;
                W(0xB8) -= (s32)(W(0xB8) * (96U - ratio * 4U)) / 304;
                break;
            }
            S(0xFA) = -32;
            W(0xB8) = 0U - W(0xB8);
            if (B(0xB2)) {
                B(0xB2) += 2;
            }
            if (V(0xB8) >= -0x44FF) {
                B(0xBC) = 0;
            }
            if (V(0xB8) >= -0x5BF) {
                W(0xB8) = 0;
                B(0xB0) = 2;
            }
        } else {
            switch ((u8)B(0xBC)) {
            case 0:
                W(0xB8) += 0x2E0;
                break;
            case 1:
                W(0xB8) += 0x2C0;
                break;
            case 2:
                W(0xB8) += 0x320;
                break;
            case 3:
                W(0xB8) += 0x338;
                break;
            }
        }
        magnitude = func_800B1128(W(0xB4) * W(0xB4) + W(0xB8) * W(0xB8));
        W(0xB4) -= (magnitude * W(0xB4)) / 0xE00000U;
        W(0xB8) -= (s32)(magnitude * W(0xB8)) / 0xE00000;
        break;
    case 2:
        S(0xFA) = -32;
        H(0xF8) += func_8001E694(B(0xB1), (s32)W(0xB4)) >> 8;
        H(0xFC) += func_8001E5A4(B(0xB1), (s32)W(0xB4)) >> 8;
        speed = W(0xB4) - (W(0xB4) >> 6);
        B(0xB2) = 0;
        W(0xB4) = speed - (speed * speed) / 0xE00000U;
        if (W(0xB4) < 256) {
            B(0xB0) = 0;
        }
        break;
    case 3:
        record = base + (u8)((u8)B(0x2A9) % 24) * 1000;
        /* Heading and speed come from distinct native record pointers. */
        heading = (*(u8 **)(scratch + 0x2F4))[0x3A4];
        H(0xF8) += (u32)func_8001E694(heading, *(s32 *)(record + 0x3A0));
        H(0xFC) += (u32)func_8001E5A4(heading, *(s32 *)(record + 0x3A0));
        /* fall through */
    case 0:
    default:
        S(0xFA) = -32;
        W(0xB4) = 0;
        break;
    }
}
