#include "common.h"

#if defined(_PSYQ) && defined(__mips__) && defined(__GNUC__) && (__GNUC__ == 2)
#define MATCHING_PS1 1
#define REG(name) __asm__(name)
#else
#define MATCHING_PS1 0
#define REG(name)
#endif

typedef struct {
    u32 word __attribute__((packed));
} PackedWord;

extern volatile u32 D_8010C1C4;
extern u32 D_8010C1C0;
extern u8 *volatile D_8010CD8C;
extern PackedWord D_800E71F8;
extern s32 D_800E71FC;
extern u32 D_800FF680;
extern void (*D_800EF8AC)(void);

void func_800B96D8(void)
{
    register u32 index REG("$2") = D_8010C1C4;
    register u8 *buffer REG("$3") = D_8010CD8C;
    register u8 *entry REG("$3");
    register PackedWord *time REG("$6");
    register s32 count REG("$2");
    register u32 next REG("$3");
    register void (*callback)(void) REG("$4");

#if MATCHING_PS1
    entry = (u8 *)((u32)buffer + (index << 5));
#else
    entry = buffer + ((u32)index << 5);
#endif
    *(u16 *)entry = 2;
    /* Keep publication of the packed bytes after the slot status write. */
#if MATCHING_PS1
    __asm__ __volatile__("" : : : "memory");
#endif
    time = &D_800E71F8;
    *time = *(PackedWord *)(entry + 0x1C);
    count = *(s32 *)(entry + 8);
    next = D_8010C1C0;
    callback = D_800EF8AC;
    D_800E71FC = count;
    D_8010C1C4 = next;
    /* The callback observes the copied fields and updated index. */
    if (callback)
        callback();
    D_800FF680 = 0;
}
