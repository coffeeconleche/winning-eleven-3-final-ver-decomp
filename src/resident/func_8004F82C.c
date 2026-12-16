#include "common.h"

typedef struct {
    s16 limit[10];
} Limits;

extern u8 D_800FF748[];
extern s16 D_800E6C28[];
extern s16 D_800E6C48[];
extern s16 D_800E6C18;
extern Limits D_800C7BC4[];

void func_8004F82C(void)
{
    u8 *base = D_800FF748;
    s32 i = 0;
    s16 *timer_base = D_800E6C48;
    Limits *limits = D_800C7BC4;
    s16 *mode = D_800E6C28;
    u32 offset = 0x410;

    do {
        u8 *entry = base + offset;
        s16 *value = (s16 *)(entry + 0x5DD0);
        s16 *timer;
        s16 next;
        s16 limit;

        if (entry[0x5DC4] != 0) {
            s32 current = *mode;
            /* Keep the shared halfword index in a2 across the switch. */
            register u32 pair __asm__("$6") = i * 2U;
            switch (current) {
            case 0:
                timer = (s16 *)(pair + (u32)timer_base);
                next = *timer - 1;
                *timer = next;
                if (next > 0) break;
                {
                    s32 position = *(u16 *)value;
                    s32 group = D_800E6C18;
                    /* Keep the limit address in the load destination, v0. */
                    register s16 *bound __asm__("$2");
                    position -= 0x40;
                    bound = (s16 *)(pair + ((u32)group * sizeof(Limits) + (u32)limits));
                    __asm__("" : : "r"(bound));
                    *value = next = (s16)position;
                    limit = *bound;
                }
                if (next >= limit) break;
                *value = limit;
                *timer = 0x1C;
                goto advance;
            case 1: {
                /* The second countdown path addresses its halfword through v1. */
                register s16 *countdown __asm__("$3") = (s16 *)(pair + (u32)timer_base);
                __asm__("" : : "r"(countdown));
                next = *countdown - 1;
                *countdown = next;
                if (next > 0) break;
            }
            advance:
                *mode = *mode + 1;
                break;
            case 2:
                next = *value - 0x40;
                *value = next;
                if (next < -0xC0) entry[0x5DC4] = 0;
                break;
            }
        }
        ++mode;
        ++i;
        offset += 0x28;
    } while (i < 10);
}
