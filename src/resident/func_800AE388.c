#include "common.h"

extern const char D_80014EC0[];
extern void (*D_800CEAC0)(const char *, u32);
typedef void (*AudioHandler)(u32);
extern AudioHandler *D_800CEABC;
extern u8 D_800CEAC5[];
extern void registerCallback(u32, u32) __asm__("func_800BA798");

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
register u32 requested __asm__("$16");
register u8 *state __asm__("$17");
register u32 previous __asm__("$18");

/* The retail frame saves s0 and s1 before loading the state address, then
 * saves ra and s2. The first 16 bytes are the o32 outgoing argument area. */
#define CALL_CLOBBERS "memory", "$3", "$6", "$7", "$8", "$9", "$10", "$11", \
    "$12", "$13", "$14", "$15", "$24", "$25", "hi", "lo"
#endif

s32 func_800AE388(u32 mode)
{
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    register u32 entryMode __asm__("$4") = mode;
    register s32 result __asm__("$2");
    u32 debugLevel;

    __asm__ __volatile__(
        "addiu $sp,$sp,-32\n\t"
        "sw $s0,16($sp)\n\t"
        "sw $s1,20($sp)"
        : : "r"(entryMode) : "memory");
    state = D_800CEAC5;
    __asm__ __volatile__(
        "sw $ra,28($sp)\n\t"
        "sw $s2,24($sp)"
        : : "r"(state) : "memory");

    debugLevel = state[1];
    previous = state[0];
    requested = entryMode;
    if (debugLevel >= 2) {
        register const char *message __asm__("$4") = D_80014EC0;
        register void (*diagnostic)(const char *, u32) __asm__("$2") = D_800CEAC0;
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "jalr %1\n\t"
            "addu $a1,%3,$zero\n\t"
            ".set reorder"
            : "=r"(diagnostic)
            : "0"(diagnostic), "r"(message), "r"(requested)
            : "$5", CALL_CLOBBERS);
    }
    /* The diagnostic callback can change the mode byte. */
    if (requested != *(volatile u8 *)state) {
        register AudioHandler handler __asm__("$2") = D_800CEABC[13];
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "jalr %1\n\t"
            "addiu $a0,$zero,1\n\t"
            ".set reorder"
            : "=r"(handler)
            : "0"(handler)
            : "$4", "$5", CALL_CLOBBERS);
        {
            register u32 operation __asm__("$4") = 2;
            register u32 argument __asm__("$5") = 0;
            /* The callee observes the byte written in the call delay slot. */
            __asm__ __volatile__(
                ".set noreorder\n\t"
                "jal func_800BA798\n\t"
                "sb %2,0(%3)\n\t"
                ".set reorder"
                : : "r"(operation), "r"(argument), "r"(requested), "r"(state)
                : "$2", CALL_CLOBBERS);
        }
    }
    result = (s32)previous;
    __asm__ __volatile__(
        "lw $ra,28($sp)\n\t"
        "lw $s2,24($sp)\n\t"
        "lw $s1,20($sp)\n\t"
        "lw $s0,16($sp)\n\t"
        "addiu $sp,$sp,32"
        : "=r"(result) : "0"(result) : "memory");
    return result;
#else
    u8 *state = D_800CEAC5;
    u32 debugLevel = state[1];
    u32 previous = state[0];

    if (debugLevel >= 2)
        D_800CEAC0(D_80014EC0, mode);
    if (mode != *(volatile u8 *)state) {
        D_800CEABC[13](1);
        state[0] = (u8)mode;
        registerCallback(2, 0);
    }
    return previous;
#endif
}
