#include "common.h"

/* Upload five packed color-matrix words to GTE controls 16 through 20. */
#define WRITE_MATRIX(word0, word1, word2, word3, word4) \
    __asm__ volatile(".set noreorder\n" \
                     "ctc2 %0,$16\nctc2 %1,$17\nctc2 %2,$18\nctc2 %3,$19\nctc2 %4,$20\n" \
                     ".set reorder" \
                     : : "r"(word0), "r"(word1), "r"(word2), "r"(word3), "r"(word4) : "memory")

void func_800B5978(const volatile u32 *matrix)
{
    register u32 word0 __asm__("$8");
    register u32 word1 __asm__("$9");
    register u32 word2 __asm__("$10");
    register u32 word3 __asm__("$11");
    register u32 word4 __asm__("$12");

    word0 = matrix[0];
    word1 = matrix[1];
    word2 = matrix[2];
    word3 = matrix[3];
    word4 = matrix[4];
    WRITE_MATRIX(word0, word1, word2, word3, word4);
}

#undef WRITE_MATRIX
