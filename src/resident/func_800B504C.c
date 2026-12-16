#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define FENCE() __asm__ volatile("" : : : "memory")

extern s32 D_800D2D80;
extern u32 D_800D2D84[];

/* Each group writes the GTE rotation or translation control words. */
#define WRITE1(value, reg) __asm__ volatile("ctc2 %0,$" #reg "\nnop" : : "r"(value) : "memory")
#define WRITE2(x, y, m, n) __asm__ volatile("ctc2 %0,$" #m "\nctc2 %1,$" #n : : "r"(x), "r"(y) : "memory")
#define WRITE3(x, y, z) __asm__ volatile("ctc2 %0,$5\nctc2 %1,$6\nctc2 %2,$7" : : "r"(x), "r"(y), "r"(z) : "memory")

void func_800B504C(void)
{
    register s32 offset REG("$14") = D_800D2D80;
    register const u32 *input REG("$15");
    register u32 first REG("$8"), second REG("$9"), third REG("$10");

    if (offset <= 0) {
        /* This frame-free diagnostic returns via the saved global link. */
        __asm__ volatile(
            ".set noreorder\n"
            ".set noat\n"
            "lui $1,%%hi(D_800D2D74)\n"
            "sw $31,%%lo(D_800D2D74)($1)\n"
            "lui $4,%%hi(D_800D3035)\n"
            "jal func_800AD698\n"
            "addiu $4,$4,%%lo(D_800D3035)\n"
            "lui $31,%%hi(D_800D2D74)\n"
            "lw $31,%%lo(D_800D2D74)($31)\n"
            "nop\n"
            "jr $31\n"
            "nop\n"
            ".set at\n"
            ".set reorder"
            :
            :
            : "memory");
    }

    /* On this path offset is positive, so subtracting 32 cannot overflow. */
    __asm__ volatile("addi %0,%1,-32" : "=r"(offset) : "0"(offset) : "memory");
    D_800D2D80 = offset;
    FENCE();
    input = D_800D2D84;
    KEEP(input);
    input = (const u32 *)((unsigned long)input + (unsigned long)offset);

    /* Restore rotation controls 0-4, then translation controls 5-7. */
    first = input[0];
    second = input[1];
    WRITE2(first, second, 0, 1);
    first = input[2];
    second = input[3];
    WRITE2(first, second, 2, 3);
    first = input[4];
    WRITE1(first, 4);
    first = input[5];
    second = input[6];
    third = input[7];
    WRITE3(first, second, third);
}
