#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && __GNUC__ == 2
#define CLASSIFIER_PSYQ 1
#define CLASSIFIER_REGISTER(name) __asm__(name)
extern u8 scratch2FC __asm__("0x1F8002FC");
extern u8 scratch29A __asm__("0x1F80029A");
extern u8 scratch240 __asm__("0x1F800240");
extern u8 scratch241 __asm__("0x1F800241");
extern u8 scratch2E2 __asm__("0x1F8002E2");
extern s32 scratchWord __asm__("0x1F800290");
extern u8 scratch31F[] __asm__("0x1F80031F");
#else
#define CLASSIFIER_PSYQ 0
#define CLASSIFIER_REGISTER(name)
#define scratch2FC (*(u8 *)0x1F8002FC)
#define scratch29A (*(u8 *)0x1F80029A)
#define scratch240 (*(u8 *)0x1F800240)
#define scratch241 (*(u8 *)0x1F800241)
#define scratch2E2 (*(u8 *)0x1F8002E2)
#define scratchWord (*(s32 *)0x1F800290)
#define scratch31F ((u8 *)0x1F80031F)
#endif

/* The caller uses the result as a classifier from 0 through 5. */
s32 func_800228BC(u8 *arg0)
{
    u8 *record = arg0;
    u32 key = record[0x38D];
    register u8 *scratch CLASSIFIER_REGISTER("$5") = (u8 *)0x1F800000;

    if (key == 1 || key == 12) {
        return 0;
    } else if (record[0x39A] != 1 && scratch2FC == 0 &&
        scratch29A == 1) {
        if (key == scratch240) {
            return 1;
        } else if (key == scratch241) {
            if (scratch2E2 == 3) {
                return 3;
            } else {
                return 2;
            }
        } else if ((u8)(key % 22U) == scratchWord % 22) {
            return 4;
        } else {
            register u32 compared CLASSIFIER_REGISTER("$2") =
                scratch31F[record[0x399] * 2];
#if CLASSIFIER_PSYQ
            /* Both paths return with v0 set in a delay slot. The a1 output
             * ends the scratch base's live range on this path because the
             * compiler models the opaque block as falling through. */
            __asm__ volatile(
                ".set\tnoreorder\n"
                "beq %2,%0,.Lfunc_800228BC_return\n"
                "addiu %0,$0,4\n"
                "j .Lfunc_800228BC_return\n"
                "addiu %0,$0,5\n"
                ".set\treorder"
                : "=r"(compared), "=r"(scratch) : "r"(key), "0"(compared));
#else
            return key == compared ? 4 : 5;
#endif
        }
    }
    {
        u32 selected = record[0x38D];
        u8 *entries = scratch + record[0x399] * 2;

        if (selected == entries[0x31E]) {
            return 4;
        } else {
            register u32 second CLASSIFIER_REGISTER("$2") = entries[0x31F];
#if CLASSIFIER_PSYQ
            /* On a match, return 4 through the shared epilogue. */
            __asm__ volatile(
                ".set\tnoreorder\n"
                "beq %1,%0,.Lfunc_800228BC_return\n"
                "addiu %0,$0,4\n"
                ".set\treorder"
                : "=r"(second) : "r"(selected), "0"(second));
#else
            if (selected == second)
                return 4;
#endif
            if ((u8)(selected % 22U) == *(s32 *)(scratch + 0x290) % 22)
#if CLASSIFIER_PSYQ
                return ({
                    register s32 result __asm__("$2") = 4;
                    /* Keep the assignment in the ABI return register. */
                    __asm__ volatile("" : : "r"(result));
                    result;
                });
#else
                return 4;
#endif
            return 5;
        }
    }
}

#if CLASSIFIER_PSYQ
/* The compiler's two-word leaf epilogue is shared by the scoped branches. */
__asm__(".set .Lfunc_800228BC_return, . - 8");
#endif
