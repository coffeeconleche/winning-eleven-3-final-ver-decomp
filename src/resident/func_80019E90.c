#include "common.h"

extern void *func_800B2178(void *, void *);

extern volatile u16 scratch106 __asm__("0x1F800106");
extern volatile u16 scratch108 __asm__("0x1F800108");
extern volatile u16 scratch10A __asm__("0x1F80010A");
extern volatile u16 scratch10C __asm__("0x1F80010C");
extern volatile u16 scratch10E __asm__("0x1F80010E");
extern volatile u16 scratch110 __asm__("0x1F800110");
extern volatile u16 scratch112 __asm__("0x1F800112");
extern volatile u16 scratch114 __asm__("0x1F800114");
extern volatile u32 scratch13C __asm__("0x1F80013C");
extern volatile u32 scratch140 __asm__("0x1F800140");
extern volatile u32 scratch144 __asm__("0x1F800144");
extern volatile u32 scratch118 __asm__("0x1F800118");
extern volatile u32 scratch11C __asm__("0x1F80011C");
extern volatile u32 scratch120 __asm__("0x1F800120");

/* The matrix loads write COP2 control registers 0-7. The column
 * operations move signed halfword coefficients through IR1-IR3.
 * The translation transform loads V0 and writes MAC1-MAC3 to scratch.
 * The projection operations load V0-V2 and write packed SXY FIFO words.
 * The two nops before each command preserve the COP2 issue spacing. */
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
#define gte_ldclmv(r0) __asm__ volatile(                                   \
    "lhu $12, 0(%0);" "lhu $13, 6(%0);" "lhu $14, 12(%0);"             \
    "mtc2 $12, $9;" "mtc2 $13, $10;" "mtc2 $14, $11"                  \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_stclmv(r0) __asm__ volatile(                                   \
    "mfc2 $12, $9;" "mfc2 $13, $10;" "mfc2 $14, $11;"                  \
    "sh $12, 0(%0);" "sh $13, 6(%0);" "sh $14, 12(%0)"                \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r0) __asm__ volatile(                                    \
    "lhu $13, 4(%0);" "lhu $12, 0(%0);" "sll $13, $13, 16;"            \
    "or $12, $12, $13;" "mtc2 $12, $0;" "lwc2 $1, 8(%0)"              \
    : : "r"(r0) : "$12", "$13", "memory")
#define gte_stlvnl(r0) __asm__ volatile(                                   \
    "swc2 $25, 0(%0);" "swc2 $26, 4(%0);" "swc2 $27, 8(%0)"           \
    : : "r"(r0) : "memory")
#define gte_rtir() __asm__ volatile("nop;" "nop;" "mvmva 1, 0, 3, 3, 0")
#define gte_rt() __asm__ volatile("nop;" "nop;" "mvmva 1, 0, 0, 0, 0")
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

void func_80019E90(const u8 *vertices, u8 *packet)
{
    /* Keep the vertex and packet cursors live across setup. The remaining
     * bindings place matrix and projection addresses in the retail registers. */
    register const u8 *input REG("$16") = vertices;
    register u8 *output REG("$17") = packet;
    volatile u16 *matrix = (volatile u16 *)0x1F800104;
    u16 m00, m01, m02;
    u16 m10, m11, m12;
    u16 m20, m21, m22;
    u32 x, y, z;
    register void *gteAddress REG("$15");
    register const u8 *vertex1 REG("$3"), *vertex2;
    register u8 *screen0 REG("$4"), *screen1 REG("$3"), *screen2;

    func_800B2178((void *)0x1F800124, (void *)0x1F800104);

    /* The original snapshots all nine coefficients before writing them back. */
    m00 = *matrix;
    m01 = scratch106;
    m02 = scratch108;
    m10 = scratch10A;
    m11 = scratch10C;
    m12 = scratch10E;
    m20 = scratch110;
    m21 = scratch112;
    m22 = scratch114;
    x = scratch13C;
    y = scratch140;
    z = scratch144;
    /* Keep the first GTE address setup after the scratchpad snapshot. */
    __asm__ volatile("" : : : "$15");
    gteAddress = (void *)0x1F8001A8;
    *matrix = m00;
    scratch106 = m01;
    scratch108 = m02;
    scratch10A = m10;
    scratch10C = m11;
    scratch10E = m12;
    scratch110 = m20;
    scratch112 = m21;
    scratch114 = m22;
    scratch118 = x;
    scratch11C = y;
    scratch120 = z;
    gte_SetRotMatrix(gteAddress);

    gteAddress = (void *)0x1F800104;
    gte_ldclmv(gteAddress);
    gte_rtir();
    gte_stclmv(gteAddress);
    gteAddress = (void *)0x1F800106;
    gte_ldclmv(gteAddress);
    gte_rtir();
    gte_stclmv(gteAddress);
    gteAddress = (void *)0x1F800108;
    gte_ldclmv(gteAddress);
    gte_rtir();
    gte_stclmv(gteAddress);

    gteAddress = (void *)0x1F8001A8;
    gte_SetTransMatrix(gteAddress);
    gteAddress = (void *)0x1F800118;
    gte_ldlv0(gteAddress);
    gte_rt();
    gte_stlvnl(gteAddress);
    gteAddress = (void *)0x1F800104;
    gte_SetTransMatrix(gteAddress);
    gte_SetRotMatrix(gteAddress);

    vertex1 = input + 8;
    vertex2 = input + 16;
    gte_ldv3(input, vertex1, vertex2);
    gte_rtpt();
    screen0 = output + 8;
    screen1 = output + 16;
    screen2 = output + 24;
    gte_stsxy3(screen0, screen1, screen2);
    input += 24;
    gte_ldv0(input);
    gte_rtps();
    output += 32;
    gte_stsxy(output);
}
