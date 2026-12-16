#include "types.h"

extern u8 D_800FF748[];
extern u8 D_8010A400;
extern s32 func_8001E6B8(s32);
extern u8 scratchA9 __asm__("0x1F8002A9");
extern u8 scratchA8 __asm__("0x1F8002A8");
extern s32 func_8005C7A0(u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u8 *volatile currentPlayer __asm__("0x1F8002F4");

void func_80081DEC(void)
{
    u8 *row;
    register u8 *fields __asm__("$17");
    register s32 index __asm__("$19");
    u32 angle;
    s32 phase;
    register u8 *pool __asm__("$4");
    s32 adjusted;
    register u32 result __asm__("$2");
    u32 threshold;
    register s32 low __asm__("$3");
    s32 full;
    u32 random;
    u32 animation;
    u8 *animationRow;

    /* Scratchpad reloads stay independent of stores through the loaded pointer. */
    *(s16 *)(currentPlayer + 0x24) = 0;
    *(s16 *)(currentPlayer + 0x26) = 0;
    *(s16 *)(currentPlayer + 0x28) = 0;
    random = func_8001E6B8(21);
    {
        u8 *destination;
        u8 *next;
        s32 initialX;
        register s32 initialY __asm__("$2");
        initialX = -10480U - (u32)random;
        destination = currentPlayer;
        initialY = -32;
        *(s16 *)(destination + 2) = initialX;
        next = currentPlayer;
        index = 0;
        *(s16 *)(next + 4) = initialY;
    }
    *(s16 *)(currentPlayer + 6) = 0;
    currentPlayer[0x3A4] = 128;
    pool = D_800FF748;
    row = pool + 1000;
    scratchA9 = 0;
    scratchA8 = 0;
    currentPlayer[0x396] = 0;
    fields = pool + 0x782;
    currentPlayer[0x3B0] = 0;
    do {
        *(s16 *)(fields - 0x398) = func_8005C7A0(1152);
        if (fields[-2] == 0) {
            random = (u32)func_8005C7A0(1152) + 1024;
        } else {
            random = (u32)func_8005C7A0(1152) - 1024;
        }
        *(s16 *)(fields - 0x394) = random;
        *(u16 *)(fields + 0x2A) = *(volatile u16 *)(fields - 0x394);
        random = func_8001E6B8(2);
        animationRow = row;
        if (random != 0) {
            /* Keep the animation choice in this branch for GCC 2.7.2. */
            __asm__ __volatile__("" : : "r"(animationRow));
            animation = 70;
        } else {
            animation = 71;
        }
        func_8005BA30(animationRow, animation, 0);
        {
            register u32 direction __asm__("$2");
            u32 limit;
            direction = func_8005B36C(*(s16 *)(fields - 0x398), *(s16 *)(fields - 0x394), -13088, 0);
            limit = 8;
            /* Schedule the argument before saving the heading across the call. */
            __asm__("" : "=r"(limit), "=r"(direction) : "0"(limit), "1"(direction));
            angle = direction;
            angle += func_8005C7A0(limit);
        }
        low = (u8)angle;
        full = 448;
        phase = full - low;
        adjusted = phase;
        fields[0x10] = angle;
        /* Preserve the signed remainder sequence and scale its result by 16. */
        if (phase < 0)
            adjusted = phase + 255;
        result = 12;
        fields[0xB] = result;
        result = 24;
        fields[0xC] = result;
        result = 54;
        fields[-4] = result;
        result = 5;
        fields[0x48] = result;
        result = (u32)phase - ((u32)(adjusted >> 8) << 8);
        fields[0x39] = 0;
        fields[-3] = 0;
        fields[0x49] = 0;
        threshold = D_8010A400;
        result <<= 4;
        *(s16 *)(fields - 0x374) = result;
        if (threshold >= 100U) {
            fields[0] = 1;
        }
        index += 1;
        fields += 1000;
        row += 1000;
    } while (index < 22);
}
