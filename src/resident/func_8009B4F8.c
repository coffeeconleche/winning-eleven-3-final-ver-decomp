#include "common.h"
/* COP2 transfers and commands follow the existing resident GTE macro forms.
 * Their memory clobbers preserve the hardware-visible scratchpad ordering. */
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

/* SDK depth-output shape: read SZ3, honor its transfer delay, and store OTZ.
   The temporary is initialized by the actual GTE read, never incoming CPU data. */
#define gte_stszotz(p) __asm__ volatile( \
    "mfc2 $12, $19;" "nop;" "sra $12, $12, 2;" "sw $12, 0(%0)" \
    : : "r"(p) : "$12", "memory")


extern u8 D_800E8208[], D_800E6E2D[], D_800F3568[];
extern u8 *D_800CB168[];
extern u8 D_800CB2CC[], D_800CB2D4[], D_800CB2DC[], D_800CB2E4[];
extern u8 D_800CB2EC[], D_800CB2F4[], D_800CB2FC[], D_800CB304[];
extern void func_8009B36C(u8 *, u8 *, u8 *);
extern void *func_800B1348(void *, void *);
extern void *func_800B19A8(void *, void *);
extern s32 *func_800B12C8(u8 *, u16 *, s32 *);
extern void func_800ADC04(u32 *, u32 *);

void func_8009B4F8(u16 *inX, u16 *inY, u16 *inZ, u32 inputIndex, u8 *item, u8 *palette)
{
    u8 *scratch;
    u8 index = inputIndex;
    u8 *descriptor;
    register u32 matrixBase __asm__("$4");
    register u8 *packet __asm__("$5");
    register u32 bank __asm__("$3");
    register u32 packetIndex __asm__("$4");
    register u8 *packetBase __asm__("$5");
    register u32 bankBase __asm__("$2");
    register u32 itemOffset __asm__("$3");
    register s32 depth __asm__("$6");
    u32 offset;
    register s32 shifted __asm__("$2");
    register s32 numerator __asm__("$3");
    register s32 sign __asm__("$3");
    register u32 shiftValue __asm__("$3");
    register u32 bankAgain __asm__("$6");
    register u8 *orderingBase __asm__("$2");
    register u8 *slot __asm__("$4");
    register s32 reciprocal __asm__("$4");
    s32 high;
    long long product;
    s32 bucket;

    func_8009B36C(item, &index, palette);
    descriptor = D_800CB168[*item];
    /* Keep the actual descriptor and matrix base available before scratch
       writes; the empty constraint emits no instructions. */
    matrixBase = 0x1F800000;
    __asm__ volatile("" : "=r"(matrixBase) : "0"(matrixBase), "r"(descriptor));
    scratch = (u8 *)0x1F800000;
    *(u16 *)(scratch + 0x124) = 0;
    *(u16 *)(scratch + 0x126) = 0;
    *(u16 *)(scratch + 0x128) = 0;
    *(u32 *)(scratch + 0x14C) = 0x1000;
    *(u32 *)(scratch + 0x150) = 0x1000;
    *(u32 *)(scratch + 0x154) = 0x1000;
    *(u16 *)(scratch + 0x12C) = *inX;
    *(u16 *)(scratch + 0x12E) = *inY;
    *(u16 *)(scratch + 0x130) = *inZ;
    func_800B1348((void *)(matrixBase | 0x104), scratch + 0x14C);
    func_800B19A8(scratch + 0x124, scratch + 0x104);
    func_800B12C8(scratch + 0x1A8, (u16 *)(scratch + 0x12C), (s32 *)(scratch + 0x13C));
    *(u32 *)(scratch + 0x118) = *(u32 *)(scratch + 0x13C) + (u32)(s32)*(s16 *)descriptor + *(u32 *)(scratch + 0x1BC);
    *(u32 *)(scratch + 0x11C) = *(u32 *)(scratch + 0x140) + *(u32 *)(scratch + 0x1C0);
    *(u32 *)(scratch + 0x120) = *(u32 *)(scratch + 0x144) + *(u32 *)(scratch + 0x1C4);
    gte_SetRotMatrix(scratch + 0x104);
    gte_SetTransMatrix(scratch + 0x104);
    /* Preserve the fresh bank and index reads and packet base across setup. */
    bank = ((volatile u8 *)scratch)[0x29D];
    packetIndex = *(volatile u8 *)&index;
    __asm__ volatile("" : "=r"(bank), "=r"(packetIndex)
        : "0"(bank), "1"(packetIndex) : "memory");
    packetBase = D_800E8208;
    *(volatile u32 *)(scratch + 0x190) = (u32)packetBase;
    __asm__ volatile("" : "=r"(packetBase) : "0"(packetBase) : "memory");
    bankBase = bank * 0x3AC0U + (u32)packetBase;
    itemOffset = packetIndex * 40 + 0x3660;
    packet = (u8 *)(bankBase + itemOffset);
    packetIndex = D_800E6E2D[packetIndex * 16];
    if (packetIndex) {
        gte_ldv3(D_800CB2F4, D_800CB2FC, D_800CB2EC);
        gte_rtpt();
        gte_stsxy3(packet + 8, packet + 16, packet + 24);
        gte_ldv0(D_800CB304);
        gte_rtps();
        gte_stsxy(packet + 32);
    } else {
        gte_ldv3(D_800CB2D4, D_800CB2DC, D_800CB2CC);
        gte_rtpt();
        gte_stsxy3(packet + 8, packet + 16, packet + 24);
        gte_ldv0(D_800CB2E4);
        gte_rtps();
        gte_stsxy(packet + 32);
    }
    gte_stszotz((s32 *)(scratch + 0xEC));
    depth = *(s32 *)(scratch + 0xEC);
    if (depth > 0) {
        u32 shiftCount;
        reciprocal = 0x66666667;
        shiftValue = *(u32 *)scratch;
        shiftCount = 14U - shiftValue;
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        /* SRAV consumes only the low five bits of the count register. */
        __asm__("srav %0, %1, %2"
                : "=r"(shifted) : "r"(depth), "0"(shiftCount));
#else
        /* Depth is positive here, so an unsigned shift is equivalent. */
        shifted = (s32)((u32)depth >> (shiftCount & 31U));
#endif
        numerator = (s32)((u32)shifted * 37U);
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
        /* Signed division by 40: the high half of n * 0x66666667,
           shifted right four and corrected for n's sign.  The ordinary
           signed-division reference is the alternative branch below. */
        product = (long long)numerator * reciprocal;
        sign = numerator >> 31;
        __asm__("" : "=r"(sign) : "0"(sign), "x"(product));
        bankAgain = ((volatile u8 *)scratch)[0x29D];
        orderingBase = D_800F3568;
        bankAgain <<= 14;
        __asm__ volatile("" : "=r"(bankAgain) : "0"(bankAgain), "x"(product), "r"(sign) : "memory");
        __asm__("" : "=h"(high) : "x"(product));
        bucket = (high >> 4) - sign;
        offset = bankAgain;
#else
        bucket = numerator / 40;
        bankAgain = ((volatile u8 *)scratch)[0x29D];
        offset = bankAgain << 14;
        orderingBase = D_800F3568;
#endif
        slot = (u8 *)((u32)bucket * 4U + (u32)orderingBase);
        func_800ADC04((u32 *)(offset + (u32)slot), (u32 *)packet);
    }
}
