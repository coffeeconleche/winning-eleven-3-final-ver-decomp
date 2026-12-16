#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define NATIVE_DECODER 1
#define REG(name) __asm__(name)
#define ADD(dst, lhs, rhs) __asm__ __volatile__("add %0,%1,%2" : "=r"(dst) : "r"(lhs), "r"(rhs))
#define ADDI(dst, src, offset) __asm__ __volatile__("addi %0,%1,%2" : "=r"(dst) : "r"(src), "i"(offset))
#define SUB(dst, lhs, rhs) __asm__ __volatile__("sub %0,%1,%2" : "=r"(dst) : "r"(lhs), "r"(rhs))
#define LEFT(dst, value, count) __asm__("sllv %0,%1,%2" : "=r"(dst) : "r"(value), "r"(count))
#define RIGHT(dst, value, count) __asm__("srlv %0,%1,%2" : "=r"(dst) : "r"(value), "r"(count))
#else
#define NATIVE_DECODER 0
#define REG(name)
static u32 checkedWord(long long value)
{
    if (value < -2147483648LL || value > 2147483647LL)
        __builtin_trap();
    return (u32)value;
}
/* Retain host pointer bits outside the native address width. */
#define ADD(dst, lhs, rhs) do {                                                 \
    unsigned long left = (unsigned long)(lhs);                                 \
    u32 value = checkedWord((long long)(s32)left + (s32)(unsigned long)(rhs));    \
    (dst) = (__typeof__(dst))((left & ~0xFFFFFFFFUL) | value);                   \
} while (0)
#define ADDI(dst, src, offset) ADD(dst, src, offset)
#define SUB(dst, lhs, rhs) ((dst) = checkedWord((long long)(s32)(lhs) - (s32)(rhs)))
#define LEFT(dst, value, count) ((dst) = (u32)(value) << ((count) & 31))
#define RIGHT(dst, value, count) ((dst) = (u32)(value) >> ((count) & 31))
#endif

extern volatile s32 D_800C55B8;
extern volatile u32 D_800D5A44[];
extern const u32 D_800D627C[], D_800E627C[];


#if NATIVE_DECODER

/* The retail branches share a register ABI with the checkpoint leaf.
 * Registers are bound across the native landing pads so the compiler
 * cannot move their live values into callee-saved registers or spill them. */
register const u16 *cursor REG("$4");
register u16 *output REG("$5");
register const u32 *primary REG("$6");
register const u32 *secondary REG("$7");
register u32 window REG("$2");
register u32 bitsUsed REG("$3");
register u32 scaledQuant REG("$12");
register u32 block REG("$13");
register s32 outputLimit REG("$14");
register u32 firstPredictor REG("$15");
register u32 secondPredictor REG("$24");
register u32 repeatedPredictor REG("$25");

register u32 symbol REG("$8");
register u32 code REG("$9");
register u32 width REG("$10");
register u32 packed REG("$11");
register u32 flag REG("$1");

/* PsyQ GCC has no asm goto. The fixed registers and ordered landing pads
 * keep the native transfers independent of GCC's linear view of the code.
 * The delay slots below can advance a pointer, publish a coefficient, or
 * update live decode state even when the branch is taken. */
#define BRANCH_TEXT(instruction, slot) \
    ".set noreorder\n\t.set noat\n\t" instruction "\n\t" slot "\n\t.set at\n\t.set reorder"
#define BRANCH(instruction, slot) \
    __asm__ __volatile__(BRANCH_TEXT(instruction, slot) : : : "memory")
#define TARGET(name) __asm__ __volatile__(".Lc55ec_" #name ":" : : : "memory")
/* A tied, initialized operand orders a value with no emitted instructions. */
#define ORDER(value) __asm__ __volatile__("" : "=r"(value) : "0"(value) : "memory")
#define ZERO(dst) __asm__ __volatile__("add %0,$zero,$zero" : "=r"(dst))
#define CONST(dst, immediate) __asm__ __volatile__("addi %0,$zero,%1" : "=r"(dst) : "i"(immediate))

/* Refill after crossing a halfword boundary. The branch delay slot masks
 * bitsUsed on either path. The append uses the masked count. */
