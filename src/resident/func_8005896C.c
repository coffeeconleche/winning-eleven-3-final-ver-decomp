#include "types.h"

/* Recovered guest-memory/caller views, not complete native structures or a
 * portable host API. The sole known caller ignores this function's result.
 * 4F3CC is imported as its actual no-argument raw-word return: both unsigned
 * divisions below are defined for every returned bit pattern. Its invalid
 * settings-mode register residue is an unresolved callee issue, not a hidden
 * argument, a fabricated return, or a settings-range assumption here.
 * 1E6B8(n), for these positive n, returns a signed remainder in [1-n,n-1];
 * additions remain signed-safe and explicit byte casts preserve negative bits.
 */
extern u8 D_800FF748[], D_8010A5A8[], D_800C7D6C[];
extern u8 D_8010A323, D_8010A397, D_8010A3A9, D_800E6C68;
extern void func_800AB620(s32);
extern s32 func_8001E6B8(s32);
extern s32 func_80057AE4(u8 *, u32, u32);
extern s32 func_80087BF8(void);
extern u32 func_8004F3CC(void);
extern void func_8005A1F0(u32, u32);
extern void func_80058FCC(u8 *, u32);

#define B(o) (*(u8 *)(scratch+(o)))

void func_8005896C(u8 *record)
{
    u8 *bank;
    u8 *settings;
    u32 scratch;
    s32 choice;
    u8 flag;
    s32 selected;
    s32 difference;
    s32 count, offset;
    s32 value;

    func_800AB620(0x10);
    bank = D_800FF748;
    settings = D_8010A5A8;
    scratch = 0x1F800000;
    if (D_8010A323 != 0) {
        u8 event = bank[record[0x398]+0xAC70];
        u8 *eventRecord;
        if (event == 0) {
            func_800AB620(func_8001E6B8(3)+0xD58);
            choice = func_8001E6B8(3);
            if ((u32)(B(0x2DF)-2) < 2U && (u8)choice == 1)
                choice = 2;
            func_80057AE4(record,0,0);
            func_800AB620((u8)choice+0xD5B);
        } else {
            func_800AB620((event-1)%3+0xD5E);
            func_800AB620(((s32)bank[record[0x398]+0xAC70]-1)%3+0xD61);
        }
        eventRecord = bank+record[0x398]+0xAC70;
        eventRecord[0]++;
        bank[0xAC72] = record[0x398]^1;
        return;
    }
    if ((u8)func_80087BF8() || B(0x2CE) == 1) {
        choice = (u8)func_8001E6B8(4);
        choice *= 2;
        func_800AB620(choice+0xCF2);
        func_800AB620(choice+0xCF3);
        if (D_8010A397 != 8) return;
        goto extra;
    }
    D_8010A3A9++;
    func_800AB620(D_800C7D6C[(u8)((u32)D_8010A3A9%7U)]*2+0xCFA);
    func_800AB620(D_800C7D6C[(u8)((u32)D_8010A3A9%7U)]*2+0xCFB);
    func_80057AE4(record,0,1);
    if (D_8010A397 == 8) {
extra:
        func_800AB620(func_8001E6B8(7)+0xE00);
        return;
    }
    D_800E6C68 = 0;
    count = 0;
    offset = 0;
    do {
        u8 *entry = bank+(offset+record[0x398]*96);
        if (entry[0x88FD] == record[0x392])
            D_800E6C68++;
        count++;
        offset += 3;
    } while (count < 16);
    {
        u32 mode = (u8)B(0x2DF);
        if (mode >= 2U) {
            s32 phase = (u8)B(0x2E1);
            if (phase == 0 || (flag = 1, phase == 3)) {
                flag = 1;
                if (!(settings[14]&2)) {
                    flag = 0;
                    if (mode == 3) {
                        if (func_8004F3CC()/3600U >= 11U) {
                            /* Matching-only control-flow fence; emits nothing and
                             * prevents sharing the two threshold-result paths. */
                            __asm__("");
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            flag = 0;
            if (mode == 1) flag = func_8004F3CC()/3600U >= 40U;
        }
    }
    if (D_800E6C68 == 3 && !(u8)flag) {
        func_800AB620(func_8001E6B8(7)+0xD1C);
        return;
    }
    selected = record[0x398];
    difference = *(u8 *)((selected|scratch)+0x2D1)-B(0x2D1+(selected^1));
    value = (u8)B(0x2E2);
    if (value != 1 && value != 4) selected = 0;
    if (difference == 0) goto equal;
    if (difference > 0) goto positive;
    if (difference == -1) goto losing;
    goto fallback;
positive:
    if (difference != 1) goto fallback;
    if (func_8001E6B8(2) != 0) {
        func_8005A1F0(B(0x2DD+record[0x398]),0x1006);
        func_800AB620(func_8001E6B8(2)+0xD1A);
        return;
    }
    goto fallback;
equal:
    if (B(0x2D1)+B(0x2D2) == 0) {
        func_8005A1F0(B(0x2DD+record[0x398]),0x1036);
        func_800AB620(func_8001E6B8(2)+0xD0E);
        return;
    }
    if ((u8)flag) {
        if ((u8)selected == record[0x398]) {
            func_8005A1F0(B(0x2DD+(u8)selected),0x1036);
            func_800AB620(func_8001E6B8(3)+0xD12);
            return;
        }
        func_8005A1F0(B(0x2DD+(record[0x398]^1)),0xFD6);
        func_800AB620(func_8001E6B8(5)+0xD15);
        return;
    }
    if ((u8)selected == record[0x398]) {
        func_8005A1F0(B(0x2DD+(u8)selected),0x1006);
        func_800AB620(0xD10);
        return;
    }
    func_8005A1F0(B(0x2DD+(record[0x398]^1)),0xFD6);
    func_800AB620(0xD11);
    return;
losing:
    func_8005A1F0(B(0x2DD+record[0x398]),0x1006);
    if ((u8)flag) func_800AB620(func_8001E6B8(3)+0xD0A);
    else func_800AB620(func_8001E6B8(2)+0xD08);
    bank[0xAC72] = record[0x398];
    return;
fallback:
    func_80058FCC(record,1);
}
