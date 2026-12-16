#include "common.h"

extern s8 D_800FB578;
extern u32 D_800D4F0C;
extern s16 D_800E78D8[];
extern u16 D_8010A3E2;
extern void func_800BFCD8(u32 voice);
extern void func_800BFD18(s32 unused);

/* R3000 SLLV uses the low five bits of the count. It writes one GPR
 * and touches neither memory nor HI/LO. Keep the C fallback defined. */
#if defined(_PSYQ) && defined(__mips__) && !defined(WE3_PORTABLE_SHIFTS)
#define SHIFT_VOICE_BIT(one, index) ({ \
    u32 bit; \
    __asm__("sllv %0,%1,%2" : "=r"(bit) : "r"(one), "r"(index)); \
    bit; \
})
#else
#define SHIFT_VOICE_BIT(one, index) ((one) << ((index) & 31U))
#endif

/* Use v0 for the addressed halfword and keep page setup out of branch slots. */
#define VOICE_FIELD(offset, field_offset) ({ \
    register u32 page __asm__("$2"); \
    __asm__("" : : : "$2"); \
    page = 0x800E0000U; \
    __asm__("" : "=r"(page) : "0"(page)); \
    *(s16 *)(page + offset + (field_offset)); \
})

s32 func_800BF1FC(s32 first, s32 second, s32 third, u32 tag)
{
    u8 voice = 0;
    s32 matches = 0;

    if (D_800FB578 > 0) {
        /* Compare the sign-extended record fields against the narrowed keys. */
        u32 one = 1;
        s32 filter = (u16)tag;
        s32 key3 = (s16)third;
        s32 key1 = (s16)first;
        s32 key2 = (s16)second;

        do {
            /* BFCD8 consumes the index in a0. BFD18 reads the stored index. */
            u32 index = voice;

            if (!(D_800D4F0C & SHIFT_VOICE_BIT(one, index))) {
                u32 offset = index * 54U;
                if (VOICE_FIELD(offset, 0x78E6U) == filter &&
                    VOICE_FIELD(offset, 0x78ECU) == key3 &&
                    VOICE_FIELD(offset, 0x78E8U) == key1 &&
                    VOICE_FIELD(offset, 0x78F0U) == key2) {
                    if (*(s16 *)((u8 *)D_800E78D8 + offset) == 0xFF) {
                        matches++;
                        func_800BFCD8(index);
                    } else {
                        D_8010A3E2 = voice;
                        func_800BFD18(0);
                        matches++;
                    }
                }
            }
            voice++;
        } while (voice < D_800FB578);
    }
    return matches;
}
