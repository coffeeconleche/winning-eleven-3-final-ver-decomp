#include "common.h"

typedef struct Record18 {
    u8 unknown[12];
    u16 first;
    u16 last;
    u8 trailing[2];
} Record18;

extern Record18 D_80123020[];
extern Record18 *D_80123044;
extern u8 *D_800F0FEC;
extern u8 D_800FF748[], D_800EF788[], D_800EF78B[];
extern u8 D_800CA30C[], D_8012235C[], D_8012235D[];
extern u8 *func_8001D004(u32);
extern s32 func_8006FAF4(u32, u32, u32);
extern s32 func_8006FB30(u32, u32, u32, u32);
extern s32 func_8006FB90(u32, u32, u32);
extern s32 func_8006FBCC(u32, u32, u32);

#define PTR(base, offset) ((u8 *)((u32)(base) + (u32)(offset)))

/*
 * WE3_PORTABLE_REFERENCE selects the ordinary C reference for this 32-bit
 * address space. The matching path uses GCC register bindings and empty
 * constraints to preserve observed allocation and read order. Each constraint
 * carries initialized values; tied outputs are identities and emit no code.
 */
#if defined(WE3_PORTABLE_REFERENCE)
void func_80120A58(u32 argument)
{
    u32 side = argument & 0xFF;
    Record18 *selected = (Record18 *)PTR(D_80123020, side * 18);
    u16 row = selected->first;
    u32 pos;
    u32 side11;
    u32 side128;
    u8 *sideBase;
    u8 *lineTable;
    u8 *scratch = (u8 *)0x1F800000;
    u8 *items;
    u32 digit;
    u32 icon;
    u32 j;
    u32 value;
    u32 number;
    u32 a2;
    u32 a3;

    D_80123044 = selected;
    pos = row;
    if (selected->last < pos) return;
    side11 = side * 11;
    sideBase = PTR(D_800FF748, side * 22);
    lineTable = PTR(sideBase, 0x8E9C);
    side128 = side << 7;
    do {
        D_800F0FEC = PTR(D_800EF788, side11 * 8 + lineTable[pos] * 4);
        items = func_8001D004(side + 0x73);
        if ((u8)(D_800F0FEC[0] / 10) != 0) {
            PTR(items, (pos - D_80123044->first) * 24)[10] = 0x1D;
            PTR(items, (pos - D_80123044->first) * 24)[4] = (D_800F0FEC[0] / 10) * 8 - 0x80;
            PTR(items, (pos - D_80123044->first) * 24)[16] = (u8)(D_800F0FEC[0] % 10) * 8 - 0x80;
            *(u16 *)PTR(items, (pos - D_80123044->first) * 24 + 18) = side * 180 - 0x5E;
        } else {
            PTR(items, (pos - D_80123044->first) * 24)[10] = 0x5B;
            PTR(items, (pos - D_80123044->first) * 24)[16] = (u8)(D_800F0FEC[0] % 10) * 8 - 0x80;
            *(u16 *)PTR(items, (pos - D_80123044->first) * 24 + 18) = side * 180 - 0x62;
        }
        pos = row;
        func_8006FBCC(side + 0x16, pos - D_80123044->first, D_800F0FEC[2] * 16 + 0x30);
        func_8006FAF4(side + 0x16, pos - D_80123044->first, D_800F0FEC[2] + 0x6B);

        if ((u32)(scratch[0x2E1] - 1) < 2U) {
            number = lineTable[pos];
            value = scratch[0x2DD + side] * 132 + number * 6;
            if (PTR(D_800FF748, value + 0x93A9)[0] == 1) {
                func_8006FB30(side + 0x14, pos - D_80123044->first, 8, 0x80);
            } else {
                icon = PTR(D_800FF748, value + 0x93A8)[0] | (PTR(sideBase, 0x88A5)[number] * 16);
                if (icon != 0) {
                    for (j = 0; (u16)j < 15U; j++) {
                        if (D_8012235C[(u16)j * 2] == icon) {
                            func_8006FB30(side + 0x14, pos - D_80123044->first, D_8012235D[(u16)j * 2], 0x80);
                        }
                    }
                } else {
                    func_8006FB30(side + 0x14, pos - D_80123044->first, 0x50, 0x90);
                }
            }
        } else {
            icon = PTR(sideBase, 0x88A5)[lineTable[pos]] * 16;
            if (icon != 0) {
                for (j = 0; (u16)j < 15U; j++) {
                    if (D_8012235C[(u16)j * 2] == icon) {
                        func_8006FB30(side + 0x14, pos - D_80123044->first, D_8012235D[(u16)j * 2], 0x80);
                    }
                }
            } else {
                func_8006FB30(side + 0x14, pos - D_80123044->first, 0x50, 0x90);
            }
        }
        pos = row;
        digit = lineTable[pos];
        if (digit < 11) {
            a2 = side << 7;
            a3 = digit << 4;
        } else {
            a2 = side128 + 0x40;
            a3 = (digit - 11) << 4;
        }
        func_8006FB30(side + 14, pos - D_80123044->first, a2, a3);
        pos = row;
        if (pos >= 11) {
            func_8006FAF4(side + 14, pos - D_80123044->first, 0x69);
            a2 = D_800F0FEC[1] << 4;
        } else {
            func_8006FAF4(side + 14, pos - D_80123044->first, 8);
            a2 = D_800CA30C[scratch[0x2FD + side] * 11 + pos] << 4;
        }
        func_8006FB90(side + 12, pos - D_80123044->first, a2);
        pos = row;
        if (PTR(sideBase, 0x88A5)[lineTable[pos]] >= 2) {
            func_8006FAF4(side + 14, pos - D_80123044->first, 0x6A);
        }
        if ((u32)(scratch[0x2E1] - 1) < 2U) {
            number = lineTable[(u16)row];
            value = scratch[0x2DD + side] * 132 + number * 6;
            if (PTR(D_800FF748, value + 0x93A9)[0] == 1) {
                func_8006FAF4(side + 14, pos - D_80123044->first, 0x6A);
            }
        }
        pos = row;
        if (D_800EF78B[lineTable[pos] * 4 + side11 * 8] & 0x10) {
            func_8006FAF4(side + 14, pos - D_80123044->first, 0x6A);
        }
        row++;
        pos = row;
    } while (D_80123044->last >= pos);
}
#else
void func_80120A58(u32 argument)
{
    register u32 input __asm__("$4") = argument & 0xFF;
    register u32 side __asm__("$18");
    Record18 *selected = (Record18 *)PTR(D_80123020, input * 18);
    u16 row = selected->first;
    u32 pos;
    u32 side11;
    register u32 side3 __asm__("$22");
    u32 side128;
    register u8 *sideBase __asm__("$23");
    register u8 *lineTable __asm__("$21");
    register u8 *scratch;
    u8 *items;
    register u8 *currentLine __asm__("$16");
    u32 icon;
    u32 j;
    u32 value;
    u32 a2;
    register u32 digitNum __asm__("$5");
    register u8 *lookupBase;
    register u8 *lookupFirst __asm__("$4");
    register u8 *lookupLast __asm__("$3");

    D_80123044 = selected;
    pos = row;
    if (selected->last < pos) return;
    scratch = (u8 *)0x1F800000;
    __asm__("" : "=r"(scratch) : "0"(scratch));
    side = input;
    lookupBase = D_800FF748;
    {
        register u32 twice __asm__("$2") = side << 1;
        side3 = twice + side;
    }
    side11 = side3 * 4 - side;
    {
        register u32 offset __asm__("$2") = side11 << 1;
        __asm__ volatile("" : "=r"(offset) : "0"(offset) : "memory");
        sideBase = (u8 *)(offset + (u32)lookupBase);
        __asm__ volatile("" : : "r"(lookupBase), "r"(sideBase));
    }
    {
        register u32 offset __asm__("$2") = 0x8E9C;
        __asm__("" : "=r"(offset) : "0"(offset));
        lineTable = PTR(sideBase, offset);
    }
    side128 = side << 7;
loop_entry:
        {
            register u32 lineValue __asm__("$3");
            register u32 rowOffset __asm__("$5");
            register u32 indexed __asm__("$3");
            register u8 *table __asm__("$2");
            register u8 *record __asm__("$5");
            lineValue = lineTable[pos];
            __asm__ volatile("" : "=r"(lineValue) : "0"(lineValue) : "memory");
            table = D_800EF788;
            rowOffset = side11 * 8;
            __asm__("" : "=r"(table), "=r"(rowOffset) : "0"(table), "1"(rowOffset), "r"(lineValue));
            indexed = lineValue * 4 + (u32)table;
            record = (u8 *)(rowOffset + indexed);
            D_800F0FEC = record;
            __asm__ volatile("" : : "r"(record) : "memory");
        }
        items = func_8001D004(side + 0x73);
        if ((u8)(D_800F0FEC[0] / 10) != 0) {
            PTR(items, (pos - D_80123044->first) * 24)[10] = 0x1D;
            {
                register u8 actualDigit __asm__("$2");
                register u32 start __asm__("$2");
                register u8 *entry __asm__("$3");
                u32 result;
                actualDigit = D_800F0FEC[0];
                result = (actualDigit / 10) * 8 - 0x80;
                start = D_80123044->first;
                __asm__("" : "=r"(start) : "0"(start));
                entry = (u8 *)((pos - start) * 24 + (u32)items);
                __asm__("" : "=r"(entry) : "0"(entry));
                entry[4] = result;
            }
            {
                register u32 start __asm__("$2");
                register u8 *entry __asm__("$4");
                u32 result;
                digitNum = D_800F0FEC[0];
                __asm__("" : "=r"(digitNum) : "0"(digitNum));
                result = (u8)(digitNum % 10) * 8 - 0x80;
                start = D_80123044->first;
                __asm__("" : "=r"(start) : "0"(start));
                entry = (u8 *)((pos - start) * 24 + (u32)items);
                __asm__("" : "=r"(entry) : "0"(entry));
                entry[16] = result;
            }
            *(u16 *)PTR(items, (pos - D_80123044->first) * 24 + 18) = side3 * 60 - 0x5E;
        } else {
            PTR(items, (pos - D_80123044->first) * 24)[10] = 0x5B;
            {
                register u32 start __asm__("$2");
                register u8 *entry __asm__("$4");
                u32 result;
                digitNum = D_800F0FEC[0];
                __asm__("" : "=r"(digitNum) : "0"(digitNum));
                result = (u8)(digitNum % 10) * 8 - 0x80;
                start = D_80123044->first;
                __asm__("" : "=r"(start) : "0"(start));
                entry = (u8 *)((pos - start) * 24 + (u32)items);
                __asm__("" : "=r"(entry) : "0"(entry));
                entry[16] = result;
            }
            *(u16 *)PTR(items, (pos - D_80123044->first) * 24 + 18) = side3 * 60 - 0x62;
        }
        {
            register u32 helperIndex __asm__("$16") = side + 0x16;
            register u32 helperArg __asm__("$4") = helperIndex;
            __asm__("" : "=r"(row) : "0"(row), "r"(helperIndex), "r"(helperArg));
            pos = row;
            func_8006FBCC(helperArg, pos - D_80123044->first, D_800F0FEC[2] * 16 + 0x30);
            func_8006FAF4(helperIndex, pos - D_80123044->first, D_800F0FEC[2] + 0x6B);
        }

        if ((u32)(scratch[0x2E1] - 1) < 2U) {
            register u32 selectedNum __asm__("$5");
            register u8 *teamAddr __asm__("$2");
            register u32 teamValue __asm__("$4");
            selectedNum = lineTable[pos];
            __asm__ volatile("" : "=r"(selectedNum) : "0"(selectedNum) : "memory");
            teamAddr = PTR(scratch, side);
            __asm__("" : "=r"(teamAddr) : "0"(teamAddr), "r"(selectedNum));
            __asm__("" : : "r"(lookupBase), "r"(selectedNum), "r"(teamAddr));
            teamValue = teamAddr[0x2DD];
            __asm__("" : "=r"(selectedNum), "=r"(teamValue) : "0"(selectedNum), "1"(teamValue));
            value = selectedNum * 6 + teamValue * 132;
            lookupFirst = PTR(lookupBase, value);
            if (lookupFirst[0x93A9] == 1) {
                func_8006FB30(side + 0x14, pos - D_80123044->first, 8, 0x80);
            } else {
                {
                    register u32 offset __asm__("$2") = 0x88A5;
                    register u32 iconValue __asm__("$3");
                    register u32 glyph __asm__("$2");
                    register u32 attribute __asm__("$3");
                    __asm__("" : "=r"(offset) : "0"(offset));
                    glyph = PTR(sideBase, offset)[selectedNum];
                    attribute = lookupFirst[0x93A8];
                    __asm__("" : "=r"(glyph), "=r"(attribute) : "0"(glyph), "1"(attribute));
                    iconValue = attribute | (glyph * 16);
                    __asm__("" : "=r"(iconValue) : "0"(iconValue));
                    j = 0;
                if (iconValue != 0) {
                    icon = iconValue;
icon_loop_1:
                    if (D_8012235C[(u16)j * 2] == icon) {
                        func_8006FB30(side + 0x14, pos - D_80123044->first, D_8012235D[(u16)j * 2], 0x80);
                    }
                    j++;
                    if ((u16)j < 15U) goto icon_loop_1;
                } else {
                    func_8006FB30(side + 0x14, pos - D_80123044->first, 0x50, 0x90);
                }
                }
            }
        } else {
            {
                register u32 offset __asm__("$3") = 0x88A5;
                register u32 iconValue __asm__("$2");
                register u8 *linePos __asm__("$2") = PTR(lineTable, pos);
                __asm__("" : "=r"(linePos) : "0"(linePos));
                __asm__("" : "=r"(offset) : "0"(offset));
                iconValue = PTR(sideBase, offset)[*linePos] * 16;
                __asm__("" : "=r"(iconValue) : "0"(iconValue));
            if (iconValue != 0) {
                j = 0;
                __asm__("" : "=r"(j), "=r"(iconValue) : "0"(j), "1"(iconValue));
                icon = iconValue;
icon_loop_2:
                if (D_8012235C[(u16)j * 2] == icon) {
                    func_8006FB30(side + 0x14, pos - D_80123044->first, D_8012235D[(u16)j * 2], 0x80);
                }
                j++;
                if ((u16)j < 15U) goto icon_loop_2;
            } else {
                func_8006FB30(side + 0x14, pos - D_80123044->first, 0x50, 0x90);
            }
            }
        }
        {
            register u32 rowNow __asm__("$3");
            register u32 digitNow __asm__("$7");
            register u32 slotArg __asm__("$4");
            register u32 start __asm__("$5");
            register Record18 *active __asm__("$2");
            rowNow = (u16)row;
            __asm__("" : "=r"(rowNow) : "0"(rowNow));
            digitNow = lineTable[rowNow];
            slotArg = side + 14;
            if (digitNow < 11) {
                __asm__ volatile("" : : "r"(digitNow) : "memory");
                active = D_80123044;
                __asm__("" : "=r"(active) : "0"(active));
                a2 = side << 7;
                start = active->first;
                __asm__("" : "=r"(digitNow) : "0"(digitNow), "r"(start));
                digitNow = digitNow << 4;
            } else {
                digitNow = digitNow - 11;
                __asm__("" : "=r"(digitNow) : "0"(digitNow));
                digitNow = digitNow << 4;
                __asm__ volatile("" : : "r"(digitNow) : "memory");
                active = D_80123044;
                __asm__ volatile("" : : "r"(side128), "r"(active));
                start = active->first;
                __asm__("" : "=r"(start) : "0"(start));
                a2 = side128 + 0x40;
            }
            func_8006FB30(slotArg, rowNow - start, a2, digitNow);
        }
        {
            register u32 rowCheck __asm__("$16") = (u16)row;
            register u32 firstArg __asm__("$4");
            register u32 secondArg __asm__("$5");
            register u32 thirdArg __asm__("$6");
            __asm__("" : "=r"(rowCheck) : "0"(rowCheck));
            if (rowCheck >= 11) {
                firstArg = side + 14;
                func_8006FAF4(firstArg, rowCheck - D_80123044->first, 0x69);
                firstArg = side + 12;
                secondArg = rowCheck - D_80123044->first;
                thirdArg = D_800F0FEC[1];
                __asm__("" : "=r"(secondArg), "=r"(thirdArg) : "0"(secondArg), "1"(thirdArg));
                thirdArg <<= 4;
            } else {
                firstArg = side + 14;
                func_8006FAF4(firstArg, rowCheck - D_80123044->first, 8);
                {
                    register u32 team __asm__("$3");
                    register u8 *tableBase __asm__("$5");
                    register u32 offset __asm__("$2");
                    register Record18 *current __asm__("$3");
                    register u32 start __asm__("$5");
                    firstArg = side + 12;
                    __asm__ volatile("" : : "r"(firstArg) : "memory");
                    {
                    register u8 *teamAddr __asm__("$2") = PTR(scratch, side);
                    __asm__("" : "=r"(teamAddr) : "0"(teamAddr));
                    team = teamAddr[0x2FD];
                    }
                    __asm__("" : "=r"(team) : "0"(team));
                    tableBase = D_800CA30C;
                    __asm__("" : "=r"(tableBase) : "0"(tableBase), "r"(team));
                    offset = team * 11;
                    __asm__("" : "=r"(offset) : "0"(offset), "r"(tableBase));
                    offset = offset + (u32)tableBase;
                    __asm__("" : "=r"(offset) : "0"(offset), "r"(rowCheck));
                    offset = offset + rowCheck;
                    current = D_80123044;
                    thirdArg = ((u8 *)offset)[0];
                    start = current->first;
                    __asm__("" : "=r"(thirdArg), "=r"(start) : "0"(thirdArg), "1"(start));
                    thirdArg <<= 4;
                    secondArg = rowCheck - start;
                }
            }
            func_8006FB90(firstArg, secondArg, thirdArg);
        }
        pos = row;
        currentLine = PTR(lineTable, pos);
        {
            register u32 offset __asm__("$2") = 0x88A5;
            __asm__("" : "=r"(offset) : "0"(offset));
            if (PTR(sideBase, offset)[*currentLine] >= 2) {
                func_8006FAF4(side + 14, pos - D_80123044->first, 0x6A);
            }
        }
        {
            register u32 finalRow __asm__("$7");
            __asm__("" : "=r"(row) : "0"(row));
            finalRow = (u16)row;
            if ((u32)(scratch[0x2E1] - 1) < 2U) {
                {
                register u32 selectedValue __asm__("$2") = *currentLine;
                register u32 numberTimes3 __asm__("$3");
                register u8 *teamAddr __asm__("$2");
                register u32 teamValue __asm__("$4");
                __asm__ volatile("" : "=r"(selectedValue) : "0"(selectedValue) : "memory");
                __asm__("" : : "r"(lookupBase), "r"(selectedValue));
                numberTimes3 = selectedValue * 3;
                __asm__("" : "=r"(numberTimes3) : "0"(numberTimes3));
                teamAddr = PTR(scratch, side);
                __asm__("" : "=r"(teamAddr) : "0"(teamAddr), "r"(numberTimes3));
                teamValue = teamAddr[0x2DD];
                __asm__("" : "=r"(numberTimes3), "=r"(teamValue) : "0"(numberTimes3), "1"(teamValue));
                value = numberTimes3 * 2 + teamValue * 132;
                lookupLast = PTR(lookupBase, value);
                }
                if (lookupLast[0x93A9] == 1) {
                    register Record18 *active __asm__("$2") = D_80123044;
                    register u32 firstArg __asm__("$4");
                    register u32 start __asm__("$5");
                    __asm__ volatile("" : "=r"(active), "=r"(side) : "0"(active), "1"(side) : "memory");
                    firstArg = side + 14;
                    start = active->first;
                    __asm__("" : : "r"(start));
                    func_8006FAF4(firstArg, pos - start, 0x6A);
                    __asm__("" : "=r"(row) : "0"(row));
                    finalRow = (u16)row;
                }
            }
            {
            register u32 lineValue __asm__("$2") = lineTable[finalRow];
            register u32 group __asm__("$3");
            __asm__ volatile("" : "=r"(lineValue) : "0"(lineValue) : "memory");
            lineValue *= 4;
            group = side11 * 8;
            __asm__("" : "=r"(lineValue), "=r"(group) : "0"(lineValue), "1"(group));
            lineValue += group;
            __asm__("" : "=r"(lineValue) : "0"(lineValue));
            if (D_800EF78B[lineValue] & 0x10) {
                func_8006FAF4(side + 14, finalRow - D_80123044->first, 0x6A);
            }
            }
        }
        row++;
        pos = row;
    if (D_80123044->last >= pos) goto loop_entry;
}
#endif
