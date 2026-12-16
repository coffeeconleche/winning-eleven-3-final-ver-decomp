#include "common.h"

typedef struct {
    u32 mask;
    u32 mode;
    u16 left, right;
    u32 delay, feedback;
} Request;

extern Request D_800E81B8;
extern s32 func_800C2E28(s32);
extern s32 func_800C3008(Request *);

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#else
#define MATCHING_PS1 0
#define REG(name)
#endif

s32 func_800BDD88(u32 mode)
{
    register u32 reverse REG("$5") = 0;
    register u32 magnitude REG("$3") = mode;
    register u32 test REG("$2") = mode << 16;
    register s32 result REG("$16");
    register Request *request REG("$4");

    /* The mode and its sign come from the incoming low halfword. */
    if ((s32)test < 0) {
        reverse = 1;
        magnitude = 0U - mode;
    }
    if ((u16)magnitude >= 10U)
        goto invalid;
    request = &D_800E81B8;
    request->mask = 1;
    if (reverse) {
        test = (magnitude | 0x100U) << 16;
    } else {
        test = magnitude << 16;
    }
    request->mode = (s32)test >> 16;
    test = magnitude << 16;
    result = (s32)test >> 16;
    if (!result) {
#if MATCHING_PS1
        __asm__ __volatile__("" : "=r"(result) : "0"(result));
#endif
        func_800C2E28(0);
    }
    func_800C3008(&D_800E81B8);
    return result;
invalid:
#if MATCHING_PS1
    /* Keep the invalid branch on its separate retail return path. */
    __asm__ __volatile__("");
#endif
    return -1;
}
