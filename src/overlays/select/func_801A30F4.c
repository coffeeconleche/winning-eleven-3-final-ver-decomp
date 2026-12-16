#include "common.h"

/* Layout copied by the submission routine. */
typedef struct {
    s16 left, top, width, height;
    u8 colors[12];
} SelectDescriptor;

extern u8 D_800FF748[];
extern s32 D_801DA060, D_801DA064;
extern u8 D_801D9217[], D_801D92A3[], D_801D8042[];
extern u8 D_801D1F84, D_801D1F85, D_801D1F86;
extern u8 D_801D1F87, D_801D1F88, D_801D1F89;
extern u8 D_801D8D98, D_801D8D99, D_801D8D9A, D_801D8D9B;
extern u8 D_801D8D9C, D_801D8D9D, D_801D8D9E, D_801D8D9F;
extern u8 D_801D8DA0, D_801D8DA1, D_801D8DA2, D_801D8DA3;
extern u8 D_801D8B17, D_801D8A70;
extern SelectDescriptor D_801D8D90;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
#define USE_SELECT_O32_CALL 1
#define BIND_REG(name) __asm__(name)

/* The first submission is a normal six-word call and reserves the outgoing
 * area for the whole function. The second submission prepares its two stack
 * words in that same area before calling the same entry with its four register
 * arguments. On this compiler profile, the frame address is the adjusted sp. */
typedef struct {
    u32 register_home[4];
    u32 entry_halfword;
    u32 side;
} SelectSubmitStackArgs;

extern void func_801940EC(s32, u32, SelectDescriptor *, s32, s32, s32);
extern void submit_with_prepared_stack(s32, u32, SelectDescriptor *, s32)
    __asm__("func_801940EC");
#else
#define USE_SELECT_O32_CALL 0
#define BIND_REG(name)
extern void func_801940EC(u8 index, u32 word, SelectDescriptor *source, u8 byte2,
                         u16 entry_halfword, u8 byte3);
#endif

