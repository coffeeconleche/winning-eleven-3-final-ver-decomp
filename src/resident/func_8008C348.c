#include "common.h"
extern void func_800512B8(u8 *, u32);
extern void func_80094FF4(u8 *);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005BD1C(u8 *);
extern u32 func_8005B7CC(u32, u32, u32);
extern u32 func_8008BD20(u8 *);
extern void func_8005B908(u8 *);
extern void func_800954E8(u8 *);

/* Partial native record and scratchpad views. The caller passes this record
 * to func_80094FF4, which may change it and the scratchpad. Halfword and word
 * accesses require the same alignment as the original instructions.
 * The complete record layout and historical helper declarations are unknown. */
void func_8008C348(u8 *object)
{
    u8 *scratch = (u8 *)0x1F800000;
    s32 x;
    s32 angle;
    u32 result;
    func_800512B8(object, 4);
    switch (object[0x397]) {
    case 0:
        object[0x3D1] = 0;
        func_80094FF4(object);
        x = *(s16 *)(object + 2);
        if (x < 0) x = -x;
        *(u32 *)(object + 0x3A0) = 0;
        if (x >= 0x28F1) {
            func_8005BA30(object, 0x69, 0);
            object[0x3A4] = object[0x399] << 7;
            object[0x397]++;
        } else {
            func_8005BA30(object, 0x69, 0x2D);
            object[0x397] = 2;
            object[0x3A4] = (object[0x399] ^ 1) << 7;
        }
        break;
    case 1:
        func_8005BD1C(object);
        object[0x3AA] = func_8005B7CC((object[0x399] << 7) & 0x80, object[0x3AA], 16);
        angle = 0x1C0 - object[0x3AA];
        *(u16 *)(object + 0x26) = (angle % 256) * 16;
        if (object[0x390] < 0x26) *(u32 *)(object + 0x3A0) = 18;
        if (object[0x390] == 0x2D) {
            object[0x396] = 0x81;
            object[0x397] = 0;
        }
        break;
    case 2:
        func_8005BA30(object, 0x69, (u8)(object[0x390] - 1));
        object[0x3AA] = func_8005B7CC((object[0x399] << 7) & 0x80, object[0x3AA], 16);
        angle = 0x1C0 - object[0x3AA];
        *(u16 *)(object + 0x26) = (angle % 256) * 16;
        if (object[0x390] >= 8) *(u32 *)(object + 0x3A0) = 18;
        if (object[0x390] == 0) {
            object[0x396] = 0x81;
            object[0x397] = 0;
        }
        break;
    }
    if (object[0x39A] == 0 && object[0x3AA] == (object[0x399] << 7)) {
        if ((*(u16 *)(object + 0x3D6) & *(u16 *)(scratch + 0x1A + 2 * object[0x398])) != 0) {
            x = *(s16 *)(object + 2);
            if (x < 0) x = -x;
            if (x >= 0x2563) {
                object[0x396] = 0x94;
                object[0x397] = 0;
                goto finish;
            }
        }
        if (((*(u16 *)(scratch + 0x12 + 2 * object[0x398]) |
              *(u16 *)(scratch + 0x16 + 2 * object[0x398])) &
              *(u16 *)(object + 0x3D6)) != 0) {
            result = (u8)func_8008BD20(object);
            *(u16 *)(object + 0x3C2) = result;
            if (result != 0) {
                object[0x396] = 0x92;
                object[0x397] = 0;
            }
        }
    }
finish:
    object[0x3B1]++;
    func_8005B908(object);
    *(u32 *)(object + 0x3A0) = 0;
    scratch[0x332] = 0;
    func_800954E8(object);
}
