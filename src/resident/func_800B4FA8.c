#include "common.h"

extern s32 D_800D2D80;
extern u32 D_800D2D84[];

/* CFC2 reads one GTE control word to a CPU register. The C stores write
 * the saved words in the original groups. The lone read needs a load delay. */
#define READ_CONTROL(value, reg) __asm__ volatile("cfc2 %0,$" #reg : "=r"(value) : : "memory")
#define READ_CONTROL_DELAYED(value, reg) \
    __asm__ volatile(".set noreorder\ncfc2 %0,$" #reg "\nnop\n.set reorder" : "=r"(value) : : "memory")

void func_800B4FA8(void)
{
    register s32 offset __asm__("$14") = D_800D2D80;
    register s32 fits __asm__("$1") = offset < 0x280;
    register volatile u32 *output __asm__("$15");
    register u32 first __asm__("$8");
    register u32 second __asm__("$9");
    register u32 third __asm__("$10");

    if (!fits) {
        /* The diagnostic path exits here. The call may clobber the ABI's
         * caller-saved state. Reloading the global link bypasses the C path
         * and preserves the caller's original stack pointer. */
        __asm__ volatile(
            ".set noreorder\n"
            "lui $1,%%hi(D_800D2D74)\n"
            "sw $31,%%lo(D_800D2D74)($1)\n"
            "lui $4,%%hi(D_800D3004)\n"
            "jal func_800AD698\n"
            "addiu $4,$4,%%lo(D_800D3004)\n"
            "lui $31,%%hi(D_800D2D74)\n"
            "lw $31,%%lo(D_800D2D74)($31)\n"
            "nop\n"
            "jr $31\n"
            "nop\n"
            ".set reorder"
            :
            :
            : "memory");
    }

    /* Materialize the buffer base before adding the byte offset. */
    output = D_800D2D84;
    __asm__("" : "=r"(output) : "0"(output));
    output = (volatile u32 *)((u32)output + (u32)offset);

    READ_CONTROL(first, 0);
    READ_CONTROL(second, 1);
    output[0] = first;
    output[1] = second;
    READ_CONTROL(first, 2);
    READ_CONTROL(second, 3);
    output[2] = first;
    output[3] = second;
    READ_CONTROL_DELAYED(first, 4);
    output[4] = first;
    READ_CONTROL(first, 5);
    READ_CONTROL(second, 6);
    READ_CONTROL(third, 7);
    output[5] = first;
    output[6] = second;
    output[7] = third;

    /* The signed upper bound makes this addition safe for every offset. */
    __asm__ volatile("addi %0,%1,32" : "=r"(offset) : "0"(offset) : "memory");
    D_800D2D80 = offset;
    /* Keep the published offset store ahead of the generated return. */
    __asm__ volatile(".Lgte_snapshot_return:" : : : "memory");
}

#undef READ_CONTROL_DELAYED
#undef READ_CONTROL
