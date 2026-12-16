#include "common.h"

/* Native record/scratch access views, not complete portable layouts.
 * 5B36C consumes four signed low halfwords and returns a byte heading.
 * B1128 consumes/returns full words; narrow only at the actual call site. */
#define scratchF8 (*(s16 *)0x1F8000F8)
#define scratchFC (*(s16 *)0x1F8000FC)
extern u32 func_8005B36C(s32, s32, s32, s32);
extern void func_8005BA30(u8 *, u32, u32);
extern u32 func_800B1128(u32);
extern u32 func_800494C0(u8 *);
extern s32 func_80054A68(u8 *, u32);
extern u32 func_8005B7CC(u32, u32, u32);
extern void func_80048D94(u8 *, u32, u32, u32);
extern void func_80054A1C(u8 *);
extern void func_8005BA78(u8 *, u32, u32);

void func_800479B8(u8 *inputRecord, u32 inputFlag)
{
    /* Measured allocation and unsigned-halfword load aids. */
    register u8 *record __asm__("s1") = inputRecord;
    register volatile u16 *scratch __asm__("s2") = (u16 *)0x1F800000;
    u32 flag;
    u32 angle;
    u32 second;
    s32 delta;
    u32 distance;
    u32 value;
    u32 difference, counter;
    register s32 coordinateDifference __asm__("v0");
    u32 squareX, squareZ;
    u8 *other;
    u32 result;
    u32 returnedHeading;
    flag = inputFlag;
    returnedHeading = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6), scratchF8, scratchFC);
    /* Preserve the initialized scratch base across the first call. */
    __asm__("" : "=r"(scratch) : "0"(scratch));
    {
        s32 differenceSigned;
        u32 raw = record[0x3AA];
        angle = returnedHeading;
        differenceSigned = angle - raw;
        if (((u32)differenceSigned & 255) < 129) delta = differenceSigned;
        else delta = raw - angle;
    }
    other = *(u8 **)((u8 *)scratch + 0x2F4);
    second = func_8005B36C(*(s16 *)(record + 2), *(s16 *)(record + 6),
                          *(s16 *)(other + 2), *(s16 *)(other + 6));
    if (*(u16 *)(record + 0x38E) == 89) func_8005BA30(record, 4, record[0x390]);
    coordinateDifference = *(s16 *)(record + 2);
    coordinateDifference -= (s16)scratch[0x36/2];
    /* MIPS retains the low word for every full-s16 coordinate difference. */
    squareX = (u32)coordinateDifference * (u32)coordinateDifference;
    coordinateDifference = *(s16 *)(record + 6);
    coordinateDifference -= (s16)scratch[0x66/2];
    squareZ = (u32)coordinateDifference * (u32)coordinateDifference;
    distance = func_800B1128(squareX + squareZ);
    if (((u8 *)scratch)[0x2A9] == 0) {
        if ((s16)scratch[0x4E/2] >= -256) {
            u32 raw = (*(u8 **)((u8 *)scratch + 0x2F4))[0x3A4];
            difference = (raw - second) & 255;
            if (difference >= 129) {
                if ((s32)((second - raw) & 255) >= 126) goto checkDistance;
                goto ordinary;
            } else {
                if ((s32)difference < 126) goto ordinary;
            }
checkDistance:
            if (func_800494C0(record) > 0x90000U) {
                u32 incomingSpeed = *(u32 *)(*(u8 **)((u8 *)scratch + 0x2F4) + 0x3A0);
                if ((incomingSpeed >> 5) + 384 >= distance) {
                    if (incomingSpeed >= 0x6000U && distance < 321) {
                        if (*(u16 *)(record + 0x38E) != 1) func_8005BA30(record, 1, 0);
                        counter = *(u32 *)(record + 0x3A0);
                        if (counter < 19) *(u32 *)(record + 0x3A0) = 0;
                        else *(u32 *)(record + 0x3A0) = counter - 18;
                        return;
                    }
                    flag = 0;
                }
            }
        }
    }
