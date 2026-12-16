#include "common.h"

#ifdef __mips__
#define REG(name) __asm__(name)
#else
#define REG(name)
#endif
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))

extern s16 D_8010CD54;
extern volatile u32 D_8010CD50;
extern u16 D_800E7800[], D_800E789C[];
typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect display, screen;
    u8 interlace, rgb24, mode, pad;
} DisplayEnv;

extern DisplayEnv D_800F0FD8;
extern DisplayEnv *func_800AED64(DisplayEnv *);
extern s32 func_800AE49C(s32);
extern void func_800B47C8(void), func_800B4698(void);

void func_800B48A8(void)
{
    register unsigned long tableOffset REG("v0") = (unsigned long)(long)D_8010CD54;
    register u32 x REG("v1");
    register u32 y REG("v0");
    register DisplayEnv *display REG("a0");
    register u32 count REG("v0");
    register u32 next REG("v1");
    register s32 selection REG("v0");

    tableOffset *= sizeof(u16);
    x = *(u16 *)((unsigned long)D_800E7800 + tableOffset);
#ifdef __mips__
    /* Keep display address setup after the first table read. */
    __asm__ volatile("" : : "r"(x) : "a0");
#endif
    display = &D_800F0FD8;
    KEEP(display);
    display->display.x = (s16)x;
    y = *(u16 *)((unsigned long)D_800E789C + tableOffset);
    display->display.y = (s16)y;
    func_800AED64(display);
    func_800AE49C(1);

    /* Publish the increment, then replace a wrapped zero with one. */
    count = D_8010CD50;
    count += 1;
    KEEP(count);
    next = count;
    D_8010CD50 = next;
    if (next == 0)
        next = 1;
    /* Read the selector after the callbacks and before the final count store. */
    selection = D_8010CD54;
    D_8010CD50 = next;
    D_8010CD54 = (selection == 0);
    func_800B47C8();
    func_800B4698();
}
