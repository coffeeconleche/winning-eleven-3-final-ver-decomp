#include "common.h"

extern u8 D_800FF748[], D_8010C1D8[];
extern u8 D_801002B0, D_8010C1E7;
extern u32 func_8005B36C(s32, s32, s32, s32);

/* Native byte/halfword views of existing records, not complete object types.
 * The only caller supplies no arguments and ignores the result. */
void func_8009FFB0(void)
{
    u8 *scratch = (u8 *)0x1F800000;
    u8 *base = D_800FF748;
    u8 *output = D_8010C1D8;
    /* Both native scans process ten records; keep the real counter register. */
    register s32 counter __asm__("s2");
    s32 nearCount;
    s32 comparison;
    s32 expected;
    u32 timer, heading;
    u32 selectedIndex;
    u32 recordOffset;
    u8 *record;
    u32 incremented;
    u8 countdown, selector;
    u8 *current, *currentBefore;
    u8 *selectedRecord;
    u8 *field;
    u8 *coordinate;

    if (*(u8 *)(scratch + 0x29A) == 1) {
        incremented = *(u8 *)(scratch + 4) + 1;
        timer = incremented & 0xFF;
        *(u8 *)(scratch + 4) = incremented;
        if (timer >= 0x11U) {
            *(u8 *)(scratch + 0xA) = 1;
        }
        if (timer >= 0x21U) {
            *(u8 *)(scratch + 9) = 1;
            *(u8 *)(scratch + 4) = 0x40;
        }
        countdown = *(u8 *)(scratch + 0xB);
        if (countdown != 0) {
            *(u8 *)(scratch + 0xB) = countdown - 1;
        }
        if (D_8010C1E7 != 0) {
            D_8010C1E7 -= 1;
        } else {
            nearCount = 0;
            if (*(u8 *)(scratch + 0x30B) == 4) {
                output[0] = 0;
                *(u8 *)(scratch + 0xB) = 0;
            } else {
                record = base + 0x7D0;
                if (*(u8 *)((u32)scratch + D_801002B0 + 0x2CF) == 0) {
                    record = base + 0x32C8;
                }
                output[0] = 1;
                counter = 0;
                coordinate = record + 6;
                do {
                    if (*record != 0) {
                        /* Preserve the real coordinate cursor, emitting no instructions. */
                        __asm__("" : "=r"(coordinate) : "0"(coordinate));
                        currentBefore = *(u8 **)(scratch + 0x2F4);
                        heading = func_8005B36C(*(s16 *)(currentBefore + 2), *(s16 *)(currentBefore + 6), *(s16 *)(coordinate - 4), *(s16 *)coordinate);
                        current = *(u8 **)(scratch + 0x2F4);
                        if (((heading - (*(u8 **)(scratch + 0x2F4))[0x3A8]) & 0xFF) >= 0x81U) {
                            heading = func_8005B36C(*(s16 *)(current + 2), *(s16 *)(current + 6), *(s16 *)(coordinate - 4), *(s16 *)coordinate);
                            if ((s32)(((*(u8 **)(scratch + 0x2F4))[0x3A8] - heading) & 0xFF) >= 0x1C) {
                                counter += 1;
                            } else {
                                goto near_heading;
                            }
                        } else {
                            heading = func_8005B36C(*(s16 *)(current + 2), *(s16 *)(current + 6), *(s16 *)(coordinate - 4), *(s16 *)coordinate);
                            if ((s32)((heading - (*(u8 **)(scratch + 0x2F4))[0x3A8]) & 0xFF) < 0x1C) {
near_heading:
                                output[0] = 0;
                                nearCount += 1;
                            }
                            goto next_heading;
                        }
                    } else {
next_heading:
                        counter += 1;
                    }
                    coordinate += 0x3E8;
                    record += 0x3E8;
                } while ((u32)(counter & 0xFF) < 10U);
                if ((u32)(nearCount & 0xFF) < 2U) {
                    *(u8 *)(scratch + 0xB) = 0x10;
                }
                if (output[0] == 1) output[0xF] = 0x10;
            }
        }
        selector = *(u8 *)(scratch + 0x2A9);
        output[0xC] = 0;
        if ((selector & 0xFF) &&
            (selectedIndex = (((selector & 0xFF) % 24U) & 0xFF),
             recordOffset = selectedIndex * 0x3E8,
             selectedRecord = base + recordOffset,
             ((u8)selectedRecord[0x391] >= 0x11U))) {
            record = base + 0x7D0;
            if (*(u8 *)((u32)scratch + base[0xB68] + 0x2CF) == 1) {
                record = base + 0x32C8;
            }
            counter = 0;
            do {
                field = record + 0x38D;
                if (*record == 0) goto next_record;
                if (field[0] == *(u8 *)(scratch + 0x2A9)) goto next_record;
                switch (field[4]) {
                case 0x14:
                case 0x16:
                    comparison = selectedRecord[0x391];
                    if (comparison == 0x12) goto found_record;
                    if (comparison < 0x12) goto next_record;
                    if (comparison >= 0x16) goto next_record;
                    counter++;
                    if (comparison < 0x14) goto advance_record;
                    goto found_record;
                case 0x13:
                case 0x15:
                    comparison = selectedRecord[0x391];
                    if (comparison == 0x13) goto found_record;
                    if (comparison < 0x14) {
                        counter++;
                        if (comparison == 0x11) goto found_record;
                        goto advance_record;
                    }
                    expected = 0x16;
                    goto compare_record;
                case 0x11:
                case 0x12:
                    comparison = selectedRecord[0x391];
                    if (comparison >= 0x1A) goto next_record;
                    if (comparison < 0x17) goto next_record;
                    comparison = 1;
                    if (*(s16 *)(*(u8 **)(scratch + 0x2F4) + 6) < 0) comparison = -1;
                    if (*(s16 *)(field - 0x387) < 0) {
                        expected = -1;
                        counter++;
                        if (comparison == expected) goto found_record;
                        goto advance_record;
                    }
                    expected = 1;
compare_record:
                    counter++;
                    if (comparison != expected) goto advance_record;
                case 0x17:
                case 0x18:
                case 0x19:
found_record:
                    output[0xC] = field[0];
                    return;
                default:
                    break;
                }
next_record:
                counter++;
advance_record:
                /* Preserve the shared advance block; no instructions or clobbers. */
                __asm__ volatile ("");
                record += 0x3E8;
            } while ((u32)(counter & 0xFF) < 10U);
        }
    }
}