ordinary:
    {
        u8 *callRecord = record;
        /* Keep the captured call argument ahead of the heading mask. */
        __asm__("" : "=r"(callRecord) : "0"(callRecord));
        value = angle & 255;
        if (func_80054A68(callRecord, value) != 0) return;
    }
    if (*(u16 *)(record + 0x38E) == 4) {
        if ((flag & 255) != 0) goto checkAlignment;
        {
            u32 owner = ((u8 *)scratch)[0x2A9];
            if (record[0x38D] != owner) goto notAccelerating;
        }
checkAlignment:
        if (((u32)delta & 255) >= 33) goto notAccelerating;
        {
            s32 quotient;
            u32 accelerated;
            u32 maximum;
            result = func_8005B7CC(value, record[0x3AA], 4);
            /* 23078 initializes 0x3B5 in 3..31, so the divisor is nonzero. */
            quotient = (s32)record[0x3B4] / ((s32)record[0x3B5] - 2);
            record[0x3AA] = result;
            record[0x3A4] = result;
            /* Retain the native reloads after these actual byte stores. */
            __asm__("" : "=r"(record) : "0"(record));
            accelerated = *(u32 *)(record + 0x3A0);
            maximum = record[0x3B4];
            accelerated += quotient;
            *(u32 *)(record + 0x3A0) = accelerated;
            if (maximum < accelerated) *(u32 *)(record + 0x3A0) = maximum;
            if (*(u32 *)(record + 0x3A0) < 30) *(u32 *)(record + 0x3A0) = 30;
            return;
        }
    }
notAccelerating:
    {
        u8 nativeMode = ((u8 *)scratch)[0x29A];
        u32 mode;
        /* Retain the captured native byte before its explicit promotion. */
        __asm__("" : "=r"(nativeMode) : "0"(nativeMode));
        mode = nativeMode & 255;
        if (mode == 1) {
            u32 raw = flag & 255;
            if (raw != 0 && *(u32 *)(record + 0x3A0) >= 48) {
                if (raw != mode) goto fallback;
                difference = (second - angle) & 255;
                if (difference >= 129) {
                    if ((s32)((angle - second) & 255) >= 112) goto runTowards;
                    goto fallback;
                } else {
                    if ((s32)difference < 112) goto fallback;
                }
            }
runTowards:
            coordinateDifference = *(s16 *)(record + 2);
            coordinateDifference -= (s16)scratch[0xF8/2];
            squareX = (u32)coordinateDifference * (u32)coordinateDifference;
            coordinateDifference = *(s16 *)(record + 6);
            coordinateDifference -= (s16)scratch[0xFC/2];
            squareZ = (u32)coordinateDifference * (u32)coordinateDifference;
            func_80048D94(record, angle & 255, second & 255,
                         func_800B1128(squareX + squareZ) & 65535);
        } else {
fallback:
            if (((u8 *)scratch + record[0x398])[0x2CF] == 0) func_80054A1C(record);
            func_8005BA78(record, 38, record[0x390]);
            /* Keep this heading capture after the state-changing call. */
            __asm__ volatile("" : "=r"(angle) : "0"(angle));
            value = angle & 255;
            record[0x3AA] = func_8005B7CC(value, record[0x3AA], 12);
            record[0x3A4] = func_8005B7CC(value, record[0x3A4], 24);
            if (record[0x3AA] == value) {
                *(u32 *)(record + 0x3A0) += 12;
                if (*(u32 *)(record + 0x3A0) >= 49) *(u32 *)(record + 0x3A0) = 48;
            } else {
                *(u32 *)(record + 0x3A0) += 8;
                if (*(u32 *)(record + 0x3A0) >= 35) *(u32 *)(record + 0x3A0) = 34;
            }
        }
    }
    if ((flag & 255) == 0 || *(u32 *)(record + 0x3A0) != 48) return;
    {
        u8 nativeStatus = ((u8 *)scratch)[0x2A9];
        u32 raw;
        /* Retain the second captured native byte before promotion. */
        __asm__("" : "=r"(nativeStatus) : "0"(nativeStatus));
        raw = nativeStatus & 255;
        if (raw == 0) {
            if (((u8 *)scratch + record[0x398])[0x2CF] != 0 && (s16)scratch[0x31C/2] < 16) return;
        } else if (record[0x38D] != raw) goto reset;
    }
    {
        u32 raw = (*(u8 **)((u8 *)scratch + 0x2F4))[0x3A4];
        difference = (raw - angle) & 255;
        if (difference >= 129) result = (s32)((angle - raw) & 255) < 17;
        else result = (s32)difference < 17;
        if (result == 0) {
            coordinateDifference = *(s16 *)(record + 2);
            coordinateDifference -= (s16)scratch[0xF8/2];
            squareX = (u32)coordinateDifference * (u32)coordinateDifference;
            coordinateDifference = *(s16 *)(record + 6);
            coordinateDifference -= (s16)scratch[0xFC/2];
            squareZ = (u32)coordinateDifference * (u32)coordinateDifference;
            /* This final test interprets the wrapped sum as a signed word. */
            if ((s32)(squareX + squareZ) <= 0x40000) {
                if ((*(u32 *)(*(u8 **)((u8 *)scratch + 0x2F4) + 0x3A0) >> 8) < 48) return;
            }
        }
    }
reset:
    func_80054A1C(record);
    func_8005BA78(record, 4, record[0x390]);
}

