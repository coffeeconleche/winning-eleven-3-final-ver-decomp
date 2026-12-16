#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#else
#define MATCHING_PS1 0
#define REG(name)
#endif

extern u32 D_800E81D8;
typedef struct {
    u32 word __attribute__((packed));
} PackedWord;

extern PackedWord D_800E71F8;
extern s32 D_800E71FC;
extern s32 func_800B7598(const u8 *time);
extern void func_800B7494(s32 position, u8 *time);

s32 func_800B9764(u8 *output)
{
    register u8 *dest REG("$16") = output;
    if (D_800E81D8)
        return -1;
    func_800B7494((s32)((u32)func_800B7598((const u8 *)&D_800E71F8) + 1U), dest);
    return D_800E71FC;
}
