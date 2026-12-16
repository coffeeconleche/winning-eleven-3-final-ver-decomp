#include "common.h"

extern u8 D_800FF748[], D_8010A5A8[];
extern u8 D_8010A320, D_8010A321, D_8010A326, D_8010A327;
extern u8 D_800F109C, D_8010C1D0, D_8010A5B2;
/* Observed five-position ABI: the current implementation consumes positions
 * 1,3,4 and the genuine fifth stack argument; position2 is unused. */
extern void func_80071AF8(u32, u32, u32, u32, u32);
extern u8 *func_8001D004(u32);
extern s32 func_8006F4A8(u32, u32);
extern s32 func_80071D94(s32, s32);
extern u8 func_80071F24(s32, s32);
extern void func_8006FCFC(u32), func_800AB620(s32), func_80072904(void);
extern s32 func_8006FFC4(void), func_8006EC80(u32);

/* Actual caller 70008 dispatches only states 2/5/6, with count 3 or 5.
 * Those paths define the constructor key and exclude transition division by 0.
 * Controller selection retains the original initialized-runtime 0..2 domain;
 * no default controller/key is invented for unsupported raw entry state.
 * The original boot clears both selection F109C and saved selection A326.
 * Their actual constructors, navigation and save/import writers preserve
 * 0..4 (actual counts 3/5, or special 2). Thus selection+1 is 1..5 at the
 * variable shifts below. This lifecycle prerequisite excludes raw-RAM or
 * malformed-save splices and requires valid original packet/driver storage;
 * it does not claim arbitrary byte-state or injected-callback equivalence.
 * Arbitrary raw-byte entry would instead require a low-five-bit shift mask.
 * These are partial byte views of original aligned writable packet storage.
 * Seven scoped bindings and three initialized, consumed-output identities
 * retain measured allocation/order; no storage or observations are added. */
