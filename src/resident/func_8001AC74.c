#include "common.h"
/* Old PsyQ matching uses the PS1's low-five-bit hardware shift count.
   Out-of-range raw counts are not portable C; the masked reference is the
   default elsewhere and can be forced with WE3_PORTABLE_SHIFTS. */
#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && \
    (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
#define WE3_SHIFT_COUNT32(n) (n)
#else
#define WE3_SHIFT_COUNT32(n) ((u32)(n)&31U)
#endif


extern u8 D_800E8208[];
extern u8 D_800F3468[];
extern u8 D_800F3560[];
extern void *func_800B2178(void *, void *);
extern void *func_800B1348(void *, void *);
extern void *func_800B1318(void *, void *);

/* Scalar views of observed scratch storage, not a complete historical layout. */
extern s16 scratch2B8 __asm__("0x1F8002B8");
extern s16 scratch2BA __asm__("0x1F8002BA");
extern s32 scratch13C __asm__("0x1F80013C");
extern s32 scratch140 __asm__("0x1F800140");
extern s32 scratch144 __asm__("0x1F800144");
extern u16 scratch124 __asm__("0x1F800124");
extern u16 scratch126 __asm__("0x1F800126");
extern u16 scratch128 __asm__("0x1F800128");
extern u32 scratch14C __asm__("0x1F80014C");
extern u32 scratch150 __asm__("0x1F800150");
extern u32 scratch154 __asm__("0x1F800154");
extern u8 scratch0F6 __asm__("0x1F8000F6");
extern volatile u8 scratch29D __asm__("0x1F80029D");

/* These instruction sequences match conventional PsyQ GTE intrinsic shapes.
 * C has no operators for coprocessor 2, so narrow inline assembly is retained
 * for the hardware operations around otherwise ordinary C data flow. */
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

void func_8001AC74(void)
{
    /* The scratch, packet and depth pointers are initialized before use.
       Their qualifiers preserve GCC2's declaration slots after register binding.
       Those slots have no runtime accesses; historical SDK locals are unknown. */
    register u32 *volatile scratch __asm__("$16")=(u32 *)0x1F800000;
    s32 x=scratch2B8;
    u32 *entry;
    register u32 tag __asm__("$4");
    register u32 pointerBits __asm__("$2");
    register u8 *volatile packetBase __asm__("$8");
    register u8 *packetBank __asm__("$4");
    register s32 *volatile depth __asm__("$7");

    if(x==0x7FFF) return;
    scratch13C=x;
    scratch124=0;
    scratch126=0;
    scratch128=0;
    scratch140=0;
    scratch14C=0x1C92;
    scratch150=0x1C92;
    scratch154=0x1C92;
    scratch144=scratch2BA;
    func_800B2178((void *)0x1F800124,(void *)0x1F800104);
    func_800B1348((void *)0x1F800104,(void *)0x1F80014C);
    func_800B1318((void *)0x1F800104,(void *)0x1F80013C);

    packetBank=D_800E8208;
    gte_CompMatrixScratch((u8 *)0x1F8001A8,(u8 *)0x1F800104,(u8 *)0x1F800104,(u8 *)0x1F800000);
    gte_SetRotMatrix((u8 *)0x1F800104);
    gte_SetTransMatrix((u8 *)0x1F800104);
    {
        register s32 bankOffset __asm__("$2")=*(u8 *)0x1F80029D*0x3AC0;
        packetBase=packetBank+bankOffset;
    }
    gte_ldv3((void *)0x1F800268,(void *)0x1F800270,(void *)0x1F800278);
    gte_rtpt();
    gte_stsxy3(packetBase+0x30,packetBase+0x38,packetBase+0x40);
    gte_ldv0((void *)0x1F800280);
    gte_rtps();
    gte_stsxy(packetBase+0x48);
    depth=(s32 *)0x1F8000EC;
    gte_stszotz(depth);

    if(scratch0F6) {
        u32 addressMask=0xFFFFFFU;
        register u32 tagMask __asm__("$6")=0xFF000000U;
        {
            u32 offset=(u32)*depth;
            u32 selector;
            tag=*(u32 *)(packetBase+0x28);
            selector=scratch29D;
            offset=(u32)((s32)offset>>2)<<2;
            selector<<=14;
            offset+=selector;
            tag=(tag&tagMask)|(*(u32 *)(D_800F3468+offset)&addressMask);
            *(u32 *)(packetBase+0x28)=tag;
        }
        {
            register u8 *tableBase __asm__("$4")=D_800F3468;
            u32 offset=(u32)*depth;
            register u32 selector __asm__("$2")=scratch29D;
            offset=(u32)((s32)offset>>2)<<2;
            selector<<=14;
            offset+=selector;
            entry=(u32 *)(tableBase+offset);
        }
        pointerBits=(u32)(packetBase+0x28)&addressMask;
        tag=*entry&tagMask;
    } else {
        if(*depth<=0) return;
        {
            u32 addressMask=0xFFFFFFU;
            u32 shiftBase=4U;
            register u32 tagMask __asm__("$7")=0xFF000000U;
            {
                u32 shifted;
                register u32 offset __asm__("$2");
                tag=*(u32 *)(packetBase+0x28);
                shifted=*scratch;
                offset=scratch29D;
                shifted=shiftBase<<WE3_SHIFT_COUNT32(shifted);
                offset<<=14;
                offset+=shifted;
                tag=(tag&tagMask)|(*(u32 *)(D_800F3560+offset)&addressMask);
                *(u32 *)(packetBase+0x28)=tag;
            }
            {
                register u8 *tableBase __asm__("$4")=D_800F3560;
                u32 count=*scratch;
                u32 selector=scratch29D;
                shiftBase=shiftBase<<WE3_SHIFT_COUNT32(count);
                selector<<=14;
                selector+=shiftBase;
                entry=(u32 *)(tableBase+selector);
            }
            pointerBits=(u32)(packetBase+0x28)&addressMask;
            tag=*entry&tagMask;
        }
    }
    tag=tag|pointerBits;
    *entry=tag;
}
