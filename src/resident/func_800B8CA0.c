#include "common.h"

typedef void (*CdCallback)(u32, u8 *);

extern volatile u8 *D_800D3C14;
extern volatile u8 D_800D3C2C[];
extern CdCallback D_800D3950, D_800D394C;
extern u8 D_800E71D0[], D_800E71C8[];

/* Both hardware callbacks return with the four saved registers intact. */
#define CALLER_SCRATCH "$1", "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo", "memory"

#define INVOKE_CALLBACK(callback, statusAddress, bufferAddress) do { \
    register u32 status __asm__("$4") = *(statusAddress); \
    register u8 *buffer __asm__("$5") = (bufferAddress); \
    __asm__ volatile("jalr %0" \
                     : "=r"(callback), "=r"(status), "=r"(buffer) \
                     : "0"(callback), "1"(status), "2"(buffer) \
                     : CALLER_SCRATCH); \
} while (0)

/* Reserve these registers for this translation unit without emitting a
 * compiler frame. The scoped native frame saves and restores their values. */
register s32 flags __asm__("$16");
register volatile u8 *firstStatus __asm__("$17");
register u32 savedBank __asm__("$18");
register volatile u8 *secondStatus __asm__("$19");

void func_800B8CA0(void)
{
    volatile u8 *bankPointer;
    register u32 rawBank __asm__("$2");
    register s32 pollResult __asm__("$2");
    register CdCallback callback __asm__("$2");
    u32 secondBit;

    /* The initial pointer load precedes the native frame setup. */
    __asm__ volatile(
        ".set noreorder\n"
        "lui %0,%%hi(D_800D3C14)\n"
        "lw %0,%%lo(D_800D3C14)(%0)\n"
        "addiu $sp,$sp,-40\n"
        "sw $17,0x14($sp)\n"
        ".set reorder"
        : "=r"(bankPointer) : : "memory");

    firstStatus = &D_800D3C2C[1];
    __asm__ volatile(
        ".set noreorder\n"
        "sw $31,0x20($sp)\n"
        "sw $19,0x1C($sp)\n"
        "sw $18,0x18($sp)\n"
        "sw $16,0x10($sp)\n"
        ".set reorder"
        : : "r"(firstStatus) : "memory");

    rawBank = *bankPointer;
    secondStatus = firstStatus - 1;
    savedBank = rawBank & 3;

poll:
    /* The service routine returns its event bits in v0. */
    __asm__ volatile(".set noreorder\njal func_800B7618\nnop\n.set reorder"
                     : "=r"(pollResult) : : "$4", "$5", CALLER_SCRATCH);
    flags = pollResult;
    if (flags == 0)
        goto done;
    if (flags & 4) {
        callback = D_800D3950;
        if (callback != 0)
            INVOKE_CALLBACK(callback, firstStatus, D_800E71D0);
    }
    secondBit = flags & 2;
    if (secondBit != 0) {
        callback = D_800D394C;
        if (callback != 0)
            INVOKE_CALLBACK(callback, secondStatus, D_800E71C8);
    }
    goto poll;

done:
    /* Use the current port pointer after the last callback. GAS places the
     * final stack adjustment in the compiler-generated return's delay slot. */
    *D_800D3C14 = savedBank;
    __asm__ volatile(
        "lw $31,0x20($sp)\n"
        "lw $19,0x1C($sp)\n"
        "lw $18,0x18($sp)\n"
        "lw $17,0x14($sp)\n"
        "lw $16,0x10($sp)\n"
        "addiu $sp,$sp,40"
        : : : "memory");
}

#undef INVOKE_CALLBACK
#undef CALLER_SCRATCH