#define REFILL(skip, halfword) do {                                        \
    flag = bitsUsed & 16;                                                  \
    BRANCH("beq $at,$zero,.Lc55ec_" #skip, "andi $v1,$v1,15");               \
    (halfword) = *cursor;                                                  \
    ADDI(cursor, cursor, 2);                                               \
    LEFT(halfword, halfword, bitsUsed);                                    \
    window |= (halfword);                                                 \
    TARGET(skip);                                                         \
} while (0)

s32 func_800C55EC(const u16 *compressed, u16 *destination)
{
    /* The budget load runs for both fresh entry and resume. */
    cursor = compressed;
    output = destination;
    symbol = (u32)&D_800C55B8;
    primary = D_800D627C;
    secondary = D_800E627C;
    __asm__ __volatile__(
        BRANCH_TEXT("bne $a0,$zero,.Lc55ec_begin", "lw %0,0(%1)")
        : "=r"(code) : "r"(symbol), "r"(cursor) : "memory");

    /* Resume from nine words. The save entry leaves word six untouched. */
    symbol = (u32)(D_800D5A44 + 2);
    cursor = (const u16 *)((const volatile u32 *)symbol)[0];
    output = (u16 *)((const volatile u32 *)symbol)[1];
    window = ((const volatile u32 *)symbol)[2];
    bitsUsed = ((const volatile u32 *)symbol)[3];
    scaledQuant = ((const volatile u32 *)symbol)[4];
    block = ((const volatile u32 *)symbol)[5];
    firstPredictor = ((const volatile u32 *)symbol)[6];
    secondPredictor = ((const volatile u32 *)symbol)[7];
    repeatedPredictor = ((const volatile u32 *)symbol)[8];
    ADD(code, code, code);
    __asm__ __volatile__(
        BRANCH_TEXT("beq $zero,$zero,.Lc55ec_decode", "add %0,%1,%2")
        : "=r"(outputLimit) : "r"(output), "r"(code) : "memory");

    TARGET(begin);
    /* Open the six-halfword header before writing through output. */
    ZERO(block);
    ZERO(firstPredictor);
    ZERO(secondPredictor);
    ZERO(repeatedPredictor);
    ADD(code, code, code);
    ADD(outputLimit, (s32)output, code);
    symbol = cursor[0];
    code = cursor[1];
    scaledQuant = cursor[2];
    width = cursor[3];
    window = cursor[4];
    bitsUsed = cursor[5];
    ADDI(width, width, -3);
    __asm__ __volatile__(
        BRANCH_TEXT("bltz %2,.Lc55ec_header", "sll %0,%1,10")
        : "=r"(scaledQuant) : "0"(scaledQuant), "r"(width) : "memory");
    CONST(block, 1);

    TARGET(header);
    ADDI(cursor, cursor, 12);
    window <<= 16;
    window |= bitsUsed;
    __asm__ __volatile__("or %0,$zero,$zero" : "=r"(bitsUsed));
    output[0] = (u16)symbol;
    output[1] = (u16)code;
    ADDI(output, output, 2);

    TARGET(nextBlock);
    __asm__ __volatile__(
        BRANCH_TEXT("beq %2,$zero,.Lc55ec_direct", "srl %0,%1,22")
        : "=r"(symbol) : "r"(window), "r"(block) : "memory");

    flag = symbol ^ 0x3FF;
    BRANCH("beq $at,$zero,.Lc55ec_finish", "addi $a1,$a1,2");
    /* The first two blocks and the later blocks use separate DC tables. */
    ADDI(flag, block, -3);
    BRANCH("bltz $at,.Lc55ec_dcLookup", "addi $at,$a2,-1024");
    ADDI(flag, flag, -1024);
    TARGET(dcLookup);
    symbol = window >> 24;
    symbol <<= 2;
    ADD(symbol, symbol, flag);
    code = ((const u16 *)symbol)[0];
    width = ((const u16 *)symbol)[1];
    __asm__ __volatile__("and %0,$zero,$zero" : "=r"(symbol));
    __asm__ __volatile__(
        BRANCH_TEXT("beq %2,$zero,.Lc55ec_dcConsume", "sllv %0,%1,%3")
        : "=r"(window) : "0"(window), "r"(width), "r"(code) : "memory");

    CONST(flag, 32);
    SUB(flag, flag, width);
    RIGHT(symbol, window, flag);
    __asm__ __volatile__(
        BRANCH_TEXT("bltz %1,.Lc55ec_dcMagnitude", "sllv %0,%1,%2")
        : "=r"(window) : "0"(window), "r"(width) : "memory");
    CONST(packed, -1);
    RIGHT(packed, packed, flag);
    SUB(symbol, symbol, packed);

    TARGET(dcMagnitude);
    ADD(bitsUsed, bitsUsed, width);
    TARGET(dcConsume);
    ADD(bitsUsed, bitsUsed, code);
    REFILL(dcReady, code);
    /* The two speculative sums trap on overflow even on the paths
     * that eventually select a different predictor. */
    ADDI(flag, block, -2);
    __asm__ __volatile__(
        BRANCH_TEXT("bgtz %1,.Lc55ec_updateRepeatedPredictor", "add %0,%2,%3")
        : "=r"(code) : "r"(flag), "r"(repeatedPredictor), "r"(symbol) : "memory");
    __asm__ __volatile__(
        BRANCH_TEXT("beq %1,$zero,.Lc55ec_updateSecondPredictor", "add %0,%2,%3")
        : "=r"(code) : "r"(flag), "r"(secondPredictor), "r"(symbol) : "memory");
    ADD(code, firstPredictor, symbol);
    BRANCH("beq $zero,$zero,.Lc55ec_dcStore", "add $t7,$t7,$t0");

    TARGET(updateSecondPredictor);
    BRANCH("beq $zero,$zero,.Lc55ec_dcStore", "add $t8,$t8,$t0");
    TARGET(updateRepeatedPredictor);
    ADD(repeatedPredictor, repeatedPredictor, symbol);

    TARGET(dcStore);
    code <<= 2;
    /* Keep the retail mask after the shift, including its low two bits. */
    ORDER(code);
    code &= 0x3FF;
    code = scaledQuant | code;
    ADDI(block, block, 1);
    ADDI(flag, block, -7);
    BRANCH("bne $at,$zero,.Lc55ec_saveCheck", "sh $t1,0($a1)");
    BRANCH("beq $zero,$zero,.Lc55ec_saveCheck", "addi $t5,$t5,-6");

    TARGET(direct);
    flag = symbol ^ 0x1FF;
    BRANCH("beq $at,$zero,.Lc55ec_finish", "addi $a1,$a1,2");
    window <<= 10;
    ADDI(bitsUsed, bitsUsed, 10);
    REFILL(directReady, code);
    symbol = scaledQuant | symbol;
    *output = (u16)symbol;

    TARGET(saveCheck);
    /* The bound compares a wrapping pointer difference. C58F8 returns
     * directly to this decoder's caller with the advanced pointer saved. */
    flag = (u32)output - (u32)outputLimit;
    BRANCH("bgez $at,func_800C58F8", "addi $a1,$a1,2");

    TARGET(decode);
    symbol = window >> 19;
    symbol <<= 3;
    ADD(symbol, symbol, primary);
    code = *(const u32 *)symbol;
    BRANCH("bne $t1,$zero,.Lc55ec_packed", "andi $at,$t1,255");

    window <<= 8;
    ADDI(bitsUsed, bitsUsed, 8);
    REFILL(secondaryReady, symbol);
    symbol = window >> 23;
    symbol <<= 2;
    ADD(symbol, symbol, secondary);
    code = *(const u32 *)symbol;
    ZERO(packed);
    BRANCH("beq $zero,$zero,.Lc55ec_consume", "andi $at,$t1,255");

    TARGET(packed);
    packed = ((const u32 *)symbol)[1];
    TARGET(consume);
    LEFT(window, window, flag);
    ADD(bitsUsed, bitsUsed, flag);
    REFILL(packedReady, symbol);

    /* Emit the primary coefficient and up to two packed extras. */
    code >>= 16;
    flag = code ^ 0x7C1F;
    BRANCH("beq $at,$zero,.Lc55ec_literal", "xori $at,$t1,0xfe00");
    BRANCH("beq $at,$zero,.Lc55ec_nextBlock", "sh $t1,0($a1)");
    BRANCH("beq $t3,$zero,.Lc55ec_decode", "addi $a1,$a1,2");
    width = packed & 0xFFFF;
    flag = width ^ 0x7C1F;
    BRANCH("beq $at,$zero,.Lc55ec_literal", "xori $at,$t2,0xfe00");
    BRANCH("beq $at,$zero,.Lc55ec_nextBlock", "sh $t2,0($a1)");
    width = packed >> 16;
    BRANCH("beq $t2,$zero,.Lc55ec_decode", "addi $a1,$a1,2");
    flag = width ^ 0x7C1F;
    BRANCH("beq $at,$zero,.Lc55ec_literal", "xori $at,$t2,0xfe00");
    BRANCH("beq $at,$zero,.Lc55ec_nextBlock", "sh $t2,0($a1)");
    BRANCH("beq $zero,$zero,.Lc55ec_decode", "addi $a1,$a1,2");

    TARGET(literal);
    symbol = window >> 16;
    *output = (u16)symbol;
    ADDI(output, output, 2);
    symbol = *cursor;
    ADDI(cursor, cursor, 2);
    window <<= 16;
    LEFT(symbol, symbol, bitsUsed);
    BRANCH("beq $zero,$zero,.Lc55ec_decode", "or $v0,$v0,$t0");

    TARGET(finish);
    symbol = 0xFE00;
    /* Testing before decrement makes this a 65-halfword fill. */
    CONST(window, 64);
    TARGET(fill);
    *output = (u16)symbol;
    ADDI(output, output, 2);
    BRANCH("bne $v0,$zero,.Lc55ec_fill", "addi $v0,$v0,-1");
    /* Preserve the original COP0 Status read delay and set bit 17. */
    __asm__ __volatile__("mfc0 %0,$12\n\tnop" : "=r"(code));
    flag = 0x20000;
    code |= flag;
    __asm__ __volatile__("mtc0 %0,$12" : : "r"(code));

    ZERO(window);
    return (s32)window;
}

