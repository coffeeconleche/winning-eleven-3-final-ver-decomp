#include "types.h"
extern void func_800171DC(void), func_80096050(void), func_80098428(void);
extern s32 func_8001E6B8(s32), func_8001E5A4(u32,s32), func_8001E694(u32,s32);
extern u32 func_8005B61C(s32,s32,s32,s32), func_800B1128(u32);
extern s16 D_800EF934, D_800EF938, D_800F2B08, D_8010C2A0;
extern u16 D_800EF936, D_800F0EE0;
extern u8 D_800FF748[], D_8010A322;
extern u8 *func_80188F78[];
#define H(o) (*(u16 *)(scratch+(o)))
#define HV(o) (*(volatile u16 *)(scratch+(o)))
#define SH(o) ((s16)HV(o))
#define W(o) (*(u32 *)(scratch+(o)))
#define B(o) (scratch[(o)])
#define BALL (*(u8 *volatile *)(scratch+0x2F4))

/* Native scratch/record access views, not recovered complete object types.
 * The sole wrapper forwards argument registers, but this routine reads none.
 * Real helper inputs are at most four words; no frame storage is fabricated.
 * Halfword/pointer qualification retains observed reloads, not an MMIO claim.
 * Random scaling is bounded signed multiplication; position/square and final
 * coordinate sums explicitly retain the low 32 bits. Remaining initialized
 * identities/bindings emit no instructions and are individually measured. */
