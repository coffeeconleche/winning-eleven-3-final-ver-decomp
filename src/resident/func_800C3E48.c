#include "common.h"

extern volatile u16 D_800D55A4;
extern volatile u32 D_800D55B4, D_800D55C4;
extern u32 D_800D55C0;
extern u32 func_800C1B5C(const void *data, u32 size);
extern u32 func_800C1C88(s32 mode, u32 address);

u32 func_800C3E48(const void *data, u32 size)
{
    register u32 address __asm__("$16");
    register u32 shift __asm__("$2");
    u32 result;
    u32 status;

    if (size > 0x7EFF0U)
        size = 0x7EFF0U;

    address = D_800D55A4;
    shift = D_800D55B4;
#if defined(_PSYQ) && defined(__mips__) && (__GNUC__ == 2) && !defined(WE3_PORTABLE_SHIFTS)
    {
        register const void *input __asm__("$4") = data;
        register u32 bytes __asm__("$5");
        /* Load the address and shift count before placing the length in a1. */
        __asm__("" : "=r"(size) : "0"(size), "r"(address), "r"(shift));
        bytes = size;
        /* The call uses a0 and a1. Its delay slot shifts the saved address
         * using the R3000's five count bits. Model the call's register and
         * memory effects even though its return value is discarded. */
        __asm__ volatile(
            ".set\tnoreorder\n"
            "jal func_800C1B5C\n"
            "sllv %0,%0,%3\n"
            ".set\treorder"
            : "=r"(address), "=r"(input), "=r"(bytes), "=r"(shift)
            : "0"(address), "1"(input), "2"(bytes), "3"(shift)
            : "$1", "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
              "$14", "$15", "$24", "$25", "hi", "lo", "$31", "memory");
    }
#else
    address <<= shift & 31U;
    func_800C1B5C(data, size);
#endif
    result = func_800C1C88(-1, address + size);
    status = D_800D55C4;
    D_800D55A4 = (u16)result;
    if (status == 0)
        D_800D55C0 = 0;

    return size;
}
