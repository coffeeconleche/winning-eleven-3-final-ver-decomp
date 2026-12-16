#include "common.h"

extern u16 D_800E6B76, D_800E6B82, D_800E6B4C;
extern s16 D_800E6B6E, D_800E6AA0, D_800E6BD6, D_800E6B16;
extern s16 D_800E6B84, D_800E6A98, D_800E6A9A;
extern u8 D_800E6BD8, D_800E6B15, D_800E6B14, D_800E6AC8, D_800E6B74;
extern s32 D_800E6BCC;
extern s16 D_800EF89C, D_800EF89E;
extern u8 D_800CE868[], D_800CE86A[];
extern s16 D_800CE7B8[32];
extern u8 D_800CE845[], D_800CE846[], D_800CE86C[];
extern void func_800AAC48(void), func_800AAC90(void), func_800ABB94(void);
extern void func_800C0B78(void), func_800C0B88(void), func_800AC074(void);
extern void func_800AB620(s32);
extern s32 func_800BDFA4(s16, s16, s16);
extern void func_800BCEB8(s16, s16);
extern void func_800BCEF8(s16, s16, u16, u16);
extern void func_800BD040(s16, s16, u16, u16);
extern void func_800A97A0(s16);
extern s32 func_800A9394(s16);
extern s32 func_800A920C(s32);
extern s32 func_800B73F0(u8 *);
/* SsUtAllKeyOff's documented short compatibility argument is unused by this SDK body. */
extern void func_800BD328(s16);
extern s32 func_800C3ED8(s32);

/* Matching-only GCC 2.7.2 allocation views: five initialized, consumed
 * volatile hard-register scalars reserve 20 bytes, rounded to 24, before
 * the genuine four-byte CdlATV packet (an eight-byte compiler slot).
 * Together with 16 outgoing bytes and an eight-byte rounded RA save this
 * naturally yields frame56 and packet at sp40. No padding object exists;
 * the five scalar slots have no generated stack loads/stores.
 *
 * Five measured empty basic asm fences preserve dispatch/case scheduling.
 * They emit no instructions, assert no memory barrier or MMIO volatility,
 * and do not replace C logic. Per-site and joint removals change the match.
 * Register qualifiers/bindings likewise describe this compiler, not the
 * unknown historical source or a portable host interface.
 *
 * Dispatch subtraction and the descending clear address use unsigned wrap.
 * Signed-halfword table offsets and the loop count fit s32. The full-word
 * -1 sentinel to func_800A920C is deliberate; narrowing it changes meaning.
 */

void func_800AB698(s32 command)
{
    register volatile s32 setting __asm__("$2");
    register volatile s32 index __asm__("$2");
    register volatile s32 value __asm__("$4");
    register volatile s32 count __asm__("$3");
    register volatile u32 walk __asm__("$2");
    u8 volume[4];

    D_800E6B82 = D_800E6B76 - 0x100;
    if (((u32)command - 1U) >= 17U) return;
    __asm__ __volatile__("");
    switch (command) {
    case 2:
        if (D_800E6BD8 == 0) {
            D_800E6BD8 = 1;
            func_800AAC48();
            func_800BDFA4(22, 0, 0);
            index = D_800EF89E * 8;
            func_800BCEB8(*(s16 *)(D_800CE868 + index), *(s16 *)(D_800CE86A + index));
            index = D_800EF89C * 8;
            func_800BCEB8(*(s16 *)(D_800CE868 + index), *(s16 *)(D_800CE86A + index));
            func_800BCEF8(*(s16 *)D_800CE868, *(s16 *)D_800CE86A, 95, 95);
            if (D_800E6B76 < 0x200U) {
                if (D_800E6B76 != 0)
                    func_800BD040(0, D_800CE845[D_800E6B82 * 32], 50, 50);
            } else if ((u32)(D_800E6B4C - 3) < 2U) {
                setting = (s16)D_800E6B4C;
                if (setting == 3) setting = 60; else setting = 68;
                D_800E6B4C = setting;
            }
            func_800AB620(0x513);
        } else {
            func_800A97A0(D_800E6AA0);
            func_800BCEB8(*(s16 *)D_800CE868, *(s16 *)D_800CE86A);
            index = D_800EF89E * 8;
            func_800BCEF8(*(s16 *)(D_800CE868 + index), *(s16 *)(D_800CE86A + index),
                D_800CE86C[index], (D_800CE86C + 1)[index]);
            if (D_800E6B76 < 0x200U) {
                if (D_800E6B76 != 0) {
                    index = D_800E6B82 * 32;
                    func_800BD040(0, D_800CE845[index], D_800CE846[index], (D_800CE846 + 1)[index]);
                }
            } else {
                if ((u32)(D_800E6B4C - 60) < 2U) {
                    func_800A9394(1);
                    D_800E6B4C = 62;
                }
                if ((s16)D_800E6B4C == 68 || (s16)D_800E6B4C == 71) {
                    value = -1;
                    if (D_800E6B6E != 0) value = D_800E6B76;
                    func_800A920C(value);
                    D_800E6B4C = 70;
                }
            }
            D_800E6BD8 = 0;
            func_800AC074();
        }
        break;
    case 3:
        D_800E6B15 = 1;
        break;
    case 4:
        D_800E6B14 = 1;
        D_800E6B15 = 0;
        D_800E6BD6 = 0;
        func_800C0B78();
        volume[0] = 80;
        volume[1] = 80;
        volume[2] = 80;
        volume[3] = 80;
        func_800B73F0(volume);
        break;
    case 5:
        D_800E6B14 = 0;
        D_800E6B15 = 0;
        D_800E6BD6 = 4;
        func_800C0B88();
        volume[0] = 127;
        volume[1] = 0;
        volume[2] = 127;
        volume[3] = 0;
        func_800B73F0(volume);
        break;
    case 6:
        if ((u32)(D_800E6B4C - 3) < 2U) {
            __asm__ __volatile__("");
            D_800E6B16 = 1;
        }
        break;
    case 7:
        if ((u32)(D_800E6B4C - 3) < 2U) {
            __asm__ __volatile__("");
            D_800E6B16 = 2;
        }
        break;
    case 8:
        if ((u32)(D_800E6B4C - 3) < 2U) {
            __asm__ __volatile__("");
            D_800E6B16 = 3;
        }
        break;
    case 9:
        if ((u32)(D_800E6B4C - 3) < 2U) {
            __asm__ __volatile__("");
            D_800E6B16 = 8;
        }
        break;
    case 10:
        func_800ABB94();
        break;
    case 15:
        D_800E6B84 = 0;
        func_800AAC48();
        func_800BD328(0);
    case 14:
        func_800ABB94();
        D_800E6B76 = 0;
        func_800AAC90();
        D_800E6BD8 = 0;
        D_800E6AC8 = 0;
        break;
    case 1:
        func_800AAC90();
        func_800AAC48();
        D_800E6BD8 = 0;
        D_800E6B76 = 0;
        break;
    case 12:
        D_800E6B74 = 1;
        break;
    case 13:
        D_800E6B74 = 0;
        break;
    case 17:
        func_800C3ED8(0);
        func_800AAC48();
    case 16:
        count = 31;
        walk = (u32)&D_800CE7B8[31];
        do {
            *(s16 *)walk = 0;
            --count;
            walk -= 2;
        } while (count >= 0);
        D_800E6A98 = 0;
        D_800E6A9A = 0;
        if (D_800E6BCC < 2000) D_800E6B84 = 0;
        break;
    }
}
