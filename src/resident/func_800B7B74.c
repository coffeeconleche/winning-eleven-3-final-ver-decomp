#include "common.h"

extern s32 func_800BA518(s32);
extern void func_800B8D80(char *);
extern s32 func_800AD698(char *, ...);
extern void func_800B8550(void);
extern u32 func_800BA88C(void);
extern s32 func_800B7618(void);
extern char D_800152C8[], D_800152D8[], D_80015350[];
extern char *D_800D3974[], *D_800D39F4[];
extern u8 D_800D396D, D_800D3C2C[];
extern volatile u8 *D_800D3C14;
extern void (*D_800D394C)(u32, u8 *);
extern void (*D_800D3950)(u32, u8 *);
extern u8 D_800E71C8[], D_800E71D0[];
extern u32 D_800E71E0, D_800E71E4;
extern char *D_800E71E8;

u32 func_800B7B74(u32 mode, void *output)
{
    u32 start = func_800BA518(-1);
    char **command_names = D_800D3974;
    char **status_names = D_800D39F4;
    u8 *status = D_800D3C2C;
    u8 *second_status = status + 1;
    u32 complete = 2;

    D_800E71E0 = start + 0x3C0U;
    D_800E71E4 = 0;
    D_800E71E8 = D_80015350;

    do {
        s32 now = func_800BA518(-1);
        s32 timeout;
        u32 result;
        u32 count;
        register u32 previous __asm__("$3");

        if ((s32)D_800E71E0 < now)
            goto expired;
        count = D_800E71E4;
        previous = count;
        /* Retain the signed comparison of the pre-increment word. */
        __asm__("" : "=r"(previous) : "0"(previous));
        D_800E71E4 = count + 1U;
        if ((s32)previous > 0x3C0000) {
expired:
            func_800B8D80(D_800152C8);
            {
                u32 first_offset = status[0];
                u32 second_offset = status[1];
                register char *message __asm__("$5") = D_800E71E8;
                register char **second_name __asm__("$2") = (char **)(second_offset * 4 + (u32)status_names);
                register char *fifth __asm__("$3");
                u32 channel;
                char **first_name;
                char **command_name;

                /* The diagnostic uses a1 for the operation name, v0 for
                 * the ready-name address and v1 for the eventual fifth argument.
                 * These empty constraints retain the measured load order. */
                first_offset <<= 2;
                __asm__("" : "=r"(second_name) : "0"(second_name));
                fifth = *second_name;
                __asm__("" : "=r"(fifth) : "0"(fifth));
                channel = D_800D396D;
                first_name = (char **)(first_offset + (u32)status_names);
                command_name = (char **)(channel * 4 + (u32)command_names);
                __asm__("" : "=r"(fifth) : "0"(fifth), "r"(command_name));
                func_800AD698(D_800152D8, message, *command_name, *first_name, fifth);
            }
            func_800B8550();
            timeout = -1;
        } else {
            timeout = 0;
        }
        if (timeout != 0)
            return (u32)-1;

        if (func_800BA88C() != 0) {
            u32 saved = *D_800D3C14 & 3;
            u32 flags;

            while ((flags = func_800B7618()) != 0) {
                /* A ready callback can change the next callback and status. */
                if ((flags & 4) && D_800D3950)
                    D_800D3950(*second_status, D_800E71D0);
                if ((flags & 2) && D_800D394C)
                    D_800D394C(status[0], D_800E71C8);
            }
            *D_800D3C14 = saved;
        }

        {
            u32 raw = status[0];
            /* Retain the explicit byte mask after the native load. */
            __asm__("" : "=r"(raw) : "0"(raw));
            result = (u8)raw;
        }
        if (result == complete || result == 5) {
            u8 *destination;
            u8 *source;
            s32 remaining;

            status[0] = complete;
            /* Keep the status store ahead of the output pointer setup. */
            __asm__ volatile("");
            destination = output;
            source = D_800E71C8;
            if (destination) {
                for (remaining = 7; remaining != -1; --remaining) {
                    u8 value = *source++;
                    *destination++ = value;
                }
            }
            return result;
        }
    } while (mode == 0);
    return 0;
}
