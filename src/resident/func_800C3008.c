#include "common.h"

/* Partial guest-memory access views, not recovered original SDK/API types.
 * Request +0x0C is delay; +0x10 is feedback. Inactive masked fields are not read.
 * The parameter page consumed by func_800C34E8 is exactly 68 bytes.
 * Register bindings, initialized empty constraints and qualified alias accesses
 * below are measured GCC 2.8.1 matching aids, not portable interface contracts.
 */
typedef struct { u32 mask; u16 values[32]; } RegisterWriteView;
typedef struct {
    u32 mask;
    u32 mode;
    u16 left, right;
    u32 delay, feedback;
} Request;
typedef struct { s32 mode; u16 left, right; s32 delay, feedback; } State;
extern State D_800D5130;
/* Separate qualified mode access retains the native store/reloads; the ordinary
 * State view retains the separate switch read. Both name the same guest word. */
extern volatile s32 current_mode_global __asm__("D_800D5130");
/* Genuine adjacent words at +0x0C/+0x10, viewed as an array for the zero pair. */
extern s32 delay_feedback_pair[2] __asm__("D_800D5138");
extern u16 D_800D5134[2];
extern s32 D_800D5138, D_800D513C;
extern u32 D_800D5128;
extern u16 *D_800D558C;
extern RegisterWriteView D_800D564C[];
extern s32 func_800C2F78(u32);
extern void func_800C34E8(const RegisterWriteView *);
extern s32 func_800C39E8(u32);
extern void func_800C1C44(u32, u32, u32);

#define MODE current_mode_global
#define COPY_VIEW_MODE(index) do { \
    u8 *src = (u8 *)&D_800D564C[index]; \
    u8 *dst = (u8 *)&view; \
    s32 count = 67; \
    do { *dst++ = *src++; } while (--count != -1); \
} while (0)
#define COPY_VIEW() COPY_VIEW_MODE(MODE)

