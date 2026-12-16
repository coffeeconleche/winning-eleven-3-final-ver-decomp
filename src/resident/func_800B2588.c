#include "common.h"

extern u32 D_8010C1B8;

typedef struct {
    u32 reserved;
    u32 *buckets;
    u32 depthBias;
} OrderingTable;

#define W(p, offset) (*(volatile const u32 *)((p) + (offset)))
#define H(p, offset) (*(volatile const u16 *)((p) + (offset)))
#define OUT(p, offset) (*(volatile u32 *)((p) + (offset)))
#define REG(name) __asm__(name)
#define KEEP(v) __asm__("" : "=r"(v) : "0"(v))

/* Extract the low-halfword index and convert it to an eight-byte offset. */
#define LOW16_OFFSET(dst, value) do { \
    (dst) = (value) << 16; \
    (dst) >>= 13; \
} while (0)
#define LOW24(dst, value) do { \
    (dst) = (value) << 8; \
    (dst) >>= 8; \
} while (0)

/* V0-V2 load from packed vector pairs. RTPT/RTPS update the SXY and SZ
 * FIFOs, using the current transform and projection controls. NCLIP
 * writes MAC0, and AVSZ4 writes OTZ. SWC2 copies SXY directly to the
 * packet. The bundled nops retain the original COP2 spacing. */
#define gte_loadV0(p) __asm__ __volatile__("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(p) : "memory")
#define gte_loadV1(p) __asm__ __volatile__("lwc2 $2, 0(%0); lwc2 $3, 4(%0)" : : "r"(p) : "memory")
#define gte_loadV2(p) __asm__ __volatile__("lwc2 $4, 0(%0); lwc2 $5, 4(%0)" : : "r"(p) : "memory")
#define gte_projectThree() __asm__ __volatile__("nop; rtpt")
#define gte_projectOne() __asm__ __volatile__("nop; rtps")
#define gte_clip() __asm__ __volatile__("nclip")
#define gte_avgDepth() __asm__ __volatile__("avsz4")
#define gte_flags(v) __asm__ __volatile__("cfc2 %0, $31; nop" : "=r"(v))
#define gte_clipArea(v) __asm__ __volatile__("mfc2 %0, $24; nop" : "=r"(v))
#define gte_depth(v) __asm__ __volatile__("mfc2 %0, $7" : "=r"(v))
#define gte_screenThree(p) __asm__ __volatile__( \
    "swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(p) : "memory")
#define gte_screenFourth(p) __asm__ __volatile__("swc2 $14, 32(%0)" : : "r"(p) : "memory")

