#include "common.h"

/* Read the five packed matrix words before writing the control bank. */
#define WRITE_MATRIX(word0, word1, word2, word3, word4) \
    __asm__ volatile(".set noreorder\n" \
                     "ctc2 %0,$0\nctc2 %1,$1\nctc2 %2,$2\nctc2 %3,$3\nctc2 %4,$4\n" \
                     ".set reorder" \
                     : : "r"(word0), "r"(word1), "r"(word2), "r"(word3), "r"(word4) : "memory")

/* Load V0 from two packed words, then apply the rotation matrix with
 * sf=1 and no translation. Store the three MAC outputs as full words. */
#define TRANSFORM_VECTOR(input, output) \
    __asm__ volatile(".set noreorder\nlwc2 $0,0(%0)\nlwc2 $1,4(%0)\nnop\ncop2 0x486012\n" \
                     "swc2 $25,0(%1)\nswc2 $26,4(%1)\nswc2 $27,8(%1)\n.set reorder" \
                     : : "r"(input), "r"(output) : "memory")

s32 *func_800B12C8(const volatile u32 *matrix, const void *input, s32 *output)
{
    register s32 *destination __asm__("$6") = output;
    register s32 *result __asm__("$2");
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
    TRANSFORM_VECTOR(input, destination);
    /* Keep the output pointer in a2 through the stores, then return it. */
    result = destination;
    __asm__ volatile(".Lrotate_return:" : : "r"(result));
    return result;
}

#undef TRANSFORM_VECTOR
#undef WRITE_MATRIX