#else

/* C model for hosts without the PS1 register ABI or COP0. */
#define REFILL(temp) do {                         \
    flag = bitsUsed & 16;                         \
    bitsUsed &= 15;                               \
    if (flag) {                                   \
        (temp) = *input;                          \
        ADDI(input, input, 2);                    \
        LEFT(temp, temp, bitsUsed);               \
        window |= (temp);                         \
    }                                             \
} while (0)
#define ZERO(dst) ((dst) = 0)
#define CONST(dst, immediate) ((dst) = (immediate))

s32 func_800C55EC(const u16 *compressed, u16 *destination)
{
    const u16 *input;
    u16 *output;
    u32 window, bitsUsed, scaledQuant, block;
    u32 firstPredictor, secondPredictor, repeatedPredictor;
    s32 outputLimit;
    const u32 *primary = D_800D627C;
    const u32 *secondary = D_800E627C;
    u32 flag;
    u32 value;
    u32 code;
    u32 width;
    u32 packed;
    const u8 *address;
    const u8 *base;
    volatile u32 *checkpoint;

    input = compressed;
    output = destination;
    code = D_800C55B8;
    if (input)
        goto begin;

    checkpoint = D_800D5A44 + 2;
    input = (const u16 *)(unsigned long)checkpoint[0];
    output = (u16 *)(unsigned long)checkpoint[1];
    window = checkpoint[2];
    bitsUsed = checkpoint[3];
    scaledQuant = checkpoint[4];
    block = checkpoint[5];
    firstPredictor = checkpoint[6];
    secondPredictor = checkpoint[7];
    repeatedPredictor = checkpoint[8];
    ADD(code, code, code);
    ADD(outputLimit, (s32)(unsigned long)output, code);
    goto decode;

begin:
    ZERO(block);
    ZERO(firstPredictor);
    ZERO(secondPredictor);
    ZERO(repeatedPredictor);
    ADD(code, code, code);
    ADD(outputLimit, (s32)(unsigned long)output, code);
    {
        value = ((const u16 *)input)[0];
        code = ((const u16 *)input)[1];
        scaledQuant = ((const u16 *)input)[2];
        width = ((const u16 *)input)[3];
        window = ((const u16 *)input)[4];
        bitsUsed = ((const u16 *)input)[5];
    }
    ADDI(width, width, -3);
    scaledQuant <<= 10;
    if ((s32)width >= 0)
        CONST(block, 1);
    ADDI(input, input, 12);
    window <<= 16;
    window |= bitsUsed;
    bitsUsed = 0;
    output[0] = value;
    output[1] = code;
    ADDI(output, output, 2);

nextBlock:
    value = window >> 22;
    if (block == 0)
        goto direct;
    flag = value ^ 0x3FF;
    ADDI(output, output, 2);
    if (!flag)
        goto finish;
    ADDI(flag, block, -3);
    ADDI(base, (const u8 *)primary, -1024);
    if ((s32)flag >= 0)
        ADDI(base, base, -1024);
    ADD(address, (window >> 24) << 2, base);
    {
        const volatile u16 *difference = (const volatile u16 *)address;
        code = difference[0];
        width = difference[1];
    }
    value = 0;
    LEFT(window, window, code);
    if (width != 0) {
        CONST(flag, 32);
        SUB(flag, flag, width);
        RIGHT(value, window, flag);
        if ((s32)window < 0) {
            LEFT(window, window, width);
        } else {
            LEFT(window, window, width);
            CONST(packed, -1);
            RIGHT(packed, packed, flag);
            SUB(value, value, packed);
        }
        ADD(bitsUsed, bitsUsed, width);
    }
    ADD(bitsUsed, bitsUsed, code);
    REFILL(code);
    ADDI(flag, block, -2);
    ADD(code, repeatedPredictor, value);
    if ((s32)flag > 0) {
        ADD(repeatedPredictor, repeatedPredictor, value);
    } else {
        ADD(code, secondPredictor, value);
        if (!flag) {
            ADD(secondPredictor, secondPredictor, value);
        } else {
            ADD(code, firstPredictor, value);
            ADD(firstPredictor, firstPredictor, value);
        }
    }
    code = scaledQuant | ((code << 2) & 0x3FF);
    ADDI(block, block, 1);
    ADDI(flag, block, -7);
    *output = (u16)code;
    if (!flag)
        ADDI(block, block, -6);
    goto saveCheck;

direct:
    flag = value ^ 0x1FF;
    ADDI(output, output, 2);
    if (!flag)
        goto finish;
    window <<= 10;
    ADDI(bitsUsed, bitsUsed, 10);
    REFILL(code);
    value = scaledQuant | value;
    *output = (u16)value;

saveCheck:
    flag = (u32)(unsigned long)output - (u32)outputLimit;
    ADDI(output, output, 2);
    if ((s32)flag >= 0) {
        checkpoint = D_800D5A44 + 2;
        checkpoint[0] = (u32)(unsigned long)input;
        checkpoint[1] = (u32)(unsigned long)output;
        checkpoint[2] = window;
        checkpoint[3] = bitsUsed;
        checkpoint[4] = scaledQuant;
        checkpoint[5] = block;
        checkpoint[7] = firstPredictor;
        checkpoint[8] = secondPredictor;
        checkpoint[9] = repeatedPredictor;
        return 1;
    }

decode:
    ADD(address, (const u8 *)primary, (window >> 19) << 3);
    code = ((const volatile u32 *)address)[0];
    if (code != 0) {
        packed = ((const u32 *)address)[1];
    } else {
        window <<= 8;
        ADDI(bitsUsed, bitsUsed, 8);
        REFILL(value);
        ADD(address, (const u8 *)secondary, (window >> 23) << 2);
        code = ((const volatile u32 *)address)[0];
        ZERO(packed);
    }
    flag = code & 0xFF;
    LEFT(window, window, flag);
    ADD(bitsUsed, bitsUsed, flag);
    REFILL(value);
    code >>= 16;

    flag = code ^ 0x7C1F;
    if (!flag)
        goto literal;
    flag = code ^ 0xFE00;
    *output = (u16)code;
    if (!flag)
        goto nextBlock;
    ADDI(output, output, 2);
    if (!packed)
        goto decode;

    width = packed & 0xFFFF;
    flag = width ^ 0x7C1F;
    if (!flag)
        goto literal;
    flag = width ^ 0xFE00;
    *output = (u16)width;
    if (!flag)
        goto nextBlock;
    width = packed >> 16;
    ADDI(output, output, 2);
    if (!width)
        goto decode;

    flag = width ^ 0x7C1F;
    if (!flag)
        goto literal;
    flag = width ^ 0xFE00;
    *output = (u16)width;
    if (!flag)
        goto nextBlock;
    ADDI(output, output, 2);
    goto decode;

literal:
    value = window >> 16;
    *output = (u16)value;
    ADDI(output, output, 2);
    value = *input;
    ADDI(input, input, 2);
    window <<= 16;
    LEFT(value, value, bitsUsed);
    window |= value;
    goto decode;

finish:
    value = 0xFE00;
    CONST(window, 64);
    do {
        *output = (u16)value;
        ADDI(output, output, 2);
        width = window;
        ADDI(window, window, -1);
    } while (width);

    ZERO(window);
    return (s32)window;
}

#endif
