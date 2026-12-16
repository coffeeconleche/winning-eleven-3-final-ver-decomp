#include "common.h"

extern u8 D_8010C330[];
extern u8 D_8010C32F[];

#define B(o) (actor[(o)])
#define U(o) (*(u16 *)(scratch + (o)))

#define INDEX (B(0x392)*12 + B(0x398)*264)

/* Recovered PS1 access views, not original structure types. Attribute masks
 * bound every scale/product below signed-word overflow. Input distance and
 * angle subtraction retain native unsigned-word comparisons/wrapping.
 * Register bindings and the two empty fences are measured matching aids for
 * initialized, consumed arithmetic/control values; they emit no instructions. */
s32 func_80090968(u8 *actor, u32 distance, u32 heading, u32 reference)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 index = INDEX;
    s32 firstAttribute = ((*(u32 *)(D_8010C330 + index) >> 11) & 127) + 100;
    s32 secondAttribute, thirdAttribute;
    s32 fourthAttribute;
    s32 reject, delta, folded;
    s32 secondIndex, thirdIndex, fourthIndex;
    s32 scale1;
    s32 product1;
    s32 scale2, scale3, scale4, product2, product3, product4;
    u32 difference;
    s32 current;
    s32 cutoff;
    s32 cutoffScale;
    register u32 minimum __asm__("$9");
    register s32 angleTest __asm__("$2");
    s32 action;
    register s32 result __asm__("$2");
    register s32 staminaLow __asm__("$3");
    register s32 staminaLimit __asm__("$2");
    register u32 staminaBucket __asm__("$4");
    s32 finalTest1;
    register s32 slope3 __asm__("$3");
    register s32 slope5 __asm__("$2");
    register s32 quotient5 __asm__("$3");
    register s32 slope6 __asm__("$3");
    register s32 quotient6 __asm__("$2");
    s32 signedHeight;
    register u32 shiftedHeight __asm__("$3");
    u32 mode;
    u8 turn;
    u16 height;

    scale1 = firstAttribute * 384;
    product1 = (scale1 / 180) * scale1;
    if (distance >= (u32)(product1 / 180)) {
        cutoffScale = -(firstAttribute * 736);
        cutoff = cutoffScale / 180;
        cutoff += 6;
        cutoff -= D_8010C32F[index] & 15;
        if (*(s16 *)0x1F800060 < cutoff)
            return 0;
        if (*(s16 *)0x1F80031C < 4)
            return 0;
        if (*(s16 *)(actor + 0x3BC) != 0 && *(u32 *)(*(u8 **)0x1F8002F4 + 0x3A0) >= 0x4000U) {
            scale2 = firstAttribute * 1280;
            product2 = (scale2 / 180) * scale2;
            reject = (u32)(product2 / 180) < distance;
            goto testReject;
        }
        secondIndex = INDEX;
        secondAttribute = ((*(u32 *)(D_8010C330 + secondIndex) >> 11) & 127) + 100;
        scale3 = secondAttribute * 576;
        product3 = (scale3 / 180) * scale3;
        if ((u32)(product3 / 180) < distance) return 0;
        if ((s16)U(0x60) < -(secondAttribute * 656) / 180) return 0;
        reject = (s16)U(0x31C) < 16;
testReject:
        if (reject) return 0;
        current = (*(u8 **)(scratch + 0x2F4))[0x3A4];
        delta = (u32)current - heading;
        minimum = 36;
        if (((u32)delta & 255U) < 129U) {

            folded = delta;
        }
        else folded = heading - (u32)current;

        difference = folded & 255;
        angleTest = difference < minimum;
        if (angleTest) return 0;

        angleTest = difference < 77U;
        if (!angleTest) {
fail:

            return 0;
        }
        thirdIndex = INDEX;
        thirdAttribute = ((*(u32 *)(D_8010C330 + thirdIndex) >> 11) & 127) + 100;
        scale4 = thirdAttribute * 832;
        product4 = (scale4 / 180) * scale4;
        if ((u32)(product4 / 180) < distance) {
            slope3 = -(thirdAttribute * 176);
            if (slope3 / 180 < (s16)U(0x60)) {
                staminaBucket = (u8)(B(0x3B9) / 10U);
                staminaLimit = 17 - staminaBucket;
                staminaLow = (s16)U(0x31C) < staminaLimit;
                result = 1;
                if (staminaLow) {
                    /* Preserve the native separate stamina branch. */ __asm__("");
                    action = 0x96;
                    goto finish;
                }
            } else {
                staminaBucket = (u8)(B(0x3B9) / 10U);
                staminaLimit = 21 - staminaBucket;
                staminaLow = (s16)U(0x31C) < staminaLimit;
                result = 1;
                if (staminaLow) {
                    action = 0x96;
                    goto finish;
                }
            }
        }
        B(0x3A4) = heading;
        B(0x3AC) = (u32)((heading - reference) & 255) < 129U;
        *(u16 *)(actor + 0x3C2) = U(0x48);
        *(u16 *)(actor + 0x3C4) = U(0x60);
        *(u16 *)(actor + 0x3C6) = U(0x78);
        /* Preserve this consumed mode reload after the coordinate stores. */ __asm__("");
        mode = *(u8 *)(actor + 0x3AC);
        heading &= 255;
        if (!mode) turn = heading + 64;
        else turn = heading - 64;
        B(0x3AB) = turn;
        B(0x3D0) = 8;
        B(0x3D1) = 0;
        fourthIndex = INDEX;
        fourthAttribute = ((*(u32 *)(D_8010C330 + fourthIndex) >> 11) & 127) + 100;
        height = U(0x60);
        shiftedHeight = (u32)height << 16;
        signedHeight = (s32)shiftedHeight >> 16;
        slope5 = -(fourthAttribute * 176);
        quotient5 = slope5 / 180;
        finalTest1 = quotient5 < signedHeight;
        result = 1;
        if (finalTest1) action = 0x8F;
        else {
            slope6 = -(fourthAttribute * 480);
            quotient6 = slope6 / 180;
            if (quotient6 >= signedHeight) {
                result = 1;

                action = 0x8E;
            } else {
                result = 1;
                action = 0x8D;
            }
        }
finish:
        B(0x396) = action;
        B(0x397) = 0;
        return result;
    }
    goto fail;
}
