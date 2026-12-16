#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

/* B5C78 runs with the incoming link saved in D_800D3084.
 * The block restores that link and models the call's other volatile state. */
#define INIT_FIRMWARE() __asm__ volatile( \
    ".set\tnoreorder\n.set\tnoat\n" \
    "lui $1,%%hi(D_800D3084)\n" \
    "sw $31,%%lo(D_800D3084)($1)\n" \
    "jal func_800B5C78\nnop\n" \
    "lui $31,%%hi(D_800D3084)\n" \
    "lw $31,%%lo(D_800D3084)($31)\nnop\n" \
    ".set\tat\n.set\treorder" \
    : : : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", \
          "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory")

#define READ_STATUS(value) __asm__ volatile("mfc0 %0,$12" : "=r"(value) : : "memory")
#define WRITE_STATUS(value) __asm__ volatile("mtc0 %0,$12\nnop" : : "r"(value) : "memory")
#define WRITE_GTE(value, control) __asm__ volatile("ctc2 %0,$" #control "\nnop" : : "r"(value))
/* Preserve the hardware spacing after the consecutive OFX and OFY writes. */
#define CLEAR_ORIGIN() __asm__ volatile( \
    ".set noreorder\nctc2 $0,$24\nctc2 $0,$25\nnop\n.set reorder")

void func_800B5BD0(void)
{
    register u32 status REG("$2");
    register u32 enable REG("$3");
    register s32 value REG("$8");

    INIT_FIRMWARE();
    /* Preserve the remaining COP0 Status bits when enabling COP2. */
    READ_STATUS(status);
    enable = 0x40000000U;
    KEEP(enable);
    status |= enable;
    KEEP(status);
    WRITE_STATUS(status);

    /* Set depth averaging, projection distance, and depth cue controls. */
    value = 0x155;
    WRITE_GTE(value, 29);
    value = 0x100;
    WRITE_GTE(value, 30);
    value = 1000;
    WRITE_GTE(value, 26);
    value = -0x1062;
    WRITE_GTE(value, 27);
    value = 0x1400000;
    WRITE_GTE(value, 28);
    CLEAR_ORIGIN();
}
