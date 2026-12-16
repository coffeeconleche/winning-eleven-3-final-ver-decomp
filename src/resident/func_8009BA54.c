#include "common.h"

extern const u16 *D_800CADF0[];
extern const u8 D_800CB250[][8];
extern const u8 D_800CB290[], D_800CB291[], D_800CB292[], D_800CB293[];
extern u8 D_800E8208[], D_800F3568[];
extern void *func_800B19A8(void *, void *);
extern void *func_800B1C38(s32, void *);
extern void *func_800B1DD8(s32, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B11B8(void *, void *);
extern s32 *func_800B12C8(void *, void *, void *);
extern void func_800ADC04(u32 *, u8 *);

extern volatile u16 scratch124 __asm__("0x1F800124");
extern volatile u16 scratch126 __asm__("0x1F800126");
extern volatile u16 scratch12C __asm__("0x1F80012C");
extern volatile u16 scratch12E __asm__("0x1F80012E");
extern volatile u16 scratch130 __asm__("0x1F800130");
extern volatile u16 scratch128 __asm__("0x1F800128");
extern volatile u32 scratch14C __asm__("0x1F80014C");
extern volatile u32 scratch150 __asm__("0x1F800150");
extern volatile u32 scratch154 __asm__("0x1F800154");

/* Matrix loads write COP2 control registers 0-7. Vertex loads fill V0-V2
 * from packed scratch or resident vectors. RTPT and RTPS update the SXY
 * and SZ FIFOs. The stores write packed SXY words to the packet. */
#define gte_SetRotMatrix(r0) __asm__ volatile(                              \
    "lw $12, 0(%0);" "lw $13, 4(%0);"                                    \
    "ctc2 $12, $0;" "ctc2 $13, $1;"                                     \
    "lw $12, 8(%0);" "lw $13, 12(%0);" "lw $14, 16(%0);"                \
    "ctc2 $12, $2;" "ctc2 $13, $3;" "ctc2 $14, $4"                    \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetTransMatrix(r0) __asm__ volatile(                            \
    "lw $12, 20(%0);" "lw $13, 24(%0);" "ctc2 $12, $5;"                \
    "lw $14, 28(%0);" "ctc2 $13, $6;" "ctc2 $14, $7"                  \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldv3(r0, r1, r2) __asm__ volatile(                             \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0);"                                 \
    "lwc2 $2, 0(%1);" "lwc2 $3, 4(%1);"                                 \
    "lwc2 $4, 0(%2);" "lwc2 $5, 4(%2)"                                  \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0(r0) __asm__ volatile(                                     \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0)" : : "r"(r0) : "memory")
#define gte_rtpt() __asm__ volatile("nop;" "nop;" "rtpt")
#define gte_rtps() __asm__ volatile("nop;" "nop;" "rtps")
#define gte_stsxy3(r0, r1, r2) __asm__ volatile(                           \
    "swc2 $12, 0(%0);" "swc2 $13, 0(%1);" "swc2 $14, 0(%2)"            \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy(r0) __asm__ volatile(                                    \
    "swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define REG(name) __asm__(name)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define USE(value) __asm__("" : : "r"(value))

#define HOLD2(a, b) __asm__ volatile("" : "=r"(a), "=r"(b) : "0"(a), "1"(b) : "memory")
#define FENCE() __asm__ volatile("" : : : "memory")
#define WORD(base, offset) (*(volatile u32 *)((base) + (offset)))

/* Read SZ3 from COP2 data register 19 and store the SDK quarter-depth value. */
#define gte_stszotz(p) __asm__ volatile( \
    "mfc2 $12, $19;" "nop;" "sra $12, $12, 2;" "sw $12, 0(%0)" \
    : : "r"(p) : "$12", "memory")

void func_8009BA54(u32 x, u32 y, u32 z, u32 side, const u8 *object, u32 firstPacket)
{
    register u32 i;
    register u8 *matrix;
    register const u8 (*vertexBase)[8] REG("$17");
    register u32 index;
    register u8 *scratch;
    register u32 initialPacket REG("$19");
    register const volatile u16 *angles;
    register u16 angleZ;
    register u32 sideWord REG("$16");
    register u32 objectIndex;
    register u16 firstAngle REG("$2"), secondAngle REG("$2");
    register u32 scale;
    register u32 posX = x;
    register u32 posY = y;
    register u32 posZ = z;
    register void *angleArg;
    register u32 matrixBase;
    register s32 angle;

    /* The bindings and empty constraints preserve the retail argument
     * captures and instruction order around the fixed scratch accesses. */
    objectIndex = *object;
    KEEP(objectIndex);
    angles = D_800CADF0[objectIndex];
    /* The sixth argument is read by byte from its little-endian ABI slot. */
    initialPacket = *(const volatile u8 *)&firstPacket;
    firstAngle = angles[0];
    scratch124 = firstAngle;
    secondAngle = angles[1];
    scratch126 = secondAngle;
    FENCE();
    angleZ = angles[2];
    sideWord = side;
    scratch12C = posX;
    __asm__ volatile("" : : : "$4", "memory");
    angleArg = (void *)0x1F800124;
    KEEP(angleArg);
    scratch12E = posY;
    __asm__ volatile("" : : : "$5", "$2", "memory");
    matrixBase = 0x1F800000;
    scale = 0x1000;
    scratch130 = posZ;
    scratch14C = scale;
    scratch150 = scale;
    scratch154 = scale;
    scratch128 = angleZ;
    HOLD2(matrixBase, angleZ);
    func_800B19A8(angleArg, (void *)(matrixBase | 0x104U));

    sideWord &= 255U;
    scratch = (u8 *)0x1F800000;
    if (sideWord == 0) {
        angle = -0x400;
        func_800B1C38(angle, (void *)0x1F800104);
        angle = 0x300;
    } else {
        angle = 0x400;
        func_800B1C38(angle, (void *)0x1F800104);
        angle = -0x300;
    }
    func_800B1DD8(angle, (void *)0x1F800104);

    matrix = scratch + 0x104;
    func_800B1348(matrix, (void *)((u32)scratch | 0x14CU));
    {
        register u8 *view = scratch + 0x1A8;
        func_800B11B8(view, matrix);
        func_800B12C8(view, (void *)((u32)scratch | 0x12CU), (void *)((u32)scratch | 0x13CU));
    }

    {
        register u32 rotatedX = WORD(scratch, 0x13C);
        register u32 viewX = WORD(scratch, 0x1BC);
        register u32 viewY = WORD(scratch, 0x1C0);
        register u32 viewZ = WORD(scratch, 0x1C4);
        register u32 rotatedY, rotatedZ;

        WORD(scratch, 0x118) = rotatedX + viewX;
        rotatedY = WORD(scratch, 0x140);
        rotatedZ = WORD(scratch, 0x144);
        WORD(scratch, 0x11C) = rotatedY + viewY;
        WORD(scratch, 0x120) = rotatedZ + viewZ;
    }
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);

    /* Each iteration projects four indexed vertices into a 40-byte packet.
     * Reload the bank and packet base because the prior link can alias them. */
    i = 0;
    KEEP(i);
    vertexBase = D_800CB250;
    __asm__ volatile("" : : "r"(vertexBase) : "$2", "memory");
    WORD(scratch, 0x190) = (u32)D_800E8208;
    __asm__ volatile("" : : : "$4", "memory");
    index = initialPacket + i;
    do {
        register u8 *packet;
        register u32 tableOffset;
        register u32 bank REG("$3");
        register u32 bankOffset REG("$2");
        register u32 buffer REG("$3");
        register u32 packetOffset REG("$2");
        register u32 vIndex0 REG("$4"), vIndex1 REG("$3"), vIndex2 REG("$2");
        register volatile s32 *depthAddress;
        register const u8 *v0 REG("$4"), *v1 REG("$3"), *v2;
        register u8 *screen0 REG("$4"), *screen1 REG("$3"), *screen2;
        register s32 depth REG("$5");

        index &= 255U;
        tableOffset = i & 255U;
        bank = ((volatile u8 *)scratch)[0x29D];
        tableOffset <<= 2;
        HOLD2(tableOffset, bank);
        bank &= 255U;
        /* Form the 15,040-byte bank stride around the packet-base reload. */
        bankOffset = (bank << 4) - bank;
        bankOffset = (bankOffset << 2) - bank;
        bankOffset = (bankOffset << 2) - bank;
        buffer = WORD(scratch, 0x190);
        bankOffset <<= 6;
        buffer += bankOffset;
        packetOffset = index * 40U + 0x31B0U;
        packet = (u8 *)(buffer + packetOffset);
        USE(packet);
        vIndex0 = ((const volatile u8 *)D_800CB290)[tableOffset];
        vIndex1 = ((const volatile u8 *)D_800CB291)[tableOffset];
        vIndex2 = ((const volatile u8 *)D_800CB292)[tableOffset];
        v0 = (const u8 *)(vIndex0 * 8U + (u32)vertexBase);
        v1 = (const u8 *)(vIndex1 * 8U + (u32)vertexBase);
        v2 = (const u8 *)(vIndex2 * 8U + (u32)vertexBase);
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        screen0 = packet + 8;
        screen1 = packet + 16;
        screen2 = packet + 24;
        gte_stsxy3(screen0, screen1, screen2);
        v2 = (const u8 *)(D_800CB293[tableOffset] * 8U + (u32)vertexBase);
        gte_ldv0(v2);
        gte_rtps();
        screen2 = packet + 32;
        gte_stsxy(screen2);
        depthAddress = (volatile s32 *)(scratch + 0xEC);
        gte_stszotz(depthAddress);
        depth = (s32)WORD(scratch, 0xEC);
        if (depth > 0) {
            register u32 count = 14;
            register s32 shifted REG("$2");
            register s32 numerator REG("$3");
            register s32 reciprocal = 0x66666667;
            register u32 shiftValue;
            register u32 bankAgain;
            register u8 *orderingBase REG("$2");
            register u8 *slot;
            s32 bucket;
            register u32 page REG("$6");
            register u8 *linkPacket REG("$5");

            /* Keep the branch-delay literal and the reciprocal setup in order. */
            KEEP(count);
            HOLD2(count, reciprocal);
            shiftValue = WORD(scratch, 0);
            count -= shiftValue;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
            /* SRAV uses the low five bits of the count on the PS1. */
            __asm__("srav %0, %1, %2"
                    : "=r"(shifted) : "r"(depth), "0"(count));
#else
            shifted = (s32)((u32)depth >> (count & 31U));
#endif
            numerator = (s32)((u32)shifted * 19U);

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
            {
                /* Signed division by 20 uses the high product word and
                 * a sign correction. The empty constraint exposes HI. */
                register s32 sign REG("$3");
                register s32 hi REG("$8");
                s32 hardwareHigh;
                long long product = (long long)numerator * reciprocal;

                bankAgain = ((volatile u8 *)scratch)[0x29D];
                linkPacket = packet;
                page = bankAgain << 14;
                sign = numerator >> 31;
                orderingBase = D_800F3568;
                __asm__("" : "=h"(hardwareHigh) : "x"(product));
                hi = hardwareHigh;
                USE(hi);
                bucket = (hi >> 3) - sign;
            }
#else
            bucket = numerator / 20;
            bankAgain = ((volatile u8 *)scratch)[0x29D];
            page = bankAgain << 14;
            linkPacket = packet;
            orderingBase = D_800F3568;
#endif
            slot = (u8 *)((u32)bucket * 4U + (u32)orderingBase);
            func_800ADC04((u32 *)(page + (u32)slot), linkPacket);
        }
        i++;
        index = initialPacket + i;
    } while ((u8)i < 5);
}
