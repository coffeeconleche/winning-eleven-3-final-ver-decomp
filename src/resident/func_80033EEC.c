#include "common.h"

/* Native record/scratch access views, not complete portable layouts.
 * 2A83C is an opaque native call boundary, not a portable API: its selector
 * fallback uses caller physical s1. Exact caller code supplies initialized
 * scratch base 0x1F800000, preserving the fallback write to 0x1F800001.
 * No restricted selector domain is assumed. */
extern void func_8002A83C(u8 *, u32);
extern void func_80034470(u8 *);
extern void func_80034ACC(u8 *);
extern void func_800479B8(u8 *, u32);
extern void func_8004840C(u8 *);
extern s32 func_8005385C(u8 *, u32);
extern s32 func_80053B44(u8 *);
extern s32 func_8001E6B8(s32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_8005B908(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern void func_8005BA78(u8 *, u32, u32);
extern void func_8005BD1C(u8 *);
extern u8 D_800C6C44[], D_800C6CB0[], D_800C6CD0[];

#define H(o) (*(u16 *)(record + (o)))
#define S(o) (*(s16 *)(record + (o)))
#define W(o) (*(u32 *)(record + (o)))

void func_80033EEC(u8 *record)
{
    u16 *scratch = (u16 *)0x1F800000;
    u32 stage = record[0x397];
    s32 sequence;
    s32 coordinate;
    s32 product;
    record[0x3A7] = 1;
    switch (stage) {
    case 0: {
        u32 next;
        sequence = H(0x38E);
        record[0x3D1] = 4;
        H(0x3C4) = 0;
        S(0x3C6) = 0;
        record[0x3B1] = 0;
        record[0x3B0] = 0;
        switch (sequence) {
        case 1:
        case 0x58:
            S(0x3CC) = 0;
            break;
        case 4:
            S(0x3CC) = 2;
            break;
        default:
            S(0x3CC) = 1;
            break;
        }
        if (record[0x38D] == ((u8 *)scratch)[0x2A8]) {
            if (W(0x3A0) != 0) {
                func_8005BA78(record, 0x26, record[0x390]);
                next = 2;
            } else {
                if (H(0x38E) != 1) func_8005BA30(record, 1, 0);
                /* Retain the record capture after the optional sequence call. */
                __asm__("" : "=r"(record) : "0"(record));
                next = 2;
            }
        } else next = 1;
        record[0x397] = next;
        /* Keep the stage store ahead of the next helper argument capture. */
        __asm__("" : "=r"(record) : "0"(record));
        func_8005BD1C(record);
        record[0x3A4] = record[0x3AA];
        break;
    }
    case 1:
        func_8005BD1C(record);
        if (H(0x3D6) & scratch[record[0x398] + 0x1A/2]) H(0x3C4)++;
        func_8004840C(record);
        func_800479B8(record, 1);
        record[0x3B0]++;
        if (func_8005385C(record, 4) != 0) record[0x397] = 2;
        break;
    case 2:
        func_8005BD1C(record);
        if (H(0x3D6) & scratch[record[0x398] + 0x1A/2]) H(0x3C4)++;
        record[0x3B0]++;
        if (record[0x3B0] < 6) {
            coordinate = (s16)scratch[0x42/2];
            if (coordinate < 0) coordinate = -coordinate;
            if (coordinate < 0x3301) break;
        }
        func_80034470(record);
        break;
    case 3:
        func_8005BD1C(record);
        record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 0x10);
        if (H(0x3D6) & scratch[record[0x398] + 0x1A/2]) H(0x3C4)++;
        if (record[0x390] == 3) {
            if (func_80053B44(record) != 0) func_80034ACC(record);
            record[0x3AB] = record[0x3AA];
            if (record[0x39B] == 0) {
                coordinate = S(2);
                if (coordinate < 0) coordinate = -coordinate;
                if (coordinate < 0x32A1) goto nextStage;
            }
            if (S(0x3CC) == 2 && func_8001E6B8(2) == 0) goto special;
nextStage:
            {
                u32 next = record[0x397] + 1;
                S(0x3CE) = W(0x3A0);
                record[0x397] = next;
            }
        }
        break;
    case 4: {
        u32 value;
        u32 heading;
        func_8005BD1C(record);
        if (record[0x390] == 0x1C) {
            record[0x396] = 0x18;
            record[0x397] = 0;
        }
        value = D_800C6CD0[record[0x390]];
        /* Capture this table byte before later record reads and retain reloads. */
        __asm__("" : "=r"(record) : "0"(record), "r"(value));
        heading = record[0x3AB];
        if (record[0x3AC]) heading -= value;
        else heading += value;
        record[0x3AA] = heading;
        /* Byte times signed halfword fits s32 over the complete domain. */
        product = D_800C6CB0[record[0x390]] * S(0x3CE);
        W(0x3A0) = product / 180;
        break;
    }
    case 5:
        func_8005BD1C(record);
        if (record[0x390] < 0x1B) {
            if (H(0x3D6) & scratch[record[0x398] + 0x1A/2]) H(0x3C4)++;
            record[0x3AA] = func_8005B7CC(record[0x3AB], record[0x3AA], 0xA);
            if (record[0x390] == 0x1A && func_80053B44(record) != 0) func_80034ACC(record);
        }
        if (record[0x390] == 0x1B) {
            if (record[0x39B] != 0 && S(0x3CC) == 2 && func_8001E6B8(2) == 0) {
special:
                record[0x396] = 0x14;
                record[0x397] = 0x10;
            } else {
                S(0x3C6) = 0;
                record[0x396] = 4;
                record[0x397] = 4;
                record[0x3AB] = record[0x3AA];
            }
        }
        break;
    case 6: {
        u8 frame;
        func_8005BD1C(record);
        frame = record[0x390];
        if (frame < 8) {
            u32 value;
            u32 heading;
            u32 next;
            u32 flag;
            /* The observed eighth byte crosses the existing C6C44 label. */
            value = D_800C6C44[frame];
            flag = record[0x3AC];
            heading = record[0x3AB];
            next = flag ? heading - value : heading + value;
            record[0x3AA] = next;
            if (record[0x390] == 7 && func_80053B44(record) != 0) func_80034ACC(record);
        } else {
            u32 value;
            if (frame == 9) func_8005BA30(record, 0x54, 0x10);
            if (record[0x390] == 0x1A) {
                record[0x396] = 0x18;
                record[0x397] = 0;
            }
            value = W(0x3A0);
            if (value < 19) W(0x3A0) = 0;
            else W(0x3A0) = value - 18U;
        }
        break;
    }
    }
    if (record[0x396] == 9) func_8002A83C(record, record[0x3C6]);
    func_8005B908(record);
}
