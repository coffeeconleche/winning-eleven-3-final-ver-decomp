#include "common.h"

/* Guest access views: descriptors have two halfwords; entries have a
 * halfword and a byte at +2. Entry alignment supplies its native 4-byte stride.
 * The fourth byte is deliberately neither copied nor initialized here. */
typedef struct { s16 start; s16 category; } Descriptor;
typedef struct { u16 value; u8 kind; } Entry;
extern Descriptor D_800CE1B4[];
extern Entry D_800CE26C[];
extern s16 D_800E6BC4;
extern s16 D_800E6BC6;
/* Observed event argument; caller discards the helper result. */
extern void func_800AB620(s32);

void func_800AACB4(u8 first, u8 second)
{
    u16 left, right;
    s16 i;
    /* Separate source-index lifetimes for the two unequal-category phases. */
    s32 leftSourceOffset, rightSourceOffset;
    s32 destinationIndex;

    /* Inputs deliberately retain the complete low-byte domain, including 0. */
    D_800E6BC4 = first + 0xFFFF;
    D_800E6BC6 = second + 0xFFFF;
    left = D_800CE1B4[first].start;
    right = D_800CE1B4[second].start;
    if (D_800CE1B4[first].category == D_800CE1B4[second].category) {
        for (i = 0; i < 10; i++) {
            D_800CE26C[i+2].value = D_800CE26C[(s16)left+i].value;
            D_800CE26C[i+2].kind = D_800CE26C[(s16)left+i].kind;
            D_800CE26C[i+12].value = D_800CE26C[(s16)right+i].value;
            D_800CE26C[i+12].kind = D_800CE26C[(s16)right+i].kind;
        }
    } else if (D_800CE1B4[first].category < D_800CE1B4[second].category) {
        for (i = 0; i < 15; i++) {
            destinationIndex = i+2;
            leftSourceOffset = i+5;
            D_800CE26C[destinationIndex].value = D_800CE26C[(s16)left+leftSourceOffset].value;
            D_800CE26C[destinationIndex].kind = D_800CE26C[(s16)left+leftSourceOffset].kind;
        }
        for (i = 0; i < 5; i++) {
            D_800CE26C[i+17].value = D_800CE26C[(s16)right+i].value;
            D_800CE26C[i+17].kind = D_800CE26C[(s16)right+i].kind;
        }
    } else {
        for (i = 0; i < 5; i++) {
            D_800CE26C[i+2].value = D_800CE26C[(s16)left+i].value;
            D_800CE26C[i+2].kind = D_800CE26C[(s16)left+i].kind;
        }
        for (i = 0; i < 15; i++) {
            destinationIndex = i+7;
            rightSourceOffset = i+5;
            D_800CE26C[destinationIndex].value = D_800CE26C[(s16)right+rightSourceOffset].value;
            D_800CE26C[destinationIndex].kind = D_800CE26C[(s16)right+rightSourceOffset].kind;
        }
    }
    func_800AB620(0x17A1);
}
