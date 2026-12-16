#include "common.h"

extern volatile u16 a124 __asm__("0x1f800124"), a126 __asm__("0x1f800126"), a128 __asm__("0x1f800128");
extern volatile u16 v12c __asm__("0x1f80012c"), v12e __asm__("0x1f80012e"), v130 __asm__("0x1f800130");
extern volatile u32 t118 __asm__("0x1f800118"), t11c __asm__("0x1f80011c"), t120 __asm__("0x1f800120");
extern volatile u32 s14c __asm__("0x1f80014c"), s150 __asm__("0x1f800150"), s154 __asm__("0x1f800154");
extern volatile u32 v13c __asm__("0x1f80013c"), v140 __asm__("0x1f800140"), v144 __asm__("0x1f800144");
extern volatile u32 t1bc __asm__("0x1f8001bc"), t1c0 __asm__("0x1f8001c0"), t1c4 __asm__("0x1f8001c4");
extern volatile u32 packetBase __asm__("0x1f800190");
extern u8 D_800E8208[], D_800F3568[], D_800CA968[], D_800CA918[], D_800CA919[], D_800CA91A[], D_800CA91B[];
extern void *func_800B1488(void *, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B11B8(void *, void *);
extern void *func_800B12C8(void *, void *, void *);
extern void func_800ADC04(u32 *, u32 *);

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
#define gte_ldv0(r0) __asm__ volatile(                                     \
    "lwc2 $0, 0(%0);" "lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps() __asm__ volatile("nop;" "nop;" "rtps")
#define gte_stsxy(r0) __asm__ volatile(                                    \
    "swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define BIND(r) __asm__(r)
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define USE(x) __asm__("" : : "r"(x))
#define HOLD2(a, b) __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define HOLD3(a, b, c) __asm__("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c))
#define FENCE() __asm__ volatile("" : : : "memory")
#define H(p, o) (*(u16 *)((p) + (o)))
#define VWORD(p, o) (*(volatile u32 *)((p) + (o)))
#define gte_store_quarter_depth(p) __asm__ volatile( \
    "mfc2 $12, $19;" "nop;" "sra $12, $12, 2;" "sw $12, 0(%0)" : : "r"(p) : "$12", "memory")
#define gte_nclip() __asm__ volatile("nop;" "nop;" "nclip")
#define gte_stmac0(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#define DRAW_ONE(index, output) do { \
    register u32 vertex BIND("$2") = ((u32)(index) << 3); \
    register u16 *screen BIND("$2"); \
    KEEP(vertex); \
    vertex += (u32)vertices; \
    gte_ldv0((u8 *)vertex); \
    gte_rtps(); \
    screen = (u16 *)(output); \
    gte_stsxy(screen); \
} while (0)

