#include "common.h"

void *func_800B1318(void *matrix, const void *translation)
{
    register u32 *destination __asm__("$4") = matrix;
    const u32 *source = translation;
    register void *result __asm__("$2");
    register u32 x __asm__("$8") = source[0];
    register u32 y __asm__("$9") = source[1];
    register u32 z __asm__("$10") = source[2];

    /* Take all three source words before writing the destination. */
    destination[5] = x;
    destination[6] = y;
    destination[7] = z;
    __asm__("" : "=r"(destination) : "0"(destination));
    result = (void *)destination;
    __asm__ volatile(".Lmatrix_return:" : : "r"(result));
    return result;
}
