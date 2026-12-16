#include "common.h"

extern volatile u16 a124 __asm__("0x1f800124"), a126 __asm__("0x1f800126"), a128 __asm__("0x1f800128");
extern volatile s32 p13c __asm__("0x1f80013c"), p140 __asm__("0x1f800140"), p144 __asm__("0x1f800144");
extern volatile u32 s14c __asm__("0x1f80014c"), s150 __asm__("0x1f800150"), s154 __asm__("0x1f800154");
extern volatile u8 bank __asm__("0x1f80029d");
extern u8 D_800E8208[], D_800F3560[];
extern void *func_800B2178(void *, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B1318(void *, void *);

/* PsyQ-style GTE operations preserve the original register transfers
 * and the instruction slots between coprocessor accesses. */
#define gte_SetRotMatrix(r0) __asm__ volatile(                              \
    "lw $12, 0(%0);" "lw $13, 4(%0);"                                    \
    "ctc2 $12, $0;" "ctc2 $13, $1;"                                     \
    "lw $12, 8(%0);" "lw $13, 12(%0);" "lw $14, 16(%0);"                \
    "ctc2 $12, $2;" "ctc2 $13, $3;" "ctc2 $14, $4"                    \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix(r0) __asm__ volatile(                            \
    "lw $12, 20(%0);" "lw $13, 24(%0);" "ctc2 $12, $5;"                \
    "lw $14, 28(%0);" "ctc2 $13, $6;" "ctc2 $14, $7"                  \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldclmv(r0) __asm__ volatile(                                   \
    "lhu $12, 0(%0);" "lhu $13, 6(%0);" "lhu $14, 12(%0);"             \
    "mtc2 $12, $9;" "mtc2 $13, $10;" "mtc2 $14, $11"                  \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_stclmv(r0) __asm__ volatile(                                   \
    "mfc2 $12, $9;" "mfc2 $13, $10;" "mfc2 $14, $11;"                  \
    "sh $12, 0(%0);" "sh $13, 6(%0);" "sh $14, 12(%0)"                \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r0) __asm__ volatile(                                    \
    "lhu $13, 4(%0);" "lhu $12, 0(%0);" "sll $13, $13, 16;"            \
    "or $12, $12, $13;" "mtc2 $12, $0;" "lwc2 $1, 8(%0)"              \
    : : "r"(r0) : "$12", "$13")
#define gte_stlvnl(r0) __asm__ volatile(                                   \
    "swc2 $25, 0(%0);" "swc2 $26, 4(%0);" "swc2 $27, 8(%0)"           \
    : : "r"(r0) : "memory")
#define gte_rtir() __asm__ volatile("nop;" "nop;" "mvmva 1, 0, 3, 3, 0")
#define gte_rt() __asm__ volatile("nop;" "nop;" "mvmva 1, 0, 0, 0, 0")
#define gte_ldv3(r0, r1, r2) __asm__ volatile(                             \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0);"                                 \
    "lwc2 $2, 0(%1);" "lwc2 $3, 4(%1);"                                 \
    "lwc2 $4, 0(%2);" "lwc2 $5, 4(%2)"                                  \
    : : "r"(r0), "r"(r1), "r"(r2))
#define gte_ldv0(r0) __asm__ volatile(                                     \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtpt() __asm__ volatile("nop;" "nop;" "rtpt")
#define gte_rtps() __asm__ volatile("nop;" "nop;" "rtps")
#define gte_stsxy3(r0, r1, r2) __asm__ volatile(                           \
    "swc2 $12, 0(%0);" "swc2 $13, 0(%1);" "swc2 $14, 0(%2)"            \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy(r0) __asm__ volatile(                                    \
    "swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define BIND(r) __asm__(r)
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__("" : : "r"(x))
#define HOLD2(a, b) __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define HOLD3(a, b, c) __asm__("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c))
#define FENCE() __asm__ volatile("" : : : "memory")
#define VWORD(p, o) (*(volatile u32 *)((p) + (o)))
#define gte_store_quarter_depth(p) __asm__ volatile( \
    "mfc2 $12, $19;" "nop;" "sra $12, $12, 2;" "sw $12, 0(%0)" : : "r"(p) : "$12", "memory")

void func_8001A19C(const u8 *input)
{
    register const u8 *object BIND("$6") = input;
    register u8 *packet BIND("$16");
    register u8 *scratch BIND("$17");
    register void *angles BIND("$4");
    register void *matrixArg BIND("$5");
    register void *ptr0 BIND("$8");
    register void *ptr1 BIND("$9");
    register void *ptr2 BIND("$10");
    register const void *screen0 BIND("$4");
    register const void *screen1 BIND("$3");
    register const void *screen2 BIND("$2");
    register u32 x BIND("$2"), byteBank BIND("$3");
    register u32 z BIND("$6");
    register u32 factor BIND("$2");
    register u8 *packets BIND("$3");
    register volatile s32 *depth BIND("$2");

    /* The retail frame reserves these eight local bytes. This routine
     * does not access them and their original declarations are unknown. */
    struct {
        u32 reserved[2];
    } frame;

    angles = (void *)0x1F800124;
    matrixArg = (void *)0x1F800000;
    HOLD3(object, angles, matrixArg);
    __asm__ volatile("" : : "m"(frame));
    a124 = 0;
    a126 = 0;
    a128 = 0;
    FENCE();
    x = *(const s16 *)(object + 2);
    USE(x);
    byteBank = bank;
    matrixArg = (void *)((u32)matrixArg | 0x104);
    HOLD3(x, byteBank, matrixArg);
    p140 = 0;
    p13c = x;
    FENCE();
    z = *(const s16 *)(object + 6);
    USE(z);
    FENCE();
    s14c = 0x1000;
    s150 = 0x1000;
    s154 = 0x1000;
    FENCE();
    factor = ((byteBank << 4) - byteBank);
    factor = (factor << 2) - byteBank;
    factor = (factor << 2) - byteBank;
    factor <<= 6;
    packets = D_800E8208;
    HOLD2(factor, packets);
    p144 = z;
    FENCE();
    packet = (u8 *)(factor + (u32)packets);
    func_800B2178(angles, matrixArg);
    func_800B1348((void *)0x1F800104, (void *)0x1F80014C);
    func_800B1318((void *)0x1F800104, (void *)0x1F80013C);

    KEEP(packet);
    FENCE();
    scratch = (u8 *)0x1F800000;
    USE(scratch);
    /* Compose the matrix in scratchpad before projecting the four vertices. */
    ptr0 = (void *)0x1F8001A8;
    gte_SetRotMatrix(ptr0);
    ptr1 = (void *)0x1F800104;
    gte_ldclmv(ptr1);
    gte_rtir();
    gte_stclmv(ptr1);
    ptr2 = (void *)0x1F800106;
    gte_ldclmv(ptr2);
    gte_rtir();
    gte_stclmv(ptr2);
    ptr0 = (void *)0x1F800108;
    gte_ldclmv(ptr0);
    gte_rtir();
    gte_stclmv(ptr0);
    ptr1 = (void *)0x1F8001A8;
    gte_SetTransMatrix(ptr1);
    ptr2 = (void *)0x1F800118;
    gte_ldlv0(ptr2);
    gte_rt();
    gte_stlvnl(ptr2);
    ptr0 = (void *)0x1F800104;
    gte_SetTransMatrix(ptr0);
    gte_SetRotMatrix(ptr0);

    ptr1 = (void *)0x1F800248;
    ptr2 = (void *)0x1F800250;
    ptr0 = (void *)0x1F800258;
    HOLD3(ptr1, ptr2, ptr0);
    gte_ldv3(ptr1, ptr2, ptr0);
    gte_rtpt();
    screen0 = packet + 8;
    screen1 = packet + 0x10;
    screen2 = packet + 0x18;
    HOLD3(screen0, screen1, screen2);
    gte_stsxy3(screen0, screen1, screen2);
    ptr1 = (void *)0x1F800260;
    gte_ldv0(ptr1);
    gte_rtps();
    screen2 = packet + 0x20;
    gte_stsxy(screen2);
    depth = (volatile s32 *)0x1F8000EC;
    gte_store_quarter_depth(depth);
    /* Preserve the upper tag bytes and exchange the 24-bit links. */
    if (*depth > 0) {
        register u32 low BIND("$6") = 0x00FFFFFFU;
        register u32 four BIND("$5") = 4U;
        register u32 high BIND("$7") = 0xFF000000U;
        register u32 saved BIND("$4");
        register u32 shift BIND("$3");
        register u32 page BIND("$2");
        register u32 item BIND("$2");
        register u8 *base BIND("$4");
        register volatile u32 *entry BIND("$2");
        register u32 bucket BIND("$3");
        register u32 packetLink BIND("$6");

        USE(low);
        HOLD3(low, four, high);
        saved = *(volatile u32 *)packet;
        shift = VWORD(scratch, 0);
        page = bank;
        HOLD3(saved, shift, page);
        /* PS1 variable shifts use the low five bits of the count. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
        shift = four << shift;
#else
        shift = four << (shift & 31U);
#endif
        page <<= 14;
        KEEP(page);
        page += shift;
        item = *(volatile u32 *)&D_800F3560[page];
        HOLD2(item, saved);
        saved &= high;
        item &= low;
        saved |= item;
        *(volatile u32 *)packet = saved;

        /* The original recomputes the bucket after the packet store. */
        base = D_800F3560;
        USE(base);
        shift = VWORD(scratch, 0);
        page = bank;
        HOLD2(shift, page);
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
        four <<= shift;
#else
        four <<= shift & 31U;
#endif
        page <<= 14;
        KEEP(page);
        page += four;
        entry = (volatile u32 *)((u32)base + page);
        bucket = *entry;
        FENCE();
        packetLink = (u32)packet & low;
        HOLD2(bucket, packetLink);
        bucket &= high;
        bucket |= packetLink;
        *entry = bucket;
    }
}