void func_8009A8FC(const u8 *input)
{
    register const u8 *object BIND("$16") = input;
    register u8 *scratch BIND("$19");
    register u8 *vertices BIND("$20");
    register s32 row BIND("$18");
    register u32 tableIndex BIND("$17"), packetOffset BIND("$16");
    register u32 x0 BIND("$21"), y0 BIND("$22"), x1 BIND("$23");
    u32 y1;
    register void *angles BIND("$4"), *matrixArg BIND("$5"), *matrix BIND("$7");
    register u32 origX BIND("$2"), origZ BIND("$3");
    register u32 px BIND("$2"), pz BIND("$3");
    register u32 tx BIND("$3"), ty BIND("$4"), tz BIND("$5");
    volatile u32 rowOffset;

    angles = (void *)0x1F800124;
    HOLD2(object, angles);
    a124 = 0;
    origX = H(object, 0x16);
    FENCE();
    matrixArg = (void *)0x1F800000;
    HOLD2(origX, matrixArg);
    a128 = 0;
    a126 = origX;
    origX = H(object, 8);
    USE(origX);
    v12e = 0;
    v12c = origX;
    origZ = H(object, 0xC);
    USE(origZ);
    s14c = 0x1000;
    s150 = 0x1000;
    s154 = 0x1000;
    v130 = origZ;
    FENCE();
    matrixArg = (void *)((u32)matrixArg | 0x104);
    func_800B1488(angles, matrixArg);
    func_800B1348((void *)0x1F800104, (void *)0x1F80014C);
    func_800B11B8((void *)0x1F8001A8, (void *)0x1F800104);
    func_800B12C8((void *)0x1F8001A8, (void *)0x1F80012C, (void *)0x1F80013C);

    FENCE();
    scratch = (u8 *)0x1F800000;
    matrix = (void *)0x1F800104;
    HOLD2(scratch, matrix);
    px = v13c;
    tx = t1bc;
    ty = t1c0;
    tz = t1c4;
    HOLD3(tx, ty, tz);
    t118 = px + tx;
    px = v140;
    pz = v144;
    HOLD2(px, pz);
    px += ty;
    pz += tz;
    HOLD2(px, pz);
    t11c = px;
    t120 = pz;
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    row = 0;
    vertices = D_800CA968;
    tableIndex = 0;
    HOLD3(row, vertices, tableIndex);
    packetBase = (u32)D_800E8208;
    FENCE();
    {
        register u32 selected BIND("$3") = object[0x8C];
        register u32 scaled BIND("$2");
        USE(selected);
        packetOffset = 0;
        USE(packetOffset);
        selected -= 10;
        scaled = (selected * 25U) << 5;
        rowOffset = scaled + 0x23F0U;
    }
    /* The first iteration always draws both leading vertices before that
     * pair's cached coordinates can be consumed by a later iteration. */
    do {
        register u8 *packet BIND("$5");
        register u32 page BIND("$2") = scratch[0x29D];
        register u32 line BIND("$7") = rowOffset;
        register u32 pageOffset BIND("$3");
        register u32 start BIND("$2");
        register volatile s32 *depthSlot BIND("$3");
        register s32 depth BIND("$6");
        HOLD2(page, line);
        page = (u8)page;
        KEEP(page);
        pageOffset = (page << 4) - page;
        pageOffset = (pageOffset << 2) - page;
        pageOffset = (pageOffset << 2) - page;
        start = VWORD(scratch, 0x190);
        HOLD2(pageOffset, start);
        start += pageOffset << 6;
        start += line;
        KEEP(start);
        packet = (u8 *)(start + packetOffset);
        if (row == 0 || row == 10) {
            DRAW_ONE(D_800CA918[tableIndex], packet + 8);
            DRAW_ONE(D_800CA919[tableIndex], packet + 0x10);
        } else {
            H(packet, 8) = x0;
            H(packet, 10) = y0;
            H(packet, 0x10) = x1;
            H(packet, 0x12) = y1;
        }
        DRAW_ONE(D_800CA91A[tableIndex], packet + 0x18);
        DRAW_ONE(D_800CA91B[tableIndex], packet + 0x20);
        x0 = H(packet, 0x18);
        y0 = H(packet, 0x1A);
        x1 = H(packet, 0x20);
        y1 = H(packet, 0x22);
        __asm__("" : "=r"(x0), "=r"(y0), "=r"(x1), "=r"(y1) : "0"(x0), "1"(y0), "2"(x1), "3"(y1));
        /* MAC0 holds the signed clip result. Nonpositive results take
         * the depth path and may link the packet into the ordering table. */
        gte_nclip();
        depthSlot = (volatile s32 *)(scratch + 0xEC);
        gte_stmac0(depthSlot);
        if (*(volatile s32 *)(scratch + 0xEC) <= 0) {
            gte_store_quarter_depth(depthSlot);
            depth = *(volatile s32 *)(scratch + 0xEC);
            if (depth > 0) {
                register u32 shift BIND("$4") = 14;
                register u32 depthBank BIND("$3") = scratch[0x29D];
                register u32 amount BIND("$2") = VWORD(scratch, 0);
                HOLD3(shift, depthBank, amount);
                depthBank <<= 14;
                shift -= amount;
                /* PS1 variable shifts use the low five bits of the count. */
#if defined(__mips__) && defined(__GNUC__) && __GNUC__ == 2
                shift = (u32)(depth >> shift) << 2;
#else
                shift = (u32)(depth >> (shift & 31U)) << 2;
#endif
                {
                    register u8 *base BIND("$2") = D_800F3568;
                    USE(base);
                    shift += (u32)base;
                    KEEP(shift);
                    func_800ADC04((u32 *)(depthBank + shift), (u32 *)packet);
                }
            }
        }
        tableIndex += 4;
        row++;
        packetOffset += 40;
    } while (row < 20);
}