void func_80075C3C(void)
{
    register u8 *scratch __asm__("$16") = (u8 *)0x1F800000;
    s32 i;
    s32 mode, random, distance;
    u32 dx, dz;
    register u8 *reset __asm__("$4");
    u8 *fields;
    register u8 *entry __asm__("$4");
    u32 initial;
    u32 phase;
    s16 value, first, second;
    if (D_8010A322 != 0) {
        i = 0;
        if (D_8010A322 == 1) goto active;
        goto done;
    }
    W(0x198) = 0;
    func_80098428();
    func_80096050();
    B(0x1E8) = 1;
    H(0x2E8) = 0;
    D_8010A322++;
    goto done;
active:
    {
        s32 twelve;
        s32 twentyFour;
        D_800FF748[0] = 0;
        reset = D_800FF748 + 1000;
        __asm__("" : "=r"(reset) : "0"(reset));
        twelve = 12;
        twentyFour = 24;

        fields = reset + 0x3D3;
        do {
            i++;
            fields[-0x2E] = twelve;
            fields[-0x2D] = twentyFour;
            fields[0] = 0;
            fields += 1000;
            __asm__("" : "=r"(fields) : "0"(fields));
            *reset = 0;
            reset += 1000;
        } while (i < 22);
        entry = func_80188F78[(s16)(SH(0x2E8) % 5)];

        {
            s32 initialValue;
            initialValue = **(u8 **)(entry + 0x30);
            H(0x288) = initialValue;
            if (initialValue == 0) initialValue = 119;
            else initialValue = initialValue - 1;
            D_8010C2A0 = initialValue;
        }
        {
            s32 sample = SH(0x288);
            u16 *source = *(u16 **)(entry+0x1C);
            initial = HV(0x288);

            *(u16 *)(BALL + 2) = source[sample];
        }
        {
            s32 sample = SH(0x288);
            u16 *selected = (u16 *)((u32)(sample * 2) + (u32)*(u8 **)(entry+0x20));
            u8 *destination;

            destination = BALL;
            *(u16 *)(destination+4) = *selected;
        }
        {
            s32 sample = SH(0x288);
            u16 *selected = (u16 *)((u32)(sample * 2) + (u32)*(u8 **)(entry+0x24));
            u8 *destination;
            u16 last;

            destination = BALL;
            last = *selected;
            D_800F0EE0 = initial;
            *(u16 *)(destination + 6) = last;
        }
        {
            u8 *firstBall = BALL;
            u8 *secondBall = BALL;
            s32 firstX = *(s16 *)(firstBall+2);
            W(0x200) = (u32)-288;
            W(0x1FC) = firstX;
            W(0x204) = (s32)*(s16 *)(secondBall+6);
        }
        mode = func_8001E6B8(4);
        switch (mode) {
        case 0:
            D_800EF934 = 0;
            random = func_8001E6B8(2);
            second = -0x4200;
            if (random != 0) second = 0x4200;
            goto storeSecond;
        case 1:
            first = -0x5535;
            if (*(s16 *)(BALL+2) > 0) first = 0x5535;
            goto storeFirst;
        case 2:
            first = 0x3320;
            if (*(s16 *)(BALL+2) > 0) first = -0x3320;
storeFirst:
            D_800EF934 = first;
            D_800EF938 = 0;
            break;
        case 3:
            {
                s32 otherX;
                value = -0x3FE8;
                if (*(s16 *)(BALL+2) > 0) value = 0x3FE8;
                {
                    u8 *otherBall = BALL;
                    otherX = *(s16 *)(otherBall+2);
                }
                D_800EF934 = value;
                second = -0x39C0;
                if (otherX > 0) second = 0x39C0;
storeSecond:
                D_800EF938 = second;
                break;
            }
        }
        {
            register s32 speedValue __asm__("$2");
            if (D_800EF938 == 0) {
                if (*(s16 *)(BALL+2) * D_800EF934 > 0)
                speedValue = func_8001E6B8(16) * 256 + 0x1480;
                else speedValue = func_8001E6B8(16) * 256 + 0xD33;
            } else speedValue = func_8001E6B8(16) * 256 + 0x1080;
            D_800F2B08 = speedValue;

        }
        {
            register s32 verticalValue __asm__("$2");
            register s32 secondState __asm__("$2") = D_800EF938;

            if (secondState == 0 && *(s16 *)(BALL+2) * D_800EF934 < 0) {
                s32 speed = D_800F2B08;
                s32 quotient;

                quotient = speed - 0xD33;
                if (quotient < 0) {
                    quotient = speed - 0xC34;
                    quotient >>= 8;
                } else {
                    quotient >>= 8;
                }
                verticalValue = -0x2E0 - quotient * 16;
            } else {
                s32 speed;
                register s32 adjusted __asm__("$4");
                register s32 count __asm__("$5");
                register s32 factor __asm__("$2");
                register s32 baseHeight __asm__("$4");
                register s32 constant __asm__("$2");
                s32 product;
                s32 difference;
                factor = func_8001E6B8(2);
                speed = D_800F2B08;
                difference = speed - 0xD33;
                adjusted = difference;
                if (difference < 0) adjusted = speed - 0xC34;
                count = adjusted >> 8;
                __asm__("" : "=r"(count) : "0"(count));
                factor *= 16;

                product = count * factor;
                constant = -0x2C0;

                baseHeight = constant - product;

                verticalValue = baseHeight - count * 16;
            }
            D_800EF936 = verticalValue;
        }
        dx = (u32)(s32)D_800EF934 - W(0x1FC);
        dz = (u32)(s32)D_800EF938 - W(0x204);
        distance = func_800B1128(dx * dx + dz * dz);
        if (distance - 0x1600 < D_800F2B08) H(0x2EA) = 0x1600;
        else H(0x2EA) = distance - D_800F2B08;
        {
            u32 verticalMotion = func_8001E5A4(func_8005B61C(0,(s16)(W(0x200)-D_800EF936),
            (s16)distance,(s16)D_800EF936) & 255, D_800F2B08);
            s32 firstX = D_800EF934;
            s32 firstZ = D_800EF938;
            u32 secondX = W(0x1FC);
            u32 secondZ = W(0x204);
            W(0x1F4) = verticalMotion;
            phase = func_8005B61C(firstX,firstZ,(s16)secondX,(s16)secondZ);
        }
        B(0x2E7) = phase;
        W(0x1F0) = (u32)(s32)D_800EF934 + (u32)func_8001E694(phase & 255,SH(0x2EA));
        W(0x1F8) = (u32)(s32)D_800EF938 + (u32)func_8001E5A4(B(0x2E7),SH(0x2EA));
        B(0x2F0)++;
        func_800171DC();
    }
done:;
}
