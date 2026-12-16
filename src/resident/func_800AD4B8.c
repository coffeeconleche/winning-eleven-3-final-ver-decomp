#include "common.h"

typedef s32 (*Callback)(u32, u32, u32, u32);
extern Callback D_800E702C;

s32 func_800AD4B8(u32 first, u32 second, u32 third, u32 fourth)
{
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    register u32 a0 __asm__("$4") = first;
    register u32 a1 __asm__("$5") = second;
    register u32 a2 __asm__("$6") = third;
    register u32 a3 __asm__("$7") = fourth;
    register Callback callback __asm__("$9");
    register s32 result __asm__("$2");

    /* This original thunk uses a 24-byte frame with only the link at +0x14. */
    __asm__ __volatile__(
        "addiu $sp,$sp,-24\n\t"
        "sw $ra,20($sp)"
        : : : "memory");
    callback = D_800E702C;
    /* The callback receives a0 through a3. None of these inputs is live after it. */
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "nop\n\t"
        "jalr %1\n\t"
        "nop\n\t"
        "lw $ra,20($sp)\n\t"
        "addiu $sp,$sp,24\n\t"
        ".set reorder"
        : "=r"(result)
        : "r"(callback), "r"(a0), "r"(a1), "r"(a2), "r"(a3)
        : "memory", "$3", "$8", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo");
    return result;
#else
    return D_800E702C(first, second, third, fourth);
#endif
}