void func_801A30F4(s32 firstRaw, s32 secondRaw)
{
    s32 firstSide = firstRaw;
    s32 secondSide = secondRaw;
    u8 *base = D_800FF748;
    s32 i = 0;
    s32 one = 1;
    s32 offset = 0x134;
    s32 callIndex;
    /* The two passes keep separate indices and vertical positions in saved registers. */
    register s32 firstY BIND_REG("$18");
    s32 extent;
    register s32 secondIndex BIND_REG("$18");
    register s32 secondY BIND_REG("$19");
    register s32 limit BIND_REG("$20");
    u32 counterFirst;
    u32 delta;
    register s32 three BIND_REG("$2");
    u32 counter;
    u8 *row;
    u32 color0Red;
    u32 color0Green;
    u32 color0Blue;
    u32 color1Red;
    u32 color1Green;
    u32 color1Blue;
    register u32 mode BIND_REG("$8");
    register s32 submittedIndex BIND_REG("$4");
    register s32 zero BIND_REG("$5");
    register s32 two BIND_REG("$7");
    register SelectDescriptor *passed BIND_REG("$6");
    register u32 field BIND_REG("$3");
    s32 partial;
    SelectDescriptor *firstDescriptor;
    SelectDescriptor *secondDescriptor;

    /* Mark the five availability entries, one byte per 28-byte record. */
    do {
        if (D_801DA060 != 0) {
            D_801D9217[offset] = one;
        }
        if (D_801DA064 != 0) {
            D_801D92A3[offset] = one;
        }
        i++;
        offset += 28;
    } while (i < 5);

    color0Red = D_801D1F87;
    color0Green = D_801D1F88;
    color0Blue = D_801D1F89;
    color1Red = D_801D1F84;
    color1Green = D_801D1F85;
    color1Blue = D_801D1F86;
    mode = D_801D8B17;
    D_801D8D98 = color0Red;
    D_801D8D99 = color0Green;
    D_801D8D9A = color0Blue;
    D_801D8D9B = color1Red;
    D_801D8D9C = color1Green;
    D_801D8D9D = color1Blue;
    D_801D8D9E = color0Red;
    D_801D8D9F = color0Green;
    D_801D8DA0 = color0Blue;
    D_801D8DA1 = color1Red;
    D_801D8DA2 = color1Green;
    D_801D8DA3 = color1Blue;
    if (mode == 0) {
        /* Keep the mode comparison separate from the mapped-row loads. */
        __asm__("" : "=r"(mode) : "0"(mode));
        row = base + D_801D8A70;
        field = row[0xAB80];
        row = base + field * 36;
        if (row[0x8F25] == 255) {
            firstSide = 0;
        }
    }

    i = 0;
    firstDescriptor = &D_801D8D90;
    /* Each call can change the counter consulted by the next row. */
    callIndex = 6;
    firstY = -42;
    do {
        submittedIndex = callIndex;
        zero = 0;
        passed = firstDescriptor;
        two = 2;
        /* Preserve the three register arguments across the row lookup. */
        __asm__("" : : "r"(zero), "r"(passed), "r"(two));
        field = D_801D8042[callIndex];
        callIndex++;
        firstDescriptor->top = firstY;
        firstY += 6;
        i++;
        firstDescriptor->left = -33;
        firstDescriptor->height = 3;
        field *= 2;
        partial = field + 12;
        counterFirst = D_801DA060;
        delta = (8U - counterFirst) * 2U;
        extent = partial - delta;
        firstDescriptor->width = extent;
        func_801940EC(submittedIndex, zero, passed, two, 0, (u8)firstSide);
    } while (i < 5);

    i = 0;
    secondDescriptor = firstDescriptor;
    /* Start the second descriptor lifetime before the color loads. */
    __asm__ volatile ("" : : "r"(i), "r"(secondDescriptor));
    /* The second pass reuses the descriptor and reverses the color groups. */
    secondIndex = 11;
    color0Red = D_801D1F84;
    color0Green = D_801D1F85;
    color0Blue = D_801D1F86;
    color1Red = D_801D1F87;
    color1Green = D_801D1F88;
    color1Blue = D_801D1F89;
    secondY = -42;
    secondDescriptor->colors[0] = color0Red;
    secondDescriptor->colors[1] = color0Green;
    secondDescriptor->colors[2] = color0Blue;
    secondDescriptor->colors[3] = color1Red;
    secondDescriptor->colors[4] = color1Green;
    secondDescriptor->colors[5] = color1Blue;
    secondDescriptor->colors[6] = color0Red;
    secondDescriptor->colors[7] = color0Green;
    secondDescriptor->colors[8] = color0Blue;
    secondDescriptor->colors[9] = color1Red;
    secondDescriptor->colors[10] = color1Green;
    secondDescriptor->colors[11] = color1Blue;
    do {
#if USE_SELECT_O32_CALL
        volatile SelectSubmitStackArgs *out;
        u32 captured_side;
#endif

        submittedIndex = secondIndex;
        zero = 0;
        passed = secondDescriptor;
        two = 2;
        /* Preserve the three register arguments across the row lookup. */
        __asm__("" : : "r"(zero), "r"(passed), "r"(two));
        field = D_801D8042[secondIndex];
        secondIndex++;
        secondDescriptor->top = secondY;
        secondY += 6;
        i++;
        three = 3;
        secondDescriptor->height = three;
#if USE_SELECT_O32_CALL
        out = (volatile SelectSubmitStackArgs *)__builtin_frame_address(0);
        captured_side = (u8)secondSide;
        out->side = captured_side;
#endif
        counter = D_801DA064;
        limit = 8;
#if USE_SELECT_O32_CALL
        out->entry_halfword = 0;
        /* The call reads this word at sp+16. Keep it ahead of the width calculation. */
#endif
        partial = field * 2 + 12;
        delta = ((u32)limit - counter) * 2U;
        extent = partial - delta;
        secondDescriptor->left = (s16)(33U - (u32)extent);
        secondDescriptor->width = extent;
#if USE_SELECT_O32_CALL
        submit_with_prepared_stack(submittedIndex, 0, secondDescriptor, 2);
#else
        func_801940EC(submittedIndex, 0, secondDescriptor, 2, 0, (u8)secondSide);
#endif
    } while (i < 5);

    D_801DA060 = (s32)((u32)D_801DA060 + 1U);
    if (D_801DA060 >= 9) {
        D_801DA060 = limit;
    }
    D_801DA064 = (s32)((u32)D_801DA064 + 1U);
    if (D_801DA064 >= 9) {
        D_801DA064 = limit;
    }
}
