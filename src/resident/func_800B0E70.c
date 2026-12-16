#include "common.h"

typedef struct {
    u32 words[6];
    void (*submit)(void *);
} SubmitView;

typedef union {
    struct {
        s16 x, y, width, height;
    } rect;
    u32 words[2];
} MoveRect;

extern SubmitView *D_800CEABC;
extern u32 *D_800CEBA8;
extern volatile u32 *D_800CEB9C;
extern u32 D_800CEBD0, D_800CEBD4;
extern char D_80014F6C[];
extern u32 D_800CEB64[];
extern void func_800AE59C(const char *, const MoveRect *);
extern s32 func_800BA518(s32);
extern s32 func_800B0AB4(void);
extern u32 func_800B10B0(void);
extern s32 func_800BA798(u32, u32 (*)(void));

s32 func_800B0E70(const MoveRect *rect, u32 low, u32 high)
{
    register u32 status __asm__("$2");
    register u32 *packet __asm__("$4");
    register SubmitView *table __asm__("$3");
    register u32 xy __asm__("$5");
    register u32 packed __asm__("$2");
    /* The rectangle logger can call back before timeout state is initialized. */
    func_800AE59C(D_80014F6C, rect);
    D_800CEBD0 = (u32)func_800BA518(-1) + 0xF0;
    D_800CEBD4 = 0;
    status = *(volatile u32 *)D_800CEBA8;
    goto check_status;
retry:
    if (func_800B0AB4())
        return -1;
    status = *(volatile u32 *)D_800CEBA8;
check_status:
    if (status & 0x1000000)
        goto retry;
    if (!(*D_800CEB9C & 0x4000000))
        goto retry;
    func_800BA798(2, func_800B10B0);
    if (rect->rect.width == 0 || rect->rect.height == 0)
        return -1;
    {
        register u32 highPart __asm__("$2") = high << 16;
        register u32 lowPart __asm__("$3") = (u16)low;
        packed = highPart | lowPart;
    }
    xy = rect->words[0];
    table = D_800CEABC;
    packet = D_800CEB64;
    /* D_800CEB64 names the payload, eight bytes into the packet. */
    packet[1] = packed;
    packet[0] = xy;
    packet[2] = rect->words[1];
    table->submit((void *)((u32)packet - 8));
    return 0;
}
