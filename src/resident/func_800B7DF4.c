#include "types.h"

extern s32 func_800BA518(s32);
extern void func_800B8D80(const char *, ...);
extern void func_800AD698(const char *, ...);
extern void func_800B8550(void);
extern u32 func_800BA88C(void);
extern u32 func_800B7618(void);
extern char D_800152C8[], D_800152D8[], D_80015358[];
extern char *D_800D3974[], *D_800D39F4[];
extern u8 D_800D396D, D_800D3C2C[];
extern u8 *D_800D3C14;
extern void (*D_800D394C)(u32, u8 *);
extern void (*D_800D3950)(u32, u8 *);
extern u8 D_800E71C8[], D_800E71D0[], D_800E71D8[];
extern u32 D_800E71E0, D_800E71E4;
extern char *D_800E71E8;

s32 func_800B7DF4(u32 mode, u8 *buffer)
{
    u32 flags, saved;
    register u32 rawResult __asm__("$2");
    register u32 result __asm__("$6");
    register char **thirdptr;
    s32 i;
    register u32 idx0 __asm__("$4");
    register u32 idx1;
    register u32 channel;
    char **ptr0;
    register char **ptr1 __asm__("$2");
    register char *fifth;
    register char *message __asm__("$5");
    register u8 *source;
    register u8 *destination __asm__("$5");
    register u32 count;
    register u32 previous __asm__("$3");
    register s32 timeoutResult;
    u32 start = func_800BA518(-1);
    register u32 savedMode __asm__("$23") = mode;
    register u8 *outBuffer __asm__("$19") = buffer;
    register u8 *status;
    register u8 *status1;
    register u8 *status2;
    register char **names2;
    char **names1;
    names1 = D_800D3974;
    names2 = D_800D39F4;
    status = D_800D3C2C;
    status1 = status + 1;
    status2 = status + 2;
    D_800E71E0 = start + 0x3C0U;
    D_800E71E4 = 0;
    D_800E71E8 = D_80015358;
    do {
        if ((s32)D_800E71E0 < func_800BA518(-1)) goto timeout;
        count = D_800E71E4;
        previous = count;
        /* Preserve the pre-increment value for the signed timeout test. */
        __asm__("" : "=r"(previous) : "0"(previous));
        D_800E71E4 = count + 1U;
        if ((s32)previous > 0x3C0000) {
timeout:
            func_800B8D80(D_800152C8);
            idx0 = *(u8 *)(status + 0);
            idx1 = *(u8 *)(status + 1);
            message = D_800E71E8;
            ptr1 = (char **)(idx1 * 4 + (u32)names2);
            idx0 <<= 2;
            /* Keep both initialized table indices available for the diagnostic. */
            __asm__("" : : "r"(ptr1), "r"(idx0));
            fifth = *ptr1;
            __asm__("" : "=r"(fifth) : "0"(fifth));
            channel = D_800D396D;
            ptr0 = (char **)(idx0 + (u32)names2);
            thirdptr = (char **)(channel * 4 + (u32)names1);
            /* Keep the fifth value live until the third table pointer is ready. */
            __asm__("" : "=r"(fifth) : "0"(fifth), "r"(thirdptr));
            func_800AD698(D_800152D8, message, *thirdptr, *ptr0, fifth);
            func_800B8550();
            timeoutResult = -1;
        } else {
            timeoutResult = 0;
        }
        if (timeoutResult != 0) return -1;
        if (func_800BA88C() != 0) {
            saved = *D_800D3C14 & 3;
            while ((flags = func_800B7618()) != 0) {
                if ((flags & 4) && D_800D3950)
                    D_800D3950(*status1, D_800E71D0);
                if ((flags & 2) && D_800D394C)
                    D_800D394C(status[0], D_800E71C8);
            }
            *D_800D3C14 = saved;
        }
        rawResult = *status2;
        /* Retain the byte value before narrowing it for the return path. */
        __asm__("" : "=r"(rawResult) : "0"(rawResult));
        result = (u8)rawResult;
        if (result != 0) {
            status[2] = 0;
            source = D_800E71D8;
            __asm__("" : : "r"(source));
            destination = outBuffer;
            if (outBuffer == 0) goto common_return;
            for (i = 7; i != -1; i--)
                *destination++ = *source++;
            __asm__("" : : "r"(outBuffer));
            return result;
        }
        rawResult = status2[-1];
        /* Retain the byte value before narrowing it for the return path. */
        __asm__("" : "=r"(rawResult) : "0"(rawResult));
        result = (u8)rawResult;
        if (result != 0) {
            status[1] = 0;
            /* Retain the initialized destination across the status update. */
            __asm__("" : "=r"(outBuffer) : "0"(outBuffer));
            destination = outBuffer;
            source = D_800E71D0;
            if (destination == 0) goto common_return;
            for (i = 7; i != -1; i--)
                *destination++ = *source++;
common_return:
            __asm__("" : : "r"(outBuffer));
            return result;
        }
        __asm__("" : "=r"(result) : "0"(result));
    } while (savedMode == 0);
    return 0;
}
