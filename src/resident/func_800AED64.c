#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect display, screen;
    u8 interlace, rgb24, mode, pad;
} DisplayEnv;

/* Existing global declaration view; only offset 0x10 is called here. */
typedef struct {
    u32 words[14];
    u32 (*callback)(u32, u32, u32, u32);
} CallbackView800AF1CC;
extern CallbackView800AF1CC *D_800CEABC;

typedef struct {
    u32 words[4];
    void (*command)(u32);
} CommandView;

extern s32 (*D_800CEAC0)(const char *, ...);
extern char D_80014FF0[];
extern u8 D_800CEAC6, D_800CEAC7, D_800CEB30[];
extern u32 D_800CEB40;
extern s32 func_800BB22C(void);
extern void *func_800B1118(void *, const void *, u32);

/* gcc281 -quiet -O2 -G0 -mno-split-addresses; natural 40-byte frame.
 * Empty inputs retain actual unsigned cache loads for signed-half comparisons.
 * Operand-free empty asm are compiler control-flow/scheduling fences only, not
 * memory barriers or hardware volatility. Cache addresses are native views of
 * the copied 20 bytes, not separate allocated objects. */
DisplayEnv *func_800AED64(DisplayEnv *input)
{
    DisplayEnv *env = input;
    s32 vertical_start;
    s32 vertical_end;
    u32 command;
    Rect *cached;
    u8 *base;

    command = 0x08000000;
    {
        base = &D_800CEAC6;
        if (*base >= 2) {
            D_800CEAC0(D_80014FF0, env);
        }
        do {
            u32 prefix = 0x05000000;
            register u32 upper __asm__("v1") = (u16)env->display.y;
            register u32 lower __asm__("a0") = (u16)env->display.x;
            register CommandView *table __asm__("a1") = (CommandView *)D_800CEABC;

            upper = (upper & 0x3FF) << 10;
            lower = (lower & 0x3FF) | prefix;
            table->command(upper | lower);
        } while (0);
        cached = (Rect *)(base + 0x72);
    }
    if (({
            u32 raw = (u16)((Rect *)(base + 0x72))->x;
            s32 other = env->screen.x;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            u32 raw = (u16)cached->y;
            s32 other = env->screen.y;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            u32 raw = (u16)cached->w;
            s32 other = env->screen.w;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            u32 raw = (u16)cached->h;
            s32 other = env->screen.h;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        })) {
        s32 horizontal_start;
        s32 horizontal_end;
        s32 screen_y;
        register s32 clamped __asm__("a1");
        s32 vstart;
        register s32 vend __asm__("v1");

        {
            u32 mode = func_800BB22C();
            s32 screen_x = env->screen.x;
            s32 product;

            env->mode = mode;
            mode = (u8)mode;
            product = screen_x * 10;
            horizontal_start = product + 0x260;
            screen_y = env->screen.y;
            if (mode) {
                vertical_start = screen_y + 0x13;
            } else {
                vertical_start = screen_y + 0x10;
            }
        }
        if (env->screen.w) {
            horizontal_end = horizontal_start + env->screen.w * 10;
        } else {
            horizontal_end = horizontal_start + 0xA00;
        }
        vertical_end = vertical_start + env->screen.h;
        if (!env->screen.h) {
            vertical_end = vertical_start + 0xF0;
        }
        if (horizontal_start < 0x1F4) {
            clamped = 0x1F4;
        } else if (horizontal_start < 0xCDB) {
            clamped = horizontal_start;
        } else {
            clamped = 0xCDA;
        }
        horizontal_start = clamped;
        clamped = horizontal_start + 0x50;
        if (horizontal_end >= clamped) {
            clamped = 0xCDA;
            if (horizontal_end < 0xCDB) {
                clamped = horizontal_end;
            }
        }
        horizontal_end = clamped;
        if (vertical_start >= 0x10) {
            if (env->mode) {
                if (vertical_start < 0x137) {
                    vstart = vertical_start;
                    __asm__("");
                    goto start_done;
                }
            } else if (vertical_start < 0x101) {
                vstart = vertical_start;
                goto start_done;
            }
            vstart = env->mode ? 0x136 : 0x100;
        } else {
            vstart = 0x10;
        }
start_done:
        vertical_start = vstart;
        {
            register s32 lower_bound __asm__("a1") = vertical_start + 2;

            {
                register s32 below __asm__("v0") = vertical_end < lower_bound;

                vend = lower_bound;
                if (!below) {
                    if (env->mode) {
                        if (vertical_end < 0x139) {
                            vend = vertical_end;
                            __asm__("");
                            goto end_done;
                        }
                    } else if (vertical_end < 0x103) {
                        vend = vertical_end;
                        goto end_done;
                    }
                    vend = env->mode ? 0x138 : 0x102;
                }
end_done:
                vertical_end = vend;
            }
        }
        do {
            register u32 upper __asm__("v1") = (horizontal_end & 0xFFF) << 12;
            u32 lower = horizontal_start & 0xFFF;
            u32 prefix = 0x06000000;
            CommandView *table = (CommandView *)D_800CEABC;

            lower |= prefix;
            table->command(upper | lower);
        } while (0);
        do {
            register u32 upper __asm__("v1") = (vertical_end & 0x3FF) << 10;
            u32 lower = vertical_start & 0x3FF;
            u32 prefix = 0x07000000;
            CommandView *table = (CommandView *)D_800CEABC;

            lower |= prefix;
            table->command(upper | lower);
        } while (0);
    }
    cached = (Rect *)&D_800CEB40;
    if (*(u32 *)cached != *(u32 *)&env->interlace || ({
            u32 raw = (u16)((Rect *)((u8 *)cached - 0x10))->x;
            s32 other = env->display.x;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            cached = (Rect *)((u8 *)cached - 0x10);
            0;
        }) || ({
            u32 raw = (u16)cached->y;
            s32 other = env->display.y;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            u32 raw = (u16)cached->w;
            s32 other = env->display.w;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        }) || ({
            u32 raw = (u16)cached->h;
            s32 other = env->display.h;
            __asm__("" : : "r"(raw));
            (s16)raw != other;
        })) {
        s32 width;
        s32 too_short;

        env->mode = func_800BB22C();
        if (env->mode == 1) command |= 8;
        if (env->rgb24) command |= 0x10;
        if (env->interlace) command |= 0x20;
        if (D_800CEAC7) command |= 0x80;
        width = env->display.w;
        if (width >= 0x119) {
            if (width < 0x161) command |= 1;
            else if (width < 0x191) command |= 0x40;
            else if (width < 0x231) command |= 2;
            else command |= 3;
        }
        {
            u32 mode = env->mode;
            s32 height = env->display.h;

            too_short = mode ? height < 0x121 : height < 0x101;
        }
        if (!too_short) command |= 0x24;
        ((CommandView *)D_800CEABC)->command(command);
    }
    func_800B1118(D_800CEB30, env, 0x14);
    return env;
}
