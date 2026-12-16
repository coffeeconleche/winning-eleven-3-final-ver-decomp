#include "common.h"

extern u8 D_801D8C60;
extern u8 D_80108667, D_801D8C64, D_801D8C65, D_801D8C66, D_801D8C67;
extern u16 D_80189F78[];
extern s8 D_80189FB8[];
/* Read-only access views guide scheduling; the underlying tables remain writable. */
extern s32 func_8019E454(s32, s32);
/* These are the raw caller-word views; both callees narrow their inputs. */
extern s32 func_8019E494(u32);
extern void func_80193FB4(s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32);

void func_8019CD0C(void) {
    register u32 raw __asm__("$4") = D_801D8C60;
    register s32 value;
    register u32 first __asm__("$18");
    register u32 second __asm__("$22");
    u32 third, fourth;
    u32 mode;
    register u32 scaleFirst __asm__("$17");
    register u32 scaleSecond;
    register u32 scaleThird;
    u32 colorFourth;
    register u32 colorThird;
    /* The empty constraints preserve the measured register allocation. */
    __asm__ volatile ("" : "=r"(raw) : "0"(raw));
    value = (s8)raw;
    {
        register u32 initial __asm__("$3") = value + 8;
        second = initial & 31;
    }
    {
        register u32 initial = value + 24;
        {
            u32 masked = initial & 31;
            fourth = masked;
        }
    }
    third = (value + 16) & 31;
    mode = *(u8 *)0x1F8002E1;
    first = raw & 31;
    if ((mode == 2 && (D_80108667 & 15) == 0) || mode == 1) {
        register s32 adjustment = *(s8 *)&D_801D8C60;
        if (adjustment < 0) {
            fourth = (adjustment * 2 + 24) & 31;
        } else {
            register u32 sum __asm__("$2");
            sum = adjustment * 2 + 8;
            __asm__ volatile ("" : "=r"(sum) : "0"(sum));
            second = sum & 31;
        }
    }
    {
        register u32 firstOffset __asm__("$6");
        register u32 secondOffset;
        register u32 helperMode __asm__("$5") = 1;
        register u32 channel = D_801D8C64;
        register u32 fourthValue __asm__("$2");
        firstOffset = first * 2;
        secondOffset = second * 2;
        __asm__ volatile ("" : : "r"(firstOffset), "r"(secondOffset), "r"(helperMode), "r"(channel));
        /* Capture all four scales before the first helper call. */
        fourthValue = D_80189F78[fourth];
        {
            register u32 result;
            register u32 category;
            register u32 lowIndex;
            register s32 offset;
            register u32 passedKey __asm__("$5");
            register u32 action __asm__("$4");
            register u32 zero6 __asm__("$6"), zero7 ;
            {
                u32 rawKey = func_8019E454(
                    ((scaleThird = D_80189F78[third]),
                     (scaleSecond = D_80189F78[second]),
                     (scaleFirst = D_80189F78[first]),
                     (colorFourth = fourthValue >> 5), channel), helperMode);
                register u32 input;
                lowIndex = (u8)first;
                input = lowIndex;
                result = (u16)rawKey;
                category = func_8019E494(input);
            }
            action = 20;
            passedKey = result;
            zero6 = 0; zero7 = 0;
            __asm__ volatile ("" : : "r"(action), "r"(passedKey), "r"(zero6), "r"(zero7));
            offset = *(const s8 *)&D_80189FB8[first];
            func_80193FB4(action, passedKey, zero6, zero7,
                           offset, 24, 0, scaleFirst,
                           scaleFirst, -88, -33, scaleFirst >> 5,
                           scaleFirst >> 5, scaleFirst >> 5, 0, (u16)category,
                           1);
            category = func_8019E494(lowIndex);
            func_80193FB4(21, 0x3022, 0, 0,
                           offset, 24, 0, scaleFirst,
                           scaleFirst, -88, -33, scaleFirst >> 5,
                           scaleFirst >> 5, scaleFirst >> 5, 0, (u16)category,
                           1);
        }
    }
    {
        register u32 result;
        register u32 category;
        register u32 lowIndex __asm__("$18");
        register s32 offset __asm__("$17");
        register u32 passedKey __asm__("$5");
        register u32 action __asm__("$4");
        register u32 zero6 __asm__("$6"), zero7 ;
        {
            u32 rawKey = func_8019E454(D_801D8C65, 1);
            register u32 input;
            lowIndex = (u8)second;
            input = lowIndex;
            result = (u16)rawKey;
            category = func_8019E494(input);
        }
        action = 22;
        passedKey = result;
        zero6 = 0; zero7 = 0;
        __asm__ volatile ("" : : "r"(action), "r"(passedKey), "r"(zero6), "r"(zero7));
        offset = *(const s8 *)&D_80189FB8[second];
        func_80193FB4(action, passedKey, zero6, zero7,
                       offset, 24, 0, scaleSecond,
                       scaleSecond, -88, -33, scaleSecond >> 5,
                       scaleSecond >> 5, scaleSecond >> 5, 0, (u16)category,
                       1);
        category = func_8019E494(lowIndex);
        func_80193FB4(23, 0x3022, 0, 0,
                       offset, 24, 0, scaleSecond,
                       scaleSecond, -88, -33, scaleSecond >> 5,
                       scaleSecond >> 5, scaleSecond >> 5, 0, (u16)category,
                       1);
    }
    /* The earlier submissions may change the scratch mode and flags. */
    {
        register u32 modeRaw __asm__("$2") = *(u8 *)0x1F8002E1;
        __asm__ volatile ("" : "=r"(modeRaw) : "0"(modeRaw));
        mode = modeRaw;
    }
    colorThird = scaleThird >> 5;
    if (!(((u8)mode == 2 && (D_80108667 & 15) == 0) || (u8)mode == 1)) {
        register u32 category;
        u32 lowIndex;
        u32 passedKey;
        {
            u32 rawKey;
            u32 key;
            rawKey = func_8019E454(D_801D8C66, 1);
            lowIndex = (u8)third;
            key = (u16)rawKey;
            passedKey = key;
        }
        {
            s32 offset;
            func_80193FB4(24, passedKey, 0, 0,
                           (offset = *(const s8 *)&D_80189FB8[third]), 24, 0, scaleThird,
                           scaleThird, -88, -33, colorThird,
                           colorThird, colorThird, 0, (u16)func_8019E494(lowIndex),
                           1);
            category = func_8019E494(lowIndex);
            func_80193FB4(25, 0x3022, 0, 0,
                           offset, 24, 0, scaleThird,
                           scaleThird, -88, -33, colorThird,
                           colorThird, colorThird, 0, (u16)category,
                           1);
        }
    }
    {
        /* E494 is pure; the final position and scale are read again. */
        u32 key;
        u32 lowIndex;
        s32 offset;
        u32 scale;
        u32 category;
        key = (u16)func_8019E454(D_801D8C67, 1);
        lowIndex = (u8)fourth;
        func_80193FB4(26, key, 0, 0,
                       (offset = *(const s8 *)&D_80189FB8[fourth]), 24, 0,
                       (scale = *(const u16 *)&D_80189F78[fourth]),
                       D_80189F78[fourth], -88, -33, colorFourth,
                       colorFourth, colorFourth, 0, (u16)func_8019E494(lowIndex),
                       1);
        category = (u16)func_8019E494(lowIndex);
        func_80193FB4(27, 0x3022, 0, 0,
                       offset, 24, 0, scale,
                       scale, -88, -33, colorFourth,
                       colorFourth, colorFourth, 0, category,
                       1);
    }
}
