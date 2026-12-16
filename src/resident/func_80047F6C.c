#include "common.h"

/* Native scratch/record access views only; complete layouts, domains and
 * gameplay names are not established here. No storage is defined. */

extern s16 scratchF2 __asm__("0x1F8000F2");
extern s16 scratchF8 __asm__("0x1F8000F8");
extern u8 scratch2A9 __asm__("0x1F8002A9");
extern s16 scratch2B8 __asm__("0x1F8002B8");
extern u8 *scratch2F4 __asm__("0x1F8002F4");
extern u32 func_800484F8(s32, s32, u32, u32);
extern u32 func_8005B36C(s32, s32, s32, s32);
extern u32 func_800B1128(u32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern s32 func_80054A68(u8 *, u32);
extern void func_80048D94(u8 *, u32, u32, u32);
extern void func_80048AD8(u8 *, u32, u32, u32);
extern void func_8005BA78(u8 *, u32, u32);

void func_80047F6C(u8 *record, u32 inputFlag)
{
    u16 *scratch = (u16 *)0x1F800000;
    u32 amount = 48;
    u32 flag = inputFlag;
    u32 counter;
    u32 time;
    u32 angle;
    u32 second;
    u32 distance;
    s32 dx, dz;
    u32 difference;
    u32 result;
    u32 firstByte, secondByte;

    /* Allocation aid: keep the initialized incoming flag copy distinct. */
    __asm__("" : "=r"(flag) : "0"(flag));
    counter = *(u32 *)(record + 0x3A0);
    if (counter >= 49) amount = counter;
    scratchF2 = -128;
    time = func_800484F8(*(s16 *)(record + 2), *(s16 *)(record + 6), amount & 65535, 1) & 255;
    if (scratch2A9 == 0 &&
        *(u32 *)(scratch2F4 + 0x3A0) >= 0x5000U &&
        scratch2B8 == 0x7FFF) {
        s32 x = scratchF8;
        if (record[0x399] != 0) {
            if (-x >= 9186) goto adjustAngle;
        } else if (x >= 9186) {
adjustAngle:
            if (((u8 *)scratch + record[0x398])[0x2CF] == 0) {
                /* Register aids retain the observed byte/test allocation. */
                register u8 raw __asm__("a0") = (*(u8 **)((u8 *)scratch + 0x2F4))[0x3A4];
                register u8 magnitude __asm__("s1");
                register u32 tested __asm__("v0");
                /* Width aid: preserve the captured native byte before promotion. */
                __asm__("" : "=r"(raw) : "0"(raw));
                magnitude = raw;
                if ((raw & 255) >= 128) magnitude = -raw;
                tested = ((u32)magnitude - 16U) & 255U;
                if (tested < 65U) {
                    s32 captured = (s16)scratch[0xF8 / 2];
                    if (record[0x399] == 0) captured -= 128;
                    else captured += 128;
                    scratch[0xF8 / 2] = captured;
                }
            }
        }
    }
    angle = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6),
                         (s16)scratch[0xF8 / 2], (s16)scratch[0xFC / 2]);
    second = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6),
                          (s16)scratch[0x36 / 2], (s16)scratch[0x66 / 2]);
    dx = *(s16 *)(record + 2) - (s16)scratch[0xF8 / 2];
    dz = *(s16 *)(record + 6) - (s16)scratch[0xFC / 2];
    distance = func_800B1128((u32)((long long)dx * dx) + (u32)((long long)dz * dz));
    if (distance >= 64) {
        u32 facing = (*(u8 **)((u8 *)scratch + 0x2F4))[0x3A4];
        difference = (facing - angle) & 255;
        if (difference >= 129) {
            if ((s32)((angle - facing) & 255) >= 120) goto checkDistance;
            goto ordinary;
        } else {
            if ((s32)difference < 120) goto ordinary;
        }
checkDistance:
        if (distance >= 129) goto ordinary;
    }
    if (*(u16 *)(record + 0x38E) != 1) func_8005BA30(record, 1, 0);
    result = func_8005B7CC(second & 255, record[0x3AA], 8);
    counter = *(u32 *)(record + 0x3A0);
    record[0x3AA] = result;
    if (counter < 19) *(u32 *)(record + 0x3A0) = 0;
    else *(u32 *)(record + 0x3A0) = counter - 18;
    return;
ordinary:
    if (func_80054A68(record, angle & 255) != 0) return;
    if (*(u16 *)(record + 0x38E) == 89) func_8005BA30(record, 4, record[0x390]);
    if (*(u16 *)(record + 0x38E) == 4) {
        if ((flag & 255) != 0 || record[0x38D] == ((u8 *)scratch)[0x2A9]) {
            u32 facing = record[0x3AA];
            difference = (angle - facing) & 255;
            if (difference >= 129) {
                if ((s32)((facing - angle) & 255) < 65) goto accelerate;
                goto fallback;
            } else {
                if ((s32)difference >= 65) goto fallback;
            }
accelerate:
            if (distance / 48U + 2 < time) goto fallback;
            result = func_8005B7CC(angle & 255, record[0x3AA], 4);
            {
                /* Native division traps at 0x3B5 == 2; this C view requires
                 * a nonzero divisor. No speculative guard is introduced. */
                s32 divisor = (s32)record[0x3B5] - 2;
                s32 quotient = (s32)record[0x3B4] / divisor;
                u32 maximum;
                u32 sum;
                record[0x3AA] = result;
                /* Reload aid after the first actual byte store. */
                __asm__("" : "=r"(record) : "0"(record));
                sum = *(u32 *)(record + 0x3A0);
                record[0x3A4] = angle;
                maximum = record[0x3B4];
                sum += quotient;
                *(u32 *)(record + 0x3A0) = sum;
                if (maximum < sum) *(u32 *)(record + 0x3A0) = maximum;
                if (*(u32 *)(record + 0x3A0) < 30) *(u32 *)(record + 0x3A0) = 30;
            }
            return;
fallback:
            func_80048D94(record, angle & 255, second & 255, distance & 65535);
            return;
        }
    }
    firstByte = angle & 255;
    secondByte = second & 255;
    func_80048AD8(record, firstByte, secondByte, distance & 65535);
    if ((flag & 255) != 0 && record[0x3AA] == secondByte &&
        record[0x3A4] == firstByte && *(u32 *)(record + 0x3A0) >= 48 &&
        distance >= 513) {
        func_8005BA78(record, 4, record[0x390]);
    }
}