u8 *func_800B2588(const u8 *facesArg, const u8 *verticesArg, u8 *outputArg,
                  u32 countArg, u32 shiftArg, const OrderingTable *orderingArg)
{
    register const u8 *face REG("$4") = facesArg;
    register const u8 *vertices REG("$5") = verticesArg;
    register u8 *output REG("$6") = outputArg;
    register u32 count REG("$7") = countArg;
    register u32 shift REG("$15") = shiftArg;
    register const OrderingTable *ordering REG("$25") = orderingArg;
    register u32 *buckets REG("$8");
    register u32 bias REG("$9");
    register const u8 *first REG("$10");
    register const u8 *second REG("$11");
    register const u8 *third REG("$12");
    register const u8 *fourth REG("$3");
    register u32 packed REG("$10");
    register u32 fourthIndex REG("$3");
    register u32 depth REG("$14");
    register u32 word REG("$3");
    register u32 other REG("$14");
    register u32 oldLink REG("$13");
    register u32 *slot REG("$14");
    register s32 flag REG("$2");
    register const u8 *previous REG("$2");
    register u32 linkBits REG("$3");
    register u32 linkWord REG("$2");
    register u32 linkTag REG("$2");
    register u32 next3 REG("$12");
    register u32 secondIndex REG("$10");
    register u32 thirdIndex REG("$11");

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    /* Keep the stack arguments in the retail load order. */
    __asm__ __volatile__("" : "=r"(ordering) : "0"(ordering), "r"(count));
    /* Count zero skips the loop, but the delay slot still reads buckets.
     * The fixed output cursor is live at both ends of this local branch. */
    __asm__ __volatile__(".set\tnoreorder\n\t"
                         "beq %1, $0, 1f\n\t"
                         "lw %0, 4(%2)\n\t"
                         ".set\treorder"
                         : "=r"(buckets) : "r"(count), "r"(ordering), "r"(shift), "r"(output)
                         : "memory");
#else
    buckets = *(u32 *volatile const *)&ordering->buckets;
    if (count == 0)
        return output;
#endif
    bias = ordering->depthBias;
    KEEP(bias);
    packed = W(face, 0x18);
    next3 = H(face, 0x1C);
    thirdIndex = packed >> 16;
    LOW16_OFFSET(secondIndex, packed);
    thirdIndex *= 8;
    next3 *= 8;
    first = (const u8 *)(secondIndex + (u32)vertices);
    second = (const u8 *)(thirdIndex + (u32)vertices);
    third = (const u8 *)(next3 + (u32)vertices);
    do {
        gte_loadV0(first);
        gte_loadV1(second);
        gte_loadV2(third);
        gte_projectThree();
        {
            register u32 color REG("$2");
            register u32 mode REG("$11");
            register u32 command REG("$10");
            color = W(face, 0x14);
            fourthIndex = *(const u16 *)(face + 0x1E);
            __asm__("" : "=r"(fourthIndex) : "0"(fourthIndex), "r"(color));
            mode = D_8010C1B8;
            {
                register s32 code REG("$10") = *(const s8 *)(face + 3);
                command = (u32)code;
            }
            mode <<= 1;
            command |= mode;
            LOW24(color, color);
            command >>= 1;
            command <<= 25;
            color |= command;
            OUT(output, 4) = color;
            __asm__ __volatile__("" : : : "memory");
        }
        face += 0x20;
        fourthIndex *= 8;
        fourth = (const u8 *)(fourthIndex + (u32)vertices);
        packed = W(face, 0x18);
        next3 = H(face, 0x1C);
        thirdIndex = packed >> 16;
        LOW16_OFFSET(secondIndex, packed);
        thirdIndex *= 8;
        next3 *= 8;
        first = (const u8 *)(secondIndex + (u32)vertices);
        second = (const u8 *)(thirdIndex + (u32)vertices);
        third = (const u8 *)(next3 + (u32)vertices);
        gte_flags(flag);
        if (flag < 0)
            continue;
        gte_clip();
        gte_loadV0(fourth);
        gte_clipArea(flag);
        if (flag <= 0)
            continue;

        gte_screenThree(output);
        gte_projectOne();

        /* Copy the four source words in pairs before the RTPS flag check. */
        previous = face - 0x20;
        KEEP(previous);
        word = W(previous, 4);
        other = W(previous, 8);
        OUT(output, 0xC) = word;
        OUT(output, 0x14) = other;
        __asm__ __volatile__("" : : : "memory");
        word = W(previous, 0xC);
        other = W(previous, 0x10);
        OUT(output, 0x1C) = word;
        OUT(output, 0x24) = other;
        gte_flags(flag);
        if (flag < 0)
            continue;

        gte_avgDepth();
        gte_depth(depth);
        gte_screenFourth(output);
        depth -= bias;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        /* The PS1 masks the SRLV count to five bits. */
        __asm__("srlv %0, %0, %2" : "=r"(depth) : "0"(depth), "r"(shift));
#else
        depth >>= shift & 31U;
#endif
        /* Select the bucket with the low 16 bits of the adjusted depth. */
        depth = (u16)depth;
        depth *= 4;
        slot = (u32 *)(depth + (u32)buckets);
        oldLink = *(volatile u32 *)slot;
        __asm__ __volatile__("" : : : "$2", "memory");
        linkTag = 0x09000000U;
        KEEP(linkTag);
        LOW24(linkBits, oldLink);
        linkTag |= linkBits;
        OUT(output, 0) = linkTag;
        /* Replace the bucket address while retaining its high byte. */
        linkWord = (u32)output ^ oldLink;
        linkBits = linkWord << 8;
        linkWord = linkBits >> 8;
        linkBits = linkWord ^ oldLink;
        *slot = linkBits;
        __asm__ __volatile__("" : "=r"(output) : "0"(output) : "memory");
        output += 0x28;
    } while (--count != 0);
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
    __asm__ __volatile__("1:" : : "r"(output));
#endif
    {
        register u8 *end REG("$2") = output;
        KEEP(end);
        return end;
    }
}
