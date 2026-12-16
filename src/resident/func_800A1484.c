#include "common.h"

/* Partial byte views of the roster and its per-record decision table. */
extern u8 D_800FF748[];
extern u8 D_8010C328[];
extern u8 func_80052D90(u8 *);
extern s32 func_8009FD40(u8 *);
extern s32 func_8009FD84(u8 *);
extern void func_800A0F30(u8 *,u32,u8 *,u8 *);

/* Select a nearby unlinked record, publishing its identifier and outputs. */
void func_800A1484(u8 *input, u8 *xOutput, u8 *zOutput, u32 distance) {
    /* Actual incoming captures; the distance dies before fields takes s0. */
    register u8 *record __asm__("s2") = input;
    register u32 capturedDistance __asm__("s0") = distance;
    u8 *savedX = xOutput;
    u8 *savedZ = zOutput;
    u8 *records = D_800FF748;
    u8 *scratch = (u8 *)0x1F800000;
    u32 threshold;
    u32 sideStart;
    u32 otherStart;
    u32 otherChoice;
    u32 skipMode;
    u8 *other;
    u8 *fields;
    u8 *scan;
    register s32 count __asm__("s5");
    s32 scanned;
    s32 linked;
    s32 value;
    s32 dx;
    s32 dz;
    u32 dxSquare;
    u32 dzSquare;
    /* These two short product lifetimes do not cross a helper call. */
    register u32 radius __asm__("v0");
    register u32 radiusSquare __asm__("v1");
    u32 offset;
    u8 identifier;
    /* This later byte capture does not overlap the radius-square lifetime. */
    register u32 capturedId __asm__("v1");

    if (!(func_80052D90(record)&0xFF)) {
        offset = record[0x392]*12 + record[0x398]*264;
        threshold = capturedDistance + (*(u32 *)(D_8010C328+offset)>>28)*80;
        sideStart = 13;
        if (record[0x399] == 1) sideStart = 2;
        otherChoice = 13;
        if (record[0x399] == 0) otherChoice = 2;
        other = ((sideStart&0xFF)*1000 + 9000) + records;
        count = 0;
        skipMode = 2;
        otherStart = otherChoice & 0xFF;
        fields = other+0x38D;
        do {
            if (fields[0x53] != 0 && other[0] != 0) {
                switch (record[0x391]) {
                case 18:
                case 20:
                    if (fields[0x53] == skipMode || fields[4] == 5) goto next;
                case 9:
                case 12:
                case 15:
                    if (func_8009FD40(other) != 0) { count++; goto advance; }
                    goto checkDistance;
                case 17:
                case 19:
                    if (fields[0x53] == skipMode || fields[4] == 5) goto next;
                case 10:
                case 11:
                case 14:
                    if (func_8009FD84(other) != 0) { count++; goto advance; }
                    goto checkDistance;
                case 21:
                    if (fields[0x53] == skipMode) goto next;
                    identifier = fields[0];
                    if (identifier == scratch[6] || identifier == scratch[7]) goto next;
                    if (func_8009FD84(other) != 0) { count++; goto advance; }
                    goto checkZ;
                case 22:
                    if (fields[0x53] == skipMode) goto next;
                    identifier = fields[0];
                    if (identifier == scratch[6] || identifier == scratch[7]) goto next;
                    if (func_8009FD40(other) != 0) { count++; goto advance; }
                    goto checkZ;
found:
                    linked = 1;
                    goto testLinked;
                case 23:
                case 24:
                case 25:
                    if (fields[0x53] == skipMode) goto next;
                    identifier = fields[0];
                    if (identifier == scratch[6] || identifier == scratch[7]) goto next;
checkZ:
                    /* Promote before negation: signed16 -32768 becomes 32768. */
                    value = *(s16 *)(fields-0x387);
                    if (value < 0) value = -value;
                    if (value >= 0x8B7) goto next;
                default:
checkDistance:
                    /* Native products/sum wrap as words before signed comparison. */
                    dx = *(s16 *)(record+2) - *(s16 *)(fields-0x38B);
                    dxSquare = (u32)dx * (u32)dx;
                    dz = *(s16 *)(record+6) - *(s16 *)(fields-0x387);
                    dzSquare = (u32)dz * (u32)dz;
                    radius = threshold&0xFFFF;
                    radiusSquare = radius*radius;
                    if ((s32)((dxSquare+dzSquare)&0xFFFF) < (s32)radiusSquare) {
                        linked = 0;
                        scanned = 0;
                        scan = records + ((otherStart%24)&0xFF)*1000;
scanLoop:
                        if (other == scan || scan[0] == 0 || fields[0] != scan[0x3E1]) {
                            scanned++;
                            scan += 1000;
                            if ((u32)(scanned&0xFF) < 10) goto scanLoop;
                        } else {
                            goto found;
                        }
testLinked:
                        if (!(linked&0xFF)) {
                            u32 firstIndex;
                            capturedId = fields[0];
                            firstIndex = record[0x392];
                            record[0x3E2] = 15;
                            record[0x3E3] = 0;
                            record[0x3E1] = capturedId;
                            /* Keep initialized index consumption after ID publication. */
                            __asm__ volatile("" : "=r"(firstIndex) : "0"(firstIndex));
                            offset = firstIndex*12 + record[0x398]*264;
                            count++;
                            if ((s32)((*(u32 *)(D_8010C328+offset)>>28)*10) >= 60) {
                                /* Actual pointer identity preserves the native call path. */
                                __asm__("" : "=r"(record) : "0"(record));
                                func_800A0F30(record,record[0x3E1],savedX,savedZ);
                                return;
                            }
                            goto advance;
                        }
                    }
                    goto next;
                }
            }
next:
            count++;
advance:
            fields -= 1000;
            other -= 1000;
        } while ((u32)(count&0xFF) < 10);
    }
}
