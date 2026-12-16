#include "common.h"

extern volatile u32 D_800D557C;
extern volatile s32 D_800D5114;
extern void func_800AD3D8(void);
extern void D_800C1778(void);
extern void func_800C1E78(void (*callback)(void));
extern s32 func_800ACE38(u32 event, s32 mode, s32 flags, void (*callback)(void));
extern s32 func_800ACE58(s32 handle);
extern void func_800ACE68(void);

void func_800C12C0(void)
{
    s32 handle;

    if (D_800D557C != 0)
        return;

    /* Keep the linked page and displacement separate so the store can
     * occupy the helper's call delay slot. */
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        register u32 enabled __asm__("$2") = 1;
        register u32 page __asm__("$1") = 0x800D0000U;
        __asm__("" : "=r"(page) : "0"(page));
        *(u32 *)(page + 0x557C) = enabled;
    }
#else
    D_800D557C = 1;
#endif
    func_800AD3D8();

#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        u32 callbackPage = 0x800C0000U;
        __asm__("" : "=r"(callbackPage) : "0"(callbackPage));
        func_800C1E78((void (*)(void))(callbackPage + 0x1778));
    }
#else
    func_800C1E78(D_800C1778);
#endif
    handle = func_800ACE38(0xF0000009, 0x20, 0x2000, 0);
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2)
    {
        register s32 argument __asm__("$4") = handle;
        register u32 page __asm__("$1") = 0x800D0000U;
        __asm__("" : "=r"(page) : "0"(page));
        *(s32 *)(page + 0x5114) = argument;
        func_800ACE58(argument);
    }
#else
    D_800D5114 = handle;
    func_800ACE58(handle);
#endif
    func_800ACE68();
}