s32 func_800C3008(Request *arg)
{
    Request *request = arg;
    RegisterWriteView view;
    s32 restore;
    register s32 changed __asm__("s4");
    s32 delay_changed;
    /* Real clear-work-area flag; register pressure naturally spills it at sp+58. */
    s32 clear;
    u32 mask;
    s32 feedback_changed;
    s32 all;
    u32 mode;
    s32 check_result;
    register s32 current_mode __asm__("v1");
    u32 delay;
    u32 feedback;
    register u32 *table __asm__("s1");
    
    restore = 0;
    __asm__("" : "=r"(restore) : "0"(restore));
    changed = 0;
    __asm__("" : "=r"(changed) : "0"(changed));
    delay_changed = 0;
    __asm__("" : "=r"(delay_changed) : "0"(delay_changed));
    clear = 0;

    mask = request->mask;
    feedback_changed = 0;
    all = mask == 0;
    view.mask = 0;
    if (all || (mask & 1)) {
        mode = request->mode;
        if (mode & 0x100) {
            mode &= ~0x100U;

            clear = 1;
        }
        if (mode >= 10) return -1;
        {
            register u32 offset __asm__("v0") = mode * 4;
            register u32 lookup_page __asm__("a0");
            register u32 table_page __asm__("s1");
            s32 result;
            register u32 argument __asm__("a0");

            /* Actual lookup address and the preserved base for subsequent use. */
            lookup_page = 0x800D0000U;
            __asm__("" : "=r"(lookup_page) : "0"(lookup_page));
            lookup_page += offset;

            argument = *(u32 *)(lookup_page + 0x55FC);

            table_page = 0x800D0000U;
            __asm__("" : "=r"(table_page) : "0"(table_page));
            result = func_800C2F78(argument);
            table = (u32 *)(table_page + 0x55FC);

            check_result = result;
        }
        changed = 1;
        if (check_result) return -1;
        {
            u8 *dst = (u8 *)&view;
            s32 count = 67;
            s32 end;
            u8 *src;
            u32 *entry;
            u32 address;
            u32 offset;
            u8 *base;

            current_mode_global = mode;
            current_mode = MODE;

            end = -1;
            entry = (u32 *)((u32)current_mode * 4 + (u32)table);

            offset = (u32)current_mode * 68;
            base = (u8 *)D_800D564C;

            address = *entry;

            src = (u8 *)(offset + (u32)base);

            D_800D5128 = address;
            do { *dst++ = *src++; } while (--count != end);
        }
        switch (D_800D5130.mode) {
        case 7: D_800D5130.feedback = 127; D_800D5130.delay = 127; break;
        case 8: D_800D5130.feedback = 0; D_800D5130.delay = 127; break;
        default: {
            delay_feedback_pair[1] = 0;
            delay_feedback_pair[0] = 0;
            break;
        }
        }
    }
    if ((all || (mask & 8)) && ({ current_mode = D_800D5130.mode; current_mode; }) < 9 && !({ register s32 low __asm__("v0") = current_mode < 7; low; })) {
        delay_changed = 1;
        if (!changed) { COPY_VIEW(); view.mask = 0x0C011C00; }
        delay = request->delay;
        D_800D5138 = delay;
        {
            /* Native 32-bit wrapping precedes signed division by 127. Keep the
             * repeated cached-state expressions, not an invented shared quotient. */
            view.values[10] = (s32)((u32)D_800D5138 << 13) / 127 - view.values[0];
            view.values[11] = (s32)((u32)D_800D5138 << 12) / 127 - view.values[1];
            view.values[12] = view.values[13] + (s32)((u32)D_800D5138 << 12) / 127;
            view.values[16] = view.values[17] + (s32)((u32)D_800D5138 << 12) / 127;
            view.values[26] = view.values[28] + (s32)((u32)D_800D5138 << 12) / 127;
            view.values[27] = view.values[29] + (s32)((u32)D_800D5138 << 12) / 127;
        }
    }
    if ((all || (mask & 16)) && ({ current_mode = D_800D5130.mode;  current_mode; }) < 9 && !({ register s32 low __asm__("v0") = current_mode < 7;  low; })) {
        feedback_changed = 1;
        if (!changed) {
            if (!delay_changed) { COPY_VIEW(); view.mask = 0x80; }
            else view.mask |= 0x80;
        }
        feedback = request->feedback;
        D_800D513C = feedback;
        view.values[7] = (s32)((u32)D_800D513C * 0x8100U) / 127;
    }
    if (changed) {
        {
            u32 control = D_800D558C[0xD5] >> 7;

            restore = control & 1;
        }
        if (restore) D_800D558C[0xD5] = ((volatile u16 *)D_800D558C)[0xD5] & 0xFF7F;
        goto clear_volumes;
    } else {
        if (all || (mask & 2)) {
            D_800D558C[0xC2] = request->left;
            D_800D5134[0] = request->left;
        }
        if (all || (mask & 4)) {
            D_800D558C[0xC3] = request->right;
            {
                /* Consume the real reread before forming its global destination. */
                u32 right = request->right;
                register u32 page __asm__("$1");
                __asm__("" : : "r"(right));
                page = 0x800D0000U;
                __asm__("" : : "r"(page));
                *(u16 *)(page + 0x5136) = right;
            }
        }
    }
    goto apply;
clear_volumes:
    D_800D558C[0xC2] = 0;
    D_800D558C[0xC3] = 0;
    D_800D5134[0] = 0;
    D_800D5134[1] = 0;
apply:
    if (changed || delay_changed || feedback_changed) func_800C34E8(&view);
    if (clear) func_800C39E8(D_800D5130.mode);
    if (changed) {
        func_800C1C44(0xD1, D_800D5128, 0);
        if (restore) D_800D558C[0xD5] = D_800D558C[0xD5] | 0x80;
    }
    return 0;
}