s32 func_80072098(s32 width, s32 count)
{
    s32 result = 0;
    register u8 *bank __asm__("$21") = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *controls = D_8010A5A8;
    u8 *packet;
    register s32 index __asm__("$16");
    s32 offset;
    s32 selectedPosition;
    s32 nextPosition;
    u32 key;
    switch (D_8010A321) {
    case 0:
        switch (D_8010A320) {
        case 2:
            D_800F109C = 0;
            D_8010C1D0 = D_8010A5B2;
            key = 0x62;
            break;
        case 5:
            D_800F109C = 1;
            key = 0x64;
            break;
        case 6:
            D_800F109C = D_8010A326;
            D_8010C1D0 = D_8010A327;
            key = 0x63;
            break;
        }
        func_80071AF8((u8)width, (u8)count, (u8)key, 0x65, 4);
        if (bank[0xABD8] == 2) {
            packet = func_8001D004(0x62);
            if (scratch[0x2E6] >= 5 && (controls[10] & 3) != 0)
                packet[4] = 0xC0;
            else packet[4] = ((controls[10] & 3) << 4) - 0x70;
            index = 1;
            do {
                s32 item = (u8)index;
                index++;
                packet[item * 12 + 4] = -0x70 - (((controls[10] >> (item + 1)) & 1) << 4);
            } while ((u8)index < 5U);
        }
        if (bank[0xABD8] == 6) {
            packet = func_8001D004(0x63);
            packet[0x28] = ((bank[0xABDF] & 1) << 4) - 0x80;
            packet[0x34] = (bank[0xABDF] >> 1) * 16 - 0x40;
        }
        {
            u32 moveKind;
            register s32 coordinate __asm__("$5");
            if (bank[0xABD8] == 5) {
                moveKind = 2;
                coordinate = D_800F109C * 16 - 8;
            } else {
                s32 selectionCoordinate = D_800F109C * 16 - 11;
                moveKind = 2;
                coordinate = ((u8)count - 1) * 8;
                coordinate = selectionCoordinate - coordinate;
            }
            func_8006F4A8(moveKind, coordinate);
        }
        bank[0xABD9]++;
        break;
    case 1:
        if ((u8)func_80071D94((u8)width, (u8)count) == 0) D_8010A321++;
        break;
    case 2:
        func_8006FCFC(0x36);
        offset = -11;
        if (D_8010A320 == 5) {
            offset = 0;
            index = 2;
        } else index = count;
        __asm__("" : "=r"(offset) : "0"(offset));
        switch (func_8006EC80((u8)func_8006FFC4())) {
        case 0x4000:
            selectedPosition = D_800F109C;
            if (selectedPosition < (u8)index - 1) {
                nextPosition = selectedPosition + 1;
                goto store_direction;
            } else selectedPosition = 0;
move_coordinate:
            D_800F109C = selectedPosition;
            {
                u32 moveKind = 2;
                register s32 coordinate __asm__("$5") = (s16)offset;
                register s32 span __asm__("$2") = (u8)index;
                __asm__("" : "=r"(moveKind) : "0"(moveKind));
                span = (span - 1) * 8;
                coordinate -= span;
                coordinate += (u8)selectedPosition * 16;
                func_8006F4A8(moveKind, coordinate);
            }
            goto move_sound;
        case 0x1000:
            nextPosition = D_800F109C;
            if (nextPosition != 0) {
                nextPosition--;
                goto store_direction;
            } else selectedPosition = index - 1;
            goto move_coordinate;
store_direction:
            D_800F109C = nextPosition;
            selectedPosition = nextPosition;
            goto move_coordinate;
        case 0x2000:
        case 0x8000:
            if (bank[0xABD8] == 2) {
                packet = func_8001D004(0x62);
                {
                    u32 selected = D_800F109C;
                    if (selected == 0) {
                        register u32 nextMode __asm__("$2");
                        count = D_8010C1D0 & 3;
                        index = count;
                        if (scratch[0x2E6] >= 5) {
                            if (count == 0) D_8010C1D0 |= 2;
                            nextMode = (u8)index;
                            if (nextMode != 0) goto mode_zero;
                            nextMode = D_8010C1D0 & 3;
                            goto mode_done;
                        }
                        if (func_8006EC80((u8)func_8006FFC4()) == 0x8000) {
                            nextMode = (u8)index;
                            if (nextMode != 0) nextMode = count - 1;
                            else nextMode = 2;
                            goto mode_done;
                        } else {
                            nextMode = (u8)index;
                            if (nextMode < 2) nextMode = count + 1;
                            else goto mode_zero;
                            goto mode_done;
                        }
mode_zero:
                        nextMode = 0;
mode_done:
                        index = nextMode;
                        __asm__("" : "=r"(index) : "0"(index));
                        {
                            u32 scene = scratch[0x2E6];
                            if (scene >= 5 && (u8)index != 0) packet[4] = 0xC0;
                            else packet[4] = (u8)index * 16 - 0x70;
                        }
                        {
                            register u32 packed __asm__("$2") = D_8010C1D0 & 0xFC;
                            packed = index | packed;
                            D_8010C1D0 = packed;
                        }
                    } else {
                        u32 shift = selected + 1;
                        u32 updated = D_8010C1D0 ^ (1U << shift);
                        D_8010C1D0 = updated;
                        packet[selected * 12 + 4] = -0x70 - ((((u8)updated >> shift) & 1) << 4);
                    }
                }
                func_800AB620(0x50D);
            }
            if (bank[0xABD8] == 6 && D_800F109C != 0) {
                packet = func_8001D004(0x63);
                {
                u32 packetChoice = D_800F109C;
                if (packetChoice == 1) {
                    s32 updated = D_8010C1D0 ^ 1;
                    D_8010C1D0 = updated;
                    packet[0x28] = ((updated & 1) << 4) - 0x80;
                } else {
                    u32 fieldOffset = packetChoice * 12U;
                    u8 *field;
                    u32 updated = D_8010C1D0 ^ 2;
                    /* Defined low-word guest address; actual offset and base. */
                    field = (u8 *)(fieldOffset - (0U - (u32)packet));
                    D_8010C1D0 = updated;
                    field[0x1C] = (updated >> 1) * 16 - 0x40;
                }
                }
                goto move_sound;
            }
            break;
move_sound:
            func_800AB620(0x50D);
            break;
        case 0x20:
            if (bank[0xABD8] == 5 && D_800F109C == 0) {
                if (scratch[0x2E1] == 5) {
                    func_8001D004(2)[10] = 3;
                }
                result = 1;
            }
            func_800AB620(0x528);
        case 0x40:
            if (bank[0xABD8] == 6) {
                u32 selected = D_800F109C;
                u32 flags = D_8010C1D0;
                bank[0xABDE] = selected;
                bank[0xABDF] = flags;
            }
            func_800AB620(0x529);
            bank[0xABD9]++;
            break;
        }
        if (scratch[0x2CE] == 0 && bank[0xABD8] == 2) {
            u32 flags = D_8010C1D0;
            controls[10] = flags;
            if (scratch[0x2A1] == 1) {
                u32 firstFlags = *(volatile u8 *)(controls + 10);
                u32 secondFlags;
                u32 thirdFlags;
                u32 fourthFlags;
                bank[0x6454] = (flags & 8) >> 3;
                secondFlags = controls[10];
                bank[0x647C] = (firstFlags & 16) >> 4;
                thirdFlags = controls[10];
                bank[0x64CC] = (secondFlags & 4) >> 2;
                fourthFlags = controls[10];
                bank[0x656C] = (thirdFlags & 4) >> 2;
                bank[0x64F4] = (fourthFlags & 4) >> 2;
                index = 0;
                do {
                    packet = func_8001D004((u8)index);
                    if (controls[10] & 32) {
                        packet[0x28] = 0xD0;
                        packet[0x26] = 16;
                        packet[0x34] = 0xE0;
                        packet[0x32] = 16;
                    } else {
                        packet[0x28] = 0xC8;
                        packet[0x26] = 8;
                        packet[0x34] = 0xC8;
                        packet[0x32] = 8;
                    }
                    index++;
                } while ((u8)index < 2U);
            }
            func_80072904();
        }
        break;
    case 3:
        if ((u8)func_80071F24((u8)width, (u8)count) == 0) {
            D_8010A320 = 0;
            D_8010A321 = 2;
        }
        break;
    }
    return result;
}
