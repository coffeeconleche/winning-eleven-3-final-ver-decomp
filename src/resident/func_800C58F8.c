#include "common.h"

#define MEMORY() __asm__ __volatile__("" : : : "memory")

extern u32 D_800D5A44[];

/* The decoder branches here with its state in the live CPU registers. */
register u32 bitWindow __asm__("$2");
register u32 bitsUsed __asm__("$3");
register u32 decodeMask __asm__("$12");
register u32 blockCount __asm__("$13");
register u32 accumulator __asm__("$15");
register u32 firstPrediction __asm__("$24");
register u32 secondPrediction __asm__("$25");

u32 func_800C58F8(u32 first, u32 second)
{
    register u32 *state __asm__("$8") = D_800D5A44 + 2;
    register u32 result __asm__("$2");
    __asm__("" : "=r"(state) : "0"(state));
    state[0] = first;
    state[1] = second;
    MEMORY();
    state[2] = bitWindow;
    state[3] = bitsUsed;
    state[4] = decodeMask;
    state[5] = blockCount;
    /* Slot 6 is untouched by this entry. */
    state[7] = accumulator;
    state[8] = firstPrediction;
    state[9] = secondPrediction;
    __asm__ __volatile__("addi %0,$zero,1" : "=r"(result));
    return result;
}
