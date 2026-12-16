#include "common.h"

extern s32 func_800BA518(s32);
extern void func_800B8D80(char *);
extern s32 func_800AD698(char *, ...);
extern void func_800B8550(void);

extern char D_800152D8[], D_800153D0[];
extern char *D_800D3974[], *D_800D39F4[];
extern u8 D_800D3C2C[];
extern volatile u32 *D_800D3C58;
extern s32 D_800E71E0;
extern u32 D_800E71E4;

/* Keep the initialized value in its measured register. */
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define MESSAGE(low) ({ \
    register u32 page __asm__("$4") = 0x80010000U; \
    KEEP(page); \
    (char *)(page + (low)); \
})

s32 func_800B8940(s32 poll_mode)
{
    s32 poll = poll_mode;
    s32 limit;
    /* The diagnostic tables remain live across both timer reads. */
    register char **commands __asm__("$19");
    register u8 *state __asm__("$17");
    register char **events __asm__("$16");
    s32 status;
    u32 start;

    start = func_800BA518(-1);
    limit = 0x3C0000;
    commands = D_800D3974;
    state = D_800D3C2C;
    events = D_800D39F4;

    /* These three adjacent alarm words use absolute-address stores. */
    (*(s32 *)0x800E71E0U) = (s32)(start + 0x3C0U);
    (*(u32 *)0x800E71E4U) = 0;
    (*(char **)0x800E71E8U) = D_800153D0;

retry:
    {
        s32 now = func_800BA518(-1);
        register u32 count __asm__("$2");
        s32 previous;
        register u32 alarm_page __asm__("$1");
        s32 timed_out;

        /* The deadline path skips the counter increment. */
        if (D_800E71E0 < now) goto timeout;
        count = D_800E71E4;
        previous = (s32)count;
        count++;
        timed_out = previous > limit;
        /* Place the counter store in the comparison branch's delay slot. */
        __asm__("" : "=r"(timed_out) : "0"(timed_out), "r"(count) : "$1");
        alarm_page = 0x800E0000U;
        KEEP(alarm_page);
        *(u32 *)(alarm_page + 0x71E4U) = count;
        if (timed_out) {
        timeout:
            func_800B8D80(MESSAGE(0x52C8U));
            {
                register u32 first __asm__("$4") = state[0];
                u32 second = state[1];
                register char *context __asm__("$5");
                char *event_b;
                u32 command;
                char **command_arg;
                register u32 second_address __asm__("$2");
                char **first_address;

                /* Snapshot the two status bytes and message context after the callback. */
                context = *(char **)0x800E71E8U;
                __asm__("" : "=r"(first), "=r"(second)
                           : "0"(first), "1"(second), "r"(context));
                second_address = second * 4U + (u32)events;
                KEEP(second_address);
                first *= 4U;
                event_b = *(char **)second_address;

                {
                    register u32 command_page __asm__("$2") = 0x800D0000U;
                    __asm__("" : "=r"(command_page), "=r"(first)
                               : "0"(command_page), "1"(first));
                    command = *(u8 *)(command_page + 0x396DU);
                }
                first_address = (char **)(first + (u32)events);
                command_arg = (char **)(command * 4U + (u32)commands);
                /* Keep the first event address in a0 until a3 is loaded. */
                __asm__("" : : "r"(first_address) : "$7");
                func_800AD698(D_800152D8, context,
                    *(char *volatile *)command_arg, *(char *volatile *)first_address, event_b);
            }
            func_800B8550();
            status = -1;
        } else {
            /* Materialize zero in v0 without reusing the comparison in v1. */
            __asm__("" : : : "$3");
            status = 0;
        }
    }

    if (status != 0) return -1;
    if ((*D_800D3C58 & 0x01000000U) == 0) return 0;
    if (!poll) goto retry;
    return 1;
}
