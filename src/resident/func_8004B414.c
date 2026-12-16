#include "common.h"

extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern u32 func_800B1128(u32);
extern u8 D_800FF748[];

#define B(n) scratch[n]
#define H(n) (*(u16 *)(scratch + (n)))
#define W(n) (*(u32 *)(scratch + (n)))
#define P (*(u8 **)(scratch + 0x2F4))
/* Signed MULT low word, without overflowing a signed 32-bit C expression. */
#define MUL(a,b) ((u32)((long long)(s32)(a) * (s32)(b)))

void func_8004B414(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *current = P;
    u32 x = *(u16 *)(current + 2);
    u32 y = *(u16 *)(current + 4);
    u32 z = *(u16 *)(current + 6);
    s32 step = 0;
    B(0xB1) = current[0x3A4];
    B(0xB2) = *(u16 *)(current + 0x3C8);
    B(0xB3) = *(u16 *)(current + 0x3CA);
    W(0xB4) = *(u32 *)(current + 0x3A0);
    W(0xB8) = *(u32 *)(current + 12);
    B(0xB0) = current[0x396];
    B(0xBC) = *(u16 *)(current + 0x3BC);
    do {
        switch (B(0xB0)) {
        case 0:
        default:
            W(0xB4) = 0;
            break;
        case 4:
            if (W(0xB8) != 0 || (s16)H(0xFA) != -32) B(0xB0) = 1;
            else B(0xB0) = 2;
            break;
        case 1:
            {
                register u32 height __asm__("$16");
                s32 rate = B(0xB2);
                if (rate != 0 && (s32)((u32)step + W(0x290)) % rate == 0) {
                    if (B(0xB3)) B(0xB1)++;
                    else B(0xB1)--;
                }
                x += (u32)(func_8001E694(B(0xB1), W(0xB4)) >> 8);
                height = y + (u32)((s32)W(0xB8) >> 8);
                y = height;
                z += (u32)(func_8001E5A4(B(0xB1), W(0xB4)) >> 8);
                if ((s16)height >= -32) {
                    u32 magnitude = W(0xB8) + 1;
                    u32 scale = W(0xB4);
                    s32 ratio;
                    u32 mode;
                    if ((s32)magnitude < 0) magnitude = 0U - magnitude;
                    ratio = scale / magnitude;
                    if (ratio >= 9) ratio = 8;
                    mode = B(0xBC);
                    switch ((s32)mode) {
                    case 0:
                        {
                            u32 vertical;
                            vertical = *(volatile u32 *)(scratch + 0xB8);
                            W(0xB4) = scale - MUL(scale, 64U - (u32)ratio * 4U) / 256U;
                            W(0xB8) = vertical - (u32)((s32)(MUL(vertical, 96U - ((u32)ratio * 4U))) / 256);
                        }
                        break;
                    case 1:
                        {
                            u32 product;
                            u32 vertical;
                            product = MUL(scale, 64U - (u32)ratio * 4U);
                            vertical = *(volatile u32 *)(scratch + 0xB8);
                            W(0xB4) = scale - product / 128U;
                            W(0xB8) = vertical - (u32)((s32)MUL(vertical, 64U - (u32)ratio * 4U) / 240);
                        }
                        break;
                    case 2:
                        {
                            s32 factor;
                            u32 scale;
                            u32 vertical;
                            u32 horizontalProduct;
                            u32 branchScaledRatio;
                            s32 verticalFactor;
                            branchScaledRatio = (u32)ratio * 4U;
                            factor = 64U - branchScaledRatio;
                            scale = *(volatile u32 *)(scratch + 0xB4);
                            horizontalProduct = MUL(scale, factor);
                            vertical = *(volatile u32 *)(scratch + 0xB8);
                            B(0xBC) = 0;
                            W(0xB4) = scale - horizontalProduct / 272U;
                            verticalFactor = 96U - branchScaledRatio;
                            W(0xB8) = vertical - (u32)((s32)MUL(vertical, verticalFactor) / 288);
                        }
                        break;
                    case 3:
                        {
                            s32 factor;
                            u32 scale;
                            u32 vertical;
                            u32 horizontalProduct;
                            u32 branchScaledRatio;
                            s32 verticalFactor;
                            branchScaledRatio = (u32)ratio * 4U;
                            factor = 64U - branchScaledRatio;
                            __asm__("" : "=r"(factor) : "0"(factor));
                            scale = *(volatile u32 *)(scratch + 0xB4);
                            horizontalProduct = MUL(scale, factor);

                            vertical = *(volatile u32 *)(scratch + 0xB8);

                            B(0xBC) = 0;
                            W(0xB4) = scale - horizontalProduct / 288U;
                            verticalFactor = 96U - branchScaledRatio;
                            W(0xB8) = vertical - (u32)((s32)MUL(vertical, verticalFactor) / 304);
                        }
                        break;
                    }
                    y = (u32)-32;
                    W(0xB8) = 0U - W(0xB8);
                    if (B(0xB2)) B(0xB2) += 2;
                    if ((s32)W(0xB8) > -0x4500) B(0xBC) = 0;
                    if ((s32)W(0xB8) > -0x5C0) {
                        W(0xB8) = 0;
                        B(0xB0) = 2;
                    }
                } else {
                    switch (B(0xBC)) {
                    case 0: W(0xB8) += 0x2E0; break;
                    case 1: W(0xB8) += 0x2C0; break;
                    case 2: W(0xB8) += 0x320; break;
                    case 3: W(0xB8) += 0x338; break;
                    }
                }
                {
                    u32 first = W(0xB4);
                    u32 second = W(0xB8);
                    u32 length = func_800B1128(MUL(first,first) + MUL(second,second));
                    u32 horizontal = W(0xB4);
                    u32 vertical = W(0xB8);
                    u32 loss = MUL(length,horizontal) / 14680064U;
                    s32 verticalLoss = (s32)MUL(length,vertical) / 14680064;
                    W(0xB4) = horizontal - loss;
                    W(0xB8) = vertical - (u32)verticalLoss;
                }
                break;
            }
        case 2:
            y = (u32)-32;
            x += (u32)(func_8001E694(B(0xB1), W(0xB4)) >> 8);
            z += (u32)(func_8001E5A4(B(0xB1), W(0xB4)) >> 8);
            {
                u32 scale = W(0xB4);
                scale -= scale / 64U;
                scale -= MUL(scale,scale) / 14680064U;
                B(0xB2) = 0;
                W(0xB4) = scale;
                if (scale < 256) B(0xB0) = 0;
            }
            break;
        case 3:
            {
                u8 *bank = D_800FF748;
                u8 *other;
                u32 phase;
                /* Equivalent guest byte-address addition, with defined word wrapping. */
                other = (u8 *)((u32)bank - (0U - (u8)(B(0x2A9) % 24U) * 1000U));
                phase = P[0x3A4];
                y = (u32)-32;
                x += (u32)func_8001E694(phase, *(u32 *)(other + 0x3A0));
                z += (u32)func_8001E5A4(phase, *(u32 *)(other + 0x3A0));
                W(0xB4) = *(u32 *)(other + 0x3A0);
            }
            break;
        }
        *(u32 *)(scratch + 0x80 + step * 4) = W(0xB4);
        *(u16 *)(scratch + 0x36 + step * 2) = x;
        *(u16 *)(scratch + 0x4E + step * 2) = y;
        *(u16 *)(scratch + 0x66 + step * 2) = z;
        step++;
    } while (step < 12);
}
