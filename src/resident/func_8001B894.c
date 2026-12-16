#include "common.h"
/* These GTE transfers and commands follow the resident SDK-style macros. */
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
#define gte_CompMatrixScratch(r0, r1, r2, scratch) do {                    \
    gte_SetRotMatrix(r0);                                                   \
    gte_ldclmv(r1); gte_rtir(); gte_stclmv(r2);                            \
    gte_ldclmv((scratch) + 0x106); gte_rtir();                              \
    gte_stclmv((scratch) + 0x106);                                          \
    gte_ldclmv((scratch) + 0x108); gte_rtir();                              \
    gte_stclmv((scratch) + 0x108);                                          \
    gte_SetTransMatrix(r0);                                                 \
    gte_ldlv0((scratch) + 0x118); gte_rt();                                \
    gte_stlvnl((scratch) + 0x118);                                          \
} while (0)


extern u8 D_800E6C10;
extern u32 func_8009F348(void);
extern s32 func_8001E694(u32, s32), func_8001E5A4(u32, s32);
extern u32 func_800B1128(u32);
extern void *func_800B2178(void *, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B1318(void *, void *);

s32 func_8001B894(void)
{
    /* The empty constraints below retain initialized operands and scratchpad
       access order for the matching compiler; they emit no instructions. */
    register u8 *scratch __asm__("$17") = (u8 *)0x1F800000;
    register s32 mode __asm__("$2");
    register s32 first __asm__("$2");
    register s32 loadedDepth __asm__("$2");
    register s32 divided __asm__("$2");
    u32 phase;
    register u32 selector __asm__("$3");
    register void *target __asm__("$2");
    register u32 x __asm__("$4");
    register u32 worldX __asm__("$3");
    register u32 matrixX __asm__("$6");
    register u32 matrixY __asm__("$3");
    register u32 matrixZ __asm__("$2");
    register u8 *angles __asm__("$4");
    register u8 *matrix __asm__("$16");
    register u8 *matrixArg __asm__("$5");
    register u32 z __asm__("$3");
    register u32 worldZ __asm__("$2");
    s32 second;
    u32 dx, dz, distance;
    register u32 dzSquare __asm__("$3");
    register u32 dxSquare __asm__("$4");
    s32 depth, quotient;
    static void *const targets[15] = {
        &&refresh, &&special, &&refresh, &&refresh, &&refresh,
        &&refresh, &&refresh, &&refresh, &&refresh, &&refresh,
        &&refresh, &&refresh, &&refresh, &&refresh, &&refresh
    };
    /* All byte values have the same nonnegative signed-word representation. */
    mode = *(volatile u8 *)(scratch + 0x29C);
    if (mode < 0) goto dispatch;
    if (mode < 5) goto refresh;
dispatch:
    __asm__("" : "=r"(scratch) : "0"(scratch));
    mode = scratch[0x29A];
    __asm__("" : "=r"(mode) : "0"(mode));
    selector = (u8)mode;
    __asm__("" : "=r"(selector) : "0"(selector));
    if (selector >= 15) goto refresh;
    target = targets[selector];
    __asm__("" : "=r"(target) : "0"(target), "r"(selector));
    goto *target;
special:
    if (*(s32 *)(scratch + 0x290) % 10 == 0) goto refresh;
    goto afterRefresh;
refresh:
    D_800E6C10 = func_8009F348();
afterRefresh:
    first = func_8001E694(D_800E6C10, -32767);
    phase = D_800E6C10;
    *(u16 *)(scratch + 0xF8) = first;
    second = func_8001E5A4(phase, -32767);
    x = *(u16 *)(scratch + 0xF8);
    worldX = *(u32 *)(scratch + 0x1F0);
    __asm__("" : "=r"(x), "=r"(worldX) : "0"(x), "1"(worldX));
    dx = worldX - (u32)(s32)(s16)x;
    dxSquare = dx * dx;
    *(volatile u16 *)(scratch + 0xFC) = second;
    z = *(volatile u16 *)(scratch + 0xFC);
    worldZ = *(u32 *)(scratch + 0x1F8);
    dz = worldZ - (u32)(s32)(s16)z;
    dzSquare = dz * dz;
    *(u16 *)(scratch + 0xFA) = *(u16 *)(scratch + 0x0E);
    distance = func_800B1128(dxSquare + dzSquare);
    if (distance < 0x1000) *(u16 *)(scratch + 0xFA) += (0x1000 - distance) >> 4;
    angles = (u8 *)((u32)scratch | 0x124);
    matrix = scratch + 0x104;
    matrixX = *(u16 *)(scratch + 0xF8);
    matrixY = *(u16 *)(scratch + 0xFA);
    __asm__ volatile("" : "=r"(matrixX), "=r"(matrixY) : "0"(matrixX), "1"(matrixY) : "memory");
    *(u32 *)(scratch + 0x14C) = 0x1000;
    *(u32 *)(scratch + 0x150) = 0x1000;
    *(u32 *)(scratch + 0x154) = 0x1000;
    __asm__ volatile("" : : : "memory");
    matrixZ = *(u16 *)(scratch + 0xFC);
    matrixArg = matrix;
    *(u16 *)(scratch + 0x124) = 0;
    *(u16 *)(scratch + 0x126) = 0;
    *(u16 *)(scratch + 0x128) = 0;
    __asm__ volatile("" : "=r"(matrixX), "=r"(matrixY), "=r"(matrixZ)
        : "0"(matrixX), "1"(matrixY), "2"(matrixZ) : "memory");
    *(u32 *)(scratch + 0x13C) = (s16)matrixX;
    *(u32 *)(scratch + 0x140) = (s16)matrixY;
    *(u32 *)(scratch + 0x144) = (s16)matrixZ;
    func_800B2178(angles, matrixArg);
    func_800B1348(matrix, (void *)((u32)scratch | 0x14C));
    func_800B1318(matrix, (void *)((u32)scratch | 0x13C));
    gte_CompMatrixScratch(scratch + 0x1A8, matrix, matrix, scratch);
    loadedDepth = *(s32 *)(scratch + 0x120);
    __asm__("" : "=r"(loadedDepth) : "0"(loadedDepth));
    depth = loadedDepth;
    if (depth <= 512) depth = 512;
    divided = (s32)(*(u32 *)(scratch + 0x11C) * *(u32 *)(scratch + 0x32C)) / depth;
    quotient = divided;
    __asm__("" : "=r"(divided), "=r"(quotient) : "0"(divided), "1"(quotient));
    if ((s16)divided >= 160) quotient = 160;
    if ((s16)quotient < -287) quotient = -288;
    return (s16)quotient;
}
